// needs: rules/finish.cpp rules/rules.cpp rules/course_path.cpp rules/experience.cpp
// Compares the start countdown (0C05AE20) and the race result (0C05CE60 with all its record keeping) with rules/finish.cpp.
//   finish_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../rules/finish.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kRace=0x0d020000,kPath=0x0d030100,kOwner=0x0d030000,kLists=0x0d030200,kPoints=0x0d040000,kDistance=0x0d050000,kTable=0x0d060000,kGo=0x0d060100;
constexpr u32 kFlags=0x0c31ce38,kMode=0x0c31c99c,kRivals=0x0c31ca10,kDepth=0x0c9032cc,kReport=0x0c91fb0c;
std::vector<u32> original_events,readable_events;
struct Events final:idas3::CountdownEvents{
    void show(int n)override{readable_events.push_back(u32(n));}void beep()override{readable_events.push_back(100);}
    void race_under_way()override{readable_events.push_back(101);}void go()override{readable_events.push_back(102);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: finish_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness h;Memory& m=h.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;h.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    h.regions={{kSelf,0x60,"event"},{kRace+0x570,0x130,"race"},{0x0c31c900,0x600,"selection and records"}};h.prepare();
    m.w16(kGo,0x000b);m.w16(kGo+2,0x0009);m.w32(kTable+56,0);m.w32(kTable+60,kGo);m.w32(kRace+12,kTable);
    h.cpu.stubs={{0x0c068500,0},{0x0c1420c0,0},{0x0c16d500,0},{0x0c16d440,0},{0x0c055d60,0},{0x0c141e40,0},{0x0c141d40,0},{0x0c061ae0,0}};
    h.cpu.watches={{0x0c068500,[](Cpu& c){original_events.push_back(c.r[5]);}},{0x0c1420c0,[](Cpu& c){original_events.push_back(c.r[4]==2?100:999);}},{0x0c16d500,[](Cpu& c){if(c.r[4]==1)original_events.push_back(101);if(c.r[4]==4)original_events.push_back(300);}},{0x0c16d440,[](Cpu& c){if(c.r[4]==4)original_events.push_back(301);}},
        {kGo,[](Cpu&){original_events.push_back(102);}},{0x0c061ae0,[](Cpu& c){original_events.push_back(200+c.r[5]);}}};
    const auto same=[](const char* what,u64 i){const bool ok=original_events==readable_events;if(!ok){std::printf("MISMATCH in %s %llu, events: original",what,(unsigned long long)i);for(u32 e:original_events)std::printf(" %u",e);std::printf("  readable");for(u32 e:readable_events)std::printf(" %u",e);std::puts("");}original_events.clear();readable_events.clear();return ok;};
    const auto start=std::chrono::steady_clock::now();
    try{
        for(int n=242;n>1;--n){                                 // the whole countdown
            m.w32(kSelf+20,u32(n));m.w32(kSelf+24,kRace);m.w32(kSelf+16,0);m.w8(kSelf+16,0);
            for(u32 at=12;at<32;at+=4)if(at!=16)m.w32(kSelf+at,at==20?u32(n):kRace);
            if(!h.compare("countdown",u64(n),[&]{h.cpu.r[4]=kSelf;h.cpu.call(0x0c05ae20,kStack);return m.r8(kSelf+16);},[&]{Events e;const bool over=idas3::update_countdown(overlay<s32>(m,kSelf+20),e);m.w8(kSelf+16,over);return u32(over);})||!same("countdown",u64(n)))return 1;
        }
        const int points=41;m.w32(kPath,0x0c386194);m.w32(kPath+12,kLists);m.w32(kLists,points);m.w32(kLists+4,kPoints);m.w32(kPath+24,kDistance);for(int i=0;i<points;++i)m.wf(kDistance+4*u32(i),float(i)*7.5f);
        m.w32(kOwner+24,kPath);
        for(u64 i=0;i<cases;++i){
            m.w32(kRace+0x40c,kOwner);m.w32(kSelf+80,kRace);auto& race=overlay<idas3::RaceProgress>(m,kRace+0x570);race={};race.finished=h.chance(60);race.time_up=h.chance(50);race.player_behind=h.chance(50);race.mode=0;
            race.player={h.integer(0,100),h.real(0,1),0};race.rival={race.player.segments+h.integer(-6,6),h.real(0,1),0};
            const int mode=h.integer(0,3),course=h.integer(0,8);m.w32(kMode,u32(mode));m.w32(kMode+4,u32(course));m.w32(kMode+24,u32(h.chance(40)?h.integer(26,30):h.integer(0,30)));
            const int style=h.integer(0,3);for(int r=0;r<31;++r)m.w8(kRivals+u32(r),style==0?0:style==1?h.integer(16,255):h.integer(0,255));if(h.chance(30)){const auto& c=idas3::kCourseRivals[h.integer(0,8)];for(int r=0;r<c.count;++r)m.w8(kRivals+u32(c.first+r),32);}if(h.chance(30))m.w8(kRivals+u32(h.integer(0,30)),h.integer(0,15));
            for(int g=0;g<9;++g)m.w32(0x0c31c9ec+4*u32(g),0);m.w32(0x0c31ca30,u32(h.chance(50)?0:h.integer(1,4)));
            for(int c=0;c<8;++c)m.w32(0x0c31cdd4+4*u32(c),u32(h.chance(60)?h.integer(8,16):h.integer(0,16)));
            auto& p=overlay<idas3::PlayerRecord>(m,0x0c31cb6c);p={h.integer(0,999),h.integer(0,999),h.integer(0,99),h.integer(0,30),h.integer(0,99),h.integer(0,99),h.integer(0,99),h.integer(0,99)};m.w32(0x0c31cb8c,u32(h.integer(0,30)));
            m.w32(kFlags,u32(h.rng())&(h.chance(50)?~0u:~3u));auto& report=overlay<idas3::DriveReport>(m,kReport);report.wall_hits=h.chance(90)?h.integer(0,8):h.integer(95,120);report.jumps=h.integer(0,5);for(int k=0;k<121;++k)m.wf(kDepth+4*u32(k),h.chance(50)?h.real(0,0.05f):h.real(0,1));
            const auto readable=[&]{
                using namespace idas3;const CoursePath path{&overlay<Vec3>(m,kPoints),nullptr,nullptr,&overlay<float>(m,kDistance),points,false,false};
                Career career{{m.at(kRivals,1)},&overlay<s32>(m,0x0c31cdd4),&overlay<s32>(m,0x0c31c9ec),overlay<s32>(m,0x0c31ca30),p,overlay<s32>(m,0x0c31cb8c)};
                Finish f{race,gap_in_metres(path,race),career,*reinterpret_cast<FinishNotes*>(m.at(0x0c31ce45,1)),overlay<u32>(m,kFlags),overlay<s32>(m,kRace+0x638),report,&overlay<float>(m,kDepth),m.rf(0x0c2909b4+36*u32(course)),mode,course,s32(m.r32(kMode+24))};
                const int music=finish_race(f);if(music)readable_events.push_back(200+u32(music));if(f.won_last>=0)readable_events.push_back(300+u32(f.won_last));m.w8(kSelf+88,1);return 0u;};
            if(!h.compare("result",i,[&]{h.cpu.r[4]=kSelf;h.cpu.call(0x0c05ce60,kStack);return 0u;},readable)||!same("result",i))return 1;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",h.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"the countdown and %llu race results",(unsigned long long)cases);h.report(0x0c05ce60,0x0c05d1c0,summary,start);
}
