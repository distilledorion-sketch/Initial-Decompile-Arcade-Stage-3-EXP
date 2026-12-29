#include "counter.h"

namespace idas3 {

namespace {
constexpr std::uint32_t kGoodCard=1,kNewCard=2,kNoCardWanted=4;             // in the flags
bool coin(std::int32_t event){return event==1||event==2;}

bool faded_in(std::int32_t& fade,std::int32_t& fading){
    if(--fade>=0)return false;
    fade=0;fading=0;
    return true;
}
bool faded_out(std::int32_t& fade){
    if(++fade<=kScreenFade)return false;
    fade=kScreenFade;
    return true;
}
// Every message of the card reader is answered by holding START and VIEW CHANGE together.
bool try_again(Counter& c,const CounterInput& in){
    if(!c.message()||!in.start_and_view_held)return false;
    c.forget_fault();
    return true;
}
}   // namespace

// ---- Buying a card -------------------------------------------------------------------------------------------------------------------

// With coins there is no button for "yes": as soon as enough credits are in the machine, the card is bought. Credits left over from before count.
void update_buy_screen(BuyScreen& s,CounterWork& w,std::int32_t& player_number,const CounterInput& in){
    Counter& c=w.counter;
    c.ask_price();
    switch(s.step){
    case BuyStep::FadeIn:
        s.coins_missing=c.coins_missing();
        if(faded_in(s.fade,s.fading))s.step=BuyStep::Question;
        break;
    case BuyStep::Question:
        s.coins_missing=c.coins_missing();
        run_menu_clock(w.clock);
        if(coin(in.event))w.clock=kTwentySeconds;
        if(in.start||w.clock==0){
            c.sound(7,1);
            s.step=BuyStep::FadeOut;s.fading=1;w.flags|=kNoCardWanted;
        }else if(!s.sold_out&&(c.free_play()?in.view:c.pay()))s.bought=1;
        if(s.bought){
            s.updates=0;
            if(c.has_reader())s.step=BuyStep::Making;
            else{w.flags|=kNewCard;s.fading=1;s.step=BuyStep::FadeOut;}
        }
        ++s.updates;
        break;
    case BuyStep::Making:
        if(c.first_save()){
            s.updates=0;s.step=BuyStep::Done;
            c.sound(1,1);
            w.flags|=kNewCard|kBlankFront;
            player_number=c.random()%1000;
        }
        if(c.message()){
            const Problem problem=c.problem();
            if(!s.message_seen)s.message_seen=1;
            if(in.start_and_view_held){
                c.forget_fault();c.start_over();
                if(problem==Problem::Jam)s.step=BuyStep::TryAgain;
            }
        }
        break;
    case BuyStep::Done:if(s.updates++>120){s.updates=0;s.step=BuyStep::FadeOut;s.fading=1;}break;
    case BuyStep::FadeOut:if(faded_out(s.fade))s.step=BuyStep::Leave;break;
    case BuyStep::Leave:if(s.leaving++>3){w.clock=kThirtySeconds;w.next=kNextStep;}break;                       // to the makers, with or without a card
    case BuyStep::TryAgain:if(c.give_card_back(true)){s.step=BuyStep::Making;c.start_over();}break;
    }
}

// ---- Replacing a card ----------------------------------------------------------------------------------------------------------------

namespace {
// What has to be done again depends on where the machine got stuck.
void retry(ReplaceScreen& s,ReplaceWork& w,const CounterInput& in){
    Counter& c=w.common.counter;
    if(!c.message()||!in.start_and_view_held)return;
    s.failed_step=w.failed_step;
    c.forget_fault();
    switch(s.failed_step){
    case 0:case 8:c.look();c.start_over();break;
    case 3:c.look();c.go_to_step(10);break;
    case 14:c.look();c.go_to_step(4);break;
    default:c.start_over();s.step=ReplaceStep::TryAgain;
    }
}

void leave(ReplaceKind kind,const ReplaceScreen& s,ReplaceWork& w){
    CounterWork& common=w.common;Counter& c=common.counter;
    if(s.updates<=3)return;
    if(!s.bought){                                          // no new card: play like somebody without one
        c.forget_player();
        common.clock=kThirtySeconds;common.next=kNextStep;
        return;
    }
    if(kind==ReplaceKind::OldVersion){common.next=jump_to(w.next_menu);return;}
    common.clock=kCarTime;
    common.next=jump_to(common.flags&kChooseColour?w.colour_menu:w.next_menu);
    int number=0;
    for(int i=0;i<w.cars_of_maker;++i)if(c.car_of_maker(w.maker,i)==w.car){number=i;break;}
    c.choose_car(w.maker,number);                           // the car menu will open on the card's car
}
}   // namespace

void update_replace_screen(ReplaceKind kind,ReplaceScreen& s,ReplaceWork& w,const CounterInput& in){
    CounterWork& common=w.common;Counter& c=common.counter;
    const bool used_up=kind==ReplaceKind::UsedUp;
    if(used_up)c.ask_price();
    const auto go=[&](ReplaceStep step){s.step=step;s.updates=0;};
    switch(s.step){
    case ReplaceStep::FadeIn:
        s.coins_missing=c.coins_missing();
        if(faded_in(s.fade,s.fading))go(ReplaceStep::Message);
        if(!used_up)break;
        [[fallthrough]];                                    // a slip: the accelerator during the fade stops it half way, and the picture stays dark
    case ReplaceStep::Message:                              // "your card is used up": 13 seconds or the accelerator
        if(s.updates>800||in.accelerator)go(w.box_empty?ReplaceStep::SoldOut:s.step==ReplaceStep::FadeIn?ReplaceStep::Message:ReplaceStep::Question);
        break;
    case ReplaceStep::Question:
        s.coins_missing=c.coins_missing();
        run_menu_clock(common.clock);
        if(in.event==1)common.clock=kTwentySeconds;         // a coin in the second slot is forgotten here
        if(common.clock==0||in.start)go(ReplaceStep::GiveBack);
        else if(c.free_play()?in.view:c.pay()){s.bought=1;go(ReplaceStep::Bought);}
        break;
    case ReplaceStep::Bought:
        if(s.updates>(used_up?120:30)||in.accelerator||in.start){
            go(ReplaceStep::Making);
            common.flags=(common.flags&~kGoodCard)|kNewCard|kBlankFront|kRetired;
        }
        break;
    case ReplaceStep::Making:
        if(used_up?c.replace_card():c.replace_old_version()){go(ReplaceStep::FadeOut);s.fading=1;}
        retry(s,w,in);
        break;
    case ReplaceStep::GiveBack:
        if(c.give_card_back(false))go(ReplaceStep::GaveBack);
        if(try_again(c,in))c.start_over();
        break;
    case ReplaceStep::GaveBack:if(s.updates>120){go(ReplaceStep::CloseReader);c.start_over();}break;
    case ReplaceStep::CloseReader:
        if(c.go_on_without_card()){s.fading=1;s.step=ReplaceStep::FadeOut;}
        if(try_again(c,in))c.start_over();
        break;
    case ReplaceStep::FadeOut:if(faded_out(s.fade))go(ReplaceStep::Leave);break;
    case ReplaceStep::Leave:leave(kind,s,w);break;
    case ReplaceStep::TryAgain:
        if(c.give_card_back(true)){
            if(s.failed_step==0||(used_up&&s.failed_step==8))c.start_over();else c.go_to_step(4);
            s.step=ReplaceStep::Making;
        }else if(try_again(c,in))c.start_over();
        break;
    case ReplaceStep::SoldOut:if(s.updates>160)go(ReplaceStep::GiveBack);break;
    }
    ++s.updates;
}

// ---- What is on the card -------------------------------------------------------------------------------------------------------------

bool update_check_screen(CheckScreen& s,std::int32_t& clock,bool confirm,bool next_page,int fade_updates,Counter& counter){
    if((s.page==kSettingsPage&&s.editing)||!s.may_leave)confirm=false;
    switch(s.step){
    case 0:if(faded_in(s.fade,s.fading))s.step=1;break;
    case 1:
        run_menu_clock(clock);
        if(confirm||clock==0){
            if(confirm)counter.sound(7,1);
            s.fading=1;s.step=2;
        }else if(next_page&&++s.page>=kCheckPages)s.page=0;
        break;
    case 2:if(++s.fade>fade_updates){s.fade=fade_updates;return true;}break;
    default:break;
    }
    return false;
}

namespace {
void keep(SettingsPage& s,std::uint8_t (&options)[7]){
    constexpr CardOption kLines[kSettings]={kMusicSet,kNavigator,kSteering,kTimeDisplay,kMayGiveUp};
    s.kept[s.line]=s.draft[s.line];
    for(int i=0;i<kSettings;++i)options[kLines[i]]=static_cast<std::uint8_t>(s.kept[i]);
}
void move_line(SettingsPage& s,int lever){                  // off either end: back to the top, and out of the list
    s.line-=lever;
    if(s.line<0||s.line>=kSettings){s.line=0;s.editing=Editing::No;}
}
}   // namespace

void update_settings_page(SettingsPage& s,int page,const CounterInput& in,std::uint8_t (&options)[7],SettingWheel& wheel,Counter& counter){
    if(in.view){keep(s,options);s.line=0;s.editing=Editing::No;}                            // turning the page keeps what was being changed
    if(page!=kSettingsPage)return;
    if(in.lever)switch(s.editing){
    case Editing::No:s.editing=Editing::ChoosingLine;if(in.lever==1)s.line=kSettings-1;break;
    case Editing::ChoosingLine:counter.sound(7,1);move_line(s,in.lever);break;
    case Editing::ChangingValue:counter.sound(7,1);keep(s,options);s.editing=Editing::ChoosingLine;move_line(s,in.lever);break;
    }
    const bool confirm=in.accelerator||in.start;
    if(s.editing==Editing::ChoosingLine){if(confirm)s.editing=Editing::ChangingValue;}
    else if(s.editing==Editing::ChangingValue){
        const int value=wheel.value(s.line);
        if(value!=s.shown)counter.sound(kMoveSound,1);
        s.shown=s.draft[s.line]=value;
        if(confirm){s.editing=Editing::ChoosingLine;keep(s,options);}
        if(in.brake){
            s.editing=Editing::ChoosingLine;
            for(int i=0;i<kSettings;++i)s.draft[i]=s.kept[i];
        }
    }
}

void update_renewed_check(RenewedCheck& s,bool& may_leave,int renewal,int failed_step,const CounterInput& in,Counter& counter){
    constexpr int kUsedUp=1,kFromOldGame=2,kStuck=8;
    switch(s.step){
    case 0:                                                 // the machine is still writing: nobody leaves
        may_leave=false;
        if(renewal==kFromOldGame||(renewal==kUsedUp&&counter.renew_in_place()))s.step=1;
        if(try_again(counter,in)){
            if(failed_step==0){counter.look();counter.start_over();}
            else{counter.start_over();s.step=kStuck;}       // it gives up here: only the clock ends the screen now
        }
        break;
    case 1:
        if(renewal!=kUsedUp){may_leave=true;break;}
        if(++s.updates>150)s.step=2;
        if(s.updates>60)may_leave=true;
        break;
    case 2:may_leave=true;break;
    default:break;
    }
}

// ---- Left over: a card after the race --------------------------------------------------------------------------------------------------

void update_save_screen(SaveScreen& s,CounterWork& w,std::uint32_t name_menu,const CounterInput& in){
    constexpr std::uint32_t kLastMenu=32;                   // (?) in the flags: the selection ends here
    const bool confirm=in.accelerator||in.start,back=in.brake||in.view;
    switch(s.step){
    case 0:if(faded_in(s.fade,s.fading))s.step=1;break;
    case 1:
        run_menu_clock(w.clock);
        if(w.clock==0)s.out_of_time=1;
        if(confirm||s.out_of_time){s.fading=1;s.step=2;}
        else if(back&&!(w.flags&kNoWayBack)){s.fading=1;s.step=4;}                          // another name after all
        break;
    case 2:if(faded_out(s.fade))s.step=3;break;
    case 3:if(w.flags&kLastMenu)w.next=kSelectionDone;else w.next|=kNextMenu;break;
    case 4:if(faded_out(s.fade))w.next=jump_to(name_menu);break;
    }
    ++s.updates;
}

void update_card_box(BoxStep& step,bool box_empty,CardBox& box,Counter& counter){
    const int answer=box.answer();
    constexpr int kDone=0,kFailed=3;
    switch(step){
    case BoxStep::Start:step=!counter.has_reader()?BoxStep::Menus:box.take_new_card()?BoxStep::TakingCard:BoxStep::Empty;break;
    case BoxStep::TakingCard:
        if(answer==kFailed)step=BoxStep::Jammed;
        else if(answer==kDone){step=BoxStep::Menus;counter.sound(1,1);}
        break;
    case BoxStep::Menus:box.run_menus();break;
    case BoxStep::Empty:
        box.show(step);
        if(answer==kDone){if(box_empty)counter.look();else step=BoxStep::Start;}
        break;
    case BoxStep::Jammed:
        box.show(step);
        if(answer==kFailed){counter.forget_fault();counter.look();}
        else if(answer==kDone){if(box.reader_is_empty())step=BoxStep::Start;else counter.look();}
        break;
    }
}

// ---- The cleaning card -----------------------------------------------------------------------------------------------------------------

bool clean_reader(CardDesk& d,std::int32_t& state,CleaningReader& r){
    const int answer=r.answer();
    switch(d.step){
    case 0:
        if(r.shutter()==Shutter::Closed){d.step=2;d.display=8;r.open_shutter();}
        else if(r.shutter()==Shutter::Open)d.step=2;
        return false;
    case 2:
        if(answer==0){d.step=5;r.clean();d.display=kCleaning;}
        return false;
    case 5:
        state=r.waiting_for_card()?kInsertCard:kCleaningNow;
        if(answer==0||answer==2){d.step=4;d.display=kGetCard;state=kTakeCard;r.look();}
        return false;
    case 4:                                                 // nothing goes on until the cleaning card has been taken away
        if(answer!=0)return false;
        if(r.empty())d.step=19;else r.look();
        return false;
    case 19:d.display=kNoText;state=kCleaned;return true;
    case 20:d.display=9;return true;
    default:return false;
    }
}
int turn_wheel_value(WheelValueInMemory& w,float& slide,float wheel){
    if(w.moves==0){
        const float turned=wheel<0?-wheel:wheel;
        if(!(turned>w.dead_zone))return w.value;
        const float wanted=(turned-w.dead_zone)*w.per_turn;
        const float speed=!(wanted>w.slowest)?(!(w.slowest>w.fastest)?w.slowest:w.fastest):(wanted>w.fastest?w.fastest:wanted);
        bool stepped=true;
        if(!(wheel>0.0f)){
            if(w.value-1>=w.lowest)--w.value;
            else if(w.goes_round)w.value=w.highest;
            else stepped=false;
        }else{
            if(w.value+1<=w.highest)++w.value;
            else if(w.goes_round)w.value=w.lowest;
            else stepped=false;
        }
        if(stepped){slide=1.0f;w.speed=-speed;w.moves=1;}
        return w.value;
    }
    if(w.moves!=1)return w.value;
    const float faster=w.speed+w.slowing,now=slide+faster;
    w.speed=faster;slide=now;
    if(!(now>0.0f)||!(0.0f>w.speed)){w.speed=0;slide=0;w.moves=0;}
    return w.value;
}
}   // namespace idas3
