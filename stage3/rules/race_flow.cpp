#include "race_flow.h"

namespace idas3 {

void draw_views(const RaceProgress& race,bool outside_view,RaceStage& stage){
    stage.draw_shared_view();
    if(!outside_view&&has_rival(race))stage.draw_mirror();
    stage.draw_player_view();
}

// ---- The loop -------------------------------------------------------------------------------------------------------------------

namespace {
void count_button(bool held,std::int32_t& now,std::int32_t& last){
    if(held)++now;
    else{last=now;now=0;}
}
}   // namespace

void update_race(RaceProgress& race,std::uint8_t buttons_held,RaceLoop& loop){
    count_button(buttons_held&kStartButton,race.start_held,race.start_was_held);
    count_button(buttons_held&kViewButton,race.view_held,race.view_was_held);
    loop.follow_course();
    loop.animations();
    loop.display();
    loop.phase();
    if(PhaseObject& current=loop.current();current.done){
        current.done=0;++race.phases_done;
        if(current.phase==Phase::FadeOut)loop.race_over();
        else loop.enter(static_cast<Phase>(static_cast<int>(current.phase)+1));
    }
    loop.move_cars();
    loop.smoke_and_sparks();
    loop.textures();
    loop.network();
    if(race.mode==kTimeAttack)loop.note_driving();
}

// ---- 1. Standby: four seconds of camera shots ------------------------------------------------------------------------------------

void standby_sounds(Standby& s){
    constexpr int kAuraLevel=10,kSnowCourse=8;
    if(s.race.wet==1&&s.race.course_number!=kSnowCourse)s.stage.rain_sound();
    if(s.race.auras&&(s.own_level>kAuraLevel||s.other_level>kAuraLevel))s.stage.aura_sound();
}

void standby_pictures(Standby& s,int updates,bool done){
    if(updates==20){
        s.stage.race_not_under_way();
        s.hold_accelerator&=~0xff;                          // from here on the driver can rev the engine
    }
    if(updates==120)s.stage.next_start_camera();
    s.stage.draw_start_scene();
    if(!done)return;
    s.stage.phase_done();
    if(s.held&kViewButton){s.stage.next_start_camera();s.flags^=0x80;}             // holding VIEW picks the other view for the race
}

void update_standby(Standby& s){
    if(s.updates==1)standby_sounds(s);
    standby_pictures(s,s.updates,s.updates>=kStandbyUpdates);
    ++s.updates;
}

// ---- 2. Countdown: 3, 2, 1, GO (finish.cpp) --------------------------------------------------------------------------------

void update_countdown_phase(const RaceProgress& race,bool outside_view,std::int32_t& music_delay,int music,RaceStage& stage){
    if(music_delay>0&&--music_delay==0&&music>=0)stage.play_music(music);
    draw_views(race,outside_view,stage);
    stage.view_and_line_buttons();
}

// ---- 3. The race ----------------------------------------------------------------------------------------------------------------

void update_race_phase(Driven& d){
    RaceProgress& race=d.race;
    draw_views(race,d.outside_view,d.stage);
    d.stage.rules();

    const bool over=race.finished||race.time_up;
    if(race.mode!=kVersusCabinet&&!over&&d.stage.challenger_waiting()){
        d.stage.meet_challenger();
        race.challenger=1;
        d.player_flags|=0x2000;                             // no more control over the car
        d.race_ending=1;
    }
    // A mistake without effect: in a time attack there is no rival, and on a dry night the original writes this to address E0 in every update. That is the console's start-up chip, which cannot be written.
    if(race.night==1&&!race.wet)d.rival_layers=!d.outside_view;           // the rival's reflections (cars/car_drawn.h, layers) only when seen from inside the car
    d.stage.view_and_line_buttons();
    d.stage.publish_cars();
    const LightSwitch change=player_switch(race,d.lights_on,d.held,d.pressed);
    if(change!=LightSwitch::Leave)d.stage.lights(change==LightSwitch::On);
    if(over||race.challenger)d.stage.phase_done();
}

// ---- 4. Finish ------------------------------------------------------------------------------------------------------------------

namespace {
void note(FinishPhase& p,Notice what){p.has_notices=1;p.notice[p.notices++]=what;}

// The list is read from the end, so the course record is announced first and the personal best last.
template<class Record,class Time>void look_for_records(FinishStage& f,int time,int personal_best,const Record* best,const Record* by_car,Time time_of){
    if(f.has_card&&(personal_best==0||time<personal_best))note(f.phase,kPersonalBest);
    if(time<time_of(by_car[f.car_model]))note(f.phase,kCarRecord);
    if(time<time_of(best[0]))note(f.phase,kCourseRecord);
}

void keep_result(FinishStage& f){
    RaceProgress& race=f.race;
    if(has_rival(race)){f.stage.keep_result();return;}
    race.player_behind=0;
    f.stage.keep_result();
    if(!race.finished)return;
    constexpr int kLastCourse=5;
    if(race.mode==kTimeAttack)
        look_for_records(f,f.goal_time,f.personal_best[personal_best_slot(race.course_number,race.direction,race.wet)],
            f.records.best,f.records.by_car,[](const TimeRecord& r){return r.time;});
    else if(race.course_number==kLastCourse)                // the all-course attack is one time over four passes, Akagi to Irohazaka (2 to 5)
        look_for_records(f,f.attack_time+f.goal_time,f.personal_best[(race.wet+1)*19-1],
            f.attack_records.best,f.attack_records.by_car,[](const AttackRecord& r){return r.total.time;});
}

// GOAL for two seconds, then WIN or LOSE. When time ran out it is TIME UP, and that is all the story mode shows.
void pick_sign(FinishStage& f){
    RaceProgress& race=f.race;
    const bool first=f.phase.updates<f.goal_sign_updates;
    const Sign result=race.player_behind?kLostSign:kWonSign;
    switch(race.mode){
    case kVersusComputer:race.sign=!race.finished?kTimeUpSign:first?kGoalSign:result;break;
    case kVersusCabinet:                                    // the loser is told at once
        race.sign=race.finished?(race.player_behind?kLostSign:first?kGoalSign:kWonSign):(first?kTimeUpSign:result);break;
    case kTimeAttack:case kAllCourseAttack:
        if(!race.finished){race.sign=kTimeUpSign;break;}
        if(first||!f.phase.has_notices){race.sign=kGoalSign;break;}
        if(f.phase.updates%120==0&&f.phase.notices)race.notice=f.phase.notice[--f.phase.notices];      // a new one every two seconds
        if(f.has_card)race.sign=kRecordSign;
    }
}

void show_result(FinishStage& f){
    FinishPhase& p=f.phase;
    pick_sign(f);
    if(p.updates<f.goal_sign_updates){f.stage.find_both_places();f.stage.publish_cars();}
    else if(p.updates>f.longest||(f.start_pressed&&f.race.mode!=kVersusCabinet)){f.stage.phase_done();f.stage.stop_voice();}
    ++p.updates;
}
}   // namespace

void update_finish(FinishStage& f){
    if(f.race.challenger){                                  // cut short by another player: only wait for the car to stop
        if(f.player_shown.flags&0x4000){f.stage.race_not_under_way();f.stage.leave_race();}
        ++f.phase.updates;
    }else if(f.phase.result_kept)show_result(f);
    else keep_result(f);
    draw_views(f.race,f.outside_view,f.stage);
}

// Leaving the finish screen in an all-course attack. The time that is left goes with you to the next course.
void carry_over(RaceProgress& race,int time_limit,int goal_time,const AttackRecords& records,AttackTotals& totals){
    totals.time_left=time_limit;
    totals.time+=goal_time;
    // A mistake: a record holds four of these, one for each pass, but the original counts with the course number, and the passes are 2 to 5. So Akagi is compared with the time after the third pass, Akina with
    // the one after the fourth, and Happogahara and Irohazaka with words of the next record. Nothing on the race screen shows this total.
    totals.behind_record+=goal_time-reinterpret_cast<const std::int32_t*>(&records.best[0])[4+race.course_number];
    ++race.next_section;
    totals.unknown+=race.next_section;
}

// ---- 5. Fade-out ----------------------------------------------------------------------------------------------------------------

// Between the courses of an all-course attack there is no fade, unless time ran out. The picture effect that opens and closes with this phase (0C211C80; 0C05D120, 0C05D200) is then left out as well.
bool skip_fade(const RaceProgress& race){return race.mode==kAllCourseAttack&&race.course_number!=5&&race.outcome<=1;}
bool update_fade(const RaceProgress& race,std::int32_t& updates){
    if(skip_fade(race))return true;
    if(updates==0)updates=1;
    const bool done=updates==6;
    if(updates!=0)++updates;
    return done;
}
}   // namespace idas3
