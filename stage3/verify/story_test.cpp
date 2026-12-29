// needs: story/rivals.cpp story/screens_result.cpp story/selection.cpp
// Compares the story's rules with story/rivals.cpp: who comes next, points, weather and the order of scenes. With them the section times on the result page (story/screens_result.cpp).
//   story_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens_result.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kParent=0x0d011000,kResult=0x0d012000,kTimes=0x0d013000,kChild=0x0d014000,kCode=0x0d015000,kTable=0x0d016000,kMusic=0x0d017000,kView=0x0d018000;
constexpr u32 kSetup=0x0c31c99c,kFlags=0x0c31ce38,kRivals=0x0c31ca10,kLevels=0x0c31cdd4,kBank=0x0c31c9e4,kEntries=0x0c31d8a8;
constexpr u32 kRun=kCode,kSelect=kCode+8,kLeave=kCode+16,kNotify=kCode+24,kDraw=kCode+32;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: story_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSetup,0x4a4,"race setup and records"},{kResult,72,"points"}};
    for(u32 a:{kSelf,kParent,kChild,kMusic,kView})t.scratch.push_back({a,0x400,"screens"});t.scratch.push_back({0x0c31ce43,1,"screen to resume"});t.prepare();
    CallLog calls{t.cpu};
    for(u32 at=kCode;at<kCode+0x40;at+=8){m.w16(at,0x000b);m.w16(at+2,0x0009);}
    const auto method=[&](u32 slot,u32 target){m.w32(kTable+slot,0);m.w32(kTable+slot+4,target);};method(48,kRun);method(56,kSelect);method(40,kLeave);
    calls.replace(kSelect,2);calls.replace(kLeave,1);calls.replace({kRun,0x0c055d60,0x0c16d440,0x0c16d500,0x0c16db80},-1);calls.replace({0x0c16de80,0x0c077900,0x0c077bc0,0x0c077980},-1);
    calls.replace({0x0c0d43a0,0x0c0d42c0,0x0c1341a0,0x0c1b39c0,0x0c141f80,0x0c114040,0x0c191d60,0x0c114020,0x0c1140a0,0x0c19a960,0x0c194ac0,0x0c1bbc60,kNotify},-1);calls.replace(0x0c0d4300,-1,1);calls.replace(0x0c134680,-1,300);calls.replace(0x0c1926a0,-1,60);
    const auto& entries=reinterpret_cast<const idas3::RivalEntry*>(m.at(kEntries,4));const idas3::RivalRecords records{m.at(kRivals,1)};
    auto& setup=overlay<idas3::RaceSetup>(m,kSetup);const s32* levels=&overlay<s32>(m,kLevels);
    const idas3::PointTables story{reinterpret_cast<const s32(*)[4]>(m.at(0x0c2a0f5c,4)),&overlay<float>(m,0x0c2a114c),&overlay<s32>(m,0x0c2a1170),nullptr,nullptr};
    const idas3::PointTables bunta{nullptr,&overlay<float>(m,0x0c28fd90),&overlay<s32>(m,0x0c28fdb0),&overlay<s32>(m,0x0c28fd78),&overlay<s32>(m,0x0c28fd84)};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int style=t.integer(0,2);for(u32 r=0;r<31;++r)m.w8(kRivals+r,style==0?t.integer(0,40):style==1?t.integer(16,60):u32(t.pick({0,1,16,17,32,48,0xff})));
        for(u32 c=0;c<9;++c)m.w32(kLevels+4*c,u32(t.chance(50)?t.pick({4,5,6,9,10,11}):t.integer(0,16)));m.w32(kFlags,t.rng());m.w32(kBank,u32(t.chance(50)?t.integer(0,5000):t.integer(0,999999)));if(t.chance(20))m.w32(kBank,u32(t.pick({1000,1001,2000,2001,4000,4001})));
        setup={t.integer(0,3),t.integer(0,8),t.integer(0,1),t.integer(0,1),t.integer(0,34),t.integer(0,34),t.integer(0,30),t.integer(0,17),t.integer(0,1)};
        const int rival=t.integer(0,30),mode=setup.game_mode;
        if(!t.compare("set up rival",i,[&]{t.cpu.r[4]=u32(rival);t.cpu.call(0x0c133ca0,kStack);return 0u;},[&]{idas3::set_up_rival(setup,rival,entries,records,overlay<u32>(m,kFlags));return 0u;}))return 1;
        if(!t.compare("next rival",i,[&]{t.cpu.r[4]=u32(rival);return t.cpu.call(0x0c134600,kStack);},[&]{return u32(idas3::next_rival(rival,m.r32(kFlags)));}))return 1;
        const int course=t.integer(0,8);constexpr int first[9]={0,3,6,9,18,14,21,24,17};const int beaten=t.chance(60)?first[course]+t.integer(0,2):rival;
        if(!t.compare("cleared before",i,[&]{t.cpu.r[4]=u32(course);t.cpu.r[5]=u32(beaten);return t.cpu.call(0x0c1342c0,kStack);},[&]{return u32(idas3::course_was_cleared_before(course,beaten,records));}))return 1;
        setup.game_mode=mode;setup.course=t.integer(0,8);setup.rival=t.integer(0,30);
        const int outcome=t.integer(0,3);const float gap=t.chance(80)?t.real(-20,200):t.pick({0.0f,150.0f,149.95f,-0.0f});
        for(u32 at=0;at<44;at+=4)m.w32(kTimes+at,u32(t.integer(0,20000)));m.w32(kTimes+16,u32(t.integer(0,4)));
        auto& points=overlay<idas3::RacePoints>(m,kResult+0x20);
        m.w32(kSelf+76,kParent);m.w32(kParent+80,u32(outcome));m.wf(kParent+84,gap);m.w32(kParent+88,kTimes);for(u32 at=0;at<72;at+=4)m.w32(kResult+at,t.rng());
        const auto section_times=[&]{idas3::fill_section_times(overlay<idas3::SectionTimes>(m,kResult),overlay<s32>(m,kResult+60),overlay<idas3::RaceTimes>(m,kTimes),setup.course,outcome,gap,false);};
        if(!t.compare("story points",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kResult;t.cpu.call(0x0c0915c0,kStack);return 0u;},[&]{section_times();idas3::story_points(points,story,setup,outcome,gap,records,s32(m.r32(kBank)));return 0u;}))return 1;
        m.w32(kSelf+388,kParent);for(u32 at=0;at<72;at+=4)m.w32(kResult+at,t.rng());
        if(!t.compare("bunta points",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kResult;t.cpu.call(0x0c187fa0,kStack);return 0u;},[&]{section_times();idas3::bunta_points(points,bunta,setup,outcome,gap,levels,s32(m.r32(kBank)));return 0u;}))return 1;
        m.w8(kSelf+92,1);
        if(!t.compare("afford",i,[&]{t.cpu.r[4]=kSelf;return t.cpu.call(0x0c185f00,kStack);},[&]{return u32(idas3::can_afford_another(levels,s32(m.r32(kBank))));}))return 1;
        {   // Choosing a course for the Bunta Challenge, at the moment START is pressed
            const int item=t.integer(0,7);for(u32 at=0;at<0x200;at+=4)m.w32(kChild+at,0);m.w32(kChild+436,u32(item));m.w32(kChild+448,1);m.w32(kChild+472,kMusic);m.w32(kChild+504,kView);m.w32(kChild+508,kView);m.w32(kChild+500,kMusic);
            m.w32(kView+412,kMusic);m.w32(kView+336,kTable);m.w32(kChild+96+336,kTable);m.w32(kTable+64,0);m.w32(kTable+68,kNotify);calls.returns(0x0c1b39c0,u32(item));setup.game_mode=2;
            const auto ready=[&]{m.w32(kChild+444,0);};
            if(!t.compare("bunta race",i,[&]{t.cpu.r[4]=kChild;t.cpu.call(0x0c184240,kStack);ready();return 0u;},[&]{idas3::set_up_bunta_race(setup,idas3::bunta_menu_course(item,levels[item]),levels,entries,records,overlay<u32>(m,kFlags));return 0u;}))return 1;
        }
        // ---- Which scene comes next. The scenes themselves are not run; the current one has just said that it is done.
        const auto scene=[&](const char* what,u32 routine,int last,u32 leave_after,const std::function<int(int)>& next){
            const int now=t.integer(0,last);m.w32(kSelf+12,kTable);m.w32(kSelf+32,1);m.w32(kSelf+36,2);m.w32(kSelf+68,kChild);m.w32(kChild+16,u32(now));m.w8(kChild+28,1);m.w32(kSelf+80,u32(outcome));
            if(!t.compare(what,i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(routine,kStack);return 0u;},[&]{const int to=next(now);if(to==int(leave_after))calls.made(kLeave,kSelf);else if(to!=now)calls.made(kSelect,kSelf,to);return 0u;})||!calls.same(what,i))return false;
            return true;};
        const bool paid=t.chance(50);const int action=t.integer(0,3);m.w8(kSelf+92,paid);m.w32(kSelf+96,u32(action));const bool card=m.r32(kFlags)&3;
        if(!scene("story scene",0x0c08e400,17,18,[&](int now){return int(idas3::next_scene(idas3::Scene(now),outcome,paid,idas3::NextAction(action),card));}))return 1;
        if(!scene("bunta scene",0x0c185c60,9,10,[&](int now){return int(idas3::next_bunta_scene(idas3::BuntaScene(now),outcome,card));}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu cases of every story rule",(unsigned long long)cases);t.report(0x0c133ca0,0x0c134700,summary,start);
}
