// needs: story/screens.cpp story/selection.cpp story/rivals.cpp
// Compares the win and lose screens with story/screens.cpp, from the opponent's first words to the choice of the next race.
//   screens_after_race_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d100000,kVisit=0x0d102000,kPanel=0x0d103000,kDial=0x0d104000,kDialUp=0x0d104040,kDialDown=0x0d104080,kConfig=0x0d105000,kLeaveTable=0x0d105100,kShown=0x0d200000,kLeave=0x0d201000;
constexpr u32 kSetup=0x0c31c99c,kSession=0x0c31ce18,kClock=0x0c31ce34,kRecords=0x0c31ca10,kStart=0x0c92ed00,kMusic=0x0c31de08,kWaiting=0x0c2eff1c,kReplay=0x0c2f4e24;
constexpr u32 kSound=0x0c141f80,kHurry=0x0c0fad20,kTalkOver=0x0c0faa80,kCloseTalk=0x0c0faaa0,kAnswer=0x0c0faa40,kMeet=0x0c0f8780,kPublish=0x0c133ca0,kStop=0x0c1431e0,kPlay=0x0c141ec0,kConquer=0x0c0c1960,kSounds=0x0c1416a0,
    kFade=0x0c141dc0,kFreePlay=0x0c156b00,kPay=0x0c202b60,kRestart=0x0c077bc0,kGroup=0x0c191da0,kMore=0x0c0fa5c0,kSettings=0x0c04fcc0;
