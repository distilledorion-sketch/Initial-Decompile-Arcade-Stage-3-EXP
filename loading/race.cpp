#include "race.h"
#include "../driving/game_math.h"
#include <cstdio>
#include <cstring>

namespace idas3 {

// ---- The order of the work ------------------------------------------------------------------------------------------------------------

void build_race(RaceBuilder& b,RaceProgress& race,RaceSetup& setup,const RaceStartFlags& flags,const CabinetState* other,bool host){
    b.quiet();
    flags.boost_off=0;flags.unknown_c8ff36c=0;
    b.course();
    // The all-course attack has goals of its own: three sets of marks per course, one for each direction and one for this.
    race.course=race.course_number*3+(race.mode==kAllCourseAttack?2:race.direction);
    race.course_direction=race.course_number*2+setup.direction;
    b.cars_on_grid();                                       // needs the course: it knows its start
    b.cars();                                               // needs the grid: a car asks where it stands
    if(race.night==1)b.lamplight();
    b.views();b.scenery_effects();b.display();b.tyre_effects();
    b.recordings();
    b.rules();b.events();
    if(race.mode==kVersusCabinet)b.versus_title(*other,host);
    else if(race.mode==kTimeAttack||race.mode==kAllCourseAttack){
        const int course=setup.course;
        setup.course=setup.course_model/2;                  // the title takes the course from here. Meant for the attack on four passes, where `course` is 9 for all of them; otherwise it is the same number
        b.record_title();
        setup.course=course;
    }else b.rival_title();
    // The cars were put down at the height of the grid. One second of driving with nobody at the wheel lets them sink into their springs.
    for(int i=0;i<kSettlingUpdates;++i){b.move_cars();b.show_cars();}
    race.running=1;
    b.forget_buttons();b.race_controls();
}

// ---- The grid -------------------------------------------------------------------------------------------------------------------------

// Place 0 is the lane on the right, place 1 the one on the left. The cars stand side by side; nobody has a head start.
int own_grid_place(int mode,bool host,int host_cabinet,int guest_cabinet){
    if(mode==kTimeAttack)return 1;
    if(mode!=kVersusCabinet)return 0;
    // The cabinet with the lower number is on the left, whoever is the host.
    const bool host_left=host_cabinet<guest_cabinet;
    return host==host_left?1:0;
}

Grid place_on_grid(const GridTables& t,const RaceProgress& race,bool host,int host_cabinet,int guest_cabinet){
    const int own=own_grid_place(race.mode,host,host_cabinet,guest_cabinet);
    const Vec3 (&place)[2]=t.place[race.course_number][race.direction];
    Vec3 road=t.road[race.course_number][race.direction][0];
    road.y=0;normalize(road);
    // A car model looks backwards along its own axis, hence the half turn.
    const float facing=std::fma(static_cast<float>(heading_turns(road.x,road.z))*(2*kPi),1.0f/65536.0f,kPi);
    return {place[own],place[1-own],facing};
}

// ---- The cars -------------------------------------------------------------------------------------------------------------------------

CarLook own_look(const Parts& parts,int colour){
    const std::uint8_t* f=parts.fitted;
    return {f[FrontSpoiler],f[Mirrors],f[Sticker],f[Bonnet],f[SideSkirts],f[RearBumper],f[RearWing],f[Muffler],f[Wheels],
        static_cast<std::uint8_t>(colour),static_cast<std::uint8_t>(f[Extra]&1),static_cast<std::uint8_t>(f[Extra]>>1&1)};
}

CarLook linked_look(const CabinetState& c){
    const auto b=[](std::int32_t v){return static_cast<std::uint8_t>(v);};
    const std::int32_t* p=c.parts;                          // front, mirrors, bonnet, skirts, rear, wing, muffler, wheels, sticker
    return {b(p[0]),b(p[1]),b(p[8]),b(p[2]),b(p[3]),b(p[4]),b(p[5]),b(p[6]),b(p[7]),b(c.colour),b(c.extra[0]),b(c.extra[1])};
}

// Wataru is the only one who changes his car: in the rain, which means from the second race on, he has another bonnet.
CarLook story_look(const CarLook* rivals,int rival,int wet){
    CarLook look=rivals[rival];
    look.sticker=1;
    if(rival==Wataru&&wet==1){look.bonnet=1;look.extra_1=1;}
    return look;
}

// Your number plate is a scrambled form of the first five letters of your name, so it is the same on every cabinet and with every card.
NumberPlate number_plate(const std::int32_t* name,int letters){
    constexpr std::int32_t kFactor[5]={0xf6b0,0x7bb9,0x145e3,0x11ced,0x17f4d},kAdded=0x452a+0xd6b1+0x14573+0x5e3+0xffa7;
    std::int32_t number=kAdded;
    for(int i=0;i<5&&i<letters;++i)number+=kFactor[i]*name[i];
    number%=100000;
    NumberPlate p{};
    for(int i=4;i>=0;--i){p.digit[i]=static_cast<std::uint8_t>(number%10);number/=10;}
    return p;
}

DressedCar dress_car(const RaceProgress& race,const std::int32_t* start_segments){
    return {race.course_number*2+race.night,start_segments[race.course],race.direction,race.wet==1?0:1};
}

// ---- The title of a recording ---------------------------------------------------------------------------------------------------------

void write_title(RecordingTitle& t,const RaceSetup& s,const PlayerData& player,const CarLook* rivals,const CabinetState* other){
    t.course_model=s.course_model;t.course=s.course_model/2;
    t.night=s.night;t.wet=s.wet;t.direction=s.direction;t.game_mode=s.game_mode;t.driver[0]=-1;
    t.flags|=1;
    t.car[0]=s.player_car;t.look[0]=own_look(player.parts,player.colour);
    switch(s.game_mode){
    case kStory:
        t.cars=2;t.car[1]=s.rival_car;t.look[1]=story_look(rivals,s.rival,s.wet);t.driver[1]=s.rival;
        break;
    case kTimeAttackMode:t.cars=1;t.driver[1]=-1;break;
    case kBuntaMode:{
        // Up to level 10 it is Takumi who drives. A mistake: Akina in the snow, course 8, has no level of its own and reads the word after the list. That is
        // always 0: the defaults have 0 there (0C1348A0), every session starts as a copy of them, and no routine writes it. So the replay of a race on snow shows Takumi's Trueno where Bunta's Impreza was.
        const int level=player.bunta_level[s.course];
        const int driver=level<=5?static_cast<int>(Takumi1):level<=10?static_cast<int>(Takumi2):-1;
        t.cars=2;t.car[1]=driver<0?s.rival_car:static_cast<int>(TruenoAE86);t.driver[1]=s.rival;
        t.look[1]=rivals[driver<0?s.rival_car:driver];      // a mistake: the car's number instead of the driver's. Nobody sees it, because driver[1] counts
        t.look[1].sticker=1;
        break;
    }
    case kTwoCabinets:t.cars=2;t.car[1]=other->car;t.look[1]=linked_look(*other);t.driver[1]=-1;break;
    }
}

// ---- Reflections and the engine -------------------------------------------------------------------------------------------------------

void set_first_strips(ReflectionPicture& p,const std::int8_t (*walls)[kWalls],int start_segment,int course_points,bool backwards){
    const int point=backwards?course_points-start_segment-1:start_segment;
    for(int wall=0;wall<kWalls;++wall)p.strip[wall].shown=p.strip[wall].next=walls[point][wall];
}

namespace {
void add_echo(SoundChip& chip,int channel,int kind,int amount){
    chip.effect(channel,0xa4,kind);chip.effect(channel,0x10a4,amount);chip.effect(channel,0x20a4,0);
    chip.channel(channel,0x40a5,0);
    chip.wait();
}
void load_pack(SoundChip& chip,int bank,const char* file){
    char path[80];
    std::snprintf(path,sizeof path,"/driveA/sound/pack/%s",file);
    if(!chip.on_disc(path))std::strcat(path,".nz");         // packed files are only used where the plain one is missing
    chip.load(bank,path);
}
}   // namespace

void load_engine(SoundChip& chip,const char* file,const EngineChannels* rows,int row_count,int engine_bank,int turbo_bank,std::int32_t* first_channel){
    const int echo=rows[0].samples[0].echo;                 // a kind of echo, the same for all of a car's sounds; 0 = none
    load_pack(chip,engine_bank,file);
    int channel=0;
    for(int row=0;row<row_count;++row){
        first_channel[row]=channel;
        for(int i=0;i<rows[row].count;++i,++channel){
            chip.channel(channel,0xa5,rows[row].samples[i].number);
            chip.channel(channel,0x20a5,0);chip.channel(channel,0x30a5,127);chip.channel(channel,0xa6,0);
            chip.wait();
            if(echo)add_echo(chip,channel,echo,10);
        }
    }
    load_pack(chip,turbo_bank,"PACK10.bin");
    chip.channel(kTurboChannel,0xa5,kTurboSample);chip.channel(kTurboChannel,0xa6,0);chip.channel(kTurboChannel,0x20a5,0);
    chip.wait();
    if(echo)add_echo(chip,kTurboChannel,echo,5);
}

// ---- The first moment of each phase ---------------------------------------------------------------------------------------------------

void enter_countdown(const RaceProgress& race,CountdownStart& c,PhaseStart& out){
    out.meet(step_name("RCTD"));
    c.music_delay=kMusicDelay;
    out.show_signal();
    c.no_mirror=(c.flags&kOutsideView)!=0;              // the mirror belongs to the driver's view
    out.view(!c.no_mirror);
    c.unknown_6a8=0;
    if(race.auras&&!race.wet){*c.own_gloss=1;*c.rival_gloss=1;}                 // the standby's cameras had them without it (?)
}

void enter_race(const RaceProgress& race,std::uint32_t& own_flags,std::uint32_t* rival_flags,PhaseStart& out){
    constexpr int kDrivingMode=13;
    out.meet(step_name("RMAI"));
    own_flags|=kRaceStarted;
    if(has_rival(race))*rival_flags|=kRaceStarted;
    out.start_sound();
    out.tell_mode(kDrivingMode);
}

void enter_finish(const RaceProgress& race,FinishStart& f,PhaseStart& out){
    constexpr int kFinishedMode=14;
    f.phase.updates=0;
    if(!race.challenger)out.leave_race();
    f.own_flags|=kControlsCut;                              // brakes on, no more steering
    f.race_ending=1;                                        // no blow-off from the turbo either
    if(f.linked)out.meet(step_name("RFIN"));                // both wait here, so that they can exchange results
    f.phase.result_kept=f.phase.has_notices=0;
    f.phase.notices=0;
    if(race.challenger)out.next_phase(4);                   // another player has paid: straight to the end
    else{out.tell_mode(kFinishedMode);out.not_interruptible();}
}
}   // namespace idas3
