// needs: attract/attract.cpp
// Compares what happens while nobody plays with attract/attract.cpp.
//   attract_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/attract.h"
using namespace verify;
namespace {
constexpr u32 kOwner=0x0d010000,kTable=0x0d011000,kNode=0x0d012000,kLink=0x0d013000,kConfig=0x0d014000,kCreditSign=0x0d015000,kNoticeSign=0x0d016000,kCardSign=0x0d017000,kCreditTable=0x0d018000,kNoticeTable=0x0d019000,kDemo=0x0d01a000,kManager=0x0d01b000,kPeer=0x0d01c000,
    kShow=0x0c0ff000,kTick=0x0c0ff100,kDrawCredit=0x0c0ff200,kPlaceCredit=0x0c0ff300,kDrawNotice=0x0c0ff400,
    kPay=0x0c202b60,kBegin=0x0c02e100,kPosition=0x0c0e1d40,kClock=0x0c203120,kCredits=0x0c2029e0,kReplayReady=0x0c2f4e24,kCoin=0x0c2eff1c,kInput=0x0c400670,kSoldOut=0x0c2fad4c,kCourse=0x0c16d680;
struct Host final:idas3::AttractHost{
    CallLog& calls;bool paid=false;explicit Host(CallLog& c):calls(c){}
    void show(s32 screen)override{calls.made(kShow,kOwner,screen);}
    void describe_race_to_replay()override{calls.made(kPosition,55);}
    bool pay()override{calls.made(kPay,0,0);return paid;}
    void begin_game()override{calls.made(kBegin,kOwner);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kReplayReady,1,"replay flag"},{kOwner+352,4,"replay asked for"},{kOwner+84,4,"ticks"}};t.scratch.push_back({kLink,0x1000,"session"});t.scratch.push_back({kNode,64,"screen"});t.scratch.push_back({0x0c400782,1,"lamp"});t.prepare();CallLog calls{t.cpu};
    calls.replace({kShow,kPay},2);calls.replace(kBegin,1);calls.replace(kPosition,1);calls.replace(kDrawNotice,2);
    for(u32 r:{kTick,kDrawCredit,kPlaceCredit,0x0c144600u,0x0c1f7e40u,0x0c1fa9e0u,0x0c075f20u,0x0c202b20u,kClock,kCredits,0x0c02de20u,0x0c160160u,0x0c16d1e0u,kCourse,0x0c1d0880u})calls.replace(r,-1);
    calls.replace(0x0c05a300,-1,kLink);calls.replace(0x0c161b00,-1,kLink+0x100);calls.replace(0x0c161b20,-1,kManager+0x100);m.w32(kLink,kManager);m.w32(kManager+12,2);m.w32(kManager+16,1);m.w32(kManager+0x100,kPeer-32);m.w32(kManager+0x104,32);calls.replace(0x0c04fcc0,-1,kConfig);calls.replace(0x0c2029c0,-1,kConfig+0x100);m.w32(kLink+0x100,kLink+0x200);m.w32(kLink+0x104,16);
    // the objects: their tables give the routine to call for "show", "tick" and "draw"
    m.w32(kOwner+12,kTable);m.w16(kTable+56,0);m.w32(kTable+60,kShow);m.w16(kTable+48,0);m.w32(kTable+52,kTick);m.w16(kTable+40,0);m.w32(kTable+44,kTick);
    m.w32(kOwner+36,kNode);m.w32(kOwner+32,kNode+0x100);m.w32(kOwner+68,kNode);
    for(u32 sign:{kCreditSign,kNoticeSign,kCardSign}){const u32 table=sign==kCreditSign?kCreditTable:kNoticeTable;m.w32(sign,table);m.w16(table+40,0);m.w32(table+44,sign==kCreditSign?kDrawCredit:kDrawNotice);m.w16(table+72,0);m.w32(table+76,kPlaceCredit);}
    auto& self=overlay<idas3::AttractInMemory>(m,kOwner);self.card_error_sheet=kCardSign;self.intro_sheet=kNoticeSign;self.replay=kDemo;m.w32(kDemo+84,55);
    Host host{calls};idas3::Clock clock{};u32 credits[27]{};
    t.cpu.watches.push_back({kClock,[&](Cpu& c){m.w8(c.r[4]+4,clock.hour);m.w8(c.r[4]+5,clock.minute);m.w8(c.r[4]+7,clock.weekday);}});
    t.cpu.watches.push_back({kCredits,[&](Cpu& c){for(u32 k=0;k<27;++k)m.w32(c.r[4]+4*k,credits[k]);}});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        idas3::Attract a{t.integer(0,17),t.chance(50),t.chance(50),t.chance(50),t.pick({0,0,0,1,2,3})};const bool ready=t.chance(15);const int mode=t.integer(0,3);const bool linked=mode!=0;const idas3::LinkedCabinet other{mode==1||mode==2,t.chance(50),t.pick({0x4c4f4144u,0x52535442u,0x52435444u,0x524d4149u,7u})};const bool free_play=t.chance(30),sign=t.chance(70),open_race=t.chance(50);
        const int place=t.integer(3,15);u32 ticks=u32(t.rng())>>t.integer(1,20);const u8 input=u8(t.rng());host.paid=t.chance(30);
        clock={u8(t.integer(0,23)),u8(t.integer(0,59)),u8(t.integer(0,6))};credits[0]=u32(t.integer(0,24));credits[1]=u32(t.integer(0,3));credits[2]=u32(t.integer(1,4));credits[3]=u32(t.integer(0,2));credits[16]=free_play;m.w32(kConfig+0x114,u32(t.integer(1,3)));
        idas3::ClosingTimes times{t.integer(0,2),{},{}};const auto random_time=[&](auto& x){x.hour=s8(t.chance(60)?(clock.hour<=6?clock.hour+24:clock.hour)+t.integer(0,1):t.integer(7,30));x.minute=s8(t.integer(0,59));};random_time(times.every_day);for(auto& x:times.by_weekday)random_time(x);
        m.w32(kConfig+16,u32(times.mode));m.w8(kConfig+20,u8(times.every_day.hour));m.w8(kConfig+21,u8(times.every_day.minute));for(u32 k=0;k<7;++k){m.w8(kConfig+22+2*k,u8(times.by_weekday[k].hour));m.w8(kConfig+23+2*k,u8(times.by_weekday[k].minute));}
        const bool sold_out=t.chance(30);m.w8(kSoldOut,sold_out);m.w8(kInput,input);m.w32(kCoin,u32(a.coin));m.w8(kPeer+92,0);m.w8(kPeer+93,other.taking_part);m.w32(kPeer+544,other.doing);m.w8(kReplayReady,a.replay_recorded);self.ranking_requested=a.ranking_requested;self.unknown_348=0;self.ticks=ticks;
        m.w32(kNode+16,u32(a.screen));self.credit_sign=sign?kCreditSign:0;
        calls.returns(0x0c02de20,ready);calls.returns(0x0c160160,u32(mode));calls.returns(0x0c16d1e0,open_race);calls.returns(kCourse,u32(place));calls.returns(kPay,host.paid);
        if(!t.compare("attract",i,[&]{m.w8(kNode+28,a.screen_finished);t.cpu.r[4]=kOwner;return t.cpu.call(0x0c02ca00,kStack)*0;},[&]{
            const bool was_screen=sign&&a.screen!=idas3::SegaLogo&&a.screen!=idas3::RossoLogo&&a.screen!=idas3::Warning&&a.screen!=idas3::Rating&&a.screen!=idas3::Rating2;
            // The notice is drawn between starting and changing screens. Take the calls apart so that the order can be checked too.
            struct Order final:idas3::AttractHost{Host& h;std::function<void()> notice;bool finished,drawn=false;Order(Host& x,std::function<void()> n,bool f):h(x),notice(std::move(n)),finished(f){}
                void draw(){if(!drawn){drawn=true;notice();}}
                void show(s32 s)override{if(finished)finished=false;else draw();h.show(s);}
                void describe_race_to_replay()override{h.describe_race_to_replay();}bool pay()override{return h.pay();}void begin_game()override{h.begin_game();}
            }order{host,[&]{
                if(!was_screen)return;
                const auto n=idas3::notice_to_show({a.screen!=idas3::Relay&&linked&&open_race&&place>4&&place<=13,idas3::closing_soon(times,clock),sold_out},ticks);
                if(n==idas3::Notice::RaceInProgress)calls.made(kDrawNotice,kNoticeSign,0);else if(n!=idas3::Notice::None)calls.made(kDrawNotice,kCardSign,n==idas3::Notice::ClosingSoon?0:n==idas3::Notice::NoCardsLeftA?1:2);
            },a.screen_finished};
            idas3::update_attract(a,{(input&128)!=0,(input&16)!=0},free_play,ready,other,order);order.draw();
            m.w8(kReplayReady,a.replay_recorded);self.ranking_requested=a.ranking_requested;self.ticks=ticks+1;return 0u;})||!calls.same("attract",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates while nobody plays",(unsigned long long)cases);t.report(0x0c02ca00,0x0c02d800,summary,start);
}
