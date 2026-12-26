// needs: sequence/session.cpp story/rivals.cpp versus/versus.cpp
// Compares what follows what, from the coin to GAME OVER, with sequence/session.cpp.
//   sequence_session_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sequence/session.h"
using namespace verify;
using idas3::Part;using idas3::Scene;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kPackets=0x0d021000,kPacketSize=0x400,kConfig=0x0d022200,kNode=0x0d030000,kTable=0x0d031000,kChild=0x0d032000,kObject=0x0d033000,kObjectTable=0x0d033800,kBlock=0x0d034000,
    kShow=0x0c0ff000,kLeave=0x0c0ff100,kRun=0x0c0ff200,kRest=0x0c0ff300,
    kFlag=0x0c16d1e0,kSet=0x0c16d440,kClear=0x0c16d500,kClearAll=0x0c16d600,kLinked=0x0c160160,kMode=0x0c16db80,kSounds=0x0c1416a0,kForget=0x0c133800,kKeep=0x0c1346c0,kRestore=0x0c134700,kOpen=0x0c164040,kAnswer=0x0c164320,
    kPop=0x0c202ae0,kNotes=0x0c077940,kUiSound=0x0c141f40,kSetUp=0x0c133ca0,kContinued=0x0c077bc0,kPlayed=0x0c077980,kInterrupted=0x0c16de80,kTimer=0x0c1642c0,kClose=0x0c164300,kHost=0x0c1641e0,kLeft=0x0c1642e0,kPlayers=0x0c164280,kStep=0x0c05a600,kStepId=0x0c1190e0,kPanelId=0x0c1190a0,
    kChoice=0x0c31c99c,kKept=0x0c31d334,kSteps=0x0c31ce43,kFlags=0x0c31ce38,kButtons=0x0c92ed00,kOver=0x0c3796e4;
