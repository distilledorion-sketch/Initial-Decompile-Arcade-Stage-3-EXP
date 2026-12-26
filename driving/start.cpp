#include "start.h"
#include "../garage/garage.h"
#include "../loading/race.h"
#include "game_math.h"
#include <algorithm>
#include <cstring>
#include <iterator>

namespace idas3 {
namespace {
template<class T,std::size_t N>void clear(T (&list)[N]){std::fill(std::begin(list),std::end(list),T{});}

void tell(const WholeRace& w,const RaceStart& s,const PlayerData& p){
    const RaceFacts& f=w.facts;
    const auto& setup=reinterpret_cast<const RaceSetup&>(p);                        // the player's data begins with the race being set up
    constexpr int kNobody=31,kCarList=35;                   // one too many: the tables have cars 0 to 34
    *f.course_direction=s.course_direction;
    *f.raining=setup.wet;
    *f.snow_course=s.course_direction>=AkinaSnow*2;
    *f.opponent=static_cast<std::uint32_t>(setup.rival)>kNobody?kNobody:setup.rival;
    *f.car=static_cast<std::uint32_t>(setup.player_car)>kCarList?kCarList:setup.player_car;
    *f.rival_car=setup.rival_car;
    *f.past_results=p.rivals[setup.rival];
    *f.difficulty=p.round;                                  // each time the story starts again, everybody is faster
    *f.engine_level=p.parts.fitted[Engine];
    *f.tuning_course=p.parts.course;
    *f.automatic=p.manual==0;
    // The racing engine of the AE86: only with one of the first three tuning courses, and from engine level 5 on.
    *f.high_rev_engine=*f.car==TruenoAE86&&p.parts.fitted[Engine]>4&&p.parts.course<=2;
    *f.wheel_weight=p.options[kSteering];
    *f.navigator=p.options[kNavigator];
    *f.game_mode=setup.game_mode;
    std::copy_n(p.bunta_level,8,f.bunta_levels);
    *f.unknown_c901640=s.unknown;
}

// Twenty-one numbers that multiply something in the driving code, all set to 1 here and by nobody else. Nine are still used (HandlingScales). For the other
// twelve no code is left that reads them: knobs from the time when the handling was tuned.
void reset_knobs(const DrivingKnobs& k){
    for(float* v:k.used)*v=1;
    for(float* v:k.unused)*v=1;
    *k.unknown_c900efc=0;
}

void put_player(WholeRace& w,const StartingPlace& at,int random){
    PlayerCar& c=w.car;Drivetrain& e=w.engine;DrivingWork& k=w.work;
    const int car=*w.facts.car;
    c.position=w.shown.position=at.position;
    w.shown.flags=(w.shown.flags&~63u)|(static_cast<std::uint32_t>(car)&63);
    clear(w.shown.brake_effect_a);clear(w.shown.slip_effect_a);
    c.pitch=at.rotation.x;c.facing=at.rotation.y;c.roll=at.rotation.z;
    c.travel=c.travel_total=c.facing_total=at.rotation.y;   // rolling straight ahead

    // What depends on the car. The average of the accelerator is why some cars answer the pedal at once and others with a delay.
    c.layout=static_cast<DriveLayout>(w.tables.layout[car]);
    c.accelerator_history=w.tables.accelerator_history[car];
    k.turn_in_interval_mask=w.tables.turn_in_interval[*w.facts.opponent];
    c.raining=*w.facts.raining!=0;c.snow_course=*w.facts.snow_course!=0;

    // Standing still, in first gear, wheels on the road.
    e.gear=1;e.race_updates=0;e.target_rpm=e.rpm=e.tachometer_rpm=0;
    c.speed=c.previous_speed=c.speed_change=c.speed_ratio=0;
    c.drive_step={};c.previous_drive_step={};c.drive_step_x=c.drive_step_z=0;
    c.turn_rate=c.turn_step=c.travel_turn_rate=c.travel_turn_step=0;
    c.slip=c.slip_angle=c.previous_slip_angle=c.extra_turn_in=c.pending_turn_in=0;
    c.rear_wheelspin=c.rear_lockup=0;
    c.wall_push_x=c.wall_push_z=c.car_push_x=c.car_push_z=0;
    clear(c.weight_shift);clear(c.wheel_in_air);clear(c.brake_glow);
    for(float& h:c.road_height)h=at.position.y;
    for(Vec3& p:c.wheel_point)p.y=at.position.y;
    c.jump_phase=c.on_oil=c.updates_since_oil=0;
    c.controls_cut=c.stopped_after_cut=c.brake_lights=c.backfire=0;
    c.course_point=0;
    w.update_counter=0;

    // The statistics for the advice after the race.
    c.peak_speed_kmh=c.accelerator_sum=c.brake_sum=0;c.pedal_samples=0;
    c.wall_hits=c.gutter_runs=c.wall_hits_in_gutter=c.reached_top_gear=c.jumps=0;c.largest_steering_change=c.previous_steering_sample=0;
    w.report=*w.tables.empty_report;

    c.unknown_120=0;c.unknown_232[1]=c.unknown_232[3]=0;c.unknown_536=0;c.unknown_580=0;
    const float unread=std::fma(static_cast<float>(random),0.01f,0.001f);
    std::memcpy(&c.unknown_540,&unread,4);
    for(int i:{0,1,2,3,5,6})c.unknown_388[i]=0;
    clear(c.unknown_656);clear(c.unknown_824);
    std::fill(c.unknown_856+8,c.unknown_856+20,0);

    k.limiter_phase=0;k.previous_speed=k.speed_change=k.extra_top_speed_kmh=0;
    k.drag=k.wall_drag=0;k.accelerator_input=0;k.shift_rpm_drop=k.rev_ratio=0;k.kickdown_updates=0;
    k.unknown_9890=k.unknown_98a4=0;clear(k.unknown_98b4);clear(k.unknown_98d4);clear(k.unknown_9cf4);
    k.rev_change_cursor=k.accelerator_cursor=0;             // not the steering's: it goes on from where the last race stopped, which makes no difference
    clear(k.rev_change_history);clear(k.steering_history);
    std::fill_n(k.accelerator_history,c.accelerator_history,0.0f);
    w.unknown_c8ff37c=0;

    // The two probes of every wheel and corner have to look for the road from scratch.
    for(auto* probes:{w.contact.road_probe,w.contact.wall_probe})for(int i=0;i<4;++i){
        RoadProbe& p=probes[i];p.section=p.triangle=-1;p.normal={0,1,0};p.distance=0;
    }
    w.contact.was_in_gutter=0;w.crash_sound_ready=0;
}

void put_rival(WholeRace& w,const RaceStart& s){
    const RaceFacts& f=w.facts;
    constexpr int kLimitOnFirstCourses=5,number=1;
    if(*f.course_direction<=Usui*2)*f.difficulty=std::min(*f.difficulty,kLimitOnFirstCourses);      // Myogi both ways, and Usui one way (the number is course * 2 + direction)
    if(*f.game_mode==kBuntaMode)*f.opponent=kBuntaChallenge;
    *f.driver=*f.opponent;
    w.line=*f.opponent==Evo5?s.line_of_evo5:s.line;
    w.race_updates=0;

    RivalCar& r=w.rivals[number];CarSnapshot& shown=w.rivals_shown[number];
    const StartingPlace& at=s.rival_place;
    r.active=1;r.updates=0;r.unknown_8=number;r.line_point=r.reached_end=r.line=0;
    r.position=shown.position=at.position;
    r.pitch=at.rotation.x;r.facing=at.rotation.y;r.roll=at.rotation.z;
    r.pitch_rate=0;r.unknown_240=0;r.roll_rate=0;
    r.travel=at.rotation.y+3.14159274f;r.travel_turn_rate=r.turn_rate=r.slide=0;
    r.wobble_phase=0;
    r.wall_push_x=r.wall_push_z=r.car_push_x=r.car_push_z=0;r.unknown_60=0;
    r.speed=r.speed_ratio=0;
    r.previous_drive_step={};r.drive_step={};
    clear(r.weight_shift);clear(r.weight_shift_step);clear(r.unknown_524);
    for(int i:{1,2})r.unknown_76[i]=0;
    for(int i:{0,1,2,4,5,6,7,8,9,10,11})r.unknown_92[i]=0;
    for(int i=0;i<4;++i)r.wheel_turns[i]=(i+1)*0x1000;      // a sixteenth of a turn apart, so the four wheels never look the same
    clear(shown.suspension);
    shown.flags=(shown.flags&0xffffe0c0)|number<<8|(static_cast<std::uint32_t>(w.tables.model_of[*f.opponent])&63);
    for(int i=0;i<4;++i){RoadProbe& p=w.rival_probes[i];p.section=p.triangle=-1;p.normal={0,1,0};p.distance=0;}
}
}

void start_driving(WholeRace& w,const RaceStart& s,const PlayerData& player,int operator_wheel_power,int boost_off,int random){
    constexpr int kRivals=8;
    tell(w,s,player);
    reset_knobs(w.knobs);
    put_player(w,s.own,random);
    for(int i=0;i<kRivals;++i)w.rivals[i].active=0;
    w.race_updates=0;
    if(s.rival>=0)put_rival(w,s);
    *w.facts.versus=s.rival==kOtherCabinet;
    *w.facts.wheel_power=clamp(operator_wheel_power,0,10);
    *w.facts.boost_off=boost_off;

    // What drawing and sound look at from now on, and the place to return to when the car leaves the road.
    w.shared[0]=w.shown;
    if(!*w.facts.versus)w.shared[1]=w.rivals_shown[1];
    w.safe_car=w.car;
    clear(w.safe_car.surface);
}
}   // namespace idas3
