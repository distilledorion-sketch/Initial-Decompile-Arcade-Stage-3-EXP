// needs: cars/street_lights.cpp
// Compares the choice of the four nearest lamps on two night courses, and the light in the tunnel, with cars/street_lights.cpp.
//   cars_street_lights_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cars/street_lights.h"
using namespace verify;using idas3::Vec3;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_street_lights_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kCourse=0x0d010000,kLamps=0x0d012000,kPath=0x0d014000,kFader=0x0d015000,kPlayer=0x0d016000,kCode=0x0d017000,kPlacesHere=0x0c33be44;constexpr int kMost=31;
    t.regions={{kLamps,64*kMost,"lamps"},{kFader,20,"fader"}};for(const Region& r:std::initializer_list<Region>{{0x0c380780,0x40,"exception records"},{0x0cb53400,0x200,"exception records"}})t.scratch.push_back(r);t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};const u32 kWhere=kCode;calls.replace({kWhere,kCode+8,0x0c19b060,0x0c03a2e0},-1);Vec3 car{};
    t.cpu.watches.push_back({kWhere,[&](Cpu& c){overlay<Vec3>(m,c.r[6])=car;}});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto real=[&](float lo,float hi){return as_bits(t.real(lo,hi));};const bool usui=i&1;const int count=usui?31:10;
        for(u32 o=0;o<64*kMost;o+=4)m.w32(kLamps+o,t.rng());idas3::CourseLamp* lamps[kMost];
        for(int k=0;k<kMost;++k){lamps[k]=&overlay<idas3::CourseLamp>(m,kLamps+64*u32(k));m.w32(kCourse+176+4*u32(k),kLamps+64*u32(k));}
        if(!usui)for(u32 o=0;o<120;o+=4)m.w32(kPlacesHere+o,real(-500,500));                 // filled in by the game when the course is loaded
        const Vec3* places=&overlay<Vec3>(m,usui?0x0c2a506c:kPlacesHere);const Vec3& near=places[t.integer(0,count-1)];car={near.x+t.real(-90,90),near.y+t.real(-9,9),near.z+t.real(-90,90)};
        m.w32(kCourse+24,kPath);m.w32(kPath,kPath+0x100);m.w32(kPath+0x100+40,0);m.w32(kPath+0x100+44,kWhere);const bool night=!usui||t.chance(80);m.w32(kCourse+52,night);
        if(!t.compare(usui?"31 lamps":"10 lamps",i,[&]{t.cpu.r[4]=kCourse;t.cpu.call(usui?0x0c1a5580:0x0c1a8100,kStack);return 0u;},[&]{if(night)idas3::light_nearest(lamps,places,count,car);return 0u;}))return 1;
        // The tunnel.
        auto& fader=overlay<idas3::Fader>(m,kFader);const float smoothing=t.real(1,60);fader={1-smoothing,1/(1+smoothing),float(t.integer(0,1)),t.real(0,1),0};
        m.w32(0x0c900954,kPlayer);const int tunnel=t.chance(60)?7:t.integer(0,255);for(u32 k=0;k<4;++k)m.w8(kPlayer+116+k,u8(t.chance(85)?tunnel:t.integer(0,255)));const u32 seven=u32(t.integer(0,1));
        m.w32(kCourse+52,seven);m.w32(kCourse+140,kLamps);m.w32(kCourse+1380,kFader);for(u32 k=0;k<2;++k)m.w32(kCourse+1252+4*k,kPath);m.w32(kPath+0x100+24,0);m.w32(kPath+0x100+28,kCode+8);
        if(!t.compare("tunnel",i,[&]{t.cpu.r[4]=kCourse;t.cpu.r[5]=t.cpu.r[6]=0;t.cpu.call(0x0c1a7480,kStack);return 0u;},[&]{idas3::light_tunnel(*lamps[0],fader,overlay<idas3::CarSnapshot>(m,kPlayer),seven!=0);return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu choices of four lamps, %llu updates of the tunnel's light",(unsigned long long)cases,(unsigned long long)cases);t.report(0x0c1a5580,0x0c1a8400,summary,start);
}
