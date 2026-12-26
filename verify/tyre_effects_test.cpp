// needs: effects/tyre_effects.cpp
// Compares tyre smoke, spray, dust and skid marks with effects/tyre_effects.cpp, over runs of consecutive updates.
//   tyre_effects_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/tyre_effects.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0d010000,kOwnCar=0x0d012000,kOtherCar=0x0d014000,kOwnShown=0x0d016000,kOtherShown=0x0d016100,kTable=0x0d017000,kSmokeStore=0x0d018000,kMarkStore=0x0d019000,kMatrix=0x0c0ff000,kEffects=kRace+1272,
    kNewSmoke=0x0c140320,kStartSmoke=0x0c140660,kMoveSmoke=0x0c140980,kEndSmoke=0x0c13e940,kNewMark=0x0c1514e0,kExtendMark=0x0c150b80,kWheelPoint=0x0c028940;
u32 point[4][3],up[3];
struct Output final:idas3::EffectOutput{
    CallLog& calls;u32 smoke=0,mark=0;explicit Output(CallLog& c):calls(c){}
    u32 new_smoke()override{calls.made(kNewSmoke,kSmokeStore);return smoke;}
    void start_smoke(u32 s,int w,float size,u32 color)override{calls.made(kStartSmoke,s,point[w][0],point[w][1],point[w][2],as_bits(size),w,as_bits(1.0f),as_bits(0.8f),as_bits(2.1f),color);}
    void move_smoke(u32 s,int w,float o)override{calls.made(kMoveSmoke,s,point[w][0],point[w][1],point[w][2],as_bits(o));}
    void end_smoke(u32 s)override{calls.made(kEndSmoke,s);}
    u32 new_mark()override{calls.made(kNewMark,kMarkStore);return mark;}
    void extend_mark(u32 k,int w,int d)override{calls.made(kExtendMark,k,point[w][0],point[w][1],point[w][2],up[0],up[1],up[2],d&255);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: tyre_effects_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kEffects,sizeof(idas3::TyreEffects),"tyre effects"},{kSmokeStore+40,32,"kinds of smoke"}};t.scratch.push_back({0x0c380780,0x100,"exception records"});t.scratch.push_back({0x0cb53400,0x400,"exception records"});t.prepare();CallLog calls{t.cpu};
    calls.replace(kNewSmoke,1);calls.replace(kNewMark,1);calls.replace(kEndSmoke,1);for(u32 r:{kStartSmoke,kMoveSmoke,kExtendMark,kWheelPoint,kMatrix,0x0c13ef00u,0x0c1f6260u,0x0c1f64a0u,0x0c1f65c0u,0x0c1f6ac0u,0x0c1fcc60u})calls.replace(r,-1);
    auto& original=calls.original;const auto stack=[&](Cpu& c,u32 k){return m.r32(c.r[15]+4*k);};
    t.cpu.watches.push_back({kStartSmoke,[&](Cpu& c){original.push_back({kStartSmoke,c.r[4],c.r[5],c.r[6],c.r[7],c.fr[4],stack(c,0),stack(c,1),stack(c,2),stack(c,3),stack(c,4)});}});
    t.cpu.watches.push_back({kMoveSmoke,[&](Cpu& c){original.push_back({kMoveSmoke,c.r[4],c.r[5],c.r[6],c.r[7],c.fr[4]});}});
    t.cpu.watches.push_back({kExtendMark,[&](Cpu& c){original.push_back({kExtendMark,c.r[4],c.r[5],c.r[6],c.r[7],stack(c,0),stack(c,1),stack(c,2),stack(c,3)});}});
    t.cpu.watches.push_back({kWheelPoint,[&](Cpu& c){for(u32 k=0;k<3;++k)m.w32(c.r[2]+4*k,point[c.r[5]&3][k]);calls.returns(kWheelPoint,c.r[2]);}});
    t.cpu.watches.push_back({kMatrix,[&](Cpu& c){for(u32 k=0;k<3;++k)m.w32(c.r[2]+16+4*k,up[k]);}});
    m.w32(kRace+1048,kOwnCar);m.w32(kRace+1052,kOtherCar);m.w32(kRace+1268,kSmokeStore);m.w32(kRace+1304,kMarkStore);
    for(u32 car:{kOwnCar,kOtherCar}){m.w32(car+2400,0);m.w32(car+2396,car==kOwnCar?kOwnShown:kOtherShown);m.w32(car+2404+64,kTable);}m.w16(kTable+16,0);m.w32(kTable+20,kMatrix);
    Output out{calls};auto& e=overlay<idas3::TyreEffects>(m,kEffects);auto& kind=overlay<s32[8]>(m,kSmokeStore+40);const auto table=[&](u32 a){return reinterpret_cast<const float*>(m.at(a,4));};
    auto& own=overlay<idas3::CarSnapshot>(m,kOwnShown);auto& other=overlay<idas3::CarSnapshot>(m,kOtherShown);
    bool outside=true,night=false,wet=false;int mode=0,course=0;u32 handle=1;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%100==0){course=t.pick({7,7,8,t.integer(0,8)});night=t.chance(30);wet=t.chance(40);mode=t.integer(0,4);e={};e.mark_store=kMarkStore;for(auto& k:kind)k=0;}
        if(t.chance(5))outside=!outside;
        for(auto* car:{&own,&other}){
            for(auto* list:{car->brake_effect_a,car->slip_effect_a,car->brake_effect_b,car->slip_effect_b})for(int k=0;k<2;++k)if(t.chance(20))list[k]=u8(t.chance(40)?0:t.integer(0,255));
            for(auto& s:car->surface)if(t.chance(10))s=u8(t.pick({0,0,1,6,7,15,32,33,38,t.integer(0,255)}));
            if(t.chance(20)){const float size=t.pick({0.0f,0.04f,0.1f,0.12f,1.0f});car->movement={t.real(-size,size),t.real(-size,size)*0.1f,t.real(-size,size)};}
        }
        for(auto& p:point)for(u32& x:p)x=t.rng();for(u32& x:up)x=t.rng();out.smoke=t.chance(15)?0:++handle;out.mark=++handle;calls.returns(kNewSmoke,out.smoke);calls.returns(kNewMark,out.mark);
        m.w8(kRace+1172,outside);m.w32(kRace+1640,u32(mode));m.w32(kRace+1652,u32(course));m.w32(0x0c31c9a0,u32(course));m.w32(kRace+1664,night);m.w32(kRace+1668,wet);
        if(!t.compare("tyre effects",i,[&]{t.cpu.r[4]=kRace;return t.cpu.call(0x0c066840,kStack)*0;},[&]{
            idas3::update_tyre_effects(e,kind,{outside,mode,course,night,wet,&own,&other,table(0x0c2f4bf0),table(0x0c2f4c14),table(0x0c2f4c38),table(0x0c2f4c80)},out);return 0u;})||!calls.same("tyre effects",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::map<u32,u64> seen=calls.seen;for(const auto& c:seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of smoke, spray, dust and skid marks",(unsigned long long)cases);t.report(0x0c060860,0x0c061480,summary,start);
}
