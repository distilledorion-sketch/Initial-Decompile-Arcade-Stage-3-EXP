#include "opening.h"
#include <algorithm>

namespace idas3 {

void open_maker_menu(MakerMenu& m,int maker,const std::int32_t* position_of,const SecretCode& code){
    m.updates=0;m.phase=0;m.fading=1;m.fade=kShortFadeIn;
    m.position=position_of[maker];
    m.out_of_time=0;
    m.code_open=1;m.code_matched=0;
    if(!code.found)code.unknown_a=code.unknown_b=-1;                         // nothing found reads these two; the code makes them 4 and 2
}

void open_transmission_menu(TransmissionMenu& m,std::int32_t& clock,int manual){
    clock=menu_time(10);
    m.updates=m.leave=m.phase=0;m.fade=kLongFade;m.fading=1;m.confirmed=0;
    m.choice=manual;m.out_of_time=0;
}

void open_tuning_course_menu(TuningCourseMenu& m,std::int32_t& clock,std::uint8_t& out_of_time,int car,int course,bool changing_course,int courses,const std::int32_t* rival_with_car){
    clock=menu_time(20);
    m.shown=m.phase=0;m.fade=m.leave=kShortFadeIn;m.fading=1;
    m.course=course;m.previous=changing_course?course:-1;
    m.car=car;m.courses=courses;
    m.default_display=static_cast<std::uint32_t>(car==SilviaS15?-1:rival_with_car[car]);
    m.updates_here=m.updates=0;out_of_time=0;
}

void open_colour_menu(ColourMenu& m,std::int32_t& clock,int colour){
    clock=menu_time(40);
    m.updates=m.held=m.phase=0;m.unknown_476=0;m.fade=kLongFade;m.closing=1;
    m.answer=0;m.chosen=m.original=colour;
    m.unknown_532=1;m.time_up=0;
}

// Somebody who only changes his name finds the old one typed already and the cursor on "end": confirming once keeps it.
int open_name_entry(NameEntry& n,NameFades& f,std::int32_t& clock,const std::int32_t* old_name,int old_length,bool changing_name){
    clock=menu_time(60);
    n.count=changing_name?old_length:0;
    if(changing_name)for(int i=0;i<kLongestName;++i)n.letters[i]={i<old_length?old_name[i]:kSpaceLetter,0};
    n.done=n.phase=0;
    n.page=2;                                               // Latin letters
    n.out_of_time=0;
    f.updates=0;f.fade=kLongFade;f.unknown_584=f.unknown_592=0;f.fading=1;
    return changing_name?kEndKey:0;
}

// The only one that lets the clock run on if there is enough left.
void open_save_screen(SaveScreen& s,std::int32_t& clock){
    s.updates=0;s.step=0;s.fade=kLongFade;s.fading=1;s.out_of_time=0;
    clock=std::max(clock,menu_time(10));
}

int open_mode_menu(ModeMenu& m,std::int32_t& clock,const std::int32_t* best_time,const std::int32_t* bunta_level){
    clock=menu_time(15);
    m.updates=m.phase=0;m.fade=kLongFade;m.fading=1;m.confirmed=0;
    m.choice=kStory;m.out_of_time=0;
    m.too_few_points=m.too_few_points_updates=m.no_card=m.no_card_updates=0;
    m.has_a_time=std::any_of(best_time,best_time+36,[](std::int32_t t){return t!=0;});
    const int lowest=*std::min_element(bunta_level,bunta_level+8);
    return lowest>=20?4000:lowest>=10?2000:1000;
}

void open_course_menu(CourseMenu& m,CourseMenuStart& s,std::int32_t& clock,int game_mode){
    clock=menu_time(20);
    m.updates=m.phase=0;m.fade=kLongFade;m.fading=1;
    m.selected=0;
    s={game_mode==kTimeAttackMode,0,0};
    m.courses=9+s.time_attack;
}
}   // namespace idas3
