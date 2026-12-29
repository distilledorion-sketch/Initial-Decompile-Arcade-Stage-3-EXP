#include "course_choice.h"

namespace idas3 {

void choose_course(RaceSetup& s,int course){
    if(s.course!=course)s.direction=s.night=s.wet=0;
    s.course=course;
}

// Some questions have only one answer. Happogahara is always raced at night, snowy Akina at night and in the wet, and the all-course attack
// (which the menu above does not offer) by day in the dry.
CourseQuestion next_question(CourseQuestion answered,RaceSetup& s){
    constexpr int kAllCourses=9;
    if(s.course==kAllCourses&&answered==CourseQuestion::Course){s.night=s.direction=s.wet=0;return CourseQuestion::Done;}
    if(s.course==AkinaSnow&&answered==CourseQuestion::Direction){s.night=s.wet=1;return CourseQuestion::Done;}
    if(s.course==Happogahara&&answered==CourseQuestion::Weather){s.night=1;return CourseQuestion::Done;}
    return static_cast<CourseQuestion>(static_cast<int>(answered)+1);
}
}   // namespace idas3
