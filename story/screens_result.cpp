#include "screens_result.h"
#include <algorithm>

namespace idas3 {
namespace {
constexpr int kFadeTime=30,kCountTime=60,kWaitTime=300;
enum {FadingIn,Counting,Waiting,Shopping,FadingOut};
void enter(ResultScreen& s,int phase){s.phase=phase;s.updates=-1;}          // the update ends by adding one

void check_goal(ResultWork& w){if(w.shown.points>=w.screen.goal)w.shown.goal_reached=1;}

void count(ResultWork& w){
    ResultScreen& s=w.screen;
    w.shown.points=std::min(s.points_before+s.earned*s.updates/kCountTime,kMostPoints);
    check_goal(w);
    if(s.updates%3==0)w.out.sound(5);
    if(w.shown.special&&s.updates==30)w.out.sound(14);
    if(s.updates==kCountTime)enter(s,Waiting);
}

void serve(ResultWork& w){
    ResultScreen& s=w.screen;
    constexpr int kTurnBack=60,kDone=6;
    if(!w.has_shop){enter(s,FadingOut);return;}
    switch(w.out.shop()){
    case kFitStep:w.out.sound(kDone);w.out.fit_step();s.turn_back=kTurnBack;break;
    case kRaiseEngine:w.out.sound(kDone);w.out.raise_engine();break;
    case kBuyPart:w.out.sound(kDone);w.out.buy_part();s.turn_back=kTurnBack;w.out.next_part();break;
    case kDeclinePart:                                      // the next visit offers another part; the one you already wear is passed over
        w.out.next_part();
        if(w.parts.offer==w.parts.fitted[Wheels])w.out.next_part();
        break;
    case kShowPart:w.out.show_part(true);break;
    case kTakePartOff:w.out.show_part(false);break;
    case kCountMoney:if(s.updates%3==0)w.out.sound(5);break;
    case kLookAtPart:
        if(!s.part_in_view){
            s.part_in_view=1;w.out.look_at_part();
            if(!s.finished_view&&(w.flags&kCourseFinished)){w.out.stay();s.finished_view=1;}
        }
        w.out.sound(11);
        break;
    case kTextSound:w.out.sound(12);break;
    case kNextGoalSound:w.out.sound(13);break;
    case kShopCloses:enter(s,FadingOut);break;
    default:break;
    }
}
}   // namespace

// A second to count, five to look, then the shop if it is open. START skips the counting and most of the wait.
void fill_section_times(SectionTimes& s,std::int32_t& fewer_sections,const RaceTimes& times,int course,int outcome,float gap,bool two_cabinets){
    s.outcome=outcome;s.gap=gap;
    s.sections=course==Myogi?3:course==Usui?2:4;
    fewer_sections=course==Myogi||course==Usui;
    int before=0;
    for(int i=0;i<s.sections-1;++i){
        const bool crossed=i<times.checkpoints;
        s.section[i]=crossed?times.checkpoint[i]-before:0;
        if(crossed)before=times.checkpoint[i];
    }
    const bool shown=outcome<=(two_cabinets?0:1);
    s.section[s.sections-1]=shown?times.goal-before:0;
    s.total=shown?times.goal:0;
}
bool result_has_music(int game_mode,std::uint32_t result_flags){
    return game_mode!=kTimeAttackMode||(result_flags&kGaveUp);
}
Banked bank_points(ShownPoints& shown,std::int32_t total,bool lost_points,std::int32_t& bank){
    const std::int32_t earned=lost_points?-total:total,before=shown.points-earned;       // the sheet comes with the new sum
    shown.points=before;shown.goal_reached=shown.special=0;
    bank=std::min(before+earned,kMostPoints);
    return {earned,before};
}

void update_result_screen(ResultWork& w,bool start_pressed){
    ResultScreen& s=w.screen;
    switch(s.phase){
    case FadingIn:if(s.updates==kFadeTime)enter(s,Counting);break;
    case Counting:count(w);break;
    case Waiting:
        w.shown.points=w.bank;
        if(s.updates==kWaitTime){
            if(w.has_shop){enter(s,Shopping);s.shop_open=1;}
            else enter(s,FadingOut);
        }
        break;
    case Shopping:serve(w);break;
    case FadingOut:if(s.updates==kFadeTime+3){w.out.leave();enter(s,FadingIn);}break;
    }
    if(s.turn_back!=0&&--s.turn_back==0){w.out.look_at_car();s.part_in_view=0;}
    if(start_pressed){
        if(s.phase<=Counting){w.shown.points=w.bank;check_goal(w);s.phase=Waiting;s.updates=kWaitTime-60;}
        else if(s.phase==Waiting)s.updates=kWaitTime-1;
    }
    ++s.updates;
}

// The part is on the car while "buy" is selected. If the clock runs out it is not bought.
void open_part_counter(PartCounterWork& w){
    w.counter={0,0};w.money=w.bank;
    w.dial.selected=1;lay_out_dial(w.dial,1);
    w.choice=-1;w.clock=kCarTime;
}
ShopEvent update_part_counter(PartCounterWork& w,float wheel,bool confirm){
    enum {Choosing,Bought,Pause,Paying,LastPause,Closed};
    PartCounter& c=w.counter;
    const auto go=[&](int phase){c.phase=phase;c.updates=0;};
    ShopEvent event=kNoEvent;
    switch(c.phase){
    case Choosing:{
        run_menu_clock(w.clock);
        const int before=w.choice;
        w.choice=turn_dial(w.dial,wheel);
        if(w.choice!=before){w.out.sound(kMoveSound);event=w.choice?kTakePartOff:kShowPart;}
        if(confirm&&w.choice==0){w.money_before=w.money;go(Bought);event=kLookAtPart;}
        else if(confirm||w.clock==0){go(Closed);event=kDeclinePart;}
        break;}
    case Bought:case Pause:case LastPause:
        if(c.updates>60){if(c.phase==Bought)event=kBuyPart;go(c.phase+1);}
        break;
    case Paying:
        w.money=w.money_before-w.price*c.updates/kCountTime;
        if(c.updates>=kCountTime){w.money=w.bank;go(LastPause);}
        event=kCountMoney;
        break;
    case Closed:event=kShopCloses;break;
    }
    ++c.updates;
    return event;
}
}   // namespace idas3