struct Output final:idas3::AfterRaceOutput{
    CallLog& calls;Memory& m;bool free=false,paid=false;Output(CallLog& c,Memory& a):calls(c),m(a){}
    void sound(int s)override{calls.made(kSound,s);}
    void hurry_talk()override{calls.made(kHurry);}
    void answer(int w)override{calls.made(kAnswer,kPanel,w);}
    void close_talk()override{calls.made(kCloseTalk);}
    void opponent(int r)override{calls.made(kPublish,r);}
    void meet(int r,idas3::Talk t)override{calls.made(kMeet,kPanel,r,int(t));}
    void stop_music()override{calls.made(kStop);}
    void play_music(int t)override{calls.made(kPlay,t);}
    void show_conquered(int c)override{calls.made(kConquer,kShown,c);}
    void end_conquered()override{}
    void fade_music()override{calls.made(kFade,8);}
    bool free_play()override{calls.made(kFreePlay);return free;}
    bool pay()override{calls.made(kPay,0,1);return paid;}
    void restart_session()override{calls.made(kRestart);}
    int music_group(int r)override{calls.made(kGroup,r);return r%7;}
    void leave()override{calls.made(kLeave);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_after_race_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen+108,8,"phase, opponent"},{kScreen+248,4,"choice"},{kScreen+492,4,"updates waited"},{kScreen+504,4,"updates shown"},{kScreen+528,8,"course cleared"},{kVisit+92,8,"next scene"},{kDial+4,4,"dial"},{0x0c31c9ec,36,"beaten in a row"},{0x0c31ce0c,4,"music"},{kSession,0x3c,"session"},{kReplay,1,"replay"}};
    t.scratch={{kScreen,0x1000,"screen"},{kShown,0x1000,"what is shown"},{kPanel,0x400,"talk"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"}};t.prepare();
    CallLog calls{t.cpu};calls.replace({kSound,kPlay,kFade,kPublish,kGroup},1);calls.replace({kHurry,kCloseTalk,kStop,kFreePlay,kRestart,kLeave},0);calls.replace(kTalkOver,-1);calls.replace({kAnswer,kPay},2);calls.replace(kMeet,3);calls.replace(kConquer,2,kShown);calls.replace(kMore,-1);
    calls.replace(kSettings,-1,kConfig);calls.replace({0x0c021960,kShown},-1,kShown);calls.replace(0x0c0f8340,-1,kPanel);calls.replace(0x0c09c200,-1,kDial);
    // drawing, memory, sound channels and the coin display
    calls.replace({0x0c0f0560,0x0c0f0600,0x0c113ee0,0x0c1b8240,0x0c1d5400,0x0c145900,0x0c030760,0x0c055d60,0x0c059f80,0x0c0c1da0,0x0c0c1dc0,0x0c0c5200,0x0c1d0880,0x0c1db8c0,0x0c0f07c0,0x0c141d00,0x0c141d40,0x0c141d80,0x0c141e40,0x0c142fc0,0x0c077900,0x0c141f40,kSounds,0x0c0d4260,0x0c156c40,0x0c1b81c0,0x0c202b20,0x0c229420,0x0c229080},-1);
    calls.replace({0x0c0c4f60,0x0c113920,0x0c143ba0,0x0c145420,0x0c1b7f80},-1,kShown);
    Output out{calls,m};const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};const auto byte=[&](u32 a)->std::uint8_t&{return *m.at(a,1);};
    t.cpu.watches.push_back({kPublish,[&](Cpu& c){m.w32(kSetup+24,c.r[4]);}});t.cpu.watches.push_back({0x0c09c200,[&](Cpu&){m.w32(kDial+4,0);}});t.cpu.watches.push_back({kGroup,[&](Cpu& c){calls.returns(kGroup,c.r[4]%7);}});
    t.scratch.push_back({kSetup+24,4,"next opponent"});
    m.w32(kDial+20,2);m.w32(kDial+28,kDialUp);m.w32(kDial+32,kDialDown);{std::int32_t zero=0;idas3::WheelDial d{zero,2,reinterpret_cast<float*>(m.at(kDialUp,4)),reinterpret_cast<float*>(m.at(kDialDown,4))};idas3::lay_out_dial(d,0);}
    for(u32 o=0;o<0x200;o+=8){m.w32(kLeaveTable+o,0);m.w32(kLeaveTable+o+4,kLeave);}
    u64 updates=0,ends[8]={},conquered=0,bunta=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const bool won=i&1;
        for(u32 o=0;o<0x400;o+=4){m.w32(kScreen+o,kShown);m.w32(kPanel+o,kShown);}for(u32 o=0;o<0x1000;o+=4)m.w32(kShown+o,kShown);
        auto& screen=overlay<idas3::AfterRaceInMemory>(m,kScreen);screen.methods=kLeaveTable;screen.visit=kVisit;screen.panel=kPanel;screen.dial.at=kDial;m.w32(kDial+4,0);
        const int rival=t.pick({30,29,11,17,t.integer(0,30),t.integer(0,30),t.integer(0,30)}),course=rival>27?(rival==30?3:7):[&]{for(int c=0;c<9;++c)if(rival>=idas3::kCourseRivals[c].first&&rival<idas3::kCourseRivals[c].first+idas3::kCourseRivals[c].count)return c;return 0;}();
        const int most=t.pick({1,1,2,15});for(u32 k=0;k<32;++k)m.w8(kRecords+k,u8(t.integer(0,t.chance(70)?most:0)<<4|t.integer(0,most)));if(t.chance(40))for(int k=0;k<idas3::kCourseRivals[course].count;++k)m.w8(kRecords+u32(idas3::kCourseRivals[course].first+k),0x10);
        if(won&&!(m.r8(kRecords+u32(rival))>>4))m.w8(kRecords+u32(rival),0x10|m.r8(kRecords+u32(rival)));
        for(u32 o=0;o<0x3c;o+=4)m.w32(kSession+o,0);m.w32(kSession+32,t.rng()&0x0840c000);m.w32(kSession+32,m.r32(kSession+32)|u32(t.pick({0,1,2,3}))|(t.chance(20)?0x2000:0));m.w8(0x0c31ce3c,u8(t.chance(20)));
        m.w32(kSetup+4,u32(course));m.w32(kSetup+24,u32(rival));m.w32(0x0c31ca30,u32(t.integer(0,1)));m.w32(kVisit+80,u32(won?0:t.integer(0,3)));m.w32(kVisit+92,1);m.w32(kVisit+96,0);m.w32(kMusic,kShown);m.w8(kReplay,1);
        const bool allowed=t.chance(85);m.w32(kConfig+12,u32(allowed)<<5|(t.rng()&0x1f));out.free=t.chance(30);calls.returns(kFreePlay,out.free);m.w32(kWaiting,0);
        idas3::WheelDial dial{word(kDial+4),2,reinterpret_cast<float*>(m.at(kDialUp,4)),reinterpret_cast<float*>(m.at(kDialDown,4))};
        const auto work=[&]{return idas3::AfterRaceWork{screen.screen,screen.choice,screen.waited,screen.shown,dial,word(kClock),byte(kVisit+92),overlay<idas3::NextAction>(m,kVisit+96),byte(kSession+43),
            overlay<std::uint32_t>(m,kSession+32),word(0x0c31ce0c),byte(kReplay),byte(0x0c31ce3c),screen.conquered,screen.conquered_updates,int(m.r32(kVisit+80)),course,allowed,m.r32(kWaiting)==1||m.r32(kWaiting)==2,m.r32(0x0c31ca30)!=0,idas3::RivalRecords{&byte(kRecords)},out};};
        screen.screen.rival=rival;m.w32(kScreen+528,0);screen.conquered_updates=0;screen.waited=0;screen.shown=0;overlay<idas3::AfterRaceInMemory>(m,kScreen);
        if(!t.compare(won?"won":"lost",i*10000,[&]{t.cpu.r[4]=kScreen;t.cpu.call(won?0x0c0f1a40:0x0c0f0b40,kStack);return 0u;},[&]{auto w=work();if(won)idas3::open_won_screen(w,&word(0x0c31c9ec));else idas3::open_lost_screen(w,&word(0x0c312a58));return 0u;})||!calls.same(won?"won":"lost",i*10000))return 1;
        conquered+=won&&screen.conquered;bunta+=rival==30;
        const int hurry=t.pick({0,3,20}),coins=t.pick({0,0,2,10}),slow=t.pick({5,30});const float side=t.real(0,1);
        for(int n=1;n<4000;++n){
            overlay<idas3::AfterRaceInMemory>(m,kScreen);screen.wheel=t.chance(90)?side:t.real(-0.1f,1.1f);screen.confirm=t.chance(hurry);m.w8(kStart,u8(t.chance(hurry)?0x80:t.chance(3)?0x7f:0));if(t.chance(1))m.w32(kWaiting,u32(t.integer(0,3)));
            const bool over=t.chance(slow),gone=t.chance(slow),more=t.chance(50);calls.returns(kTalkOver,over);m.w32(kPanel+20,gone?8:7);calls.returns(kMore,more?1:t.integer(0,1)?0:2);out.paid=t.chance(coins);calls.returns(kPay,out.paid);
            if(t.chance(3)){const u32 o=t.pick({kScreen+492,kScreen+504,kScreen+532});if(m.r32(o)<400)m.w32(o,m.r32(o)+u32(t.integer(0,50)));}if(t.chance(1))m.w32(kClock,u32(t.integer(0,130)));
            const idas3::AfterRaceInput in{screen.wheel,screen.confirm!=0,(m.r8(kStart)&0x80)!=0,over,gone,more};const int before=screen.screen.phase;
            if(!t.compare(won?"won":"lost",i*10000+u64(n),[&]{t.cpu.r[4]=kScreen;t.cpu.call(won?0x0c0f2240:0x0c0f12a0,kStack);return 0u;},[&]{auto w=work();if(won)idas3::update_won_screen(w,in);else idas3::update_lost_screen(w,in);return 0u;})){std::printf("  in phase %d\n",before);calls.same("calls",0);return 1;}
            const bool left=!calls.original.empty()&&calls.original.back()[0]==kLeave;if(!calls.same(won?"won":"lost",i*10000+u64(n))){std::printf("  in phase %d\n",before);return 1;}
            ++updates;if(left){++ends[(m.r8(kVisit+92)?4:0)+int(m.r32(kVisit+96)&3)];break;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("left without paying: %llu, with the ending %llu; paid and raced on: %llu, chose another opponent %llu; courses cleared %llu, Bunta %llu\n",(unsigned long long)ends[0],(unsigned long long)ends[3],(unsigned long long)ends[5],(unsigned long long)ends[6],(unsigned long long)conquered,(unsigned long long)bunta);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu races followed by %llu updates",(unsigned long long)cases,(unsigned long long)updates);t.report(0x0c0f0b40,0x0c0f3000,summary,start);
}
