// needs: bunta/bunta.cpp story/selection.cpp story/rivals.cpp
// Compares the course menu and the talks of the Bunta Challenge with bunta/bunta.cpp.
//   bunta_challenge_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../bunta/bunta.h"
using namespace verify;
namespace {
constexpr u32 kMenu=0x0d100000,kEnd=0x0d101000,kList=0x0d102000,kTable=0x0d103000,kShown=0x0d200000,kLeave=0x0d201000;
constexpr u32 kSetup=0x0c31c99c,kLevels=0x0c31cdd4,kClock=0x0c31ce34,kFlags=0x0c31ce38,kRecords=0x0c31ca10,kPedals=0x0c2fc494,kSamples=0x0c92f0e0,kCentre=0x0c9015e8,kStart=0x0c92ed00;
constexpr u32 kSound=0x0c141f80,kMusicOf=0x0c191d60,kSettle=0x0c1140a0,kPrepare=0x0c0f88c0,kPlay=0x0c141ec0,kHurry=0x0c0fad20,kOver=0x0c0faa80,kClose=0x0c0faaa0,kStop=0x0c1431e0;
struct MenuOut final:idas3::ChallengeMenuOutput{
    CallLog& calls;explicit MenuOut(CallLog& c):calls(c){}
    void sound(int s)override{calls.made(kSound,s);}void play_music_of(int c)override{calls.made(kMusicOf,c);}void settle_music()override{calls.made(kSettle);}
};
struct EndOut final:idas3::ChallengeEndOutput{
    CallLog& calls;explicit EndOut(CallLog& c):calls(c){}
    void hurry_talk()override{calls.made(kHurry);}void close_talk()override{calls.made(kClose);}void stop_music()override{calls.made(kStop);}void leave()override{calls.made(kLeave);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: bunta_challenge_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kMenu+436,28,"menu"},{kMenu+496,4,"menu, end"},{kList,24,"list"},{kSetup,0x40,"race"},{kLevels,40,"levels"},{kClock,8,"clock, flags"},{kPedals,12,"pedals"},{kEnd+108,4,"end"}};
    t.scratch={{kMenu,0x3000,"menu"},{kShown,0x1000,"what is shown"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"}};t.prepare();CallLog calls{t.cpu};
    calls.replace({kSound,kMusicOf,kPlay},1);calls.replace({kSettle,kHurry,kClose,kStop,kLeave},0);calls.replace(kPrepare,3);calls.replace(kOver,-1);
    calls.replace({0x0c114020,0x0c114040,0x0c194ac0,0x0c19a960,0x0c1bbc60,0x0c0ef620,0x0c0f0560,0x0c0f0760,0x0c055d60,0x0c142fc0,0x0c059f80,0x0c1416a0},-1);calls.replace({0x0c021960,0x0c0f8340,kShown},-1,kShown);
    MenuOut menu_out{calls};EndOut end_out{calls};const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};auto& pedals=overlay<idas3::Pedals>(m,kPedals);auto& list=overlay<idas3::WheelList>(m,kList);
    const auto* repeat=reinterpret_cast<const idas3::WheelRepeat*>(m.at(0x0c2a7aa4,4));const auto* rivals=reinterpret_cast<const idas3::RivalEntry*>(m.at(0x0c31d8a8,4));for(u32 o=0;o<0x80;o+=8){m.w32(kTable+o,0);m.w32(kTable+o+4,kLeave);}
    u64 updates=0,chosen[9]={};const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<0x400;o+=4){m.w32(kMenu+o,kShown);m.w32(kEnd+o,kShown);}for(u32 o=0;o<0x1000;o+=4)m.w32(kShown+o,kShown);
        for(u32 k=0;k<8;++k)word(kLevels+4*k)=t.integer(0,15);m.w32(kLevels+32,0);for(u32 k=0;k<32;++k)m.w8(kRecords+k,t.rng()&255);
        for(u32 o=0;o<0x40;o+=4)m.w32(kSetup+o,u32(t.integer(0,8)));m.w32(kSetup,2);m.w32(kFlags,t.rng());m.w32(0x0c31de08,kShown);word(kClock)=t.integer(0,300);word(kCentre)=128;pedals={};
        auto& menu=overlay<idas3::ChallengeMenu>(m,kMenu+436);menu={};menu.selected=t.integer(0,7);menu.courses=8;menu.fade=t.integer(0,3);list={0,menu.selected,8,t.integer(0,30),1,0};m.w32(kMenu+476,kList);m.w32(kMenu+496,0);
        const float side=t.real(0,1);const int hurry=t.pick({0,2,30});
        for(int n=0;n<900;++n){
            m.w16(kSamples,u32((t.chance(80)?side:t.real(0,1))*255)<<8);m.w8(kPedals,m.r8(kSamples+1));m.w8(kPedals+1,u8(t.chance(hurry)?t.integer(60,255):t.integer(0,90)));m.w16(kSamples+2,t.rng()&0xffff);m.w16(kSamples+4,t.rng()&0xffff);m.w8(kStart,u8(t.chance(hurry)?0x80:0));if(t.chance(10)&&menu.updates<100)menu.updates+=t.integer(0,60);
            if(!t.compare("menu",i*1000+u64(n),[&]{t.cpu.r[4]=kMenu;t.cpu.call(0x0c184240,kStack);return 0u;},[&]{
                idas3::MenuInput in{};in.wheel=idas3::wheel_position(m.r8(kSamples+1),word(kCentre));in.confirm=idas3::pressed(pedals,1)||(m.r8(kStart)&0x80);for(u32 k=0;k<3;++k){pedals.before[k]=pedals.now[k];pedals.now[k]=u8(m.r8(kSamples+1+2*k));}
                idas3::ChallengeMenuWork w{menu,word(kClock),list,*m.at(kMenu+496,1),*m.at(kMenu+497,1),overlay<idas3::RaceSetup>(m,kSetup),&word(kLevels),rivals,idas3::RivalRecords{m.at(kRecords,1)},overlay<std::uint32_t>(m,kFlags),repeat,menu_out};idas3::update_challenge_menu(w,in);return 0u;})||!calls.same("menu",i*1000+u64(n)))return 1;
            ++updates;if(m.r8(kMenu+497))break;
        }
        ++chosen[word(kSetup+4)];if(t.chance(10)){word(kSetup+4)=8;word(kLevels+12)=t.integer(0,16);word(kLevels+32)=t.integer(0,15);}      // snowy Akina at any level, which the menu does not allow
        const int course=word(kSetup+4);
        // the talks
        const auto talk=[&](const char* what,u32 routine,int music,const std::function<int()>& number){m.w32(kEnd+80,kShown);
            return t.compare(what,i,[&]{t.cpu.r[4]=kEnd;t.cpu.call(routine,kStack);if(music==33)std::swap(calls.original[0],calls.original[1]);return 0u;},[&]{calls.made(kPrepare,kShown,number(),course);calls.made(kPlay,music);return 0u;})&&calls.same(what,i);};
        auto* levels=&word(kLevels);if(!talk("before",0x0c182c00,33,[&]{return idas3::bunta_talk_before(course,levels);})||!talk("after a defeat",0x0c182a60,35,[&]{return idas3::bunta_talk_after_loss(course,levels);}))return 1;
        if(course!=8&&t.chance(50))levels[course]=t.integer(14,16);if(!talk("after a win",0x0c182760,34,[&]{return idas3::bunta_talk_after_win(course,levels);}))return 1;
        // and the end of the last screen
        auto& end=overlay<idas3::ChallengeEnd>(m,kEnd+108);end.phase=0;m.w32(kEnd+12,kTable);
        for(int n=0;n<200;++n){const bool over=t.chance(10),gone=t.chance(10),press=t.chance(20);calls.returns(kOver,over);m.w32(kShown+20,gone?8:7);m.w8(kStart,u8(press?0x80:0x7f));
            if(!t.compare("end",i*1000+u64(n),[&]{t.cpu.r[4]=kEnd;t.cpu.call(0x0c182840,kStack);return 0u;},[&]{idas3::update_challenge_end(end,press,over,gone,end_out);return 0u;}))return 1;
            const bool left=!calls.original.empty()&&calls.original.back()[0]==kLeave;if(!calls.same("end",i*1000+u64(n)))return 1;if(left)break;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("courses chosen:");for(u64 n:chosen)std::printf(" %llu",(unsigned long long)n);std::puts("");
    char summary[120];std::snprintf(summary,sizeof summary,"%llu challenges, %llu menu updates",(unsigned long long)cases,(unsigned long long)updates);t.report(0x0c182760,0x0c184700,summary,start);
}
