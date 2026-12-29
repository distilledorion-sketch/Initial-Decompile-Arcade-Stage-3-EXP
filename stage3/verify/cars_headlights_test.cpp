// needs: cars/headlights.cpp road/road.cpp
// Compares the headlights' light on the road and on the walls with cars/headlights.cpp, over a made-up course.
//   cars_headlights_test <idas3_main_0C020000.bin> [cases] [seed]
#include "test_course.h"
#include "../cars/headlights.h"
using namespace verify;using idas3::Vec3;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_headlights_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kBeam=0x0d300000,kShape=0x0d300100,kShown=0x0d300800,kProbes=0x0d301000,kCar=0x0d302000;constexpr int kMost=24;
    t.regions={{kShown,32*kMost,"light"},{kProbes,64*kMost,"probes"}};t.scratch={kRoadScratch};t.scratch.push_back({0x0c96ad00,0x200,"debug text"});t.prepare();t.cpu.stubs.push_back({0x0c1fa9e0,0});
    const auto start=std::chrono::steady_clock::now();u64 lit=0,off=0,walls=0;
    try{for(u64 i=0;i<cases;++i){
        if(i%5000==0)build_course(t,t.pick({0,5,20,40}));
        const auto real=[&](float lo,float hi){return as_bits(t.real(lo,hi));};
        const int count=3*t.integer(1,kMost/3);const bool wall=i&1;
        for(int k=0;k<count;++k){const u32 v=kShape+32*u32(k);for(u32 o=0;o<32;o+=4)m.w32(v+o,t.rng());for(u32 o:{4u,8u,12u})m.w32(v+o,real(-1,1));}
        for(u32 o=0;o<32*kMost;o+=4)m.w32(kShown+o,t.rng());for(int k=0;k<kMost;++k){auto& p=overlay<idas3::RoadProbe>(m,kProbes+64*u32(k));p={};p.section=p.triangle=-1;}
        // The car, sometimes near the edge of the world.
        const float reach=t.chance(20)?kHalf+5:kHalf-30;idas3::Pose car({t.real(-reach,reach),0,t.real(-reach,reach)});car.origin.y=hill(car.origin.x,car.origin.z)+t.real(-1,2);car.yaw(t.real(-3,3));car.pitch(t.real(-0.1f,0.1f));car.roll(t.real(-0.1f,0.1f));
        {u32 at=kCar;for(const Vec3* v:{&car.right,&car.up,&car.ahead,&car.origin}){for(float f:{v->x,v->y,v->z}){m.w32(at,as_bits(f));at+=4;}m.w32(at,v==&car.origin?0x3f800000:0);at+=4;}}
        idas3::Beam beam{wall?idas3::kWallLamp:idas3::kRoadLamp,wall?idas3::kWallPitch:0x4000,wall?idas3::kWallReach:8,wall?idas3::kWallSize:idas3::kRoadSize,&overlay<idas3::BeamVertex>(m,kShape),&overlay<idas3::BeamVertex>(m,kShown),&overlay<idas3::RoadProbe>(m,kProbes),count};
        if(t.chance(50)){beam.lamp={t.real(-2,2),t.real(-1,5),t.real(-4,4)};beam.pitch=t.integer(-3000,3000);beam.reach=t.real(-20,20);beam.size={t.real(1,10),t.real(0,6),t.real(1,20)};}
        for(u32 o=0;o<0x100;o+=4)m.w32(kBeam+o,t.rng());{auto& b=overlay<idas3::BeamInMemory>(m,kBeam);b.corners.moved=kShown;b.corners.original=kShape;b.corners.different=count;b.lamp=beam.lamp;b.pitch=beam.pitch;b.reach=beam.reach;b.size=beam.size;b.probes=kProbes;}
        const auto road=course(m);
        for(int n=0;n<3;++n){                               // the probes remember where they were
            if(!t.compare(wall?"walls":"road",i,[&]{t.cpu.r[4]=kBeam;t.cpu.r[5]=kCar;t.cpu.call(wall?0x0c0d5620:0x0c0d50a0,kStack);return 0u;},[&]{if(wall)idas3::light_the_walls(beam,car,road);else idas3::light_the_road(beam,car,road);return 0u;}))return 1;
            for(int k=0;k<count;++k){const bool shows=beam.shown[k].colour!=0;(wall?walls:lit)+=shows;off+=!shows&&!wall;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("corners: %llu on the road, %llu off the world, %llu on walls\n",(unsigned long long)lit,(unsigned long long)off,(unsigned long long)walls);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu beams laid three times each",(unsigned long long)cases);t.report(0x0c0d50a0,0x0c0d5900,summary,start);
}
