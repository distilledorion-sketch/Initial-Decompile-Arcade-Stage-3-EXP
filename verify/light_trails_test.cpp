// needs: effects/light_trails.cpp
// Compares lit tail lamps and their streaks with effects/light_trails.cpp: which lamps are followed, and one lamp over many updates.
//   light_trails_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/light_trails.h"
using namespace verify;
namespace {
constexpr u32 kEffect=0x0d010000,kOwn=0x0d020000,kOther=0x0d022000,kSnapshots=0x0d024000,kPointers=0x0d025000,kTable=0x0d026000,kModel=0x0d027000,kWrapper=0x0d028000,kPoint=0x0d029000,kEye=0x0d029100,kShine=0x0d029200,kMatrix=0x0d029300,
    kViewObject=0x0d02a000,kTrails=0x0caaeb30,kLamp=0x0c1a9320,kTransform=0x0c1f6260,kStore=0x0c1f63c0,kProject=0x0c1fe480,kDepth=0x0c156ba0,kRoad=0x0c022d20,kAlpha=0x0c1a9100,kFinish=0x0c1d5400,kScale=0x0c1f69d0,kVirtual=0x0d0f0000;
struct Lamps final:idas3::TrailLamps{
    CallLog& calls;explicit Lamps(CallLog& c):calls(c){}
    void lamp(int trail,const idas3::Vec3& p,float half,bool front,bool lit)override{calls.made(kLamp,trail,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(half),front,lit);}
};
struct View final:idas3::LampView{
    CallLog& calls;bool front=true;int road=1;explicit View(CallLog& c):calls(c){}
    bool in_front(const idas3::Vec3&)override{calls.made(kDepth);return front;}
    bool in_view(const idas3::Vec3&,const idas3::Vec3&)override{calls.made(kRoad);return road==1;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: light_trails_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    const auto vector=[&](u32 a){return idas3::Vec3{m.rf(a),m.rf(a+4),m.rf(a+8)};};const auto store=[&](u32 a,const idas3::Vec3& v){m.wf(a,v.x);m.wf(a+4,v.y);m.wf(a+8,v.z);};
    t.regions={{kTrails,16*108,"trails"},{kEffect+0x114,12,"effect"}};t.scratch={{0x0caaeaf0,64,"line of sight"},{kPoint,12,"lamp"},{kModel,0x800,"streak"},{kEffect,0x114,"work"},{kEye,12,"eye"}};t.prepare();
    CallLog calls{t.cpu};Lamps lamps{calls};View view{calls};auto& effect=overlay<idas3::TrailEffect>(m,kEffect+0x114);auto& self=overlay<idas3::TrailsInMemory>(m,kEffect);auto* trails=&overlay<idas3::Trail>(m,kTrails);static_assert(sizeof(idas3::TrailEffect)==12);
    for(u32 r:{0x0c1f6610u,0x0c1f65c0u,0x0c1fbd60u,0x0c1fc0a0u,0x0c1fc5a0u,0x0c1fa9e0u,0x0c1fd3e0u,0x0c1fcc60u,0x0c1fd060u,0x0c1f6ac0u,0x0c1d7120u,0x0c1d37e0u,kTransform,kStore,kProject,kAlpha,kFinish,kScale,kLamp})calls.replace(r,-1);
    calls.replace(kVirtual,-1,kMatrix);calls.replace(0x0c05a8e0,-1,kModel);calls.replace(kDepth,0);calls.replace(kRoad,0);m.w16(kTable+24,0);m.w32(kTable+28,kVirtual);
    t.cpu.watches.push_back({kLamp,[&](Cpu& c){const u32 s=c.r[15];const auto p=vector(c.r[6]);calls.original.push_back({kLamp,m.r32(s+12),as_bits(p.x),as_bits(p.y),as_bits(p.z),c.fr[4],vector(m.r32(s)).z>0,m.r32(s+8)});
        if((m.r32(s+4)-kTrails)/108!=m.r32(s+12))throw Fault("another trail");}});
    // The lamp's four points, first in the world, then seen from the camera. The matrices themselves are not run.
    idas3::Vec3 world{},seen[4];float screen[2]={0,0};int transformed=0,stored=0;bool single=false;u32 brightness=0,size=0;std::vector<u32> strip;
    t.cpu.watches.push_back({kTransform,[&](Cpu& c){if(single){const int k=transformed++;store(c.r[5],k<4?world:seen[k-4]);}else store(c.r[5],vector(c.r[4]));}});
    t.cpu.watches.push_back({kStore,[&](Cpu& c){if(stored++==0)store(c.r[4],world);}});t.cpu.watches.push_back({kProject,[&](Cpu& c){m.wf(c.r[4],screen[0]);m.wf(c.r[5],screen[1]);}});
    t.cpu.watches.push_back({kDepth,[&](Cpu& c){c.fr[0]=as_bits(view.front?1.0f:-0.5f);}});t.cpu.watches.push_back({kRoad,[&](Cpu& c){m.w32(c.r[4]+28,view.road==2?0x8000:0);calls.returns(kRoad,view.road!=0);}});
    t.cpu.watches.push_back({kAlpha,[&](Cpu& c){brightness=c.r[6];}});t.cpu.watches.push_back({kScale,[&](Cpu& c){size=c.fr[4];}});
    t.cpu.watches.push_back({kFinish,[&](Cpu&){for(u32 k=0;k<18;++k)for(u32 o:{4u,8u,12u,24u})strip.push_back(m.r32(kModel+0x100+32+32*k+o));}});
    for(u32 k=0;k<16;++k)m.w32(0x0caaeab0+4*k,kWrapper);
    m.w32(kWrapper+16,kModel+0x100);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        single=!t.chance(30);calls.allow(kLamp,single);
        if(!single){                                        // which lamps
            idas3::TrailCar cars[2];const u32 at[2]={kOwn,kOther};
            for(u32 k=0;k<2;++k){
                const int model=t.integer(0,34);const auto& table=overlay<idas3::LampTable>(m,0x0c33c5f4+16*u32(model));const bool off=t.chance(30);const u32 snapshot=kSnapshots+0x100*k;
                m.w32(at[k]+844,u32(model));m.w32(snapshot+80,(off?0x10000:0)|(u32(t.rng())&0xfffe0000u&~0x10000u)|u32(t.integer(0,3)));const bool replaced=t.chance(50);m.w32(at[k]+2364+36,replaced?snapshot:0);m.w32(at[k]+2364+32,replaced?0:snapshot);m.w32(at[k]+2404+64,kTable);m.w32(kPointers+4*k,at[k]);
                cars[k]={&table,&overlay<idas3::Vec3>(m,table.places),off};
            }
            const bool cut=t.chance(20),other=t.chance(70);const int night=t.integer(0,1),film=t.integer(0,1);if(!other)m.w32(kPointers+4,0);
            m.w32(kPointers+8,cut);self.own_car=kPointers;self.other_car=kPointers+4;self.night=night;self.film=film;effect={t.integer(0,9),kPointers+8,t.integer(0,1)};
            const idas3::TrailScene s{cut,night==1,film==1,&cars[0],other?&cars[1]:nullptr};
            if(!t.compare("lamps",i,[&]{t.cpu.r[4]=kEffect;t.cpu.call(0x0c1a9ce0,kStack);return 0u;},[&]{idas3::update_light_trails(effect,s,lamps);return 0u;}))return 1;
        }else{                                              // one lamp
            const u32 k=u32(t.integer(0,15));const bool lit=t.chance(90),shown=t.chance(85);transformed=stored=0;brightness=size=0;strip.clear();
            if(i%50==0)for(auto& p:trails[k].point)p={t.real(-1,1),t.real(-1,1),-1};
            const float depth=t.real(-120,-2);const idas3::Vec3 c{t.real(-1,1)*-depth*0.7f,t.real(-1,1)*-depth*0.5f,depth};seen[0]=c;seen[1]={c.x+t.real(-0.01f,0.01f),c.y-0.1f,c.z};const float w=t.pick({0.0005f,0.2f,1.0f});seen[2]={c.x+w,c.y,c.z+t.real(-0.1f,0.1f)};seen[3]={c.x-w,c.y,c.z};
            if(t.chance(60)){const auto old=trails[k].point[0];seen[0].x=(old.x+t.real(-0.01f,0.01f))*-depth;}
            screen[0]=shown?t.pick({0.0f,640.0f,t.real(0,640)}):t.pick({-1.0f,641.0f});screen[1]=shown?t.pick({0.0f,480.0f,t.real(0,480)}):t.real(-5,485);if(!shown&&t.chance(50)){screen[0]=100;screen[1]=t.pick({-1.0f,481.0f});}
            view.at=world={t.real(-60,60),t.real(-2,2),t.real(-60,60)};view.camera={t.real(-60,60),t.real(-2,2),t.real(-60,60)};view.points_to={view.camera.x-world.x+t.real(-90,90),0,view.camera.z-world.z+t.real(-90,90)};idas3::normalize(view.points_to);
            view.near_plane=t.real(0.1f,1);view.film=t.chance(50);view.cutting=t.chance(5);view.front=t.chance(95);view.road=t.pick({1,1,1,1,1,1,0,2});
            self.view=kPointers+12;m.w32(kPointers+12,kViewObject);m.wf(kViewObject+144,view.near_plane);self.film=view.film;self.cutting=view.cutting;self.pictures=kModel;store(kPoint,{0,0,0});store(kEye,view.camera);store(kShine,view.points_to);
            for(u32 o=0;o<16;o+=4)m.w32(kStack-16+o,o==0?kShine:o==4?kTrails+108*k:o==8?u32(lit):k);
            idas3::LampLight light{};if(!t.compare("lamp",i,[&]{auto& r=t.cpu.r;r[4]=kEffect;r[5]=kMatrix;r[6]=kPoint;r[7]=kEye;t.cpu.fr[4]=as_bits(0.2f);t.cpu.call(kLamp,kStack-16);return 0u;},[&]{light=idas3::update_lamp(trails[k],{seen[0],seen[1],seen[2],seen[3],shown},lit,view);return 0u;}))return 1;
            bool same=brightness==(light.shown?u32(light.brightness):0)&&size==(light.shown?as_bits(light.size):0)&&strip.size()==(light.streak?72u:0u);
            if(light.streak)for(u32 n=0;n<18&&same;++n){const auto& e=light.edge[n];same=strip[4*n]==as_bits(e.x)&&strip[4*n+1]==as_bits(e.y)&&strip[4*n+2]==as_bits(e.z)&&strip[4*n+3]>>24==u32(idas3::streak_opacity(int(n),light.brightness));if(!same)std::printf("edge %u: %08X %08X %08X %08X\n",n,strip[4*n],strip[4*n+1],strip[4*n+2],strip[4*n+3]);}
            if(!same){std::printf("DIFFERENT LIGHT %llu: %u %g %zu, readable %d %d %g %d\n",(unsigned long long)i,brightness,as_float(size),strip.size(),light.shown,light.brightness,light.size,light.streak);return 1;}
        }
        if(!calls.same("the lamps",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X (from %08X): %s\n",t.cpu.where,t.cpu.pr,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of lamps and streaks",(unsigned long long)cases);t.report(0x0c1a9080,0x0c1aa0a0,summary,start);
}
