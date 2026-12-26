// needs: scenery/shade.cpp
// Compares how much daylight the cars get along the course with scenery/shade.cpp.
//   scenery_shade_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/shade.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0d010000,kOwn=0x0d012000,kOther=0x0d014000,kCourse=0x0d016000,kPath=0x0d016100,kLight=0x0d017000,kTable=0x0d018000,kDaylight=0x0d0f0000,kCount=0x0d0f0010;
struct Car final:idas3::ShadedCar{CallLog& calls;u32 at;Car(CallLog& c,u32 a):calls(c),at(a){}void daylight(float s)override{calls.made(kDaylight,at,as_bits(s));}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_shade_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};int points=2;calls.replace({kDaylight,kCount},-1);t.cpu.watches.push_back({kDaylight,[&](Cpu& c){calls.original.push_back({kDaylight,c.r[4],c.fr[4]});}});t.cpu.watches.push_back({kCount,[&](Cpu& c){if(c.r[4]!=kPath)throw Fault("wrong path");calls.returns(kCount,u32(points));}});
    m.w16(kTable+32,0);m.w32(kTable+36,kCount);m.w16(kTable+0x100+40,0);m.w32(kTable+0x100+44,kDaylight);m.w32(kPath,kTable);m.w32(kCourse+24,kPath);m.w32(kRace+1036,kCourse);
    for(u32 k=0;k<2;++k){const u32 car=k?kOther:kOwn;m.w32(car,kTable+0x100);m.w32(kRace+1048+4*k,car);}Car own{calls,kOwn},other{calls,kOther};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        points=t.integer(2,200);auto* light=&overlay<float>(m,kLight);for(int k=0;k<=points;++k)light[k]=t.chance(70)?t.real(0,1):t.pick({0.0f,1.0f,-0.3f,1.4f});
        const idas3::CourseShade c{points,t.chance(90)?light:nullptr,t.chance(50)};m.w32(kCourse+44,c.light?kLight:0);m.w32(kCourse+48,c.backwards);const int mode=t.integer(0,4);m.w32(kRace+1640,u32(mode));
        idas3::Place place[2];for(u32 k=0;k<2;++k){place[k]={t.integer(0,points-1),t.chance(10)?0.0f:t.real(0,1)};const u32 car=k?kOther:kOwn;m.w32(car+2524,u32(place[k].segment));m.wf(car+2528,place[k].along);}
        if(!t.compare("daylight",i,[&]{t.cpu.r[4]=kRace;t.cpu.call(0x0c063480,kStack);t.cpu.r[4]=kRace;t.cpu.call(0x0c063c20,kStack);return 0u;},[&]{idas3::shade_cars(c,mode,place[0],place[1],own,other);return 0u;})||!calls.same("daylight",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu places on courses",(unsigned long long)cases);t.report(0x0c03d100,0x0c03d1c0,summary,start);
}