struct Host final:idas3::PlayHost,idas3::StoryHost,idas3::ProgramHost,idas3::JoinHost{
    CallLog& calls;u32 bits=0;bool linked=true;Part finished{};u32 event=0;explicit Host(CallLog& c):calls(c){}
    bool flag(idas3::ModeFlag f)override{return bits>>f&1;}
    void set_flag(idas3::ModeFlag f)override{calls.made(kSet,f);}
    void clear_flag(idas3::ModeFlag f)override{calls.made(kClear,f);}
    bool linked_cabinet()override{return linked;}
    void mode(idas3::CabinetMode v)override{calls.made(kMode,v);}
    void show(Part p)override{calls.made(kShow,kNode,p==Part::Select2&&finished==Part::Select1?-1:int(p));}        // there the original says "the next one"
    void show(Scene s)override{calls.made(kShow,kNode,int(s));}
    void sounds(idas3::SoundSet s)override{calls.made(kSounds,s);}
    void forget_player()override{calls.made(kForget);}
    void clear_flags()override{calls.made(kClearAll);}
    void keep_choice()override{calls.made(kKeep);}
    void restore_choice()override{calls.made(kRestore);}
    void open_session()override{calls.made(kOpen,kManager+0x300);calls.made(kAnswer,kManager+0x300,1);}
    void leave()override{calls.made(kLeave,kNode);}
    void set_up_race()override{calls.made(kSetUp);}
    void count_continue()override{calls.made(kContinued);}
    void count_play()override{calls.made(kPlayed);}
    s32 next_event()override{calls.made(kPop);return s32(event);}
    void run_part()override{calls.made(kRun,kNode);}
    void next_part()override{calls.made(kShow,kNode,-1);}
    void forget_play()override{calls.made(kNotes);}
    void coin_sound()override{calls.made(kUiSound,0,1);}
    void restart_timer(int n)override{calls.made(kTimer,kManager+0x300,n);}
    void close_list()override{calls.made(kClose,kManager+0x300);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_session_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):30000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPackets,3*kPacketSize,"messages"},{kFlags,4,"flags"},{kChoice,40,"next race"},{kSteps-3,4,"steps done"},{0x0c31ce0c,4,"music"},{kChild+28,4,"finished"},{kOver,4,"play over"},{0x0c2eff1c,4,"event"},
        {0x0c4008e8,4,"attack"},{0x0c2f4bd4,4,"attack"},{0x0c4008b8,4,"attack"},{0x0c400894,4,"attack"},{0x0c4008a8,4,"attack"},{0x0c400948,4,"attack"},{kNode+80,4,"over"},{kNode+92,12,"story"}};
    t.scratch={{kNode+76,4,"heap"},{kNode+84,8,"story"},{kNode+1380,4,"updates"},{0x0c2f4bbc,4,"heap"},{0x0c2f4b94,64,"drawing"},{0x0c2f4e44,8,"statistics"},{kBlock,64,"object"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"},{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"}};
    t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;Host host{calls};
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+12,2);m.w32(kManager+20,kPairs);m.w32(kManager+24,kPairs+16);for(u32 k=0;k<3;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}m.w32(0x0c2f4b70,kConfig);
    calls.replace(0x0c161be0,-1,kManager+0x300);
    // what every part can be asked to do: 40 leave, 48 run, 56 show
    m.w32(kNode+12,kTable);for(u32 at=0;at<120;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);m.w32(kObjectTable+at,0);m.w32(kObjectTable+at+4,kRest);}m.w32(kTable+44,kLeave);m.w32(kTable+52,kRun);m.w32(kTable+60,kShow);
    m.w32(kNode+32,kChild+0x100);m.w32(kNode+36,kChild);m.w32(kNode+68,kChild);
    calls.replace(kOpen,1);calls.replace({kShow,kAnswer,kUiSound,kTimer},2);calls.replace({kLeave,kMode,kSounds,kSet,kClear,kClose},1);calls.replace({kForget,kClearAll,kKeep,kRestore,kPop,kNotes,kContinued,kPlayed},0);calls.replace(kSetUp,0);calls.replace(kRun,1);
    for(u32 r:{kRest,kFlag,kLinked,kInterrupted,kHost,kLeft,kPlayers,kStepId,kPanelId,0x0c055d60u,0x0c059f80u,0x0c077900u,0x0c159f40u,0x0c15a400u,0x0c057700u,0x0c15a380u,0x0c0c5200u,0x0c1458c0u,0x0c1d0880u,0x0c04dce0u,0x0c04df80u,0x0c06f5c0u,0x0c06f920u,0x0c099440u,0x0c0ac320u,0x0c0e3260u})calls.replace(r,-1);
    calls.replace(0x0c021ee0,-1,kBlock);calls.replace(kStep,2);calls.allow(kRestore,true);
    cpu.watches.push_back({kFlag,[&](Cpu& c){calls.returns(kFlag,host.bits>>c.r[4]&1);}});
    const auto run=[&](u32 routine){return [&,routine]{cpu.r[4]=kNode;return cpu.call(routine,kStack)*0;};};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int own=t.integer(0,1);m.w32(kManager+16,u32(own));for(u32 k=0;k<3;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+k*kPacketSize+at,t.rng());
        auto& mine=overlay<idas3::CabinetState>(m,kPackets+2*kPacketSize+24);auto& theirs=overlay<idas3::CabinetState>(m,kPackets+u32(1-own)*kPacketSize+24);theirs.absent=0;for(u8* v:{&theirs.open_to_challenge,&theirs.wants_race,&theirs.coin,&theirs.inviting,&theirs.taking_part})*v=u8(t.integer(0,1));
        host.bits=t.rng();host.linked=t.chance(80);calls.returns(kLinked,host.linked);for(u32 at=0;at<40;at+=4){m.w32(kConfig+at,t.rng());m.w32(kChoice+at,t.rng()&7);}m.w32(kConfig+12,m.r32(kConfig+12)&~0x10000u);m.w32(kFlags,t.rng());
        const bool done=t.chance(85);const auto finished=[&](int part){m.w32(kChild+16,u32(part));m.w8(kChild+28,done);};auto& flag=*m.at(kChild+28,1);
        const auto child_done=[&]{const bool was=flag!=0;flag=0;return was;};

        // the whole program: coins, and the three parts in turn
        const int part=t.integer(0,2);finished(part);host.event=u32(t.pick({0,0,1,2,3,4}));calls.returns(kPop,host.event);
        if(!t.compare("program",i,run(0x0c04f900),[&]{idas3::Program p{overlay<s32>(m,0x0c2eff1c),mine.coin};bool over=flag!=0;idas3::update_program(p,host,idas3::ProgramPart(part),over);flag=over;return 0u;})||!calls.same("program",i))return 1;

        // one play
        for(u32 a:{0x0c4008e8u,0x0c2f4bd4u,0x0c4008b8u,0x0c400894u,0x0c4008a8u,0x0c400948u})m.w32(a,t.rng());m.w8(kOver,0);
        const auto word=[&](u32 a)->s32&{return overlay<s32>(m,a);};
        idas3::Play play{mine.taking_part,overlay<u32>(m,kFlags),{word(0x0c2f4bd4),word(0x0c4008e8),word(0x0c4008b8),word(0x0c4008a8)},word(0x0c400894),word(0x0c400948),*m.at(kOver,1)};
        host.finished=Part::None;
        if(!t.compare("play opens",i,run(0x0c050b60),[&]{idas3::open_play(play,{m.r32(kConfig+8),m.r32(kConfig+12),0},host);return 0u;})||!calls.same("play opens",i))return 1;
        int now=t.integer(0,5);finished(now);calls.allow(kRestore,false);
        if(!t.compare("play",i,run(0x0c050d20),[&]{calls.made(kRun,kNode);if(child_done())idas3::update_play(play,Part(now),host);return 0u;})||!calls.same("play",i))return 1;
        calls.allow(kRestore,true);

        const int steps=t.integer(0,6),mode=t.pick({0,1,2,2,3});m.w8(kSteps,u32(steps));m.w32(kChoice,u32(mode));
        if(!t.compare("single opens",i,run(0x0c076980),[&]{idas3::open_single(idas3::StepsDone(steps),mode,host);return 0u;})||!calls.same("single opens",i))return 1;
        now=t.integer(4,10);finished(now);host.finished=Part(now);
        if(!t.compare("single",i,run(0x0c076a40),[&]{calls.made(kRun,kNode);if(child_done())idas3::update_single(Part(now),mode,host);return 0u;})||!calls.same("single",i))return 1;
        for(u32 at=0;at<1216;at+=4)m.w32(kKept+at,t.rng());
        if(!t.compare("choice comes back",i,run(kRestore),[&]{idas3::Choice c{overlay<idas3::RaceSetup>(m,kChoice),*m.at(kSteps,1),word(0x0c31ce0c)};idas3::restore_choice(c,overlay<idas3::RaceSetup>(m,kKept),u8(m.r8(kKept+1191)),s32(m.r32(kKept+1136)));return 0u;}))return 1;
        calls.original.clear();

        // the story
        auto& story=overlay<idas3::Story>(m,kNode+80);
        m.w8(kSteps,u32(steps));
        if(!t.compare("story opens",i,run(0x0c08e1c0),[&]{idas3::open_story(story,idas3::StepsDone(steps),host);return 0u;})||!calls.same("story opens",i))return 1;
        now=t.integer(0,17);finished(now);const int outcome=t.integer(0,3),next=t.integer(0,3);const bool paid=t.chance(50),interrupted=t.chance(10);m.w32(kNode+80,u32(outcome));m.w8(kNode+92,paid);m.w32(kNode+96,u32(next));calls.returns(kInterrupted,interrupted);
        if(!t.compare("story",i,run(0x0c08e400),[&]{
            calls.made(kRun,kNode);if(interrupted){host.leave();return 0u;}
            if(child_done())idas3::update_story(story,Scene(now),*m.at(kSteps,1),m.r32(kFlags),host);return 0u;})||!calls.same("story",i))return 1;

        // two cabinets
        auto& join=overlay<idas3::JoinScreen>(m,kNode+80);join.over=t.chance(20);join.unknown_84[0]=join.unknown_84[1]=join.unknown_84[2]=s32(kObject);m.w32(kObject,kObjectTable);join.phase=t.integer(0,2);join.updates=t.pick({0,5,27,28,29,30,31,-1,-2,-3,-4});
        idas3::JoinView view{mine,theirs,t.pick({0,0,1,300}),t.chance(30),t.integer(1,2),t.chance(75),t.chance(75)};m.w8(kButtons,view.start_pressed?0x80:0x7f);calls.returns(kLeft,u32(view.updates_left));calls.returns(kHost,view.host);calls.returns(kPlayers,u32(view.players));m.w32(kPackets+u32(own)*kPacketSize+4,u32(view.player_ready?t.integer(2,3):t.pick({0,1,4}))<<24|0x0f000000u*0);
        if(!t.compare("waiting for a second player",i,run(0x0c030e80),[&]{idas3::update_join_screen(join,view,host);return 0u;})||!calls.same("waiting for a second player",i))return 1;
        join.unknown_84[1]=s32(kObject);
        if(!t.compare("invited",i,run(0x0c030040),[&]{if(!idas3::still_invited(mine,theirs))calls.made(kLeave,kNode);return 0u;})||!calls.same("invited",i))return 1;
        // watching a race: its camera and texts are left out
        m.w32(kNode+1048+12,kTable);m.w8(kNode+636,1);m.w32(kNode+1132,kObject);m.w32(kNode+228,kObject);m.w32(kObject+24,kObject);theirs.step=t.pick({0x52535442u,0x52435444u,0x524d4149u,0x4c4f4144u,0u});calls.returns(kRest,as_bits(1));calls.returns(0x0c099440,as_bits(2));
        if(!t.compare("watching",i,run(0x0c06ec00),[&]{if(!idas3::relay_goes_on(theirs.step))calls.made(kLeave,kNode+1048);return 0u;})||!calls.same("watching",i))return 1;

        // a race between two players
        const bool is_host=t.chance(50);calls.returns(kHost,is_host);
        if(!t.compare("link opens",i,run(0x0c055920),[&]{calls.made(kShow,kNode,int(idas3::open_link(overlay<s32>(m,kChoice),is_host)));calls.made(kStep,slot,0);return 0u;})||!calls.same("link opens",i))return 1;
        now=t.pick({5,10});finished(now);const int step=t.integer(2,5),panel=t.integer(0,2);calls.returns(kStepId,u32(step));calls.returns(kPanelId,u32(panel));
        if(!t.compare("link",i,run(0x0c0559e0),[&]{calls.made(kRun,kNode);if(now==5)calls.made(kStep,slot,idas3::link_step(step,panel));if(child_done()){if(now==10)calls.made(kLeave,kNode);else calls.made(kShow,kNode,-1);}return 0u;})||!calls.same("link",i))return 1;
        const int pause=t.integer(0,8);m.w32(kNode+76,u32(pause));cpu.r[4]=kNode;cpu.call(0x0c077880,kStack);if(pause+1==idas3::kPauseUpdates)calls.made(kLeave,kNode);if(!calls.same("pause",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu decisions of each kind about what comes next",(unsigned long long)cases);t.report(0x0c050b60,0x0c050fe0,summary,start);
}
