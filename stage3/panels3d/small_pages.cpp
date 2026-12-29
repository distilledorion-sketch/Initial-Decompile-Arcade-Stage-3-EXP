#include "small_pages.h"

namespace idas3 {

std::uint32_t fade_colour(const PageFade& f){return static_cast<std::uint32_t>(static_cast<float>(f.updates)/static_cast<float>(kMenuFade)*255.0f)<<24;}

// ---- Choosing a course --------------------------------------------------------------------------------------------------------------------------
void draw_course_menu(CourseMenu& m,const ChosenRace& r,const PageFade& fade,CourseMenuScreen& screen){
    if(!m.stays)m.asked=m.next;
    int course=-1;
    switch(m.asked){
    case CourseMenu::Course:if(m.selected<=8)course=m.selected;break;               // the entry behind the last course is "back" (?)
    case CourseMenu::Direction:course=r.course;screen.direction(m.selected);break;
    case CourseMenu::Weather:course=r.course;screen.weather(m.selected);screen.direction(r.backwards);break;
    case CourseMenu::TimeOfDay:course=r.course;screen.time_of_day(m.selected);screen.weather(r.wet);screen.direction(r.backwards);break;
    }
    screen.course(course);
    screen.menu();
    if(fade.shown)screen.cover(fade_colour(fade));
}

bool best_times_for(const CourseMenu& m,const ChosenRace& r,const BestTimes& all,const BestTime* (&rows)[3]){
    constexpr int kSnow=8;
    int backwards=r.backwards,wet=r.wet;
    if(m.asked==CourseMenu::Direction){backwards=m.selected;wet=0;}
    else if(m.asked==CourseMenu::Weather)wet=m.selected;
    if(r.course==kSnow)wet=1;
    if(r.course<0||m.asked==CourseMenu::Course)return false;
    // A flag for the third row, "take the time in the rain if there is none in the dry", is worked out here too, but it always comes out as "no".
    for(int i=0;i<3;++i)rows[i]=&all.of[i][r.course][backwards][wet];
    return true;
}

// ---- Waiting, and two questions about the card --------------------------------------------------------------------------------------------------
void draw_waiting_for_other(const PageFade& fade,int loading_picture,WaitingScreen& screen){
    if(fade.shown)screen.cover(fade_colour(fade));
    screen.background(0);screen.background(1);
    screen.message();
    screen.loading_picture(loading_picture);                // what the game shows while it loads, 0C320034
}

void draw_card_question(const CardQuestion& q,CardQuestionScreen& screen){
    constexpr auto kSet=static_cast<ModelSet>(18);          // v3sS10conf
    constexpr int kLastPage=4;
    screen.start();
    screen.cover();
    screen.card(-0.32f);                                    // all of it stands lower than on the pages of the card reader
    screen.model({kSet,0x1b},Placement{}.moved(0,-0.48f));
    screen.page_name(q.page==q.pages-1?kLastPage:q.page,-0.32f);                    // the last page has the same name however many there are
    screen.model({kSharedParts,0x14},{});
    screen.model({kSet,0x1c},{});
    if(q.renewed&&q.step==1&&q.new_card==1)screen.inspection_done_sign();
}
}   // namespace idas3
