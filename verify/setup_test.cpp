// needs: rules/setup.cpp story/rivals.cpp story/screens_result.cpp story/selection.cpp versus/linked_race.cpp versus/link.cpp rules/rules.cpp rules/race_flow.cpp rules/course_path.cpp rules/lights.cpp
// Compares the start of a race (time limit, extensions, counters) with rules/setup.cpp, and two-cabinet points with story/rivals.cpp.
//   setup_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../rules/setup.h"
#include "../story/screens_result.h"
#include "../versus/linked_race.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0d020000,kClocks=0x0d021000,kConfig=0x0d022000,kHeap=0x0d023000,kSelf=0x0d024000,kParent=0x0d025000,kResult=0x0d026000,kTimes=0x0d027000,kPair=0x0d028000,kMessage=0x0d028100;
constexpr u32 kSetup=0x0c31c99c;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: setup_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRace+0x570,0x160,"race"},{kClocks,32,"clocks"},{0x0c2f4bd8,24,"extensions"},{kResult,72,"points"},{kHeap,44,"times"},{kMessage,720,"message"}};
    t.scratch.push_back({kRace,0x570,"race objects"});t.scratch.push_back({kHeap+44,0x100,"new objects"});t.scratch.push_back({0x0c380780,0x40,"exception records"});t.scratch.push_back({0x0cb53400,0x200,"exception records"});t.prepare();
    CallLog calls{t.cpu};calls.replace({0x0c021960,0x0c021ee0},-1,kHeap);bool second=false;calls.replace(0x0c039de0,-1);t.cpu.watches.push_back({0x0c039de0,[&](Cpu&){calls.returns(0x0c039de0,second?kClocks+16:kClocks);second=!second;}});calls.replace({0x0c160160,0x0c055d60},-1);
    // For a linked race: the message about to be sent, which only the host writes to.
    calls.replace(0x0c05a300,-1,kConfig);calls.replace({0x0c161be0,0x0c1641e0},-1);calls.replace(0x0c161b20,-1,kConfig);calls.replace(0x0c161b00,-1,kPair);m.w32(kPair,0);m.w32(kPair+4,kMessage);
    std::map<u32,u32> flags;calls.replace(0x0c16d1e0,-1);t.cpu.watches.push_back({0x0c16d1e0,[&](Cpu& c){calls.returns(0x0c16d1e0,flags[c.r[4]]);}});
    auto& setup=overlay<idas3::RaceSetup>(m,kSetup);const idas3::RivalRecords records{m.at(0x0c31ca10,1)};
    const auto table=[&](u32 a){return m.at(a,4);};
    const idas3::TimeTables tables{reinterpret_cast<const s32(*)[31]>(table(0x0c29f180)),reinterpret_cast<const s32(*)[18]>(table(0x0c29f3ec)),reinterpret_cast<const s32(*)[18]>(table(0x0c29f554)),reinterpret_cast<const s32(*)[9]>(table(0x0c29f6bc)),
        reinterpret_cast<const s32(*)[6]>(table(0x0c29f770)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fa58)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fc08)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fdb8))};
    m.w32(0x0c2f4b70,kConfig);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        auto& r=overlay<idas3::RaceProgress>(m,kRace+0x570);for(u32 at=0;at<0x160;at+=4)m.w32(kRace+0x570+at,t.rng());
        r.mode=t.integer(0,3);r.course_number=t.integer(0,8);r.direction=t.integer(0,1);r.course_direction=r.course_number*2+r.direction;r.course=t.integer(0,26);r.wet=t.integer(0,1);
        setup.game_mode=t.pick({0,1,1,2});if(setup.game_mode==2)r.mode=2;setup.rival=t.integer(0,30);for(u32 k=0;k<31;++k)m.w8(0x0c31ca10+k,t.chance(50)?0:t.rng()&0xff);
        const int difficulty=t.chance(90)?t.integer(0,4):t.integer(5,15);for(u32 at=0;at<64;at+=4)m.w32(kConfig+at,t.rng());m.w32(kConfig+8,(t.rng()&~15u)|u32(difficulty));m.w32(0x0c2f4bd4,u32(t.chance(50)?0:t.integer(0,300000)));
        for(u32 at=0;at<48;at+=4)m.w32(kHeap+at,t.rng());m.w32(kRace+0x498,kClocks);m.w32(kRace+0x49c,kClocks+16);const bool host=t.chance(50);calls.returns(0x0c1641e0,host);for(u32 at=0;at<720;at+=4)m.w32(kMessage+at,t.rng());
        if(!t.compare("start",i,[&]{t.cpu.r[4]=kRace;t.cpu.call(0x0c0671a0,kStack);return 0u;},[&]{
            r.times=kHeap;idas3::ClockStart s{r,overlay<idas3::RaceClock>(m,kClocks+4),overlay<idas3::RaceClock>(m,kClocks+20),overlay<idas3::RaceTimes>(m,kHeap),&overlay<s32>(m,0x0c2f4bd8),difficulty,s32(m.r32(0x0c2f4bd4)),setup,records,s32(m.r32(0x0c29e254+4*u32(r.course))),tables};
            auto& mine=overlay<idas3::CabinetState>(m,kMessage);idas3::Cabinets c{host,mine,mine,mine};if(r.mode==1)idas3::start_linked_race(s,c);else idas3::start_race(s);return 0u;}))return 1;
        {   // points between two cabinets
            const int outcome=t.integer(0,3);const float gap=t.real(-20,200);constexpr int limits[8]={0,1,3,5,10,20,30,99999999};const int limit=t.integer(0,7);m.w32(kConfig+12,(t.rng()&~0xf00u)|u32(limit)<<8);
            const idas3::VersusStanding v{t.chance(70),t.chance(50),t.integer(0,30),t.integer(0,12),limits[limit]};flags={{4,v.won},{3,v.challenger}};m.w32(0x0c31cb88,u32(v.wins_in_a_row));m.w32(0x0c32003c,u32(v.champions_wins));const s32 bank=t.integer(0,99999);m.w32(0x0c31c9e4,u32(bank));m.w32(kSetup+4,u32(t.integer(0,8)));
            m.w32(kSelf+80,kParent);m.w32(kParent+80,u32(outcome));m.wf(kParent+84,gap);m.w32(kParent+88,kTimes);for(u32 at=0;at<72;at+=4)m.w32(kResult+at,t.rng());for(u32 at=0;at<44;at+=4)m.w32(kTimes+at,u32(t.integer(0,9000)));m.w32(kTimes+16,4);
            m.w32(kTimes+16,u32(t.integer(0,4)));
            if(!t.compare("versus points",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kResult;t.cpu.call(0x0c177a60,kStack);return 0u;},[&]{idas3::fill_section_times(overlay<idas3::SectionTimes>(m,kResult),overlay<s32>(m,kResult+60),overlay<idas3::RaceTimes>(m,kTimes),s32(m.r32(kSetup+4)),outcome,gap,true);idas3::versus_points(overlay<idas3::RacePoints>(m,kResult+0x20),v,outcome,gap,bank);return 0u;}))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu race starts and two-cabinet results",(unsigned long long)cases);t.report(0x0c0671a0,0x0c067a00,summary,start);
}
