// needs: versus/link.cpp rules/rules.cpp rules/course_path.cpp
// Compares everything two linked cabinets tell each other during loading and in a race with versus/link.cpp. The other cabinet's messages are made up.
//   versus_link_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../versus/link.h"
using namespace verify;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kCoordinator=0x0d020200,kPackets=0x0d021000,kPacketSize=0x400,kMeeting=0x0d022000,kScreen=0x0d023000,kObject=0x0d024000,kTable=0x0d024400,kStandby=0x0d025000,kFinish=0x0d026000;
constexpr u32 kRace=0x0d030000,kProgress=kRace+0x570,kCar=0x0d040000,kOtherCar=0x0d041000,kShown=0x0d042000,kOtherShown=0x0d042200,kSeen=0x0d042400,kLimit=0x0d043000,kElapsed=0x0d043010,kTimes=0x0d043020,kConfig=0x0d044000,kOwner=0x0d045000,kPath=0x0d045100,kLists=0x0d045200,kPoints=0x0d046000,kDistance=0x0d047000,kQueue=0x0d048000;
constexpr u32 kOwnSnapshot=0x0c8ff388,kOtherSnapshot=0x0c8ff430,kSetup=0x0c31c99c,kLetters=0x0c31c9c8,kParts=0x0c31ca34,kBest=0x0c31ca4c,kNight=0x0c31cadc,kRecord=0x0c31cb6c,kFlags=0x0c31ce38,kEnding=0x0c2f4de0,kOpponent=0x0c31cb80,kChampion=0x0c32003c,kBrake=0x0c92f0e4;
constexpr u32 kDone=0x0c380010,kLoad=0x0c380020,kRest=0x0c380030,kBeep=0x0c1420c0;
struct Messages final:idas3::RaceMessages{CallLog& calls;explicit Messages(CallLog& c):calls(c){}void section_time()override{}void time_extended()override{}void goal()override{}void last_seconds_beep()override{calls.made(kBeep,0,1);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_link_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPackets,4*kPacketSize,"messages"},{kMeeting,12,"meeting point"},{kScreen+340,8,"loading screen"},{kStandby+316,8,"standby"},{kProgress,0x160,"race"},{kLimit,16,"time limit"},{kElapsed,16,"race time"},{kShown,168,"car snapshot"},{kEnding,1,"race ending"},{kFlags,4,"result flags"},{kOpponent,4,"opponent's level"},{kChampion,4,"champion's wins"}};
    t.scratch={{kStandby+76,240,"standby camera"},{0x0c98ac00,0x200,"library"},{kOwner+80,4,"course object"},{kQueue,32,"phases"},{kRace+0x60c,4,"phases done"},{0x0c2f4bc8,4,"hold accelerator"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    {const u32 context=cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exceptions"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+20,kPairs);m.w32(kManager+28,kCoordinator);m.w32(kCoordinator,kManager);t.scratch.push_back({0x0caadfa0,32,"session"});t.scratch.push_back({0x0c31ffa8,4,"session"});
    for(u32 k=0;k<4;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}
    calls.replace(0x0c160160,-1,1);calls.replace({0x0c055d60,0x0c0c5200,0x0c1baf40,0x0c1bb460,0x0c1d0880,0x0c1f65c0,0x0c1f6610,0x0c1f7e40,0x0c1fc5a0,kRest,0x0c069ec0,0x0c0a9da0,0x0c141fc0,0x0c17dfe0},-1,kObject);calls.replace(0x0c16d440,-1);calls.replace(0x0c16de40,-1,0);calls.replace(kBeep,2);calls.replace({kDone,kLoad},0);calls.replace(0x0c05ce60,1);calls.replace(0x0c024100,-1);
    calls.replace({0x0c0688a0,0x0c068620,0x0c068680,0x0c068520},1);calls.replace({0x0c156700,0x0c061660,0x0c0654e0,0x0c062de0,0x0c063ce0,0x0c066840,0x0c069020},-1);
    const auto virtual_call=[&](u32 object_field,u32 table,u32 at,u32 routine){m.w32(object_field,table);m.w32(table+at,0);m.w32(table+at+4,routine);};
    virtual_call(kObject,kTable,8,kLoad);for(u32 at:{16u,24u,40u,48u,56u,80u}){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);}virtual_call(kScreen+12,kTable+0x100,40,kDone);virtual_call(kStandby+12,kTable+0x100,40,kDone);
    for(u32 at:{84u,88u,92u})m.w32(kScreen+at,kObject);m.w32(kScreen+96,kObject);m.w32(kScreen+348,kMeeting);m.w32(0x0c2f4b70,kConfig);m.w32(kObject+268,kObject);
    m.w32(kRace+0x414,kObject);m.w32(kRace+0x410,kObject);m.w32(kRace+0x418,kCar);m.w32(kRace+0x41c,kOtherCar);m.w32(kCar+0x95c,kShown);m.w32(kOtherCar+0x95c,kOtherShown);m.w32(kOtherCar+0x960,0);m.w32(kRace+0x498,kLimit);m.w32(kRace+0x49c,kElapsed);m.w32(kRace+0x628,kTimes);m.w32(kStandby+420,kRace);m.w32(kRace+0x560,kObject);m.w32(kRace+0x6cc,kObject+0x40);m.w32(kObject+0x4c,kTable);m.w32(kRace+0x6c8,0);
    m.w32(kRace+12,kTable);m.w32(kRace+0x40c,kOwner);m.w32(kOwner,kTable);m.w32(kOwner+24,kPath);m.w32(kCar+2404+64,kTable);m.w32(kRace+32,1);m.w32(kRace+36,2);m.w32(kRace+68,kQueue);
    m.w32(kPath,0x0c386194);m.w32(kLists,81);m.w32(kLists+4,kPoints);m.w32(kPath+12,kLists);m.w32(kPath+24,kDistance);for(u32 k=0;k<=80;++k)m.wf(kDistance+4*k,float(k)*13.7f);
    auto& race=overlay<idas3::RaceProgress>(m,kProgress);auto& meeting=overlay<idas3::MeetingPoint>(m,kMeeting);const auto& parts=overlay<idas3::Parts>(m,kParts);
    const idas3::CourseMarks marks{&overlay<s32>(m,0x0c29e254),&overlay<s32>(m,0x0c29e2c0),&overlay<const s32[6]>(m,0x0c29e32c),&overlay<const s32[6]>(m,0x0c29e5b4),&overlay<const s32[4]>(m,0x0c29e83c)};
    const auto run=[&](u32 routine,u32 self){return [&cpu,routine,self]{cpu.r[4]=self;cpu.call(routine,kStack);return 0u;};};
    const auto start=std::chrono::steady_clock::now();u64 hosts=0,votes=0,starts=0;
    try{for(u64 i=0;i<cases;++i){
        // Two cabinets, or three of which one is not in the game
        const int count=t.chance(80)?2:3,local=t.integer(0,1),absent=count==3?t.pick({1-local,2}):-1,other=count==3&&absent==1-local?2:1-local;const bool host=t.chance(50);hosts+=host;
        m.w32(kManager+12,u32(count));m.w32(kManager+16,u32(local));m.w32(kManager+24,kPairs+24);        // three received messages and the one to be sent
        m.w32(kCoordinator+20,u32(host?local:other));
        for(u32 k=0;k<4;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+k*kPacketSize+at,t.rng());
        const auto block=[&](int k)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPackets+u32(k)*kPacketSize+24);};for(int k=0;k<3;++k)block(k).absent=k==absent;
        idas3::Cabinets c{host,block(3),block(other),block(host?local:other)};idas3::CabinetState &theirs=block(other),&hosts=block(host?local:other);
        // players
        for(u32 k=0;k<6;++k)m.w32(kLetters+4*k,u32(t.integer(0,255)));m.w32(0x0c31c9e8,u32(t.integer(0,5)));m.w32(0x0c31c9e4,u32(t.integer(0,99999)));m.w32(0x0c31c9ac,u32(t.integer(0,34)));for(u32 k=0;k<9;++k)m.w32(kRecord+4*k,t.rng());m.w32(kSetup,u32(t.integer(0,3)));
        for(u32 k=0;k<36;++k){m.w32(kBest+4*k,t.rng());m.w32(kNight+4*k,u32(t.integer(0,1)));}for(u32 k=0;k<15;++k)m.w8(kParts+k,u8(t.rng()));
        const idas3::LinkedPlayer player{&overlay<s32>(m,kLetters),s32(m.r32(0x0c31c9e8)),s32(m.r32(0x0c31c9e4)),s32(m.r32(0x0c31c9ac)),overlay<idas3::PlayerRecord>(m,kRecord),s32(m.r32(kRecord+32)),m.r32(kSetup)==2,&overlay<s32>(m,kBest),&overlay<s32>(m,kNight)};
        {const int mode=t.chance(90)?t.integer(0,14):t.pick({-1,16,17,100});if(!t.compare("tell about the player",i,[&]{cpu.r[4]=u32(mode);cpu.call(0x0c16db80,kStack);return 0u;},[&]{idas3::share_player(c.mine,player,mode);return 0u;}))return 1;}
        if(!t.compare("standing",i,run(0x0c16d740,0),[&]{idas3::share_standing(c.mine,player);return 0u;}))return 1;
        // meeting points
        const u32 names[]={idas3::kStandbyStep,idas3::kLoadingStep,idas3::kLoadedStep,u32(t.rng())};const u32 name=names[t.integer(0,3)];
        if(!t.compare("arrive",i,[&]{cpu.r[4]=kMeeting;cpu.r[5]=name;cpu.call(0x0c05a240,kStack);return 0u;},[&]{idas3::arrive(meeting,c.mine,name);return 0u;}))return 1;
        theirs.step=t.chance(70)?name:t.rng();meeting.updates_since=u32(t.pick({0,0,1,2,3,4,5,6}));
        if(!t.compare("both here",i,[&]{cpu.r[4]=kMeeting;return cpu.call(0x0c05a280,kStack);},[&]{return u32(idas3::both_here(meeting,theirs));}))return 1;
        if(t.chance(80))block(local).step=name;if(!t.compare("both at",i,[&]{cpu.r[4]=slot;cpu.r[5]=name;return cpu.call(0x0c05a6a0,kStack);},[&]{return u32(idas3::both_at(block(local),theirs,name));}))return 1;
        if(t.chance(50))theirs.frames=c.mine.frames+t.integer(-3,3);if(t.chance(50))c.mine.frames_ahead=c.mine.frames+1-theirs.frames;
        if(!t.compare("frames",i,run(0x0c16dca0,0),[&]{idas3::count_frame(c);return 0u;}))return 1;
        // loading
        {
            auto& updates=overlay<s32>(m,kScreen+340);auto& loaded=*m.at(kScreen+344,1);updates=t.pick({0,1,13,14,15,16,29,30,31,32,t.integer(0,40),t.integer(0,40)});loaded=u8(t.integer(0,1));m.w8(kScreen+345,0);m.w16(kScreen+346,0);
            meeting.name=loaded?idas3::kLoadedStep:idas3::kLoadingStep;meeting.updates_since=u32(t.pick({0,3,4,5,6}));theirs.step=t.chance(80)?meeting.name:t.rng();for(auto* v:{&theirs.boost_vote,&hosts.boost_off,&c.mine.boost_off})*v=u8(t.integer(0,1));m.w32(kBrake,u32(t.chance(30)?t.integer(126,130):t.integer(0,255))<<8);
            u32 shade=0;cpu.watches.push_back({0x0c0c5200,[&](Cpu& z){shade=z.r[5]>>24;}});calls.original.clear();
            const bool ok=t.compare("loading",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c08b500,kStack);return shade;},[&]{int curtain=0;const bool was_off=c.mine.boost_off;idas3::share_car(c.mine,player,local,parts,s32(m.r32(0x0c31c9dc)));
                const auto e=idas3::update_linked_loading(updates,loaded,meeting,c,m.r16(kBrake)>>8,curtain);votes+=c.mine.boost_off&&!was_off;if(e==idas3::LoadingEvent::Load)calls.made(kLoad);if(e==idas3::LoadingEvent::StartRace){calls.made(kDone);++starts;}return u32(curtain)&255u;})&&calls.same("loading",i);
            cpu.watches.pop_back();if(!ok)return 1;
        }
        // the race
        for(u32 at=0;at<0x160;at+=4)m.w32(kProgress+at,u32(t.integer(-3,3)));race.times=kTimes;m.w32(kRace+0x664,kObject);m.w32(kRace+0x6c8,0);m.w32(kRace+0x6cc,kObject+0x40);race.mode=1;race.course=t.integer(0,26);race.finished=u8(t.chance(15));race.rival_finished=u8(t.chance(15));race.next_extension=t.integer(0,3);race.next_section=t.integer(0,2);race.next_checkpoint=t.integer(0,3);race.start_held=t.integer(0,5);race.view_held=t.integer(0,5);
        const s32 goal=marks.goal[race.course];race.player.segments=t.pick({goal,marks.section[race.course][race.next_section],marks.checkpoint[race.course][race.next_checkpoint],marks.extension[race.course][race.next_extension],t.integer(0,79)})+t.integer(-1,1);race.rival.segments=race.player.segments+t.integer(-1,1);race.player.along=t.real(0,1);race.rival.along=t.chance(20)?race.player.along:t.real(0,1);
        theirs.extensions=race.next_extension+t.integer(-1,1);c.mine.extensions=race.next_extension;theirs.at_goal=t.chance(20);theirs.player_behind=t.integer(0,1);const int option=t.chance(60)?0:t.integer(1,3);m.w32(kConfig+12,(t.rng()&~0xc000u)|u32(option)<<14);
        for(u32 at=0;at<168;at+=4){m.w32(kShown+at,t.rng());m.w32(kOtherShown+at,t.rng());m.w32(kOwnSnapshot+at,t.rng());m.w32(kOtherSnapshot+at,t.rng());}m.w8(kCar+81,u8(t.integer(0,1)));m.w8(0x0c31ce41,u8(t.integer(0,1)));
        overlay<idas3::RaceClock>(m,kLimit+4)={-100,t.pick({0,-100,-30000,-29900,100,6100,6000,42000,42100,t.integer(1,60)*600})};overlay<idas3::RaceClock>(m,kElapsed+4)={100,t.integer(0,999999)};theirs.limit=t.integer(1,60)*600;theirs.elapsed=t.integer(0,999999);m.w32(kLimit+12,0);m.w32(kElapsed+12,0);
        calls.original.clear();
        if(!t.compare("lines",i,run(0x0c067a80,kRace),[&]{const auto l=idas3::linked_lines(race,marks,theirs,option);if(l.section)calls.made(0x0c0688a0,kRace);if(l.checkpoint)calls.made(0x0c068620,kRace);if(l.extension)calls.made(0x0c068680,kRace);if(l.goal)calls.made(0x0c068520,kRace);return 0u;})||!calls.same("lines",i))return 1;
        if(!t.compare("places",i,run(0x0c068a60,kRace),[&]{idas3::linked_places(race,c);return 0u;}))return 1;
        Messages messages(calls);const idas3::Vec3 none{};const idas3::CoursePath path{nullptr,nullptr,nullptr,&overlay<float>(m,kDistance),81,false,false};
        const bool seen=t.chance(80);m.w32(kCar+0x960,seen?kSeen:0);for(u32 at=0;at<168;at+=4)m.w32(kSeen+at,t.rng());      // the own car as it came back over the cable
        if(!t.compare("clocks",i,run(0x0c067d00,kRace),[&]{idas3::RaceRules r{race,overlay<idas3::RaceClock>(m,kLimit+4),overlay<idas3::RaceClock>(m,kElapsed+4),overlay<idas3::RaceTimes>(m,kTimes),path,marks,nullptr,overlay<idas3::CarSnapshot>(m,kShown),none,none,nullptr,*m.at(kEnding,1),overlay<u32>(m,kFlags),m.r8(0x0c31ce41)!=0,option,messages};
            if(seen)r.player_seen=&overlay<idas3::CarSnapshot>(m,kSeen);idas3::update_linked_clocks(r,c,overlay<idas3::CarSnapshot>(m,kOtherShown));return 0u;})||!calls.same("clocks",i))return 1;
        theirs.lead=t.real(-100,100);c.mine.lead=t.real(-100,100);if(!t.compare("gap",i,[&]{cpu.r[4]=kRace;cpu.call(0x0c06a420,kStack);return cpu.fr[0];},[&]{return as_bits(idas3::linked_gap(c));}))return 1;
        race.player.segments=t.integer(0,79);race.rival.segments=t.integer(0,79);m.w8(0x0c92ece0,0);
        if(!t.compare("tell about the race",i,[&]{const u32 keep[4]={u32(race.start_held),u32(race.view_held),u32(race.start_was_held),u32(race.view_was_held)};cpu.r[4]=kRace;cpu.call(0x0c05fdc0,kStack);race.start_held=s32(keep[0]);race.view_held=s32(keep[1]);race.start_was_held=s32(keep[2]);race.view_was_held=s32(keep[3]);return 0u;},[&]{
            idas3::share_cars(c.mine,overlay<idas3::CarSnapshot>(m,kOwnSnapshot),overlay<idas3::CarSnapshot>(m,kOtherSnapshot),m.r8(kCar+81)!=0);idas3::share_race(c,overlay<idas3::RaceClock>(m,kLimit+4),overlay<idas3::RaceClock>(m,kElapsed+4),idas3::gap_in_metres(path,race));return 0u;}))return 1;
        {   // after the goal: wait for each other, then keep the result
            const bool linked=host||t.chance(70);if(!linked)m.w32(kCoordinator+20,0xffffffff);race.challenger=0;m.w32(kFinish+0x4c,u32(t.integer(0,9)));m.w32(kFinish+0x50,kRace);m.w32(kFinish+0x54,kMeeting);m.w32(kFinish+0x58,0);
            meeting.name=name;meeting.updates_since=u32(t.pick({0,3,4,5}));theirs.step=t.chance(80)?name:t.rng();
            if(!t.compare("result",i,run(0x0c05c4a0,kFinish),[&]{if(idas3::linked_result(race,meeting,c,linked))calls.made(0x0c05ce60,kFinish);return 0u;})||!calls.same("result",i))return 1;
            if(!linked)m.w32(kCoordinator+20,u32(other));
        }
        {   // before the start
            auto& updates=overlay<s32>(m,kStandby+316);auto& together=overlay<s32>(m,kStandby+320);updates=t.pick({0,1,2,19,20,120,238,239,240,241});together=t.pick({0,0,1,7,8,9,10,11});theirs.step=t.chance(60)?idas3::kStandbyStep:t.rng();hosts.standby_updates=t.integer(236,243);const bool champion=t.chance(50);m.w32(0x0c320038,champion?8u:0);calls.original.clear();
            if(!t.compare("standby",i,[&]{run(0x0c05b760,kStandby)();auto& o=calls.original;o.erase(std::remove_if(o.begin(),o.end(),[](const CallLog::Call& call){return call[0]==kBeep;}),o.end());return 0u;},[&]{idas3::LinkedStandby s{updates,together};if(idas3::update_linked_standby(s,c,overlay<s32>(m,kOpponent),overlay<s32>(m,kChampion),champion)==idas3::StandbyStep::Done)calls.made(kDone);return 0u;})||!calls.same("standby",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[160];std::snprintf(summary,sizeof summary,"%llu updates (%llu as the host, %llu races started, boost off in %llu)",(unsigned long long)cases,(unsigned long long)hosts,(unsigned long long)starts,(unsigned long long)votes);t.report(0x0c067a80,0x0c068c00,summary,start);
}
