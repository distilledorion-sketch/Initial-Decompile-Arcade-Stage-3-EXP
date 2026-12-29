// Whole races on the real roads of the disc with the phases as Sega's code runs them: standby, countdown, race, finish and fade-out. One call of ARace::Exec (0C05FDC0) for each update, against update_race() of
// rules/race_flow.h. The five phases are Sega's own objects, made by Sega's constructors, and Sega's list decides whose turn it is; so are the count 3, 2, 1, the time extension and the blinking difference.
// Replaced are drawing, sound, the camera, smoke, textures and the link between two cabinets; what is asked of them is noted and compared.
//   <image> <folder with the road files> <course direction> <f = both codes, t = the readable code alone> [seed] [0, 1, 2: only every third race]      Started by finish_drive.py with the word phases.
#define WITH_PHASES
#include "finish_on_roads.cpp"
#include "calls.h"
#include "../rules/events.h"
#include "../rules/race_flow.h"
#include "../sequence/turns.h"
#include "../versus/linked_race.h"
constexpr u32 kPartsAt=0x0d030000,kPartSize=0x400,kHeap=0x0d032000,kHeapSize=0x4000,kEvents=0x0d036000,kCams=0x0d036100,kCamera=0x0d036300,kScene=0x0d036500,kOwnerOfRace=0x0d036600,kVoid=0x0d036700,kReportTable=0x0d036800,kReportCall=kCode+24,kDisplay=0x0d036900,kWorker=0x0d140000;
constexpr u32 kHeld=0x0c92ece0,kPressed=0x0c92ed00,kMusicWait=0x0ca9b334,kHold=0x0c2f4bc8,kSelect=0x0c31c99c;
constexpr u32 kTotals=0x0c400894,kTotalsSize=0xb8;           // of an all-course attack; the time that is left is at 0C2F4BD4
constexpr u32 part_at(int n){return kPartsAt+kPartSize*u32(n);}
struct PhaseRig;
// Two linked cabinets (linked_on_roads.cpp): the blocks they send each other.
constexpr u32 kPackets=0x0d160000,kPacketSize=0x400,kManager=0x0d162000,kPairs=0x0d162100,kCoordinator=0x0d162200,kAura=0x0d162300,kChampion=0x0c320038;
struct Link{CabinetState &mine,&other,&own_received;bool host;MeetingPoint finish{};Cabinets cabinets(){return {host,mine,other,host?own_received:other};}};
struct RoadPart:SequencePart{                                   // a phase takes its turn: how it opens, what it does in every update, how it closes
    PhaseRig& t;int kind;RoadPart(PhaseRig& r,int k):t(r),kind(k){number=k;state=0;}
    void open()override;void step()override;void close()override;
};
struct PhaseRig:FinishRig{
    CallLog calls{cpu};u32 heap=kHeap;bool heap_on=false,challenger=false;
    enum Kind{kCount,kExtended,kDifference};struct Event{Kind kind;s32 left;};std::vector<Event> events;      // the readable code's own list
    PartList list{{},0};std::vector<RoadPart> parts;
    Link* link=nullptr;s32 nobody=0;
    float distance()override{return link?linked_gap(link->cabinets()):gap_in_metres(path(),race());}
    void share_player_readable(int mode){
        const LinkedPlayer p{&at<s32>(0x0c31c9c8),s32(m.r32(0x0c31c9e8)),s32(m.r32(0x0c31c9e4)),s32(m.r32(0x0c31c9ac)),at<PlayerRecord>(0x0c31cb6c),s32(m.r32(0x0c31cb8c)),m.r32(kSetup)==2,&at<s32>(0x0c31ca4c),&at<s32>(0x0c31cadc)};
        share_player(link->mine,p,mode);
    }
    u32 self()const{return part_at(list.on);}
    const AttackRecords& attack_records(){return at<AttackRecords>(kWorker+0xd028+u32(race().wet)*0xbc8+(m.r32(kFlags)&3?0x5e4:0));}
    bool outside(){return m.r8(kRace+0x494)!=0;}
    void forget(u32 a){for(size_t i=0;i<cpu.stubs.size();)if(cpu.stubs[i].first==a)cpu.stubs.erase(cpu.stubs.begin()+long(i));else ++i;}
    void note(std::initializer_list<u32> routines,int arguments){for(u32 a:routines){forget(a);calls.replace(a,arguments);}}
    void surroundings_of_phases(){
        surroundings();for(int k=0;k<5;++k)parts.emplace_back(*this,k);for(auto& p:parts)list.parts.push_back(&p);
        for(u32 a:{0x0c0616e0u,0x0c05aee0u,0x0c05b140u})forget(a);
        for(u32 o=0;o<0x100;o+=8){m.w32(kVoid+o,0);m.w32(kVoid+o+4,kNothing);m.w32(kReportTable+o,0);m.w32(kReportTable+o+4,o==8?kReportCall:kNothing);}m.w32(kReportCall,0x0009000b);
        note({0x0c0a9da0,0x0c069ec0,0x0c024100,0x0c061a80,0x0c067000,0x0c0683c0,0x0c035120,0x0c035200,0x0c16d440,0x0c16d500,0x0c16db80,0x0c16d1e0,0x0c064680,0x0c0647a0,0x0c057700,0x0c211c80,0x0c141d00,0x0c141e40},1);
        note({0x0c1420c0,0x0c068500,0x0c061ae0},2);cpu.watches.push_back({0x0c141fc0,[this](Cpu& c){if(c.r[4]==5)calls.original.push_back({0x0c141fc0,c.r[4],c.r[5]});}});note({0x0c141d40,0x0c141d80,0x0c17dfe0,0x0c159f40,0x0c15a400},0);
        note({0x0c0203c0,0x0c05a600,0x0c156700,0x0c0654e0,0x0c066840,0x0c069020,0x0c069e40,0x0c190d00,0x0c063ce0,0x0c1d0940,0x0c1d0880,0x0c14b6c0,0x0c160160,0x0c031560,0x0c067160,0x0c16d860,0x0c16d940,kReportCall,0x0c055d60},-1);calls.returns(0x0c031560,kWorker);
        cpu.watches.push_back({0x0c05a600,[this](Cpu& c){calls.original.push_back({0x0c05a600,c.r[5]});}});
        cpu.watches.push_back({kReportCall,[this](Cpu& c){calls.original.push_back({kReportCall,c.r[5],c.r[6],c.fr[4]});}});
        cpu.watches.push_back({0x0c021ee0,[this](Cpu& c){if(!heap_on)return;for(auto& s:c.stubs)if(s.first==0x0c021ee0)s.second=heap;heap+=32;if(heap>=kHeap+kHeapSize)heap=kHeap;}});
    }
    // Sega's constructors make the five phases, the list they are in, and the list of events.
    void build_phases(){
        heap_on=true;events.clear();std::memset(m.at(kPartsAt,4),0,kPartSize*5);std::memset(m.at(kEvents,4),0,0x600);m.w32(kRace+8,0x5345514e);m.w32(kRace+12,0x0c3831c4);m.w32(kRace+0x44,0);
        cpu.r[4]=kRace+32;cpu.call(0x0c023220,kStack);
        const u32 made[5]={0x0c06ada0,0x0c06b120,0x0c06b380,0x0c06b5e0,0x0c06b8e0};
        for(int k=0;k<5;++k){cpu.r[4]=part_at(k);cpu.r[5]=kRace;cpu.call(made[k],kStack);cpu.r[4]=kRace;cpu.r[5]=part_at(k);cpu.r[6]=u32(k);cpu.call(0x0c075d40,kStack);}
        cpu.r[4]=kEvents;cpu.call(0x0c0220a0,kStack);m.w32(kRace+0x640,kEvents);
        m.w32(kRace+0x410,kCams);m.w32(kRace+0x414,kCamera);m.w32(kRace+0x560,kScene);m.w32(kRace+0x57c,kDisplay);m.w32(kRace+0x664,kOwnerOfRace);m.w32(kRace+0x6d0,kDisplay+0x80);
        m.w32(kOwner,kVoid);m.w32(kCamera,kVoid);m.w32(kScene,kVoid);m.w32(kOwnerOfRace,kReportTable);
    }
    u32 on()const{return const_cast<PhaseRig*>(this)->m.r32(kRace+0x44);}
    int phase_now()const{return int(on()-kPartsAt)/int(kPartSize);}
    void update_original(){cpu.r[4]=kRace;cpu.call(0x0c05fdc0,kStack);place_original();}
    void update_readable();
};
struct RoadStage final:RaceStage,PhaseStart,CountdownEvents,RaceMessages,LinkedSounds{
    PhaseRig& t;explicit RoadStage(PhaseRig& r):t(r){}
    template<class... A>void made(A... a){t.calls.made(a...);}
    void draw_shared_view()override{made(0x0c024100,kRace+0x2cc);}void draw_mirror()override{made(0x0c024100,kRace+0x18c);}void draw_player_view()override{made(0x0c024100,kRace+0x4c);}
    void publish_cars()override{made(0x0c067000,kRace);}void view_and_line_buttons()override{made(0x0c0683c0,kRace);}
    void rules()override{
        const CoursePath line=t.path();const CourseMarks lines=t.marks();
        RaceRules r{t.race(),t.at<RaceClock>(kClocks+4),t.at<RaceClock>(kClocks+20),t.at<RaceTimes>(kTimes),line,lines,&t.at<s32>(kExtension),t.at<CarSnapshot>(kPlayerShown),t.at<Vec3>(kOwn+0x9a8),t.at<Vec3>(kOwn+0x984),t.rival_place(),*t.m.at(kEnding,1),t.at<u32>(kFlags),false,0,*this};
        if(t.link){Cabinets c=t.link->cabinets();update_linked_rules(r,c,t.at<CarSnapshot>(0x0c4007ec),t.at<CarSnapshot>(kShared+168));}else update_rules(r);
    }
    bool challenger_waiting()override{made(0x0c16d1e0,14);return t.challenger;}void meet_challenger()override{made(0x0c16db80,12);}
    void lights(bool on)override{made(on?0x0c035120:0x0c035200,kOwn);}void race_not_under_way()override{made(0x0c16d440,1);}
    void rain_sound()override{made(0x0c141fc0,5,1);readable_sounds.push_back(5);}void aura_sound()override{made(0x0c1420c0,5,1);}
    bool leaving=false;void next_start_camera()override{made(0x0c0a9da0,leaving?kCams:kCamera);if(leaving)t.m.w32(kCams+0x30,1);}
    void draw_start_scene()override{made(0x0c069ec0,kRace);made(0x0c17dfe0);}
    void play_music(int track)override{made(0x0c141d00,track);made(0x0c141d40);}
    void keep_result()override{our_events.clear();t.result_readable();for(u32 e:our_events){if(e>=300){made(e==301?0x0c16d440:0x0c16d500,4);continue;}const bool won=e==200+13;if(won)made(0x0c141e40,98);made(0x0c061ae0,kRace,e-200);made(0x0c141d40);if(won)made(0x0c141e40,98);}our_events.clear();t.m.w8(t.self()+88,1);}
    void find_both_places()override{const CoursePath line=t.path();auto& r=t.race();find_place(line,t.at<Vec3>(kOwn+0x9a8),r.player_now.place);find_place(line,t.m.r32(kRace+0x41c)?t.at<Vec3>(kOther+0x9a8):*reinterpret_cast<const Vec3*>(t.m.at(0x9a8,4)),r.rival_now.place);}      // alone: what the original reads instead of a rival
    void stop_voice()override{made(0x0c141d80);}void leave_race()override{made(0x0c061a80,kRace);}
    void phase_done()override{t.m.w8(t.self()+28,1);}
    void boost_off()override{made(0x0c1420c0,4,1);}
    void meet(u32 step)override{if(t.link)t.link->mine.step=step;else made(0x0c05a600,step);}void show_signal()override{t.events.push_back({PhaseRig::kCount,kCountdownUpdates});}
    void view(bool mirror)override{made(mirror?0x0c064680:0x0c0647a0,kRace);}void start_sound()override{made(0x0c1420c0,3,1);}void tell_mode(int mode)override{if(t.link)t.share_player_readable(mode);else made(0x0c16db80,mode);}
    void not_interruptible()override{made(0x0c16d500,6);}void next_phase(int phase)override{t.m.w32(kRace+1592,u32(phase));}
    void show(int n)override{made(0x0c068500,kRace,n);}void beep()override{made(0x0c1420c0,2,1);}void race_under_way()override{made(0x0c16d500,1);}void go()override{change_part_or_go_on(t.list,kNextInOrder);}
    void section_time()override{t.events.push_back({PhaseRig::kDifference,kEventUpdates});}void time_extended()override{t.events.push_back({PhaseRig::kExtended,kEventUpdates});}
    void goal()override{phase_done();}void last_seconds_beep()override{made(0x0c1420c0,0,1);}
};
void RoadPart::open(){
    auto& m=t.m;auto& r=t.race();RoadStage s(t);const u32 self=part_at(kind);
    switch(Phase(kind)){
    case Phase::Standby:m.w32(self+316,0);m.w32(self+320,0);s.meet(0x52535442);m.w8(kRace+0x494,1);s.made(0x0c16d440,6);break;          // 0C05B680; the glow of the two-cabinet race left out
    case Phase::Countdown:{CountdownStart c{t.at<s32>(kMusicWait),*m.at(kRace+0x494,1),*m.at(kRace+0x6a8,1),&t.at<s32>(kOwn+0xe0),&t.at<s32>(kOther+0xe0),m.r32(kFlags)};enter_countdown(r,c,s);break;}
    case Phase::Race:enter_race(r,t.at<CarSnapshot>(kPlayerShown).flags,&t.at<CarSnapshot>(t.link?kShared+168:kRivalShown).flags,s);m.w32(self+80,0);m.w32(self+88,0);break;
    case Phase::Finish:{FinishStart f{t.at<FinishPhase>(self+76),t.at<CarSnapshot>(kPlayerShown).flags,*m.at(kEnding,1),t.link!=nullptr};enter_finish(r,f,s);if(t.link){t.link->finish={0,0,step_name("RFIN")};f.phase.network=kNewObject;}break;}
    case Phase::FadeOut:if(!skip_fade(r))s.made(0x0c211c80,1);          // 0C05D120
    }
}
void RoadPart::step(){
    auto& m=t.m;auto& r=t.race();RoadStage s(t);const u32 self=part_at(kind);u8 &held=*m.at(kHeld,1),&pressed=*m.at(kPressed,1);
    switch(Phase(kind)){
    case Phase::Standby:{const s32 now=s32(m.r32(self+316));s.leaving=now>=kStandbyUpdates;
        if(!t.link){Standby p{r,t.at<s32>(self+316),t.at<s32>(kHold),held,0,0,t.at<u32>(kFlags),s};update_standby(p);break;}
        Cabinets c=t.link->cabinets();s.leaving=c.of_host.standby_updates>=kStandbyUpdates;s32& together=t.at<s32>(self+320);
        Standby p{r,t.at<s32>(self+316),t.at<s32>(kHold),held,c.mine.level,c.other.level,t.at<u32>(kFlags),s};LinkedStandbyPhase l{p,together,c,t.at<s32>(0x0c31cb80),t.at<s32>(kChampion+4),t.challenger};
        update_linked_standby_phase(l,s);if(together<10)s.made(0x0c16d1e0,3);break;}
    case Phase::Countdown:update_countdown_phase(r,t.outside(),t.at<s32>(kMusicWait),s32(m.r32(0x0c31ce0c)),s);break;
    case Phase::Race:{Driven d{r,t.outside(),m.r8(kOwn+81)!=0,held,pressed,m.r32(kRace+0x41c)?t.at<s32>(kOther+0xe0):t.nobody,*m.at(kEnding,1),t.at<CarSnapshot>(kPlayerShown).flags,s};update_race_phase(d);break;}
    case Phase::Finish:{
        const bool card=m.r32(kFlags)&3;const auto& ordinary=t.at<CourseRecords>(kWorker+8+u32(r.course_number)*5920+u32(r.direction)*2960+u32(r.wet)*1480+740);const auto& attack=t.attack_records();
        FinishStage f{t.at<FinishPhase>(self+76),r,s32(m.r32(kTimes+40)),s32(m.r32(0x0c4008e8)),s32(m.r32(kSelect+16)),card,t.outside(),(pressed&0x80)!=0,&t.at<s32>(0x0c31ca4c),ordinary,attack,t.at<CarSnapshot>(t.link?0x0c4007ec:kPlayerShown),120,600,s};if(t.link)update_linked_finish(f,t.link->finish,t.link->cabinets(),true);else update_finish(f);break;}
    case Phase::FadeOut:if(update_fade(r,t.at<s32>(self+76)))s.phase_done();
    }
}
void RoadPart::close(){if(Phase(kind)==Phase::FadeOut&&!skip_fade(t.race()))t.calls.made(0x0c211c80,0);if(Phase(kind)==Phase::Finish&&t.link)t.at<FinishPhase>(part_at(kind)+76).network=0;      // the meeting point is given back
    if(Phase(kind)==Phase::Finish&&t.race().mode==kAllCourseAttack){AttackTotals totals{t.at<s32>(0x0c2f4bd4),t.at<s32>(0x0c4008e8),t.at<s32>(0x0c4008b8),t.at<s32>(0x0c4008a8)};carry_over(t.race(),s32(t.m.r32(kClocks+8)),s32(t.m.r32(kTimes+40)),t.attack_records(),totals);}
}
struct RoadLoop final:RaceLoop{
    PhaseRig& t;explicit RoadLoop(PhaseRig& r):t(r){}
    void follow_course()override{}
    void animations()override{
        RoadStage s(t);auto& r=t.race();
        for(size_t i=0;i<t.events.size();){
            auto& e=t.events[i];const bool over=e.kind==PhaseRig::kCount?update_countdown(e.left,s):e.kind==PhaseRig::kExtended?update_time_extension(e.left,r.sign):update_difference(e.left,t.at<u32>(kDisplay+104));
            if(over)t.events.erase(t.events.begin()+long(i));else ++i;
        }
    }
    void display()override{}void phase()override{take_turn(t.list);}
    PhaseObject& current()override{return t.at<PhaseObject>(t.self());}
    void enter(Phase next)override{change_part_or_go_on(t.list,int(next));}
    void race_over()override{
        auto& r=t.race();const float g=t.distance();t.calls.made(kReportCall,r.outcome,r.times,as_bits(g));t.calls.made(0x0c159f40);t.calls.made(0x0c15a400);t.calls.made(0x0c057700,1);t.m.w8(kRace+28,1);
    }
    void move_cars()override{
        if(!t.link){t.move_readable();return;}
        take_linked_cars(t.at<CarSnapshot>(0x0c4007ec),t.at<CarSnapshot>(kShared+168),t.link->own_received,t.link->other);t.drive_readable(t.distance());
    }
    void smoke_and_sparks()override{}void textures()override{}
    void network()override{
        if(!t.link)return;
        Cabinets c=t.link->cabinets();share_cars(c.mine,t.at<CarSnapshot>(kShared),t.at<CarSnapshot>(kShared+168),t.m.r8(kOwn+81)!=0);share_race(c,t.at<RaceClock>(kClocks+4),t.at<RaceClock>(kClocks+20),gap_in_metres(t.path(),t.race()));
    }
    void note_driving()override{}
};
void PhaseRig::update_readable(){
    for(int k=0;k<5;++k)parts[size_t(k)].state=m.r32(part_at(k)+20);list.on=phase_now();
    RoadLoop loop(*this);update_race(race(),m.r8(kHeld),loop);
    for(int k=0;k<5;++k)m.w32(part_at(k)+20,parts[size_t(k)].state);m.w32(kRace+0x44,self());
}
void prepare_phases(PhaseRig& t,std::initializer_list<Region> more={},std::initializer_list<Region> more_scratch={}){
    t.regions={{0x0c900000,0x3800,"race state, rivals, hit lists"},{0x0c8ff000,0x800,"shared snapshots"},{0x0caa9400,0xa00,"contact and driving work"},{kReport,512,"report"},{0x0c31de40,0x40,"sound"},{0x0c31fd44,4,"crash sound"},
        {0x0c92dca0,0x7e4,"where walls and gutters were hit"},{0x0c91155c,12*100,"places of the hits"},{0x0c37c778,4,"copied"},{kHold,4,"accelerator"},{0x0c31c900,0x600,"selection and records"},{kRace,0x700,"race"},{kClocks,0x40,"clocks"},{kTimes,44,"times"},
        {kEnding,4,"race ending"},{kExtension,24,"extensions"},{kOwn+0x984,12,"nose"},{kOwn+0x9a8,12,"place"},{kOther+0x984,12,"nose"},{kOther+0x9a8,12,"place"},{kMusicWait,4,"music"},{kOwn+0xe0,4,"reflections"},{kOther+0xe0,4,"reflections"},{kDisplay,0x80,"display"},{kCams,0x40,"camera"},
        {part_at(0)+12,20,"standby"},{part_at(0)+316,8,"standby"},{part_at(1)+12,20,"countdown"},{part_at(2)+12,20,"race phase"},{part_at(2)+76,16,"race phase"},{part_at(3)+12,20,"finish"},{part_at(3)+76,36,"finish"},{part_at(4)+12,20,"fade-out"},{part_at(4)+76,8,"fade-out"},{0x0c2f4bd4,4,"time left over"},{kTotals,kTotalsSize,"attack totals"}};
    t.scratch={kRoadScratch,{0x0c401b04,1248,"collision records"},{0x0ca9b360,392,"collision points"},{kOwn,0xc00,"car"},{kOther,0xc00,"car"},{kTimes+44,4,"times"},{kHeap,kHeapSize,"events"},{kEvents,0x40,"event list"},{kOwner+80,4,"course"},{part_at(0)+76,240,"standby camera"},
        {0x0c2f4bc4,4,"unknown word"},{0xe0,4,"the missing rival"}};
    for(const Region& r:more)t.regions.push_back(r);for(const Region& r:more_scratch)t.scratch.push_back(r);
    t.prepare();watch_sounds(t.cpu);build_course(t,0);t.surroundings_of_phases();
}
struct Entry{int opponent,car,level,wet,line,challenger=0,own_car=-1;float push=0;int record=0;};      // the last three only for the all-course attack: the same car on every pass, and about how long the records are
// One race from the grid to the end of the fade-out. False if the two codes differ.
bool one_race(PhaseRig& t,const char* folder,int cd,bool both,u32 seed,const Entry& e){
    static const char* results[]={"WON","LOST","TIME UP in front","TIME UP behind"};
    const bool alone=e.opponent<0;t.challenger=false;t.course_files(folder,cd,e.line);t.strip(folder);t.rng.seed(u32((e.opponent+1)*100+e.wet*10+e.level+e.challenger*7+(alone||e.opponent==31?cd*100000:0))+seed*7919);      // a time attack and Bunta drive everywhere: another car, another time of day on every course
    int id=t.integer(0,34),difficulty=t.integer(0,4);float push=t.pick({9.0f,12.0f,14.0f,16.0f,19.0f});if(e.own_car>=0){id=e.own_car;push=e.push;}const float aside=t.real(-1,1);u8 totals[4+kTotalsSize];std::memcpy(totals,t.m.at(0x0c2f4bd4,4),4);std::memcpy(totals+4,t.m.at(kTotals,4),kTotalsSize);
    original_sounds.clear();readable_sounds.clear();sega_events.clear();our_events.clear();t.calls.original.clear();t.calls.readable.clear();t.heap_on=false;
    bool same=t.grid(id,alone?0:e.opponent,e.car,e.level,e.wet,alone,both);std::memcpy(t.m.at(0x0c2f4bd4,4),totals,4);std::memcpy(t.m.at(kTotals,4),totals+4,kTotalsSize);same=t.set_up(difficulty,alone,e.wet,both)&&same;
    auto& r=t.race();if(cd==11)t.points=std::min(int(t.line.size()),530);
    t.build_phases();r.night=t.integer(0,1);t.m.w32(kFlags,t.chance(70)?3:0);*t.m.at(kEnding,1)=0;t.m.w32(0x0c31ce0c,u32(t.integer(-1,20)));
    for(u32 a=0;a<0xf000;a+=4)t.m.w32(kWorker+a,u32(1250000+t.integer(-200000,200000)));for(u32 k=0;k<41;++k)t.m.w32(0x0c31ca4c+4*k,u32(t.chance(20)?0:1250000+t.integer(-200000,200000)));
    if(t.all_courses){for(u32 a=0xd000;a<0xf000;a+=4)t.m.w32(kWorker+a,u32(e.record+t.integer(-300000,300000)));for(u32 k:{18u,37u})if(t.m.r32(0x0c31ca4c+4*k))t.m.w32(0x0c31ca4c+4*k,u32(e.record+t.integer(-300000,300000)));}
    const bool view=t.chance(50),skip=t.chance(50);const int breaks_in=e.challenger?kGo+t.integer(0,4000):1<<30,lights_from=t.integer(kGo,kGo+2000);
    int point=0,i=0,was=0,back=0,updates[5]={},over=0,stopped=0;const int goal=t.marks().goal[r.course];float moved=0;Vec3 at_end{};
    try{for(;same&&i<60000;++i){
        const int phase=t.phase_now();const bool settled=i>=kSettling,racing=phase==2;
        point=t.near(point);if(racing&&i%300==299){if(std::abs(point-was)<2&&point<t.points-12){point=std::min(t.points-13,point+2);t.car().position=t.at<CarSnapshot>(kPlayerShown).position=t.line[size_t(point)];t.car().speed=8;
            const float f=std::atan2(t.line[size_t(point)].x-t.line[size_t(point)+1].x,t.line[size_t(point)].z-t.line[size_t(point)+1].z);auto& c=t.car();c.facing=c.facing_total=c.travel=c.travel_total=t.at<CarSnapshot>(kPlayerShown).facing=f;auto& w=t.at<ContactWork>(kContactWork);for(int k=0;k<4;++k)for(auto* p:{&w.road_probe[k],&w.wall_probe[k]}){p->section=p->triangle=-1;p->position=c.position;}++back;t.place_readable();}was=point;}
        t.press(racing?t.racer(std::max(point,1),push,aside):phase>=3?In{0.4f,1.27f,0}:In{0,i%100<50?1.27f:0.0f,0});      // the pedal is also pushed before GO and after the goal, where it must do nothing
        t.m.w32(0x0c92de30,u32(r.player_now.place.segment));
        t.m.w8(kHeld,(view&&phase==0?0x10:0)|(i>=lights_from&&i<lights_from+90?0x80:0));t.m.w8(kPressed,(skip&&phase==3&&t.m.r32(part_at(3)+76)>200?0x80:0)|(i==lights_from?0x80:0));
        t.challenger=i>=breaks_in;t.calls.returns(0x0c16d1e0,t.challenger);
        // In a time attack there is no rival car (0C0634E0), but the finish phase asks where it is and reads the console's start-up chip at address 9A8. Here random numbers stand there, and only then.
        if(alone&&phase==3){if(t.m.nothing.empty())t.m.nothing.assign(0x10000,0);const Vec3 any{t.real(-900,900),t.real(-50,300),t.real(-900,900)};std::memcpy(t.m.at(0x9a8,4),&any,12);}
        else if(alone&&r.night&&!r.wet&&(phase==1||phase==2)){if(t.m.nothing.empty())t.m.nothing.assign(0x10000,0);}      // on a dry night the race phase writes to the missing rival's word E0 (update_race_phase)
        else t.m.nothing.clear();
        if(!settled){                                       // the loading screen lets the cars settle
            if(both){if(!t.compare("settling",u64(i),[&]{t.move_original();return 0u;},[&]{t.move_readable();return 0u;})||!same_sounds("settling",u64(i))){same=false;break;}}else{t.move_readable();readable_sounds.clear();}
            continue;
        }
        if(both){if(!t.compare("update",u64(i),[&]{t.update_original();return 0u;},[&]{t.update_readable();return 0u;})||!same_sounds("update",u64(i))||!t.calls.same("update",u64(i))){same=false;break;}}else{t.update_readable();readable_sounds.clear();t.calls.readable.clear();}
        sega_events.clear();our_events.clear();
        if(phase>=0&&phase<5)++updates[phase];if(phase==3&&updates[3]==1)at_end=t.car().position;if(phase==3)moved=float(t.along(t.car().position,at_end));
        if(t.m.r8(kRace+28)){over=1;++i;break;}
        if(r.challenger&&(t.at<CarSnapshot>(kPlayerShown).flags&0x4000)&&++stopped>30){over=2;++i;break;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());same=false;}
    std::printf("course %2d  %-15s %s %s car %2d: %s in %d updates | standby %d, countdown %d, race %d, finish %d, fade %d | %s, goal %.3f s, passed %d of %d, rolled on %.0f m, view %s, card %d, notices %d, sign %d, put back %d\n",cd,t.all_courses?"all courses":alone?"time attack":kNames[e.opponent],e.wet?"wet":"dry",r.night?"night":"day",id,
        both?(same?"THE SAME":"DIFFERENT"):"alone",i,updates[0],updates[1],updates[2],updates[3],updates[4],over==2?"BROKEN INTO":over?r.outcome>=0&&r.outcome<4?results[r.outcome]:"?":"not over",t.at<RaceTimes>(kTimes).goal/6000.0,r.player.segments,goal,double(moved),t.outside()?"outside":"driver",int(t.m.r32(kFlags)&3),
        int(t.m.r8(part_at(3)+89)),r.sign,back);
    std::fflush(stdout);
    return same;
}
#ifndef WITH_LINK                        // linked_on_roads.cpp builds on this and has its own
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static PhaseRig t;if(!t.m.load_image(v[1]))return 2;
    prepare_phases(t);
    const int cd=std::atoi(v[3]);const bool both=v[4][0]=='f';const u32 seed=argc>5?u32(std::atoi(v[5])):1;
    std::vector<Entry> list;
    for(int r=0;r<31;++r){const u32 e=0x0c31d8a8+32*u32(r);if(int(t.m.r32(e+12)*2+t.m.r32(e+4))==cd)for(int wet=0;wet<(cd<16?2:1);++wet)list.push_back({r,int(t.m.r32(e+8)),0,wet,r==26});}
    list.push_back({31,int(t.m.r32(0x0c31d8a8+32*13+8)),0,0,0});list.push_back({-1,0,0,0,0});list.push_back({31,int(t.m.r32(0x0c31d8a8+32*13+8)),0,0,0,1});       // Bunta, a time attack, and a race that somebody breaks into
    const int part=argc>6?std::atoi(v[6]):-1;int number=0;
    for(const Entry& e:list){
        if(part>=0&&number++%3!=part)continue;
        one_race(t,v[2],cd,both,seed,e);
    }
}
#endif
