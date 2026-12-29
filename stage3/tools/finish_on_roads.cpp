// Whole races on the real roads of the disc, from the grid over the check points to the goal and into the player's records: Sega's code against the readable code, bit for bit.
// Built on start_on_roads.cpp, which puts the cars on the grid and drives them. New here is everything that decides the race: the start of the clocks (0C0671A0), the rules (0C0680C0, 0C069C40,
// 0C067A80, 0C068A60, 0C067D00), the distance between the cars (0C06A420), which is handed to the driving code, where the cars are put for the rules (0C034840), and the result (0C05CE60).
// Sound, signs, the camera and the drawing are left out. Started by finish_drive.py.
//   <image> <folder with the road files> <course direction> <f = both codes, t = the readable code alone> [seed] [x: only the races with five minutes more, so that every goal is reached]
#define main start_main
#include "start_on_roads.cpp"
#undef main
#define CarLook DrawnCarLook             // two parts of the game use the same names, which only matters here where both are included
#include "../cars/car_drawn.h"
#undef CarLook
#include "../rules/setup.cpp"
using namespace idas3;
constexpr u32 kRace=0x0d020000,kOwner=0x0d021000,kPath=0x0d021100,kClocks=0x0d021200,kTimes=0x0d021300,kSelf=0x0d021400,kLists=0x0d021500,kCode=0x0d021600,kEvent=0x0d021700,kEventTable=0x0d021800,kConfig=0x0d021900,kChain=0x0d021a00,kNewObject=0x0d021b00;
constexpr u32 kOwn=0x0d022000,kOther=0x0d023000,kCentre=0x0d100000,kLeftEdge=0x0d110000,kRightEdge=0x0d120000,kDistance=0x0d130000;
constexpr u32 kEnding=0x0c2f4de0,kFlags=0x0c31ce38,kExtension=0x0c2f4bd8,kRivalRecords=0x0c31ca10,kWallDepth=0x0c9032cc,kNothing=kCode,kMatrix=kCode+8,kGoalCall=kCode+16;
static std::vector<u32> sega_events,our_events;
struct Messages final:RaceMessages{
    void section_time()override{our_events.push_back(1);}void time_extended()override{our_events.push_back(2);}void goal()override{our_events.push_back(3);}void last_seconds_beep()override{our_events.push_back(4);}
};
struct FinishRig:Rig{
    HitLog lists{};
    RaceProgress& race(){return at<RaceProgress>(kRace+0x570);}
    CoursePath path(){return {&at<Vec3>(kCentre),&at<Vec3>(kLeftEdge),&at<Vec3>(kRightEdge),&at<float>(kDistance),s32(m.r32(kLists)),m.r32(kPath+28)!=0,m.r8(kPath+32)!=0};}
    CourseMarks marks(){return {&at<s32>(0x0c29e254),&at<s32>(0x0c29e2c0),&at<const s32[6]>(0x0c29e32c),&at<const s32[6]>(0x0c29e5b4),&at<const s32[4]>(0x0c29e83c)};}
    const Vec3* rival_place(){return has_rival(race())?&at<Vec3>(kOther+0x9a8):nullptr;}
    // Once: everything around the race that is not the race.
    void surroundings(){
        const u32 context=cpu.call(0x0c221fc0,kStack);if(m.r32(context+4)==0)m.w32(context+4,kChain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,kChain+16);
        for(const Region& r:std::initializer_list<Region>{{context&~15u,64,"cleanup"},{owner&~15u,64,"cleanup"},{kChain,64,"cleanup"},{0x0c380780,0x40,"cleanup"},{0x0cb53400,0x200,"cleanup"},{kNewObject,0x100,"new objects"},{kSelf,0x60,"finish screen"}})scratch.push_back(r);
        for(u32 a:{kNothing,kGoalCall})m.w32(a,0x0009000b);                            // rts; nop
        for(u32 a:{0x0c0616e0u,0x0c1420c0u,0x0c16d440u,0x0c16d500u,0x0c055d60u,0x0c068500u,0x0c141e40u,0x0c141d40u,0x0c061ae0u,kNothing})cpu.stubs.push_back({a,0});
        for(u32 a:{0x0c021960u,0x0c021ee0u,0x0c05aee0u,0x0c05b140u})cpu.stubs.push_back({a,kNewObject});
        cpu.stubs.push_back({kMatrix,kOwn+0x964});cpu.stubs.push_back({0x0c161be0,0});cpu.stubs.push_back({0x0c05a300,kConfig});
        cpu.watches.push_back({0x0c05aee0,[](Cpu&){sega_events.push_back(2);}});cpu.watches.push_back({0x0c05b140,[](Cpu&){sega_events.push_back(1);}});cpu.watches.push_back({kGoalCall,[](Cpu&){sega_events.push_back(3);}});
        cpu.watches.push_back({0x0c1420c0,[](Cpu& c){sega_events.push_back(c.r[4]==0&&c.r[5]==1?4:99);}});cpu.watches.push_back({0x0c061ae0,[](Cpu& c){sega_events.push_back(200+c.r[5]);}});
        m.w32(0x0c31ff1c,0);m.w32(0x0c2f4b70,kConfig);
    }
    void strip(const std::string& dir){
        static const char* names[]={"k_ez_path","s_nm_path","h_hd_path","k_df_path","s_vh_path","s_uh_path","n_sy_path","k_tu_path","k_df_path"};
        const char* ends[]={"","_l","_r"};const u32 at_[]={kCentre,kLeftEdge,kRightEdge};m.w32(kPath,0x0c386194);m.w32(kPath+24,kDistance);m.w32(kPath+28,u32(cd&1));m.w32(kPath+32,0);
        for(u32 i=0;i<3;++i){const auto f=read(dir+"/"+names[cd/2]+ends[i]+".bin");std::memcpy(m.at(at_[i],4),&f[8],f.size()-8);std::memcpy(m.at(kLists+16*i,4),&f[0],4);m.w32(kLists+16*i+4,at_[i]);m.w32(kPath+12+4*i,kLists+16*i);}
        for(auto& s:cpu.stubs)if(s.first==0x0c021960)s.second=kDistance;
        cpu.r[4]=kPath;cpu.call(0x0c099da0,kStack);                                         // Sega's own routine measures the course
        for(auto& s:cpu.stubs)if(s.first==0x0c021960)s.second=kNewObject;
    }
    bool same_events(const char* what,u64 i){
        const bool ok=sega_events==our_events;if(!ok){std::printf("DIFFERENT messages in %s %llu:",what,(unsigned long long)i);for(u32 e:sega_events)std::printf(" %u",e);std::printf(" |");for(u32 e:our_events)std::printf(" %u",e);std::puts("");}
        sega_events.clear();our_events.clear();return ok;
    }
    // Along the opponent's line like a player in a hurry. `grip`: metres per second squared that the driver trusts the tyres with, `aside`: metres to the right of the line.
    In racer(int point,float grip,float aside){
        const auto& c=car();const float ahead=1.0f+c.speed*0.045f;const int k=std::min(points-2,point+int(ahead));const float t=ahead-int(ahead);
        Vec3 g{line[k].x+(line[k+1].x-line[k].x)*t,0,line[k].z+(line[k+1].z-line[k].z)*t};const float dx=line[k+1].x-line[k].x,dz=line[k+1].z-line[k].z,l=std::hypot(dx,dz)+1e-6f;g.x-=dz/l*aside;g.z+=dx/l*aside;
        const float e=std::remainder(std::atan2(c.position.x-g.x,c.position.z-g.z)-c.travel,6.2831853f);
        float want=1e9f;for(int i=point;i<std::min(points-3,point+25);++i){                // the bend over 40 metres, which the wobble of single points does not disturb
            const int a=std::max(i-2,0);const auto &p=line[a],&q=line[i],&n=line[i+2];const float turn=std::fabs(std::remainder(std::atan2(n.x-q.x,n.z-q.z)-std::atan2(q.x-p.x,q.z-p.z),6.2831853f)),way=(std::hypot(n.x-q.x,n.z-q.z)+std::hypot(q.x-p.x,q.z-p.z))*0.5f;
            float v=std::sqrt(grip*way/(turn+1e-4f));if(pace[i]>20)v=std::max(v,float(pace[i])*1.4f/3.6f*std::min(1.0f,grip/14));
            want=std::min(want,std::sqrt(v*v+2*9.0f*std::max(0,i-point-1)*10.0f));}
        return {std::clamp(-e*3.0f,-1.f,1.f),c.speed<want?1.27f:0.0f,c.speed>want+1.5f?std::min(1.2f,(c.speed-want)/6):0.0f};
    }
    // 0C034840 for both cars.
    void place_original(){for(u32 c:{kOwn,kOther})if(c==kOwn||has_rival(race())){for(auto& s:cpu.stubs)if(s.first==kMatrix)s.second=c+0x964;cpu.r[4]=c;cpu.call(0x0c034840,kStack);}}
    void place_readable(){
        for(u32 c:{kOwn,kOther})if(c==kOwn||has_rival(race())){
            GlowOverride glow{};const DrawnCar d=place_car(at<CarSnapshot>(m.r32(c+0x960)?m.r32(c+0x960):m.r32(c+0x95c)),glow);at<Vec3>(c+0x984)=d.place.ahead;at<Vec3>(c+0x9a8)=d.position;}
    }
    // Clocks, counters, and both cars' things.
    bool set_up(int difficulty,bool alone,bool wet,bool both){
        std::memset(m.at(kRace,4),0,0x700);std::memset(m.at(kOwn,4),0,0x1000);std::memset(m.at(kOther,4),0,0x1000);std::memset(m.at(kClocks,4),0,0x40);std::memset(m.at(kTimes,4),0,48);
        m.w32(kOwner+24,kPath);m.w32(kRace+0x40c,kOwner);m.w32(kRace+0x418,kOwn);m.w32(kRace+0x41c,alone?0:kOther);
        m.w32(kRace+0x20,0);m.w32(kRace+0x24,1);m.w32(kRace+0x44,kEvent);m.w32(kEvent+12,kEventTable);m.w32(kEventTable+40,0);m.w32(kEventTable+44,kGoalCall);
        for(u32 c:{kOwn,kOther}){                               // a car: where the driving code publishes it, its matrix, the course
            m.w32(c+0x95c,c==kOwn?kPlayerShown:kRivalShown);m.w32(c+0x960,0);const u32 table=c+0xc00;m.w32(c+2468,table);m.w32(table+24,0);m.w32(table+28,kMatrix);m.w32(c+2520,kPath);}      // SceneCarInMemory in cars/assembly.h
        std::memset(m.at(kConfig,4),0,64);m.w32(kConfig+8,u32(difficulty));
        if(linked>=0){m.w32(kOwn+0x960,0x0c4007ec);m.w32(kOther+0x95c,kShared+168);}
        auto& r=race();r.mode=linked>=0?1:all_courses?3:alone?2:0;r.course_number=cd/2;r.direction=cd&1;r.course=cd/2*3+(all_courses?2:cd&1);r.course_direction=cd;r.night=0;r.wet=wet&&cd<16;
        const auto table=[&](u32 a){return m.at(a,4);};
        const TimeTables tables{reinterpret_cast<const s32(*)[31]>(table(0x0c29f180)),reinterpret_cast<const s32(*)[18]>(table(0x0c29f3ec)),reinterpret_cast<const s32(*)[18]>(table(0x0c29f554)),reinterpret_cast<const s32(*)[9]>(table(0x0c29f6bc)),
            reinterpret_cast<const s32(*)[6]>(table(0x0c29f770)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fa58)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fc08)),reinterpret_cast<const s32(*)[6]>(table(0x0c29fdb8))};
        m.w32(kRace+0x498,kClocks);m.w32(kRace+0x49c,kClocks+16);bool second=false;
        cpu.stubs.push_back({0x0c039de0,0});cpu.watches.push_back({0x0c039de0,[&](Cpu& c){for(auto& s:c.stubs)if(s.first==0x0c039de0)s.second=second?kClocks+16:kClocks;second=!second;}});
        for(auto& s:cpu.stubs)if(s.first==0x0c021ee0)s.second=kTimes;
        const auto mine=[&]{r.times=kTimes;ClockStart s{r,at<RaceClock>(kClocks+4),at<RaceClock>(kClocks+20),at<RaceTimes>(kTimes),&at<s32>(kExtension),difficulty,s32(m.r32(0x0c2f4bd4)),at<RaceSetup>(kSetup),RivalRecords{m.at(kRivalRecords,1)},s32(m.r32(0x0c29e254+4*u32(r.course))),tables};begin(s);return 0u;};
        bool same=true;if(both)same=compare("clocks",0,[&]{cpu.r[4]=kRace;cpu.call(0x0c0671a0,kStack);return 0u;},mine);else mine();
        cpu.stubs.pop_back();cpu.watches.pop_back();for(auto& s:cpu.stubs)if(s.first==0x0c021ee0)s.second=kNewObject;
        // The places of the hits, where the game keeps them. The grid has just set them back.
        const auto& p=at<DriveReport>(kReport);
        lists={{&at<Vec3>(p.next_wall_place),p.next_wall_place},{&at<float>(p.next_wall_depth),p.next_wall_depth},{&at<s32>(p.next_wall_segment),p.next_wall_segment},{&at<Vec3>(p.next_gutter_place),p.next_gutter_place},{&at<s32>(p.next_gutter_segment),p.next_gutter_segment}};
        place_readable();return same;
    }
    virtual float distance(){return gap_in_metres(path(),race());}              // metres ahead, 0C06A420
    virtual void begin(ClockStart& s){start_race(s);}
    void rules_original(){for(u32 stage:{0x0c0680c0u,0x0c069c40u,0x0c067a80u,0x0c068a60u,0x0c067d00u}){cpu.r[4]=kRace;cpu.call(stage,kStack);}}
    void rules_readable(){
        const CoursePath line=path();const CourseMarks lines=marks();Messages messages;
        RaceRules r{race(),at<RaceClock>(kClocks+4),at<RaceClock>(kClocks+20),at<RaceTimes>(kTimes),line,lines,&at<s32>(kExtension),at<CarSnapshot>(kPlayerShown),at<Vec3>(kOwn+0x9a8),at<Vec3>(kOwn+0x984),rival_place(),
            *m.at(kEnding,1),at<u32>(kFlags),false,0,messages};
        update_rules(r);
    }
    void move_original(){
        float g=0;if(has_rival(race())){cpu.r[4]=kRace;cpu.call(0x0c06a420,kStack);g=as_float(cpu.fr[0]);}
        cpu.fr[4]=as_bits(g);cpu.call(0x0c159920,kStack);place_original();
    }
    void move_readable(){drive_readable(has_rival(race())?gap_in_metres(path(),race()):0);}
    void drive_readable(float distance){
        gap=distance;m.wf(0x0c901650,gap);m.w32(0x0c9015d4,m.r32(0x0c4004d8));
        DrivingView driving(m);RivalView view(m);view.road=road;Sounds sounds(m);
        Contact contact{car(),at<CarSnapshot>(kPlayerShown),at<ContactWork>(kContactWork),at<ContactEvents>(kContactEvents),at<DriveReport>(kReport),lists,at<CarShape>(0x0c2700f4+44*u32(id)),s32(m.r32(0x0c92de30)),road,sounds};
        Race both{driving.d,contact,view.d,&at<CarSnapshot>(kShared),at<CarSnapshot>(0x0c8ff580),at<PlayerCar>(0x0c9009f0),&at<CarShape>(0x0c2700f4),at<s32>(0x0c31fd44),at<u32>(0x0c37c778),at<s32>(0x0c900ebc),(m.r8(0x0c92ed00)&0x80)!=0,&at<float>(0x0caa9718)};
        update_race(both);driving.finish();place_readable();
    }
    u32 result_original(){cpu.r[4]=kSelf;cpu.call(0x0c05ce60,kStack);return 0;}
    u32 result_readable(){
        Career career{{m.at(kRivalRecords,1)},&at<s32>(0x0c31cdd4),&at<s32>(0x0c31c9ec),at<s32>(0x0c31ca30),at<PlayerRecord>(0x0c31cb6c),at<s32>(0x0c31cb8c)};const auto& s=at<RaceSetup>(kSetup);
        Finish f{race(),distance(),career,*reinterpret_cast<FinishNotes*>(m.at(0x0c31ce45,1)),at<u32>(kFlags),at<s32>(kRace+0x638),at<DriveReport>(kReport),&at<float>(kWallDepth),m.rf(0x0c2909b4+36*u32(s.course)),s.game_mode,s.course,s.rival};
        const int music=finish_race(f);if(music)our_events.push_back(200+u32(music));if(f.won_last>=0)our_events.push_back(300+u32(f.won_last));return 0;
    }
};
#ifndef WITH_PHASES                      // phases_on_roads.cpp builds on this and has its own
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static FinishRig t;if(!t.m.load_image(v[1]))return 2;
    t.regions={{0x0c900000,0x3800,"race state, rivals, hit lists"},{0x0c8ff000,0x800,"shared snapshots"},{0x0caa9400,0xa00,"contact and driving work"},{kReport,512,"report"},{0x0c31de40,0x40,"sound"},{0x0c31fd44,4,"crash sound"},
        {0x0c92dca0,0x7e4,"where walls and gutters were hit"},{0x0c91155c,12*100,"places of the hits"},{0x0c37c778,4,"copied"},{0x0c2f4bc8,4,"accelerator"},{0x0c31c900,0x600,"selection and records"},{kRace,0x700,"race"},{kClocks,0x40,"clocks"},{kTimes,44,"times"},{kEnding,4,"race ending"},{kExtension,24,"extensions"},
        {kOwn+0x984,12,"nose"},{kOwn+0x9a8,12,"place"},{kOther+0x984,12,"nose"},{kOther+0x9a8,12,"place"}};
    t.scratch={kRoadScratch,{0x0c401b04,1248,"collision records"},{0x0ca9b360,392,"collision points"},{kOwn,0xc00,"car"},{kOther,0xc00,"car"},{kTimes+44,4,"times"}};t.prepare();watch_sounds(t.cpu);build_course(t,0);t.surroundings();
    const int cd=std::atoi(v[3]);const bool both=v[4][0]=='f';const u32 seed=argc>5?u32(std::atoi(v[5])):1;
    struct Entry{int opponent,car,level,wet,line,extra=0;};std::vector<Entry> list;
    for(int r=0;r<31;++r){const u32 e=0x0c31d8a8+32*u32(r);if(int(t.m.r32(e+12)*2+t.m.r32(e+4))==cd)for(int wet=0;wet<(cd<16?2:1);++wet)list.push_back({r,int(t.m.r32(e+8)),0,wet,r==26});}
    for(int level:{0,15})list.push_back({31,int(t.m.r32(0x0c31d8a8+32*(level>10?30:level>5?29:13)+8)),level,0,0});
    list.push_back({-1,0,0,0,0});                               // time attack
    if(argc>6){list.clear();list.push_back({31,int(t.m.r32(0x0c31d8a8+32*13+8)),0,0,0,300});list.push_back({-1,0,0,0,0,300});}
    static const char* results[]={"WON","LOST","TIME UP in front","TIME UP behind"};
    for(const Entry& e:list){
        const bool alone=e.opponent<0;t.course_files(v[2],cd,e.line);t.strip(v[2]);t.rng.seed(u32((e.opponent+1)*100+e.wet*10+e.level+(alone||e.opponent==31?cd*100000:0))+seed*7919);
        const int id=t.integer(0,34),difficulty=t.integer(0,4);const float push=t.pick({9.0f,12.0f,14.0f,16.0f,19.0f}),aside=t.real(-1,1);
        original_sounds.clear();readable_sounds.clear();sega_events.clear();our_events.clear();
        bool same=t.grid(id,alone?0:e.opponent,e.car,e.level,e.wet,alone,both);same=t.set_up(difficulty,alone,e.wet,both)&&same;
        t.m.w32(kClocks+8,t.m.r32(kClocks+8)+u32(e.extra)*6000);
        if(cd==11)t.points=std::min(int(t.line.size()),530);  // the game has this line as 512 points, which ends 74 metres before the goal; Bunta stops there, the test driver goes on
        t.m.w32(kFlags,3);*t.m.at(kEnding,1)=0;                 // plays with a card
        auto& r=t.race();const auto lines=t.marks();const int goal=lines.goal[r.course];int point=0,i=0,was=0,back=0,wrong=0,lead=0,extensions=0;float gap=0,rival_goal=0;int left=0,jumped=0,behind_before=1;
        try{for(;same&&i<60000;++i){
            t.phase(i,alone);const bool racing=i>=kGo;
            if(racing){
                const int before=r.player.segments,rival_before=r.rival_finished,signs=r.sign;
                if(both){if(!t.compare("rules",u64(i),[&]{t.rules_original();return 0u;},[&]{t.rules_readable();return 0u;})||!t.same_events("rules",u64(i))){same=false;break;}}else{t.rules_readable();our_events.clear();}
                r.sign=0;wrong+=signs<1&&r.wrong_way_updates==61;jumped=std::max(jumped,std::abs(r.player.segments-before));lead+=!alone&&i>kGo+300&&r.player_behind!=behind_before;behind_before=r.player_behind;
                extensions=r.next_extension;if(!alone&&r.rival_finished&&!rival_before)rival_goal=float(s32(t.m.r32(kClocks+24))-100)/6000;
                
                if(r.finished||r.time_up){left=s32(t.m.r32(kClocks+8));if(!alone)gap=gap_in_metres(t.path(),r);t.at<CarSnapshot>(kPlayerShown).flags|=kControlsCut;break;}
            }
            // The driver: along the opponent's line. If he sticks somewhere for five seconds he is lifted two points on.
            point=t.near(point);if(racing&&i%300==299){if(std::abs(point-was)<2&&point<t.points-12){point=std::min(t.points-13,point+2);t.car().position=t.at<CarSnapshot>(kPlayerShown).position=t.line[point];t.car().speed=8;
                const float f=std::atan2(t.line[point].x-t.line[point+1].x,t.line[point].z-t.line[point+1].z);auto& c=t.car();c.facing=c.facing_total=c.travel=c.travel_total=t.at<CarSnapshot>(kPlayerShown).facing=f;auto& w=t.at<ContactWork>(kContactWork);for(int k=0;k<4;++k)for(auto* p:{&w.road_probe[k],&w.wall_probe[k]}){p->section=p->triangle=-1;p->position=c.position;}++back;t.place_readable();}was=point;}
            t.press(racing?t.racer(std::max(point,1),push,aside):In{0,0,0});t.m.w32(0x0c92de30,u32(r.player_now.place.segment));
            if(both){if(!t.compare("cars",u64(i),[&]{t.move_original();return 0u;},[&]{t.move_readable();return 0u;})||!same_sounds("cars",u64(i))){same=false;break;}}else{t.move_readable();readable_sounds.clear();}
        }
        if(same){                                               // the result, and the records on the card
            t.m.w32(kSelf+80,kRace);
            if(both)same=t.compare("result",0,[&]{return t.result_original();},[&]{return t.result_readable();})&&t.same_events("result",0);else{t.result_readable();our_events.clear();}
        }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());same=false;}
        const auto& times=t.at<RaceTimes>(kTimes);const auto& report=t.at<DriveReport>(kReport);
        std::printf("course %2d  %-12s %s level %2d car %2d difficulty %d: %s in %d updates | %s, goal %.3f s, rival %.3f s, gap %.1f m, %.2f s left, %d extensions, sections",cd,alone?"time attack":kNames[e.opponent],e.wet?"wet":"dry",e.level,id,difficulty,both?(same?"THE SAME":"DIFFERENT"):"alone",i,
            r.outcome>=0&&r.outcome<4?results[r.outcome]:"?",times.goal/6000.0,rival_goal,gap,left/6000.0,extensions);
        for(int k=0;k<times.sections;++k)std::printf(" %.3f",times.section[k]/6000.0);
        std::printf(" | passed %d of %d segments, at most %d at once, lead changed %d, wrong way %d, put back %d, wall hits %d, record %02X\n",r.player.segments,goal,jumped,lead,wrong,back,int(report.wall_hits),e.opponent>=0&&e.opponent<31?t.m.r8(kRivalRecords+u32(e.opponent)):0);
        std::fflush(stdout);
    }
}
#endif
