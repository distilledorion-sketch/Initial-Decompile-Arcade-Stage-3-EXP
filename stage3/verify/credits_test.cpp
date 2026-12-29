// needs: credits/credits.cpp story/screens.cpp story/selection.cpp story/rivals.cpp versus/versus.cpp
// Compares credits, the "Continue?" screens and the end of a game with credits/credits.cpp.
//   credits_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../credits/credits.h"
#include <algorithm>
using namespace verify;
using idas3::ContinueKind;using idas3::ContinueStep;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kPackets=0x0d021000,kPacketSize=0x400,kScreen=0x0d023000,kObject=0x0d024000,kTable=0x0d024400,kParent=0x0d025000,kQuiet=0x0d026000,
    kLeave=0x0c0ff000,kRest=0x0c0ff100,kBits=0x0c320038,kFlags=0x0c31ce38,kClock=0x0c31ce34,kLetters=0x0c31c9e8,kEvent=0x0c2eff1c,kButtons=0x0c92ed00,
    kSettings=0x0cb11e84,kState=0x0cb11ec8,kStatus=0x0cb11fa4,kKept=0x0cb11fcc,kSold=0x0cb1200c,
    kAsk=0x0c2017c0,kSaveA=0x0c202360,kSaveB=0x0c1ff880,kPay=0x0c202b60,kFree=0x0c156b00,kSound=0x0c141f80,kWelcome=0x0c141f40,kMusic=0x0c1416a0,kDial=0x0c09c580,kList=0x0c1b39c0,kPedal=0x0c0d4300,kSettled=0x0c04bfe0,kOpen=0x0c164040,kAnswer=0x0c164320,kMode=0x0c16db80,kOther=0x0c05a280;
