#include "first_draft.h"

namespace idas3 {

bool update_text_screen(std::int32_t& updates,bool start){return ++updates>300||start;}

bool update_figure_screen(std::int32_t& updates,std::int32_t length,bool start){return ++updates==length||start;}
float figure_below(std::int32_t updates){return updates<60?static_cast<float>(60-updates)/60.0f*55.0f:0.0f;}

DraftAnswer update_question(DraftQuestion& q,bool wheel_is_right,bool start,bool no_when_late){
    q.shows_yes=q.yes;
    q.yes=!wheel_is_right;
    q.seconds=(q.updates_left+59)/60;
    --q.updates_left;
    DraftAnswer answer=start?q.yes?DraftAnswer::Yes:DraftAnswer::No:DraftAnswer::None;
    if(q.updates_left==0){                                  // also after START in the same update: the last word is NO
        if(no_when_late)q.yes=false;
        answer=q.yes?DraftAnswer::Yes:DraftAnswer::No;
    }
    return answer;
}
}   // namespace idas3
