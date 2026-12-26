#include "first_screens.h"

namespace idas3 {

bool update_warning(Warning& w,std::uint32_t country,std::uint32_t& mark){
    const bool time_left=w.updates<w.length;
    ++w.updates;
    if(time_left&&country==0&&mark!=kWarningShown)return false;
    mark=kWarningShown;
    return true;
}

static std::int32_t part_of_fade(std::int32_t updates){
    return static_cast<std::int32_t>(static_cast<float>(updates)/static_cast<float>(kTitleFade)*255.0f);
}
static void go_to(FirstTitle& t,FirstTitle::Phase next){t.phase=next;t.updates=0;}

// Somebody plays on the other cabinet, or it is somewhere else in the show: no reason to wait.
// The original looks at the memory at address 0 if there is no other cabinet. Whatever is there, it is not "TL1", so it works.
static bool is_waiting_here(const CabinetState* other){return other&&!other->taking_part&&other->step>>8==kOnFirstTitle;}

FirstTitlePicture update_first_title(FirstTitle& t,bool loaded,FirstTitleLink& link){
    std::int32_t darkness=0;bool finished=false;
    switch(t.phase){
    case FirstTitle::FadingIn:
        if(t.updates<=kTitleFade)darkness=255-part_of_fade(t.updates);
        if(t.updates==kTitleFade)go_to(t,FirstTitle::Loading);
        break;
    case FirstTitle::Loading:
        if(loaded)go_to(t,FirstTitle::Meeting);
        break;
    case FirstTitle::Meeting:
        link.tell(kTitleLoaded);
        if(!is_waiting_here(link.other))go_to(t,FirstTitle::FadingOut);
        else if(link.step_of_other()==kTitleLoaded)go_to(t,FirstTitle::Leaving);
        break;
    case FirstTitle::Leaving:                               // both have loaded. The master gives the start for both
        if(link.master)link.tell(kTitleGo);
        if(!is_waiting_here(link.other))go_to(t,FirstTitle::FadingOut);
        if(link.step_of_master()==kTitleGo)go_to(t,static_cast<FirstTitle::Phase>(t.phase+1));
        break;                                              // both in one update: the phase becomes 5, which does not exist, and the original stops there for good, see the README
    case FirstTitle::FadingOut:
        darkness=t.updates>kTitleFade?255:part_of_fade(t.updates);
        finished=t.updates==kTitleFade;
        break;
    }
    ++t.updates;
    return {darkness,finished};
}
}   // namespace idas3