struct Host final:idas3::ContinueHost,idas3::CreditBoard{
    CallLog& calls;int choice=0;bool free=false,paid=false,cable=false;explicit Host(CallLog& c):calls(c){}
    int choice_under_wheel()override{return choice;}
    void sound(int w)override{calls.made(kSound,w,1);}
    void welcome()override{calls.made(kWelcome,1,1);calls.made(kMusic);}
    bool free_play()override{return free;}
    bool pay()override{calls.made(kPay,0,1);return paid;}
    void enter_session()override{calls.made(kOpen);calls.made(kAnswer,kManager+0x300,1);}
    void playing_alone()override{calls.made(kMode,12);}
    void leave()override{calls.made(kLeave,kScreen);}
    void ask()override{calls.made(kAsk,kSettings,kState,kStatus);}
    void save()override{calls.made(kSaveA);calls.made(kSaveB);}
};
struct Layout {u32 routine,step,choice,shown,waited,curtain,parent_paid;std::initializer_list<ContinueStep> steps;};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: credits_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):30000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    using S=ContinueStep;const Layout layouts[]={{0x0c081060,108,228,500,480,100,576,{S::Opening,S::Choosing,S::Chosen,S::Coins,S::Closing}},
        {0x0c179500,128,248,520,500,120,92,{S::OtherChoosing,S::Opening,S::Choosing,S::Chosen,S::Coins,S::ForChampion,S::ChampionGone,S::Closing}},{0x0c188f60,108,228,500,480,100,92,{S::Opening,S::Choosing,S::Coins,S::Closing}}};
    t.regions={{kPackets,2*kPacketSize,"messages"},{kBits,4,"switches"},{kFlags,4,"flags"},{kClock,4,"clock"},{kLetters,4,"letters"},{kParent,0x300,"result"},{kState,192,"credits"},{kKept,16,"kept credits"},{kSold,128,"sales"},{kObject+4,4,"letters"}};
    for(u32 at:{80u,84u,104u,108u,128u,228u,248u,336u,480u,500u,520u})t.regions.push_back({kScreen+at,4,"screen"});
    t.scratch={{kScreen,0x400,"screen"},{kObject,0x100,"object"},{0x0ca9b35c,4,"game over"},{0x0c2f4f6c,4,"game over"},{0x0d080000,64,"exceptions"},{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;Host host{calls};
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+12,2);m.w32(kManager+20,kPairs);for(u32 k=0;k<2;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}
    {const u32 context=cpu.call(0x0c221fc0,kStack),chain=0x0d080000;if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    if(m.r32(0x0c202c64)!=0xa05f7418)return 1;m.w32(0x0c202c64,kQuiet);       // the original waits for the graphics hardware here: let it look at a word that is always 0
    calls.replace(kAsk,3);calls.replace({kSaveA,kSaveB,kMusic,kOpen},0);calls.replace({kSound,kWelcome,kPay,kAnswer},2);calls.replace({kMode,kLeave},1);calls.replace({kFree,kDial,kList,kPedal,kSettled,kOther,kRest},-1);calls.replace(0x0c161be0,-1,kManager+0x300);calls.replace(0x0c160160,-1,1);
    for(u32 r:{0x0c04be00u,0x0c04bf00u,0x0c055d60u,0x0c05a8e0u,0x0c078680u,0x0c078720u,0x0c080da0u,0x0c0cff60u,0x0c0d42c0u,0x0c0d43a0u,0x0c111000u,0x0c113ee0u,0x0c156c40u,0x0c179240u,0x0c1baf40u,0x0c1bb460u,0x0c1bb6e0u,0x0c1d0880u,0x0c1d7120u,0x0c1f65c0u,0x0c1f6610u,0x0c1f69d0u,0x0c1f6ac0u,0x0c1fbd60u,0x0c1fc2a0u,0x0c1fc5a0u,0x0c1fcc60u,0x0c202b20u,0x0c2029e0u})calls.replace(r,-1);
    for(auto& s:cpu.stubs)if(s.first==0x0c1baf40)s.second=kObject;
    for(u32 at=0;at<96;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);m.w32(kTable+0x100+at,0);m.w32(kTable+0x104+at,kLeave);}
    auto& settings=overlay<idas3::CreditSettings>(m,kSettings);auto& state=overlay<idas3::CreditState>(m,kState);auto* status=&overlay<idas3::CreditStatus>(m,kStatus);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // money
        settings.separate_slots=t.integer(0,1);settings.free_play=t.chance(20)?t.integer(0,2):0;for(auto& p:settings.price)p=t.integer(0,5);settings.credits_given=t.integer(1,9);settings.coins_taken=t.integer(1,9);
        for(u32 at=0;at<192;at+=4)m.w32(kState+at,u32(t.integer(0,30)));for(int s=0;s<4;++s){status[s]={u8(t.integer(0,24)),u8(t.integer(0,8)),u8(t.integer(1,9)),u8(t.pick({0,1,2,2,2,3}))};m.w32(kKept+4*u32(s),t.rng());for(u32 k=0;k<8;++k)m.w32(kSold+32*u32(s)+4*k,t.chance(5)?0xffffffffu:t.rng());}
        state.event_next=t.integer(0,15);state.event_end=t.chance(20)?state.event_next:t.integer(0,15);const int buyer=t.integer(0,3),what=t.integer(0,7);
        idas3::Credits money{settings,state,status,&overlay<s32>(m,kKept),reinterpret_cast<std::uint32_t(*)[8]>(m.at(kSold,4)),host};
        const auto buy=[&](u32 routine){return [&,routine]{cpu.r[4]=u32(buyer);cpu.r[5]=u32(what);return cpu.call(routine,kStack);};};
        calls.allow(0x0c202b20,true);calls.allow(kPay,true);
        if(!t.compare("asking",i,[&]{return buy(0x0c202b20)()*0;},[&]{idas3::ask_for(money,buyer,idas3::Purchase(what));return 0u;})||!calls.same("asking",i))return 1;
        if(!t.compare("paying",i,buy(kPay),[&]{return u32(idas3::pay(money,buyer,idas3::Purchase(what)));})||!calls.same("paying",i))return 1;
        calls.allow(0x0c202b20,false);calls.allow(kPay,false);
        if(!t.compare("event",i,[&]{return cpu.call(0x0c202ae0,kStack);},[&]{return u32(idas3::next_event(state));}))return 1;
        const idas3::CreditStatus now=status[0];calls.allow(0x0c156c40,true);calls.allow(0x0c2029e0,true);
        if(!t.compare("coins missing",i,[&]{cpu.r[4]=u32(what);return cpu.call(0x0c156c40,kStack);},[&]{return u32(idas3::coins_missing(settings,now,idas3::Purchase(what)));}))return 1;
        calls.allow(0x0c156c40,false);calls.allow(kFree,true);if(cpu.call(kFree,kStack)!=u32(settings.free_play==1)){std::puts("MISMATCH in free play");return 1;}calls.allow(kFree,false);calls.allow(0x0c2029e0,false);

        // the three screens
        const int own=t.integer(0,1);m.w32(kManager+16,u32(own));m.w32(kManager+24,kPairs+8*u32(own));for(u32 k=0;k<2;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+k*kPacketSize+at,t.rng());
        const auto block=[&](int k)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPackets+u32(k)*kPacketSize+24);};auto& theirs=block(1-own);theirs.absent=0;for(auto* v:{&theirs.open_to_challenge,&theirs.wants_race})*v=u8(t.chance(70));theirs.mode=std::int16_t(t.pick({3,4,5,12,13,13,13,13,14,14,15}));
        idas3::ModeFlags flags{overlay<u32>(m,kBits),block(own),theirs,true};
        for(int kind=0;kind<3;++kind){
            const Layout& l=layouts[kind];m.w32(kBits,t.rng());m.w32(kFlags,(t.rng()&~3u)|u32(t.integer(0,3)));m.w32(kLetters,5);for(u32 at=0;at<0x400;at+=4)m.w32(kScreen+at,kObject);for(u32 at=0;at<0x200;at+=4)m.w32(kObject+at,kObject);m.w32(kObject,kTable);m.w32(kObject+12,kTable+0x100);m.w8(kParent+l.parent_paid,1-u32(t.integer(0,1)));
            s32 *step_,*choice_,*shown_,*waited_;const auto put=[](s32* p,u32 v){*p=s32(v);};
            if(kind==1){auto& v=overlay<idas3::VersusContinueInMemory>(m,kScreen);v.methods=kTable+0x100;v.owner=kParent;step_=&v.step;choice_=&v.choice;shown_=&v.shown;waited_=&v.waited;}
            else{auto& v=overlay<idas3::ContinueInMemory>(m,kScreen);v.methods=kTable+0x100;v.owner=kParent;step_=&v.step;choice_=&v.choice;shown_=&v.shown;waited_=&v.waited;}
            if(u32(reinterpret_cast<u8*>(step_)-m.at(kScreen,4))!=l.step||u32(reinterpret_cast<u8*>(choice_)-m.at(kScreen,4))!=l.choice||u32(reinterpret_cast<u8*>(shown_)-m.at(kScreen,4))!=l.shown||u32(reinterpret_cast<u8*>(waited_)-m.at(kScreen,4))!=l.waited){std::puts("the struct and the table disagree");return 1;}
            const int curtain=t.integer(0,5),step=t.integer(0,int(l.steps.size())-1);const bool pedal=t.chance(10),press=t.chance(15),settled=t.chance(70);
            m.w32(kObject+16,u32(curtain));put(step_,u32(step));put(choice_,u32(t.integer(0,1)));put(shown_,u32(t.pick({0,20,38,39,40,41})));put(waited_,u32(t.pick({0,20,179,180,181,182})));m.w32(kClock,u32(t.pick({0,1,1,2,59,60,61,62,121,500,879})));m.w8(kButtons,u32(t.rng()&0x7f)|(press?0x80u:0u));
            const u32 event=u32(t.pick({0,0,0,1,2,3}));m.w32(kEvent,event);host.choice=t.integer(0,1);host.free=t.chance(40);host.paid=t.chance(25);calls.returns(kDial,u32(host.choice));calls.returns(kList,u32(host.choice));calls.returns(kFree,host.free);calls.returns(kPay,host.paid);calls.returns(kPedal,pedal);calls.returns(kSettled,settled);
            if(!t.compare("continue",i*3+u64(kind),[&]{cpu.r[4]=kScreen;return cpu.call(l.routine,kStack)*0;},[&]{
                idas3::ContinueScreen s{*(l.steps.begin()+step),*choice_,*shown_,*waited_};
                idas3::ContinueWork w{s,overlay<s32>(m,kClock),*m.at(kParent+l.parent_paid,1),overlay<u32>(m,kFlags),overlay<s32>(m,kLetters),&theirs,&flags,host};
                idas3::update_continue(ContinueKind(kind),w,{pedal||press,press,curtain==0||curtain==2||curtain==4,curtain==4&&settled,s32(event)});
                put(step_,u32(std::find(l.steps.begin(),l.steps.end(),s.step)-l.steps.begin()));put(choice_,u32(s.choice));put(waited_,u32(s.waited));put(shown_,u32(s.shown));return 0u;
            })||!calls.same("continue",i*3+u64(kind)))return 1;
        }

        // GAME OVER
        for(u32 at=0;at<0x400;at+=4)m.w32(kScreen+at,kObject);m.w32(kScreen+12,kTable+0x100);const bool press=t.chance(20);m.w8(kButtons,press?0x80:0x7f);
        struct End {u32 routine,updates;};
        for(const End& e:{End{0x0c081f40,84},End{0x0c095780,80},End{0x0c189c20,84}}){
            m.w32(kScreen+e.updates,u32(t.pick({0,100,268,269,270,271,299,300,301,302})));m.w32(kObject+4,u32(t.integer(0,200)));
            if(!t.compare("game over",i,[&]{cpu.r[4]=kScreen;return cpu.call(e.routine,kStack)*0;},[&]{
                idas3::GameOver g{s32(m.r32(kScreen+e.updates)),s32(m.r32(kObject+4))};if(idas3::update_game_over(g,press))calls.made(kLeave,kScreen);
                m.w32(kScreen+e.updates,u32(g.updates));m.w32(kObject+4,u32(g.letters));return 0u;})||!calls.same("game over",i))return 1;
        }
        const bool here=t.chance(30);const u32 peer=t.chance(80)?kObject:0;calls.returns(kOther,here);m.w32(kScreen+328,peer);m.w32(kScreen+336,u32(t.integer(0,2)));m.w32(kScreen+84,u32(t.pick({0,1,100,179,180,181})));
        if(!t.compare("game over for two",i,[&]{cpu.r[4]=kScreen;return cpu.call(0x0c08cb20,kStack)*0;},[&]{
            idas3::LinkedGameOver g{s32(m.r32(kScreen+336)),s32(m.r32(kScreen+84))};if(idas3::update_linked_game_over(g,!peer||here))calls.made(kLeave,kScreen);
            m.w32(kScreen+336,u32(g.step));m.w32(kScreen+84,u32(g.updates));return 0u;})||!calls.same("game over for two",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu rounds of paying and continuing",(unsigned long long)cases);t.report(0x0c081060,0x0c081620,summary,start);
}
