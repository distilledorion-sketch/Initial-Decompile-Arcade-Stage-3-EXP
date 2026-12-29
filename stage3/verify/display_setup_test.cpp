// needs: display/race_display_setup.cpp
// Compares what is chosen for the race display before the race with prepare_display() in display/race_display_setup.cpp.
//   display_setup_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/race_display.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_setup_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kRace=0x0d010000,kData=0x0d011000,kRecords=0x0d012000,kOther=0x0d013000,kChoice=0x0c31c99c,kBest=0x0c31ca4c,kAllocate=0x0c021960,kNew=0x0c021ee0,kVisit=0x0c0c9f20,kAttack=0x0c0cb4c0,kMap=0x0c0c1fc0,kCup=0x0c17ce20;
    t.regions={{kData,108,"display"}};t.scratch={{kRace,0x700,"race"},{kData+108,60,"names"},{0x0c380780,0x200,"exceptions"},{0x0cb53400,0x100,"exceptions"},{0x0c400948,4,"unknown"}};t.prepare();
    CallLog calls{t.cpu};calls.replace({kVisit,kAttack,kMap,kCup},0,kOther);calls.replace(kNew,-1,kOther);calls.replace(0x0c031560,-1,kOther);
    calls.replace(kAllocate,-1);t.cpu.watches.push_back({kAllocate,[&](Cpu& c){calls.returns(kAllocate,c.r[5]==168?kData:kOther);}});
    // The records: each of the four routines has to be asked for this course, direction, weather and car, and gives its own time.
    int course=0,direction=0,wet=0,car=0,card=0;bool asked_well=true;
    const auto record=[&](u32 routine,u32 at,auto well){calls.replace(routine,-1,at);t.cpu.watches.push_back({routine,[&,well](Cpu& c){asked_well=asked_well&&well(c);}});};
    record(0x0c032680,kRecords,[&](Cpu& c){return s32(c.r[5])==course&&s32(c.r[6])==direction&&s32(c.r[7])==wet&&m.r32(c.r[15])==1&&m.r32(c.r[15]+4)==0;});
    record(0x0c0326c0,kRecords+4,[&](Cpu& c){return s32(c.r[5])==course&&s32(c.r[6])==direction&&s32(c.r[7])==wet&&m.r32(c.r[15])==1&&s32(m.r32(c.r[15]+4))==car;});
    record(0x0c032700,kRecords+8,[&](Cpu& c){return s32(c.r[5])==wet&&s32(c.r[6])==card&&c.r[7]==0;});record(0x0c032740,kRecords+12,[&](Cpu& c){return s32(c.r[5])==wet&&s32(c.r[6])==card&&s32(c.r[7])==car;});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        course=t.integer(0,8);direction=t.integer(0,1);wet=t.integer(0,1);car=t.chance(50)?0:t.integer(0,34);card=t.integer(0,1);const int race_mode=t.pick({0,2,3}),game_mode=t.integer(0,3),engine=t.integer(0,7),tuning=t.integer(0,4),side=t.integer(0,3);const bool manual=t.chance(50);
        for(u32 o:{1004u,1396u})m.w32(kRace+o,0);
        m.w32(kRace+0x668,u32(race_mode));m.w32(kRace+0x674,u32(course));m.w32(kRace+0x678,0);m.w32(kRace+0x67c,u32(direction));m.w32(kRace+0x684,u32(wet));
        m.w32(kChoice,u32(game_mode));m.w32(kChoice+4,u32(course));m.w32(kChoice+16,u32(car));m.w32(kChoice+68,manual);m.w8(0x0c31ca40,u32(engine));m.w8(0x0c31ca34,u32(tuning));m.w8(0x0c31ce3e,u32(side));m.w32(0x0c31ce38,card?u32(t.integer(1,3))|0x100:0x100);
        for(u32 k=0;k<4;++k)m.w32(kRecords+4*k,u32(t.integer(100000,3000000)));for(u32 k=0;k<38;++k)m.w32(kBest+4*k,u32(t.integer(100000,3000000)));
        const bool all=race_mode==idas3::kAllCourseAttack;const int slot=all?19*(wet+1)-1:course*2+direction+wet*18;
        const idas3::DisplaySetup s{race_mode,car,manual,card==1,engine,tuning,&overlay<s32>(m,0x0c2f4e48),s32(m.r32(kRecords+(all?8:0))),s32(m.r32(kRecords+(all?12:4))),s32(m.r32(kBest+4*u32(slot))),side};
        for(u32 o=0;o<108;o+=4)m.w32(kData+o,u32(t.rng()));
        if(!t.compare("setup",i,[&]{t.cpu.r[4]=kRace;t.cpu.call(0x0c064820,kStack);return 0u;},[&]{
            const auto picture=idas3::prepare_display(overlay<idas3::RaceDisplay>(m,kData),s);m.w32(kData,0x0c3873c4);   // the object's table of routines
            calls.made(race_mode>=2?kAttack:kVisit);if(picture==idas3::SidePicture::Map)calls.made(kMap);if(picture==idas3::SidePicture::CupOfWater)calls.made(kCup);return 0u;})||!calls.same("setup",i))return 1;
        if(!asked_well){std::printf("OTHER RECORDS asked for in setup %llu\n",(unsigned long long)i);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X (from %08X): %s\n",t.cpu.where,t.cpu.pr,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu preparations of the race display",(unsigned long long)cases);t.report(0x0c064820,0x0c0654e0,summary,start);
}
