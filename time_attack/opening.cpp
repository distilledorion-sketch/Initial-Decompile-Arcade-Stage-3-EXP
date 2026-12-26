#include "opening.h"

namespace idas3 {

void open_course_screen(CourseScreenStart& s,RaceSetup& setup,std::int32_t& clock,const LastCourse& last){
    clock=menu_time(20);
    s.fade=kFade;s.fading=1;
    s.phase=s.updates=s.question=s.asked=0;s.question_updates=30;
    s.show_again=1;s.out_of_time=0;
    const LastCourse start=setup.game_mode==kTwoCabinets?LastCourse{Myogi,0,0,0}:last;
    setup.course=start.course;setup.direction=start.direction;setup.night=start.night;setup.wet=start.wet;
    s.courses=9;s.place=0;
    for(int i=0;i<s.courses;++i)if(kCourseMenu[i]==setup.course){s.place=i;break;}
}

LessonStart open_lesson(std::uint32_t result_flags,LessonKind kind){
    if(result_flags&kGaveUp)return {false,0};
    return {true,menu_time(kind==LessonKind::Clean?20:15)};
}

OwnRankingStart open_own_ranking(int outcome,int place){
    const bool shown=!ran_out_of_time(outcome)&&place<10;
    return {shown,shown?place:0,0,90};
}

bool shows_password(std::uint32_t time,const std::uint32_t (&slowest)[2][10],int course,int wet){return time<slowest[wet][course];}

bool update_special_result(SpecialResult& r,Curtain& curtain,bool gone,bool start_pressed){
    constexpr int kStay=240;
    bool over=false;
    const auto close=[&]{if(curtain<=Curtain::Open)curtain=Curtain::Closing;};
    const auto next=[&]{++r.phase;r.updates=-1;};
    if(r.phase==0){if(curtain==Curtain::None||curtain==Curtain::Open||curtain==Curtain::Closed)next();}
    else if(r.phase==1){if(r.updates==kStay){next();close();}}
    else if(r.phase==2)over=curtain==Curtain::Closed&&gone;
    if(start_pressed&&r.phase==1){r.phase=2;close();}
    ++r.updates;
    return over;
}

bool update_password_page(PasswordPage& p,bool confirm,PageClock& clock){
    constexpr std::int32_t kFade=15,kLastPictures=4;
    switch(p.phase){
    case PasswordPage::Opening:
        --p.fade;
        if(confirm)p.phase=PasswordPage::Closing;           // straight back into the dark, without the clock ever starting
        else if(p.fade<0){p.fade=0;p.closing=0;p.phase=PasswordPage::Reading;}
        break;
    case PasswordPage::Reading:
        if(clock.tick()<=0||confirm){p.closing=1;p.phase=PasswordPage::Closing;}
        break;
    case PasswordPage::Closing:
        if(++p.fade>kFade){p.phase=PasswordPage::Closed;p.fade=kFade;p.pictures=0;}
        break;
    case PasswordPage::Closed:                              // five more pictures, all black
        return p.pictures>kLastPictures;
    }
    return false;
}
}   // namespace idas3
