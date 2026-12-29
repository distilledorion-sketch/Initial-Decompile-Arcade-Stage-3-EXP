// needs: effects/smoke_drawn.cpp
// Compares which side of the car a wheel's smoke is on, and where its sheet hangs, with effects/smoke_drawn.cpp.
//   smoke_drawn_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../camera/turns.h"
#include "../effects/smoke_drawn.h"
using namespace verify;using idas3::Pose;
namespace {
constexpr u32 kSmoke=0x0d010000,kTrail=0x0d011000,kView=0x0d012000,kPool=0x0d013000,kModel=0x0c1d7120,kCopy=0x0c1d5400,kSettings=0x0ca9badc;
std::array<float,16> matrix(const Pose& p){return {p.right.x,p.right.y,p.right.z,0,p.up.x,p.up.y,p.up.z,0,p.ahead.x,p.ahead.y,p.ahead.z,0,p.origin.x,p.origin.y,p.origin.z,1};}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: smoke_drawn_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{kSmoke,0x200,"smoke"},{0x0c8ff100,0x100,"counters"},{0x0ca9bfb0,4,"snow"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.regions={{kSettings,36,"numbers of the smoke"}};t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};auto& r=t.cpu.r;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    idas3::Vec3 at{};float size[2]{};calls.replace({0x0c1f69d0,kModel,kCopy,0x0c140160,0x0c13f000,0x0c057c00},-1);on(0x0c1f69d0,[&](Cpu& c){at={as_float(c.xf[12]),as_float(c.xf[13]),as_float(c.xf[14])};size[0]=as_float(c.fr[4]);size[1]=as_float(c.fr[5]);});
    on(kModel,[&](Cpu& c){calls.original.push_back({kModel,c.r[4],as_bits(at.x+0.0f),as_bits(at.y+0.0f),as_bits(at.z+0.0f),as_bits(size[0]),as_bits(size[1])});});on(kCopy,[&](Cpu& c){calls.returns(kCopy,c.r[4]);});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto random_pose=[&](float far){Pose p({t.real(-far,far),t.real(-far,far)*0.1f,t.real(-far,far)});idas3::yaw_turns(p,t.integer(0,65535));idas3::pitch_turns(p,t.integer(-5000,5000));idas3::roll_turns(p,t.integer(-3000,3000));return p;};
        const char* what="";bool same=true;m.w32(kSmoke+60,kTrail);m.w32(kSmoke+64,kView);
        if(i%3==0){
            idas3::SmokeSheet s{t.real(-3,3),t.real(-2,2),t.real(-60,-0.5f),t.real(1,600),t.real(1,400)};std::memcpy(m.at(kSmoke+24,4),&s,20);const float zoom=t.real(0.5f,4),scale=t.real(100,700);m.wf(kView+168,zoom);m.wf(kView+180,scale);m.w32(kSmoke+20,kPool);m.w32(kPool+20,0x7777);m.w32(kSmoke+52,~0u);
            for(int k=0;k<16;++k)t.cpu.xf[k]=k%5?0:0x3f800000;
            same=t.compare(what="sheet",i,[&]{r[4]=kSmoke;t.cpu.call(0x0c1401e0,kStack);return 0u;},[&]{const auto p=idas3::hang_sheet(s,zoom,scale);calls.made(kModel,0x7777,as_bits(p.at.x+0.0f),as_bits(p.at.y+0.0f),as_bits(p.at.z+0.0f),as_bits(p.width),as_bits(p.height));return 0u;});
        }else{
            const idas3::SmokingCar car{random_pose(300),1.0f,2.1f};const Pose camera=t.chance(80)?random_pose(9).inverse():random_pose(300).inverse();Pose eye=camera;if(t.chance(80)){const auto o=car.place.inverse();eye=random_pose(9)*o;}const int wheel=t.integer(0,3);
            auto a=matrix(car.place);std::memcpy(m.at(kTrail+240,4),a.data(),64);a=matrix(eye);std::memcpy(m.at(kView+64,4),a.data(),64);m.w32(kSmoke+68,u32(wheel));m.wf(kSmoke+72,car.half_width);m.wf(kSmoke+76,0.8f);m.wf(kSmoke+80,car.half_length);
            same=t.compare(what="side of the car",i,[&]{r[4]=kSmoke;t.cpu.fr[4]=as_bits(11);t.cpu.fr[5]=as_bits(22);t.cpu.call(0x0c140bc0,kStack);return t.cpu.fr[0];},[&]{return as_bits(idas3::wheel_faces_camera(car,eye,wheel)?22.0f:11.0f);});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu sheets of smoke",(unsigned long long)cases);t.report(0x0c13e960,0x0c140e00,summary,start);
}
