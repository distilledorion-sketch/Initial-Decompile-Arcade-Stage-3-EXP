// needs: display/cup_and_glow.cpp panels/sprites.cpp
// Compares how the cup of water and the glow around strong drivers are drawn with display/cup_and_glow.cpp.
//   display_cup_and_glow_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/cup_and_glow.h"
using namespace verify;
namespace {
constexpr u32 kGlow=0x0d010000,kCars=0x0d012000,kCup=0x0d016000,kView=0x0d016100,kTable=0x0d017000,kPointers=0x0d017100,kGeometry=0x0d017200,kGetMatrix=0x0d0f0000,
    kSelect=0x0c05a8e0,kModel=0x0c1d7120,kColours=0x0c17b7e0,kCopy=0x0c1d5400,kCounter=0x0c323bb0,kSlots=0x0caae298;
struct Screen final:idas3::CupScreen,idas3::GlowScreen{
    CallLog& calls;explicit Screen(CallLog& c):calls(c){}
    void model(const idas3::CupModel& m)override{calls.made(kModel,0x1000+m.number,as_bits(m.at.size),as_bits(m.at.x),as_bits(m.at.y),as_bits(m.at.z),as_bits(m.size),as_bits(m.size*0.0f+m.forward));}
    void colours(int c)override{calls.made(kColours,kGlow,kGeometry+0x40*c,0x7000+c,c);}
    void glow(int c,const idas3::Vec3& p,const idas3::Vec3& s)override{calls.made(kModel,kGeometry+0x40*c+32,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(s.x),as_bits(s.y),as_bits(s.z));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_cup_and_glow_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{kCup+36,4,"size of the cup"},{kGlow+20,140,"counter and the last places"},{kCounter,4,"counter"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    // The cup: a size, a place, and for some models another size and a step forward. The glow: two places and a size.
    bool cup=true;std::vector<std::array<float,8>> stack(1);std::array<float,3> camera{};float tangent=1;
    calls.replace({0x0c1fcc60,0x0c1f6610,0x0c1f65c0,0x0c1f69d0,0x0c1fd060,0x0c1f6ac0,0x0c1f6af0,0x0c1fbd60,0x0c1fc0a0,0x0c1fa9e0,0x0c1fa280,kSelect,kModel,kCopy,kGetMatrix},-1);calls.replace(kColours,4);
    const auto empty=[]{return std::array<float,8>{1,0,0,0,1,0,1,0};};
    on(0x0c1fcc60,[&](Cpu&){stack.push_back(empty());});on(0x0c1f6610,[&](Cpu&){stack.push_back(stack.back());});on(0x0c1f65c0,[&](Cpu&){stack.pop_back();if(stack.empty())throw Fault("too many pops");});
    on(0x0c1f69d0,[&](Cpu& c){auto& s=stack.back();if(!cup){s[4]=as_float(c.fr[4]);s[5]=as_float(c.fr[5]);s[6]=as_float(c.fr[6]);}else if(s[7]==0){s[0]*=as_float(c.fr[4]);if(c.fr[4]!=c.fr[5]||c.fr[6]!=0x3f800000)throw Fault("uneven");}else{s[4]*=as_float(c.fr[4]);if(c.fr[4]!=c.fr[5]||c.fr[4]!=c.fr[6])throw Fault("uneven");}});
    on(0x0c1fd060,[&](Cpu& c){auto& s=stack.back();for(u32 k=0;k<3;++k)s[1+k]+=m.rf(c.r[4]+4*k);s[7]=1;});on(0x0c1f6ac0,[&](Cpu& c){stack.back()[5]+=as_float(c.fr[6]);if(c.fr[4]||c.fr[5])throw Fault("moved aside");});
    on(0x0c1fbd60,[&](Cpu&){});on(0x0c1fc0a0,[&](Cpu& c){for(u32 k=0;k<3;++k)m.wf(c.r[4]+48+4*k,camera[k]);});on(0x0c1fa280,[&](Cpu& c){if(c.r[4]!=0x1000)throw Fault("another angle");c.fr[0]=as_bits(tangent);});
    on(kSelect,[&](Cpu& c){calls.returns(kSelect,0x1000+c.r[5]);});on(kCopy,[&](Cpu& c){calls.returns(kCopy,c.r[4]);});
    on(kModel,[&](Cpu& c){const auto& s=stack.back();if(cup)calls.original.push_back({kModel,c.r[4],as_bits(s[0]),as_bits(s[1]),as_bits(s[2]),as_bits(s[3]),as_bits(s[4]),as_bits(s[5])});
        else calls.original.push_back({kModel,c.r[4],as_bits(s[1]),as_bits(s[2]),as_bits(s[3]),as_bits(s[4]),as_bits(s[5]),as_bits(s[6])});});
    m.w32(kView+152,0x2000);m.w16(kTable+16,0);m.w32(kTable+20,kGetMatrix);for(u32 k=0;k<2;++k){m.w32(kCars+k*0x1000+2404+64,kTable);m.w32(kSlots+4*k,kGeometry+0x40*k);}
    Screen screen{calls};auto& water=overlay<idas3::CupOfWater>(m,kCup+4);const auto start=std::chrono::steady_clock::now();
    // where the original keeps the view and which cup it is
    try{for(u64 i=0;i<cases;++i){
        cup=i%2;stack.assign(1,empty());
        if(cup){
            for(u32 k=0;k<64;k+=4)m.w32(kCup+k,t.rng());water={0,t.integer(0,59),t.integer(-1,2),t.integer(-1,2),0,0,0};const int other=t.integer(0,2);m.w32(kCup+32,u32(other));m.w32(kCup+40,kView);tangent=t.pick({0.4142136f,t.real(0.1f,2)});m.w32(kCup,0x9999);
            if(!t.compare("cup",i,[&]{r[4]=kCup;t.cpu.call(0x0c17d020,kStack);return 0u;},[&]{idas3::draw_cup(water,other!=0,tangent,screen);return 0u;})||!calls.same("cup",i))return 1;
        }else{
            idas3::GlowingCar cars[2];const u32 counter=t.rng();m.w32(kCounter,counter-1);m.w32(kGlow+24,kPointers);m.w32(kGlow+28,kPointers+4);for(float& c:camera)c=t.real(-900,900);
            for(u32 k=0;k<2;++k){auto& c=cars[k];c={k==0||t.chance(80),{camera[0]+t.real(-20,20),camera[1]+t.real(-3,3),camera[2]+t.real(-20,20)},t.pick({0,10,11,t.integer(0,40)}),t.real(0.5f,3),t.real(0,1)};
                m.w32(kPointers+4*k,c.there?kCars+k*0x1000:0);std::memcpy(m.at(kCars+k*0x1000+2472,4),&c.place,12);m.wf(kGlow+196+8*k,c.distance);m.wf(kGlow+184+4*k,c.strength);m.w32(kGlow+208+4*k,u32(c.level));m.w32(kGlow+176+4*k,0x7000+k);}
            if(!t.compare("glow",i,[&]{r[4]=kGlow;t.cpu.call(0x0c17b900,kStack);return 0u;},[&]{idas3::draw_glow(cars,{camera[0],camera[1],camera[2]},counter,screen);return 0u;})||!calls.same("glow",i))return 1;
        }
        if(stack.size()!=1){std::printf("a matrix was left behind in %llu\n",(unsigned long long)i);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu cups of water and glows",(unsigned long long)cases);t.report(0x0c17b900,0x0c17d240,summary,start);
}
