// needs: rules/lights.cpp rules/race_flow.cpp rules/display.cpp rules/rules.cpp rules/course_path.cpp rules/experience.cpp
// Compares the five phases of a race, its main loop and its display with rules/race_flow.cpp and rules/display.cpp.
//   flow_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../rules/display.h"
#include "../rules/race_flow.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kRace=0x0d020000,kCar=0x0d021000,kRivalCar=0x0d022000,kShown=0x0d023000,kPath=0x0d030100,kOwner=0x0d030000,kLists=0x0d030200,kPoints=0x0d040000,kDistance=0x0d050000,
    kWorker=0x0d100000,kDisplay=0x0d060000,kTimes=0x0d061000,kClocks=0x0d062000,kCode=0x0d070000,kObjects=0x0d071000,kPhase=0x0d072000,kStandby=0x0d012000,kPacket=0x0d073000;
constexpr u32 kSelect=0x0c31c99c,kFlags=0x0c31ce38,kEnding=0x0c2f4de0,kHeld=0x0c92ece0,kPressed=0x0c92ed00,kHold=0x0c2f4bc8;
constexpr u32 kDone=kCode,kFollow1=kCode+8,kFollow2=kCode+16,kFollow3=kCode+24,kRun=kCode+32,kEnter=kCode+40,kReport=kCode+48,kLeave=kCode+56,kScene1=kCode+64,kScene2=kCode+72,kCamera=kCode+80,kPlace=kCode+88,kCarUpdate=kCode+96,kLight=kCode+104;
constexpr u32 kDraw=0x0c024100,kPublish=0x0c067000,kButtons=0x0c0683c0;
using Vec3Like=idas3::Vec3;
struct Test:Harness{
    CallLog calls{cpu};bool go=false;
    void method(u32 table,u32 offset,u32 target){m.w32(table+offset,0);m.w32(table+offset+4,target);}
    idas3::RaceProgress& race(){return overlay<idas3::RaceProgress>(m,kRace+0x570);}
    void random_race(){
        auto& r=race();r={};r.mode=integer(0,3);r.course_number=integer(0,8);r.direction=integer(0,1);r.night=integer(0,1);r.wet=integer(0,1);r.finished=chance(50);r.time_up=chance(20);r.player_behind=chance(50);
        r.sign=integer(0,7);r.notice=pick({0x10000000u,0x20000000u,0x40000000u});r.outcome=integer(0,3);r.sample=integer(0,1);r.next_section=integer(0,3);r.challenger=chance(10);r.auras=chance(50);
        r.lights_held=chance(60)?59:integer(0,70);r.lights_beam=integer(0,1);r.phases_done=integer(0,4);r.start_held=integer(0,5);r.view_held=integer(0,5);
        for(auto* p:{&r.player_place[0],&r.player_place[1],&r.rival_place[0],&r.rival_place[1]})p->place={integer(0,70),real(0,1)};
        r.player={integer(0,60),real(0,1),0};r.rival={r.player.segments+integer(-2,2),real(0,1),0};
        m.w8(kRace+0x494,u32(integer(0,1)));m.w32(kFlags,rng()&~(chance(50)?3u:0u));m.w8(kHeld,chance(50)?0x80:rng()&0xff);m.w8(kPressed,chance(80)?0:rng()&0xff);
        m.w32(kSelect,u32(integer(0,3)));m.w32(kSelect+4,u32(r.course_number));m.w32(kSelect+12,u32(r.direction));m.w32(kSelect+16,u32(integer(0,34)));m.w32(kSelect+32,u32(r.wet));
        m.w8(kCar+81,u32(chance(30)));m.w8(kRivalCar+81,u32(chance(50)));m.w32(kShown+80,rng());m.w32(kEnding,0);m.w32(kHold,1);
    }
};
struct Stage final:idas3::RaceStage{
    Test& t;u32 self=kSelf;explicit Stage(Test& x):t(x){}
    void draw_shared_view()override{t.calls.made(kDraw,kRace+0x2cc);}void draw_mirror()override{t.calls.made(kDraw,kRace+0x18c);}void draw_player_view()override{t.calls.made(kDraw,kRace+0x4c);}
    void publish_cars()override{t.calls.made(kPublish,kRace);}void view_and_line_buttons()override{t.calls.made(kButtons,kRace);}
    void rules()override{for(u32 a:{0x0c0680c0u,0x0c069c40u,0x0c067a80u,0x0c068a60u,0x0c067d00u})t.calls.made(a,kRace);}
    bool challenger_waiting()override{t.calls.made(0x0c16d1e0,14);for(auto& s:t.cpu.stubs)if(s.first==0x0c16d1e0)return s.second!=0;return false;}
    void meet_challenger()override{t.calls.made(0x0c16db80,12);}
    void lights(bool on)override{t.calls.made(on?0x0c035120:0x0c035200,kCar);}
    void rain_sound()override{t.calls.made(0x0c141fc0,5,1);}void aura_sound()override{t.calls.made(0x0c1420c0,5,1);}
    int cameras=0;void next_start_camera()override{const bool leaving=cameras++||t.m.r32(kStandby+316)!=120;t.calls.made(0x0c0a9da0,kObjects+(leaving?0x100:0x200));if(leaving)t.m.w32(kObjects+0x130,1);}
    void draw_start_scene()override{t.calls.made(kCamera);t.calls.made(0x0c069ec0,kRace);t.calls.made(0x0c17dfe0);t.calls.made(kScene1);t.calls.made(kScene2);}
    void play_music(int track)override{t.calls.made(0x0c141d00,track);t.calls.made(0x0c141d40);}
    void keep_result()override{t.calls.made(0x0c05ce60,kSelf);}
    void find_both_places()override{t.calls.made(kPlace,kPath,kRace+0x5cc,t.m.r32(kCar+0x9a8),t.m.r32(kCar+0x9b0));t.calls.made(kPlace,kPath,kRace+0x5d8,t.m.r32(kRivalCar+0x9a8),t.m.r32(kRivalCar+0x9b0));}
    void stop_voice()override{t.calls.made(0x0c141d80);}
    void race_not_under_way()override{t.calls.made(0x0c16d440,1);}void leave_race()override{t.calls.made(0x0c061a80,kRace);}
    void phase_done()override{t.calls.made(kDone,self);}
};
struct Loop final:idas3::RaceLoop{
    Test& t;explicit Loop(Test& x):t(x){}
    void follow_course()override{t.calls.made(kFollow1);t.calls.made(kFollow2);t.calls.made(kFollow3);}
    void animations()override{t.calls.made(0x0c061660,kRace);if(t.go)t.m.w32(kRace+68,kPhase+0x40);}      // GO: the next phase is on
    idas3::PhaseObject& current()override{return overlay<idas3::PhaseObject>(t.m,t.m.r32(kRace+68));}
    void display()override{t.calls.made(0x0c0654e0,kRace);}void phase()override{t.calls.made(kRun,kRace);}
    void enter(idas3::Phase next)override{t.calls.made(kEnter,kRace,u32(next));}
    void race_over()override{t.calls.made(kReport,kObjects+0x400,u32(t.race().outcome),t.race().times);t.calls.made(0x0c159f40);t.calls.made(0x0c15a400);t.calls.made(0x0c057700,1);t.calls.made(kLeave,kRace);}
    void move_cars()override{t.calls.made(0x0c062de0,kRace);t.calls.made(0x0c063ce0,kRace);}void smoke_and_sparks()override{t.calls.made(0x0c066840,kRace);}void textures()override{t.calls.made(0x0c069020,kRace);}
    void network()override{t.calls.made(0x0c069e40,kRace);}void note_driving()override{t.calls.made(0x0c190d00,kObjects+0x500);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: flow_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Test t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf+76,0x80,"finish screen"},{kStandby+316,8,"standby"},{kRace+0x570,0x160,"race"},{kSelect,0x4a0,"selection and records"},{kEnding,4,"race ending"},{kHold,4,"hold accelerator"},{0x0ca9b334,4,"music delay"},{kCar,0x100,"player's car"},
        {kRivalCar,0x100,"rival's car"},{kShown,168,"car snapshot"},{kObjects,0x800,"other objects"},{0x0c2f4bd4,4,"time left"},{0x0c4008a0,0xb0,"attack totals"},{kDisplay,108,"display"},{0x0c2f4dd0,16,"blind attack and oil"},{kPhase,0x60,"two phases"},{kRace+68,4,"the phase that is on"}};
    t.scratch.push_back({kStandby+76,240,"standby camera"});t.scratch.push_back({0x0c98ac00,0x200,"library"});t.scratch.push_back({kOwner+80,4,"course object"});t.scratch.push_back({0x0c380780,0x40,"exception records"});t.scratch.push_back({0x0cb53400,0x200,"exception records"});t.prepare();
    // ---- The world around the race: tables of methods, all of which only return.
    for(u32 at=kCode;at<kCode+0x100;at+=8){m.w16(at,0x000b);m.w16(at+2,0x0009);}
    const u32 table=kObjects+0x600;
    for(u32 at=0;at<0x100;at+=4)m.w32(table+at,0);
    const auto world=[&]{
        for(u32 self:{kSelf,kStandby,kRace})m.w32(self+12,kCode+0x100+(self==kRace?0x80:0));t.method(kCode+0x100,40,kDone);t.method(kCode+0x180,48,kRun);t.method(kCode+0x180,56,kEnter);t.method(kCode+0x180,40,kLeave);
        m.w32(kRace+0x40c,kOwner);m.w32(kRace+0x410,kObjects+0x100);m.w32(kRace+0x414,kObjects+0x200);m.w32(kRace+0x418,kCar);m.w32(kRace+0x41c,kRivalCar);m.w32(kRace+0x57c,kDisplay);
        m.w32(kRace+0x498,kClocks);m.w32(kRace+0x49c,kClocks+16);m.w32(kRace+0x560,kObjects+0x300);m.w32(kRace+0x664,kObjects+0x400);m.w32(kRace+0x6c8,kObjects+0x700);m.w32(kRace+0x6d0,kObjects+0x500);
        for(u32 car:{kCar,kRivalCar})for(u32 at=0x9a8;at<0x9b4;at+=4)m.w32(car+at,car+at);m.w32(kCar+0x95c,kShown);m.w32(kCar+0x960,0);
        m.w32(kObjects+0x200,kCode+0x200);t.method(kCode+0x200,80,kCamera);m.w32(kObjects+0x300,kCode+0x280);t.method(kCode+0x280,16,kScene1);t.method(kCode+0x280,24,kScene2);
        m.w32(kObjects+0x400,kCode+0x300);t.method(kCode+0x300,8,kReport);
        m.w32(kOwner,kCode+0x380);t.method(kCode+0x380,80,kFollow2);t.method(kCode+0x380,40,kFollow3);m.w32(kCar+2404+64,kCode+0x480);t.method(kCode+0x480,24,kFollow1);
        m.w32(kOwner+24,kPath);
    };
    for(int i=0;i<=80;++i)m.wf(kDistance+4*u32(i),float(i)*13.7f);
    m.w32(kLists,81);m.w32(kLists+4,kPoints);m.w32(kPath+12,kLists);m.w32(kPath+24,kDistance);
    // A second table for the path, so that the position search can be replaced while the distances are the real ones.
    const u32 path_table=kCode+0x500;for(u32 at=0;at<64;at+=4)m.w32(path_table+at,m.r32(0x0c386194+at));
    auto& calls=t.calls;
    calls.replace({kDone,kPublish,kButtons,0x0c0680c0,0x0c069c40,0x0c067a80,0x0c068a60,0x0c067d00,0x0c061660,0x0c0654e0,kRun,0x0c062de0,0x0c063ce0,0x0c066840,0x0c069020,0x0c069e40,0x0c0a9da0,0x0c069ec0,kDraw,0x0c16db80,0x0c16d440,0x0c061a80,0x0c057700,kLeave,0x0c05ce60,0x0c141d00,0x0c035120,0x0c035200,0x0c16d1e0,0x0c190d00},1);
    t.cpu.watches.push_back({0x0c061660,[&](Cpu&){if(t.go)m.w32(kRace+68,kPhase+0x40);}});
    calls.replace({0x0c141fc0,0x0c1420c0,kEnter},2);calls.replace(kPlace,-1);calls.replace(kCarUpdate,0);calls.replace(0x0c035220,1);calls.replace(kLight,-1);
    t.cpu.watches.push_back({kLight,[&](Cpu& c){calls.original.push_back({kLight,c.fr[4],c.fr[5],c.fr[6]});}});
    t.cpu.watches.push_back({kPlace,[&](Cpu& c){calls.original.push_back({kPlace,c.r[4],c.r[6],m.r32(c.r[5]),m.r32(c.r[5]+8)});}});calls.replace(kReport,3);calls.replace({kFollow1,kFollow2,kFollow3,0x0c159f40,0x0c15a400,0x0c141d40,0x0c141d80,0x0c17dfe0,kScene1,kScene2,kCamera},0);
    calls.replace({0x0c055d60,0x0c156700,0x0c1d0880,0x0c191b20,0x0c211c80},-1);calls.replace(0x0c031560,-1,kWorker);calls.replace(0x0c05a300,-1,kObjects);
    // In the display test this cabinet is the host of a linked race: it reads back what it has just sent.
    calls.replace(0x0c161be0,-1);calls.replace(0x0c1641e0,-1,1);calls.replace(0x0c164240,-1);calls.replace({0x0c161b00,0x0c161b20},-1,kPacket);t.scratch.push_back({kPacket,0x100,"link packet"});m.w32(kPacket,kPacket);m.w32(kPacket+4,16);for(u32 a:{0x0c16d860u,0x0c16d940u})calls.replace(a,-1);
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    const auto start=std::chrono::steady_clock::now();
    const auto run=[&](u32 routine,u32 self){return [routine,self]{t.cpu.r[4]=self;t.cpu.call(routine,kStack);return 0u;};};
    const auto one_view=[&]{return m.r8(kRace+0x494)!=0;};
    const bool real_display=true;u64 blackouts=0,blind=0,oil=0,records=0;
    try{for(u64 i=0;i<cases;++i){
        t.random_race();world();auto& r=t.race();Stage stage(t);m.w32(kPath,0x0c386194);r.times=kTimes;
        m.w32(kSelf+76,kRace);m.w32(kSelf+80,kRace);
        {   // the loop
            auto& phase=overlay<idas3::PhaseObject>(m,kPhase);phase.phase=idas3::Phase(t.integer(0,4));phase.done=t.chance(50);m.w32(kRace+32,1);m.w32(kRace+36,2);m.w32(kRace+68,kPhase);
            auto& next=overlay<idas3::PhaseObject>(m,kPhase+0x40);next.phase=idas3::Phase(t.integer(0,4));next.done=t.chance(50);t.go=t.chance(20);
            const int mode=r.mode;if(mode==1)r.mode=0;Loop loop(t);
            if(!t.compare("loop",i,run(0x0c05fdc0,kRace),[&]{idas3::update_race(r,m.r8(kHeld),loop);return 0u;})||!calls.same("loop",i))return 1;r.mode=mode;
        }
        {   // standby, without a linked cabinet
            const int mode=r.mode;if(mode==1)r.mode=0;auto& standby=overlay<idas3::StandbyInMemory>(m,kStandby);standby.race=kRace;standby.updates=t.pick({0,1,1,2,19,20,20,21,119,120,121,238,239,240,240,241});standby.link_count=0;
            const int own=t.integer(8,13),other=t.integer(8,13);calls.returns(0x0c16d860,u32(own));calls.returns(0x0c16d940,u32(other));
            if(!t.compare("standby",i,run(0x0c05b760,kStandby),[&]{stage.self=kStandby;idas3::Standby s{r,standby.updates,overlay<s32>(m,kHold),*m.at(kHeld,1),own,other,overlay<u32>(m,kFlags),stage};idas3::update_standby(s);return 0u;})||!calls.same("standby",i))return 1;r.mode=mode;stage.self=kSelf;stage.cameras=0;
        }
        {   // countdown
            m.w32(0x0ca9b334,u32(t.integer(-1,5)));m.w32(0x0c31ce0c,u32(t.integer(-1,20)));
            if(!t.compare("countdown phase",i,run(0x0c05be00,kSelf),[&]{idas3::update_countdown_phase(r,one_view(),overlay<s32>(m,0x0ca9b334),s32(m.r32(0x0c31ce0c)),stage);return 0u;})||!calls.same("countdown phase",i))return 1;
        }
        {   // race
            calls.returns(0x0c16d1e0,u32(t.chance(30)));
            if(!t.compare("race phase",i,run(0x0c05c040,kSelf),[&]{idas3::Driven d{r,one_view(),m.r8(kCar+81)!=0,*m.at(kHeld,1),*m.at(kPressed,1),overlay<s32>(m,kRivalCar+0xe0),*m.at(kEnding,1),overlay<u32>(m,kShown+80),stage};idas3::update_race_phase(d);return 0u;})||!calls.same("race phase",i))return 1;
        }
        {   // finish
            m.w32(kPath,path_table);t.method(path_table,16,kPlace);m.w32(kPath+4,0);m.w32(kClocks+8,u32(t.integer(-100,99999)));
            const int near=t.integer(15000,16000);m.w32(kTimes+40,u32(near+t.integer(-300,300)));m.w32(0x0c4008e8,u32(t.chance(50)?0:t.integer(0,300)));
            if(i%16==0)for(u32 at=0;at<0xf000;at+=4)m.w32(kWorker+at,u32(15500+t.integer(-600,600)));
            for(u32 k=0;k<41;++k)m.w32(0x0c31ca4c+4*k,u32(t.chance(20)?0:15500+t.integer(-600,600)));
            const bool lost_link=r.mode==1;auto& p=overlay<idas3::FinishPhase>(m,kSelf+76);p.updates=t.pick({0,1,119,120,121,240,360,480,599,600,601,777});p.race=kRace;p.network=0;p.result_kept=lost_link||t.chance(60);p.has_notices=t.chance(60);p.notices=p.has_notices?t.integer(0,3):0;for(auto& n:p.notice)n=t.pick({0x10000000u,0x20000000u,0x40000000u});
            const int before=p.notices;if(!p.result_kept)p.notices=p.has_notices=0;
            const int course=r.course_number,direction=r.direction,wet=r.wet;const bool card=m.r32(kFlags)&3;if(r.mode==3&&r.course_number>5)r.course_number=t.chance(70)?5:4;m.w32(kSelect+4,u32(r.course_number));
            const auto& ordinary=overlay<idas3::CourseRecords>(m,kWorker+8+u32(r.course_number)*5920+u32(direction)*2960+u32(wet)*1480+740);
            const auto& attack=overlay<idas3::AttackRecords>(m,kWorker+0xd028+u32(wet)*0xbc8+(card?0x5e4:0));
            if(!t.compare("finish",i,run(0x0c05c4a0,kSelf),[&]{
                idas3::FinishStage f{p,r,s32(m.r32(kTimes+40)),s32(m.r32(0x0c4008e8)),s32(m.r32(kSelect+16)),card,one_view(),(m.r8(kPressed)&0x80)!=0,&overlay<s32>(m,0x0c31ca4c),ordinary,attack,overlay<idas3::CarSnapshot>(m,kShown),120,600,stage};
                idas3::update_finish(f);return 0u;})||!calls.same("finish",i))return 1;
            records+=p.has_notices&&!before;
            {   // on to the next course
                const int mode=r.mode;r.mode=3;m.w32(kSelf+84,0);t.method(kCode+0x400,32,kCode+0xf8);m.w32(kRace+0x6ac,kObjects+0x780);m.w32(kRace+0x6b0,kObjects+0x780);m.w32(kObjects+0x780,kCode+0x400);
                for(u32 at=0x0c4008a0;at<0x0c400950;at+=4)m.w32(at,u32(t.integer(0,900)));
                if(!t.compare("carry over",i,run(0x0c05cc60,kSelf),[&]{idas3::AttackTotals totals{overlay<s32>(m,0x0c2f4bd4),overlay<s32>(m,0x0c4008e8),overlay<s32>(m,0x0c4008b8),overlay<s32>(m,0x0c4008a8)};idas3::carry_over(r,s32(m.r32(kClocks+8)),s32(m.r32(kTimes+40)),attack,totals);return 0u;}))return 1;
                r.mode=mode;calls.original.clear();r.course_number=course;r.wet=wet;
            }
        }
        {   // fade-out
            m.w32(kSelf+76,u32(t.integer(0,8)));m.w32(kSelf+80,kRace);
            if(!t.compare("fade",i,run(0x0c05d180,kSelf),[&]{if(idas3::update_fade(r,overlay<s32>(m,kSelf+76)))stage.phase_done();return 0u;})||!calls.same("fade",i))return 1;
        }
        {   // lights and the light on the cars
            const u32 update_table=kCode+0x600,light_table=kCode+0x680;m.w32(kRivalCar+0x954,update_table);m.w32(kCar+0x954,update_table);m.w32(kRivalCar+0x958,light_table);m.w32(kCar+0x958,light_table);t.method(update_table,8,kCarUpdate);t.method(light_table,8,kLight);
            m.w32(kRivalCar+0x95c,kShown);m.w32(kRivalCar+0x960,0);m.w32(kSelect,u32(t.chance(70)?0:3));m.w32(kSelect+24,u32(t.chance(70)?29:t.integer(0,30)));for(u32 k=0;k<3;++k)m.wf(kOwner+12+4*k,t.real(0,1));
            const float gap=t.chance(20)?t.pick({-5.0f,-4.8f,20.0f,0.0f}):t.real(-9,25);m.wf(kDisplay+100,gap);r.rival_close=t.chance(50)?t.integer(230,250):t.integer(0,300);r.player.segments=t.chance(50)?t.pick({1439,1440,2249,2250,1800}):t.integer(0,3000);
            const auto readable=[&]{
                const auto log=[&](const Vec3Like& v){calls.readable.push_back({kLight,as_bits(v.x),as_bits(v.y),as_bits(v.z)});};
                const idas3::Vec3 light=overlay<idas3::Vec3>(m,kOwner+12);const int course=s32(m.r32(kSelect+4));const bool wet=m.r32(kSelect+32)!=0;
                calls.made(kCarUpdate);log(idas3::player_car_light(light,course,wet));if(r.course_number==7&&r.wet==1)m.w32(kCar+0xe0,idas3::in_tunnel(overlay<idas3::CarSnapshot>(m,kShown)));calls.made(0x0c035220,kCar);
                if(!idas3::has_rival(r))return 0u;
                calls.made(kCarUpdate);log(idas3::rival_car_light(light,course,wet,r.night!=0,m.r8(kRivalCar+81)!=0,gap));
                idas3::RivalLights lights{r,s32(m.r32(kSelect)),s32(m.r32(kSelect+24)),gap,m.r32(kShown+80)};const auto change=idas3::rival_switch(lights);
                if(change!=idas3::LightSwitch::Leave)calls.made(change==idas3::LightSwitch::On?0x0c035120:0x0c035200,kRivalCar);
                if(r.mode!=1)calls.made(0x0c035220,kRivalCar);
                return 0u;};
            const int wheels=t.integer(0,3);for(u32 w=0;w<4;++w)m.w8(kShown+116+w,wheels==0?u32(t.integer(6,7))|(t.rng()&0xf0):wheels==1?u32(t.integer(5,8)):t.rng()&0xff);if(wheels==3)for(u32 w=0;w<4;++w)m.w8(kShown+116+w,5);
            if(!t.compare("lights",i,[&]{t.cpu.r[4]=kRace;t.cpu.call(0x0c063280,kStack);t.cpu.r[4]=kRace;t.cpu.call(0x0c0638c0,kStack);return 0u;},readable)||!calls.same("lights",i))return 1;
            blackouts+=r.rival_close>240&&r.player.segments>=1440&&r.player.segments<=2249;
        }
        if(real_display){
            calls.allow(0x0c0654e0,true);       // now run the display itself
            m.w32(kPath,0x0c386194);r.sign=t.integer(0,9);
            r.extending=t.chance(30);r.time_before_extension=t.integer(0,30000);r.unknown_578[0]=t.integer(0,20);m.w32(kRace+0x57c,kDisplay);m.w32(kClocks+8,u32(t.integer(0,50000)));m.w32(kClocks+24,u32(t.integer(0,50000)));
            auto& times=overlay<idas3::RaceTimes>(m,kTimes);times.checkpoints=t.integer(0,4);times.sections=r.next_section;for(int k=0;k<4;++k){times.checkpoint[k]=t.integer(0,20000);times.section[k]=t.integer(0,20000);}
            for(u32 at=0;at<108;at+=4)m.w32(kDisplay+at,t.rng());for(u32 k=0;k<108;++k)m.w32(0x0c31cb90+4*k,u32(t.chance(20)?t.integer(0,1):t.integer(1,20000)));
            m.wf(0x0c900f00+568,t.real(0,70));m.wf(0x0c900ea4,t.real(-1000,9000));m.w32(0x0c900e88,u32(t.integer(0,6)));m.w32(0x0c900954,kShown);
            const int style=t.integer(0,2);for(u32 w=0;w<4;++w)m.w8(kShown+116+w,style==0?0:style==1?8|(t.rng()&7):t.rng()&0xff);
            auto& b=overlay<idas3::BlindAttack>(m,0x0c2f4dd0);auto& o=overlay<idas3::OilCrash>(m,0x0c2f4dd4);b.state=t.integer(0,3);o={t.integer(0,2),t.integer(0,120)*t.integer(0,1),t.integer(0,4)};
            auto& report=overlay<idas3::DriveReport>(m,0x0c91fb0c);report.wall_hits=t.integer(0,5);if(t.chance(50))m.w8(kCar+81,0);
            const u32 flags=m.r32(kFlags);const auto& ordinary=overlay<idas3::CourseRecords>(m,kWorker+8+u32(r.course_number)*5920+u32(r.direction)*2960+u32(r.wet)*1480+740);
            const idas3::CoursePath path{nullptr,nullptr,nullptr,&overlay<float>(m,kDistance),81,false,false};
            m.wf(kPacket+16+76,idas3::gap_in_metres(path,r));                     // the host works out the gap once per update
            const auto readable=[&]{
                idas3::DisplayInputs in{r,path,s32(m.r32(kClocks+8)),s32(m.r32(kClocks+24)),s32(m.r32(0x0c4008e8)),s32(m.r32(0x0c400948)),times,m.rf(0x0c900f00+568),m.rf(0x0c900ea4),s32(m.r32(0x0c900e88)),one_view(),m.r8(kCar+81)!=0,m.r8(kRivalCar+81)!=0,(m.r32(kFlags)&3)!=0,
                    overlay<idas3::CarSnapshot>(m,kShown),report.wall_hits,ordinary,&overlay<s32>(m,0x0c31ca4c),reinterpret_cast<const s32(*)[3]>(m.at(0x0c31cb90,4)),b,o,overlay<u32>(m,kFlags),r.unknown_578[0]};
                if(idas3::update_display(overlay<idas3::RaceDisplay>(m,kDisplay),in))calls.made(0x0c1420c0,1,1);return 0u;};
            if(!t.compare("display",i,run(0x0c0654e0,kRace),readable)||!calls.same("display",i))return 1;
            blind+=(m.r32(kFlags)&~flags&idas3::kBlindAttack)!=0;oil+=(m.r32(kFlags)&~flags&idas3::kOilCrash)!=0;
            calls.allow(0x0c0654e0,false);
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("seen: %llu blackouts, %llu blind attacks, %llu oil crashes, %llu new records, %llu camera changes\n",(unsigned long long)blackouts,(unsigned long long)blind,(unsigned long long)oil,(unsigned long long)records,(unsigned long long)calls.seen[0x0c0a9da0]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of each phase, the loop and the display",(unsigned long long)cases);t.report(0x0c05b680,0x0c05fdc0,summary,start);
}
