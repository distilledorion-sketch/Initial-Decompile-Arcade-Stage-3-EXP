#include "opening.h"

namespace idas3 {

std::int32_t question_clock(const TestMenu& menu){return (menu.word_12>>6&3)==1?3*kMenuSecond-1:menu_time(15);}

void open_waiting_page(WaitingCar& car,SlidingWord& words,std::int32_t& clock,const WaitingControls& in){
    constexpr float kPi=3.14159274f;
    clock=menu_time(15);
    words={{0,1},{0,13}};
    const auto pedal=[](std::uint8_t raw){return static_cast<float>(raw)/255.0f;};
    float turn=(pedal(in.wheel)-0.5f)*kPi;turn+=turn;turn+=turn;             // a full turn either way
    car.turn_wanted=car.turn=turn;
    car.tilt_wanted=car.tilt=kPi/64.0f;                                      // 2.8 degrees, half of what the lever at rest asks for
    car.depth_wanted=car.depth=-4.5f-(1.0f-pedal(in.accelerator))*1.5f;
}

bool update_wait_for_him(WaitKind kind,WaitForHim& w,WaitingPage page,std::uint32_t his_step){
    if(kind==WaitKind::Waiting)page.buying_card=his_step==step_name("CARD");
    const int at_least=kind==WaitKind::EnemyInfo?180:30;
    if(!w.called&&w.updates>=at_least&&his_step==step_name("CNFM")){page.phase=3;page.fading=1;w.called=1;}
    ++w.updates;
    return page.phase==4;
}

bool update_confirm(ComingRacePage& page,std::int32_t& closing,bool both_here,ConfirmHost& host){
    constexpr int kThreeSeconds=180;
    host.draw();
    if(!both_here){host.restart_timer(kThreeSeconds);return false;}
    if(!closing&&host.time_left()==0){
        host.settle_music();
        page.phase=2;page.fading=1;closing=1;
    }
    return page.phase==3;
}

void update_confirm_page(ComingRacePage& page,ConfirmPageHost& host){
    if(page.phase==0){if(--page.fade<0){page.fade=0;page.fading=0;++page.phase;}}
    else if(page.phase==2&&++page.fade>kFade){page.fade=kFade;host.stop_tune();++page.phase;}
    host.draw();
    ++page.updates;
}

ContinueStep first_continue_step(bool won){return won?ContinueStep::Opening:ContinueStep::OtherChoosing;}
}   // namespace idas3
