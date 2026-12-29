// The rules of a race, once per update. Original routines, in this order: 0C0680C0 (progress), 0C069C40 (wrong way),
// 0C067A80 (checkpoints and goal), 0C068A60 (the rival's finish), 0C067D00 (clocks).
//
// Start with update_rules() at the bottom. Drawing and sounds are left out; two linked cabinets are in versus/linked_race.cpp.
#include "rules.h"
#include "../driving/game_math.h"

namespace idas3 {
namespace {

constexpr int kNoMark=-1;

// ---- Progress -------------------------------------------------------------------------------------------------------

// Work out which way round the course is shorter, so that crossing the seam counts as one segment and not as a lap back.
void add_progress(const CoursePath& path,const Place& before,const Place& now,Travelled& travelled){
    const int n=path.segments();
    int step=(now.segment-before.segment+n)%n;
    if(step>=n/2)step-=n;
    travelled.segments+=step;
    travelled.along=now.along;
}

void follow_car(const CoursePath& path,const Vec3& position,int sample,PlaceRecord (&pair)[2],Travelled& travelled,PlaceRecord& now){
    pair[sample].place=pair[sample^1].place;                // start looking where the car was last time
    find_place(path,position,pair[sample].place);
    add_progress(path,pair[sample^1].place,pair[sample].place,travelled);
    now.place=pair[sample].place;
}

}   // namespace

void update_progress(RaceRules& r){
    RaceProgress& race=r.race;
    race.sample=race.sample==0;
    race.player_position[race.sample].position=r.player_position;
    follow_car(r.path,r.player_position,race.sample,race.player_place,race.player,race.player_now);
    if(r.rival_position)follow_car(r.path,*r.rival_position,race.sample,race.rival_place,race.rival,race.rival_now);
    race.sample_time[race.sample]=r.elapsed.time;
}

// ---- Wrong way ------------------------------------------------------------------------------------------------------

namespace {
float along_course(const Vec3& v,const Vec3& ahead){return std::fma(v.z,ahead.z,std::fma(v.x,ahead.x,v.y*ahead.y));}
}   // namespace

// Both the car's movement and its nose have to point backwards, so neither a spin nor reversing out of a wall counts.
// After one second the sign blinks: 44 updates on request, 16 off.
void watch_direction(RaceRules& r){
    RaceProgress& race=r.race;
    const Vec3 ahead=direction_at(r.path,race.player_place[race.sample].place.segment);
    const bool backwards=along_course(r.seen().movement,ahead)<0&&along_course(r.player_facing,ahead)<0;
    race.wrong_way_updates=backwards?race.wrong_way_updates+1:0;
    if(r.clock_option==1||r.clock_option==2)return;
    if(race.wrong_way_updates>60&&race.wrong_way_updates%60>15&&race.sign<=0)race.sign=kWrongWaySign;
}

// ---- Lines across the course ----------------------------------------------------------------------------------------

namespace {
// The car crossed the line somewhere between the last two updates. Times are kept to 1/6000 second by asking how far it
// was from the line at each of them.
int time_at_line(const RaceRules& r,int mark){
    const RaceProgress& race=r.race;
    const int index=r.marks.start[race.course]+mark;
    const Vec3 line=centre_point(r.path,index);
    Vec3 ahead=direction_at(r.path,index);
    normalize(ahead);
    const auto distance_from_line=[&](const Vec3& p){return std::fabs(along_course({p.x-line.x,p.y-line.y,p.z-line.z},ahead));};
    const float before=distance_from_line(race.player_position[race.sample^1].position);
    const float after=distance_from_line(race.player_position[race.sample].position);
    const float both=before+after,share=both==0?0:before/both;
    const int earlier=race.sample_time[race.sample^1],later=race.sample_time[race.sample];
    return earlier+static_cast<int>(static_cast<float>(later-earlier)*share);
}

void note_time(std::int32_t (&list)[4],std::int32_t& count,int time){
    if(count>3)return;
    list[count++]=time&~3;                                  // the last two bits are always dropped
}

bool reached(const RaceProgress& race,int mark){return mark!=kNoMark&&race.player.segments>=mark;}

// If time had run out while the car was still rolling, crossing a line in time gives the controls back.
void give_controls_back(RaceRules& r){
    r.race_ending=0;
    r.player_shown.flags&=~kControlsCut;
    r.result_flags&=~kGaveUp;
}

}   // namespace

void cross_lines(RaceRules& r,const LinesCrossed& l){
    RaceProgress& race=r.race;const CourseMarks& m=r.marks;const int course=race.course;
    if(l.section){
        note_time(r.times.section,r.times.sections,time_at_line(r,m.section[course][race.next_section]));
        r.messages.section_time();
        ++race.next_section;
    }
    if(l.checkpoint){
        note_time(r.times.checkpoint,r.times.checkpoints,time_at_line(r,m.checkpoint[course][race.next_checkpoint]));
        ++race.next_checkpoint;
    }
    if(l.extension){
        race.extending=1;
        race.time_before_extension=r.limit.time;
        r.limit.time+=r.extension_seconds[race.next_extension]*kSecond;
        r.messages.time_extended();
        give_controls_back(r);
        ++race.next_extension;
    }
    if(l.goal){
        r.times.goal=time_at_line(r,m.goal[course])&~3;
        give_controls_back(r);
        race.finished=1;
        r.messages.goal();
    }
}

namespace {
LinesCrossed look_at_lines(const RaceRules& r){
    const RaceProgress& race=r.race;const CourseMarks& m=r.marks;const int course=race.course;
    return {reached(race,m.section[course][race.next_section]),reached(race,m.checkpoint[course][race.next_checkpoint]),reached(race,m.extension[course][race.next_extension]),
        r.clock_option!=2&&!race.finished&&race.player.segments>=m.goal[course]};
}

// Who is in front stops being updated once the rival is home, so catching up afterwards does not help.
void watch_rival(RaceRules& r){
    RaceProgress& race=r.race;
    if(race.rival_finished)return;
    race.player_behind=!player_ahead(race);
    if(race.rival.segments>=r.marks.goal[race.course])race.rival_finished=1;
}

// ---- Clocks ---------------------------------------------------------------------------------------------------------

void run_out_of_time(RaceRules& r){
    // The race is not over at zero. The controls are cut and the car rolls on; only when it has stopped is time up. A limit
    // of five more seconds is also checked, but the clock no longer runs below zero, so it never applies.
    if((r.seen().flags&kStoppedAfterCut)||r.limit.time<=-5*kSecond)r.race.time_up=1;
    r.player_shown.flags|=kControlsCut;
    r.race_ending=1;
}

// Holding both buttons for one to three updates sets the time limit to zero.
void check_give_up(RaceRules& r){
    RaceProgress& race=r.race;
    const auto just_pressed=[](int held){return held>=1&&held<=3;};
    if(!just_pressed(race.start_held)||!just_pressed(race.view_held))return;
    if(!r.may_give_up&&r.clock_option!=1&&r.clock_option!=2)return;
    race.start_held=race.view_held=4;                       // so that it counts once
    r.limit.time=0;
    r.result_flags|=kGaveUp;
}

void run_clocks(RaceRules& r){
    if(r.limit.time<=0)run_out_of_time(r);
    else{
        if(r.clock_option!=1&&r.clock_option!=2)r.limit.time+=r.limit.step;
        check_give_up(r);
        if(r.limit.time>=kSecond&&r.limit.time<7*kSecond&&r.limit.time%kSecond==0)r.messages.last_seconds_beep();   // 6 to 1
    }
    r.elapsed.time+=r.elapsed.step;                         // keeps running even when the limit has run out
}
}   // namespace

bool player_ahead(const RaceProgress& race){
    if(race.player.segments!=race.rival.segments)return race.player.segments>race.rival.segments;
    return race.player.along>race.rival.along;
}

float gap_in_metres(const CoursePath& path,const RaceProgress& race){
    return distance_along(path,{race.player.segments,race.player.along})-distance_along(path,{race.rival.segments,race.rival.along});
}

void update_rules(RaceRules& r){
    update_progress(r);
    watch_direction(r);
    cross_lines(r,look_at_lines(r));
    watch_rival(r);
    run_clocks(r);
}
}   // namespace idas3
