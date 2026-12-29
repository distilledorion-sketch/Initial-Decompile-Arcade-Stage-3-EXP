#include "selection_colour.h"

namespace idas3 {
int update_colour_menu(ColourMenuWork& w,const MenuInput& in){
    enum Phase {FadingIn,Choosing,Confirming,FadingOut,OutOfTime};
    ColourMenu& m=w.menu;
    constexpr int kLeast=menu_time(5);
    int paint=-1;bool close=false;
    const auto run_clock=[&]{run_menu_clock(w.clock);if(w.clock==0)m.time_up=1;};
    switch(m.phase){
    case FadingIn:
        if(--m.fade<0){m.fade=0;m.closing=0;++m.phase;}
        break;
    case Choosing:
        run_clock();
        if(m.lever!=0&&in.shift!=0){
            int c=w.colour+in.shift;
            if(c>=w.colours)c=0;
            if(c<0)c=w.colours-1;
            m.chosen=c;paint=c;
        }
        if(!in.confirm&&!m.time_up)break;
        w.out.sound(kConfirmSound);
        if(w.clock>=kLeast)++m.phase;
        else{m.held=0;m.phase=OutOfTime;}                    // less than five seconds left: no question any more
        break;
    case Confirming:{
        run_clock();
        const int answer=turn_dial(w.dial,in.wheel);
        if(m.answer!=answer){w.out.sound(kMoveSound);m.answer=answer;paint=answer==0?m.chosen:m.original;}
        if(!in.confirm&&!m.time_up)break;
        if(m.answer==0){w.out.sound(kConfirmSound);close=true;}
        else{                                                // no: back to the colours, with at least five seconds
            w.out.sound(kRefusedSound);
            if(w.clock<kLeast)w.clock=kLeast;
            m.answer=0;m.phase=Choosing;m.chosen=m.original;m.time_up=0;
        }
        break;}
    case FadingOut:
        if(++m.fade>kFade){
            m.fade=kFade;
            if(m.held++>3){w.done=1;w.route=(w.changing_course?w.next_menu_if_changing:w.next_menu)<<16|4;}
        }
        break;
    case OutOfTime:if(++m.held>180)close=true;break;
    }
    if(paint>=0)w.colour=paint;
    if(close){m.held=0;m.closing=1;m.phase=FadingOut;}
    ++m.updates;
    return paint;
}
}   // namespace idas3
