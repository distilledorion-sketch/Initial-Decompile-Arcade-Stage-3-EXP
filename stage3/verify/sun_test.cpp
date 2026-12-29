// needs: effects/sun.cpp
// The sun's flare in the lens (0C180C60, 0C180B00) with the game's own table of visible stretches. The matrices are not run.
//   sun_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/sun.h"
using namespace verify;
namespace {
constexpr u32 kFlare=0x0d010000,kPointer=0x0d010200,kCar=0x0d011000,kModels=0x0d012000,kMove=0x0c1f6ac0,kScale=0x0c1f69d0,kModel=0x0c05a8e0,kStrength=0x0c180a60,kProject=0x0c1fe480,kPlace=0x0c1f63c0,kDraw=0x0c1d7120,kTurn=0x0c180a00;
struct Out final:idas3::FlareOutput{CallLog& calls;Memory& m;const float (*screen)[2];int next=0;Out(CallLog& c,Memory& x):calls(c),m(x){}
    void point(float along,float& x,float& y)override{calls.made(kProject,as_bits(along));x=screen[next][0];y=screen[next][1];++next;}
    void picture(int number,float strength,float x,float y,float layer,float size)override{calls.made(kModel,m.r32(0x0c33733c+4*u32(number)));calls.made(kStrength,as_bits(strength));calls.made(kMove,as_bits(x),as_bits(y),as_bits(layer));calls.made(kScale,as_bits(size));calls.made(kDraw);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sun_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kFlare,256,"flare"}};t.scratch.push_back({0x0cb53400,0x100,"exception list"});t.scratch.push_back({0x0c380780,0x40,"exception list"});t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;
    for(u32 a:{0x0c1fa9e0u,0x0c1f6610u,0x0c1fbd60u,0x0c1fc0a0u,0x0c1fc5a0u,0x0c1fd060u,0x0c1f65c0u,0x0c1f6ad0u,0x0c1fd3e0u,0x0c1fcc60u,0x0c1f6af0u,0x0c1f67e0u,kMove,kScale,kModel,kStrength,kProject,kPlace,kDraw,kTurn})calls.replace(a,-1);
    idas3::Vec3 towards{};float screen[11][2]{};int points=0,scales=0,moves=0;u32 number=0;
    t.cpu.watches.push_back({kPlace,[&](Cpu& c){m.wf(c.r[4],towards.x);m.wf(c.r[4]+4,towards.y);m.wf(c.r[4]+8,towards.z);}});
    t.cpu.watches.push_back({kModel,[&](Cpu& c){number=c.r[5];moves=scales=0;}});u32 strength=0;t.cpu.watches.push_back({kStrength,[&](Cpu& c){strength=c.fr[4];}});
    // The original asks for the picture first and for the place on the screen afterwards; put the calls into the order of the readable version.
    t.cpu.watches.push_back({kProject,[&](Cpu& c){calls.original.push_back({kProject,c.fr[6]^0x80000000u});calls.original.push_back({kModel,number});calls.original.push_back({kStrength,strength});m.wf(c.r[4],screen[points][0]);m.wf(c.r[5],screen[points][1]);++points;}});
    t.cpu.watches.push_back({kMove,[&](Cpu& c){if(points&&++moves==2)calls.original.push_back({kMove,c.fr[4],c.fr[5],c.fr[6]});}});
    t.cpu.watches.push_back({kScale,[&](Cpu& c){if(++scales==3)calls.original.push_back({kScale,c.fr[4]});if(scales==3&&(c.fr[4]!=c.fr[5]||c.fr[4]!=c.fr[6]))throw Fault("not round");}});t.cpu.watches.push_back({kDraw,[&](Cpu&){calls.original.push_back({kDraw});}});
    Out out{calls,m};out.screen=screen;const auto& parts=*reinterpret_cast<const idas3::FlarePart(*)[11]>(m.at(0x0c28e5cc,4));m.w32(kFlare+32,kPointer);m.w32(kPointer,kCar);m.w32(kFlare+16,kModels);u64 seen=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const u32 course=u32(t.integer(0,7));const idas3::SunPlaces s{overlay<idas3::Vec3>(m,0x0c28e650+12*course),&overlay<std::int32_t>(m,m.r32(0x0c337358+4*course)),s32(m.r32(0x0c337378+4*course))};const int point=t.integer(0,s.last);const bool backwards=t.chance(50);
        m.w32(kFlare+196,course);m.w32(kCar+2524,u32(point));m.w32(kCar+2784,backwards);towards={t.real(-900,900),t.real(-900,900),t.real(-900,900)};if(t.chance(10))towards={t.real(-1,1),t.real(-1,1),-900};for(auto& p:screen)for(float& x:p)x=t.real(-400,400);points=out.next=0;
        if(!t.compare("flare",i,[&]{r[4]=kFlare;t.cpu.call(0x0c180c60,kStack);return 0u;},[&]{idas3::draw_sun_flare(towards,s,point,backwards,parts,out);return 0u;})||!calls.same("flare",i))return 1;
        seen+=points!=0;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu looks, the sun in %llu",(unsigned long long)cases,(unsigned long long)seen);t.report(0x0c180b00,0x0c180ee0,summary,start);
}
