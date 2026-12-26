#include "screens_lesson.h"
#include "rivals.h"

namespace idas3 {

LessonKind lesson_kind(const Run& r,const LessonLimits& l){
    if(r.out_of_time)return LessonKind::OutOfTime;
    return r.mistakes>l.mistakes?LessonKind::Mistakes:LessonKind::Clean;
}

int worst_section(const Run& r){
    int worst=0,most=0;
    for(int i=0;i<r.sections;++i){
        const int lost=r.now.section[i]-r.best.section[i];
        if(lost>most){most=lost;worst=i;}
    }
    return worst;
}

namespace {
// The first fault that applies is the one you hear about.
Lesson technique_lesson(const Run& r,const DriveReport& d,const LessonLimits& l){
    const bool too_short_for_sixth=r.course==Happogahara||r.course==Irohazaka||r.course==Shomaru;
    if(!too_short_for_sixth&&r.six_speeds&&r.manual&&!d.reached_top_gear)return Lesson::UseSixGears;
    // Lesson::Downshift is written, but its condition is never true.
    if(l.steering>d.largest_steering_change)return Lesson::TurnFaster;
    if(100.0f-(d.average_accelerator+d.average_brake)*100.0f>l.most_coasting)return Lesson::KeepFootDown;
    if(d.wall_hits>l.wall_hits)return Lesson::AvoidWalls;
    if(l.least_braking>d.average_brake*100.0f)return Lesson::BrakeMore;
    if(d.average_brake*100.0f>l.most_braking)return Lesson::BrakeLess;
    return Lesson::TryAnotherCourse;
}
}   // namespace

Advice choose_lesson(const Run& r,const DriveReport& d,const LessonLimits& l,RandomNumber& random){
    constexpr float kSecond=6000;
    switch(lesson_kind(r,l)){
    case LessonKind::OutOfTime:return {technique_lesson(r,d,l),0};
    case LessonKind::Mistakes:
        if(d.wall_hits>=l.wall_hits_finished)return {Lesson::BrakeBeforeWalls,0};
        if(r.has_best)return {Lesson::OneBadSection,worst_section(r)};
        return {d.gutter_runs>0?Lesson::GutterTooTight:Lesson::BrakeBeforeWalls,0};
    default:break;
    }
    if(!r.has_best||r.best.total>r.now.total)return {static_cast<Lesson>(200+random.next()%2),0};            // a new best time, or the first one
    if(static_cast<float>(r.now.total-r.best.total)/kSecond<0.5f)return {static_cast<Lesson>(202+random.next()%3),0};
    return {Lesson::OneBadSectionClean,worst_section(r)};
}
}   // namespace idas3
