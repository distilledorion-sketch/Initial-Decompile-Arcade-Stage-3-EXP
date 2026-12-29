#include "selection.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

// ---- What all menus share --------------------------------------------------------------------------------------------------

void start_pedals(Pedals& p,const std::uint8_t (&raw)[3]){
    for(int i=0;i<3;++i){p.now[i]=p.before[i]=raw[i];p.down[i]=raw[i]>80;}
}
bool pressed(Pedals& p,int which){
    constexpr int kDown=80,kUp=48;
    if(!p.down[which]){
        if(p.now[which]<=kDown)return false;
        p.down[which]=1;return true;
    }
    if(p.now[which]<=kUp)p.down[which]=0;
    return false;
}

// The reading is stretched by a fifth: full lock lies a tenth beyond 0 and 1.
float wheel_position(std::uint8_t raw,std::int32_t centre){
    const float turned=static_cast<float>(raw)/255.0f-static_cast<float>(centre-128)/255.0f;
    constexpr float kReach=1.2f;
    return turned*kReach-(kReach-1.0f)*0.5f;
}

int turn_list(WheelList& l,float wheel,const WheelRepeat* repeat){
    while(wheel>repeat->below)++repeat;
    if(l.wait!=0)--l.wait;
    else{
        if(repeat->direction>0){if(++l.selected>=l.count)l.selected=l.wraps?0:l.count-1;}
        else if(repeat->direction<0){if(--l.selected<0)l.selected=l.wraps?l.count-1:0;}
        l.wait=repeat->wait;
    }
    l.direction=repeat->direction;
    return l.selected;
}

// Without the overlap the parts would touch: the middle item's room is half left of straight, half right of it.
void lay_out_dial(WheelDial& d,int middle){
    constexpr float kReach=0.2f;                            // (?) lets the last item begin well before full lock
    const float up=kReach/(static_cast<float>(d.count-middle)-kReach),down=kReach/(static_cast<float>(middle)+kReach);
    const float overlap=0.1f/static_cast<float>(d.count),left=0.5f-down*0.5f,right=std::fma(up,0.5f,0.5f);
    d.leave_down[middle]=left-overlap;d.leave_up[middle]=right+overlap;
    for(int i=0;i<middle;++i){
        const float from=left-static_cast<float>(middle-i)*down;
        d.leave_down[i]=from-overlap;d.leave_up[i]=from+down+overlap;
    }
    for(int i=middle+1;i<d.count;++i){
        const float from=std::fma(static_cast<float>(i-middle-1),up,right);
        d.leave_down[i]=from-overlap;d.leave_up[i]=from+up+overlap;
    }
}

int turn_dial(WheelDial& d,float wheel){
    if(d.leave_down[d.selected]>wheel&&d.selected>0)--d.selected;
    else if(wheel>d.leave_up[d.selected]&&d.selected<d.count-1)++d.selected;
    return d.selected;
}

namespace {
void next_phase(std::int32_t& phase){++phase;}
}   // namespace

// ---- Game mode ------------------------------------------------------------------------------------------------------------

// The Bunta Challenge takes points away when you lose, so it wants a card and 4,000 points. If the time runs out on it anyway, you get
// a time attack.
void update_mode_menu(ModeMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing};
    ModeMenu& m=w.menu;
    const bool points=w.bank>=kBuntaEntry,card=w.flags&kHasCard;
    bool confirm=in.confirm;
    if(m.choice==kBuntaMode&&confirm&&!(points&&card)){
        w.out.sound(kRefusedSound);confirm=false;
        if(!points){m.too_few_points=1;m.too_few_points_updates=0;}
        else{m.no_card=1;m.no_card_updates=0;}
    }
    if(m.too_few_points&&m.too_few_points_updates++>120)m.too_few_points=0;
    if(m.no_card&&m.no_card_updates++>120)m.no_card=0;

    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);w.out.ready_for_a_challenge();}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)m.out_of_time=1;
        const int now=turn_dial(w.dial,in.wheel);
        if(m.choice!=now){m.too_few_points=0;w.out.sound(kMoveSound);m.choice=now;}
        if(!confirm&&!m.out_of_time)break;
        if(m.out_of_time&&m.choice==kBuntaMode&&!(points&&card))m.choice=kTimeAttackMode;
        m.shown=0;m.confirmed=1;w.out.sound(kConfirmSound);
        w.game_mode=m.choice;w.steps_done=2;next_phase(m.phase);
        break;}
    case Showing:
        if(++m.shown>kShowChoice){m.fading=1;next_phase(m.phase);}
        break;
    case Closing:
        if(++m.fade>kFade){m.fade=kFade;w.route=kSelectionDone;}
        break;
    }
    if(w.called_away)w.route=kSelectionDone;
}

// ---- Maker and car --------------------------------------------------------------------------------------------------------

// Six pulls on the shift lever, two pushes, then the brake more than half down and VIEW CHANGE: the last Subaru appears in the
// list. Any other button or lever starts the code again. There is no way to hide the car again.
void read_code(MakerMenuWork& w,const CodeInput& in){
    static constexpr char kCode[]="DDDDDDUU";
    constexpr std::uint8_t kPulled=0x20,kPushed=0x10,kView=0x10;
    MakerMenu& m=w.menu;
    if(m.code_open!=1){w.code.found=1;w.code.unknown_a=4;w.code.unknown_b=2;m.code_matched=0;return;}
    char input=in.lever==0?0:in.lever==kPushed?'U':in.lever==kPulled?'D':'E';
    if(in.buttons||in.other_buttons||in.other_lever)input='E';
    if(m.code_matched==8&&in.brake>128&&(in.buttons&kView)){m.code_open=0;w.out.sound(kCodeSound);}
    if(input)m.code_matched=kCode[m.code_matched]==input?m.code_matched+1:0;
}

namespace {
void take_car(ChosenCar& c,const std::int32_t* const* cars,int maker,int number){c.number=number;c.car=cars[maker][number];}        // 0C133A60

void take_maker(ChosenCar& c,int maker){                                                                                            // 0C1338C0
    static constexpr struct {int first,count;} kCars[kMakers]={{0,7},{7,9},{15,4},{19,5},{22,6},{27,3},{30,1}};
    c.maker=maker;c.cars_of_maker=kCars[maker].count;c.first_car=kCars[maker].first;
}
}   // namespace

void update_maker_menu(MakerMenuWork& w,const MenuInput& in,const CodeInput& code){
    enum {Opening,Choosing,Showing,Closing,Leaving};
    constexpr int kShortFade=kFade/2;
    MakerMenu& m=w.menu;
    read_code(w,code);
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)m.out_of_time=1;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.position!=now){w.out.sound(kMoveSound);m.position=now;m.updates=0;}
        if(!in.confirm&&!m.out_of_time)break;
        w.out.sound(kConfirmSound);next_phase(m.phase);m.fading=1;
        // A new maker starts with his first car, and a new car with the automatic. The original compares the old maker with the position on the screen
        // instead of the maker there, so the old car is usually forgotten even when the maker stays the same.
        if(w.car.maker!=m.position){take_car(w.car,w.cars,w.maker_at[m.position],0);w.car.manual=0;}
        take_maker(w.car,w.maker_at[m.position]);
        m.updates=0;
        break;}
    case Showing:
        if(m.updates>kShowChoice){next_phase(m.phase);m.updates=0;}
        break;
    case Closing:
        if(++m.fade>kShortFade){m.fade=kShortFade;m.updates=0;next_phase(m.phase);}
        break;
    case Leaving:
        if(m.updates>3){
            if(w.clock<=kCarTime){w.flags|=kNoWayBack;w.clock=kCarTime;}    // whoever was slow gets ten seconds for the car, but no way back
            w.route=kNextStep;
        }
        break;
    }
    ++m.updates;
}

int cars_on_offer(int maker,int cars,bool code_found){return maker==Subaru&&!code_found?cars-1:cars;}

// The menu opens on the car you had, in its colour. Every other car starts in its first colour, and so does yours once you turn away from it.
void open_car_menu(CarMenuWork& w,bool code_found,ColourCount& colours){
    CarMenu& m=w.menu;
    m.maker=w.car.maker;m.cars=cars_on_offer(m.maker,w.car.cars_of_maker,code_found);
    m.selected=0;
    for(int i=0;i<m.cars;++i)if(w.cars[m.maker][i]==w.car.car){m.selected=i;break;}
    m.cursor=m.selected;
    for(int i=0;i<m.cars;++i){w.colour_of[i]=0;w.colours[i]=colours.colours_of(w.cars[m.maker][i]);}
    w.colour=w.car.colour;
    m.phase=0;m.shown=0;m.fade=kFade/2;m.fading=1;m.updates=0;
}

// The shift lever changes the colour, the brake goes back to the makers. Maker and car share one clock.
void update_car_menu(CarMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Holding,Closing,GoingBack};
    constexpr int kHold=50;
    CarMenu& m=w.menu;
    const int phase=m.phase;
    const auto close=[&](int next){m.phase=next;m.fading=1;m.fade_length=kFade;};
    switch(phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)w.out_of_time=1;
        m.selected=turn_list(w.list,in.wheel,w.repeat);
        if(m.cursor!=m.selected){w.out.sound(kMoveSound);m.cursor=m.selected;w.colour=w.colour_of[m.selected];}
        if(in.shift){
            const int count=w.colours[m.selected];
            w.colour+=in.shift;
            if(w.colour>=count)w.colour=0;
            if(w.colour<0)w.colour=count-1;
            w.colour_of[m.selected]=w.colour;
        }
        if(in.confirm||w.out_of_time){
            w.out.sound(kConfirmSound);
            const int before=w.car.car;
            take_car(w.car,w.cars,m.maker,m.selected);
            if(w.car.car!=before)w.car.manual=0;
            w.car.colour=w.colour;
            next_phase(m.phase);m.shown=0;
        }else if(in.back&&!(w.flags&kNoWayBack)){w.out.sound(kRefusedSound);close(GoingBack);}
        break;}
    case Showing:
        if(m.shown>kShowChoice){next_phase(m.phase);m.shown=0;}
        break;
    case Holding:
        if(++m.shown>kHold)close(Closing);
        break;
    case Closing:case GoingBack:
        if(++m.fade>kFade){m.fade=kFade;w.route=phase==Closing?+kNextStep:jump_to(w.back_to);}
        break;
    }
    ++m.updates;++m.shown;
}

// ---- Transmission and tuning course -----------------------------------------------------------------------------------------

// Without a card this is the last menu before the race. With a new card come the tuning course and the name. The hidden car has only one
// tuning course, so that menu is skipped.
void update_transmission_menu(TransmissionMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing};
    constexpr std::uint32_t kNewCard=2;
    TransmissionMenu& m=w.menu;
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)m.out_of_time=1;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.choice!=now){w.out.sound(kMoveSound);m.choice=now;}
        if(!in.confirm&&!m.out_of_time)break;
        m.confirmed=1;w.manual=m.choice;w.out.sound(kConfirmSound);next_phase(m.phase);m.updates=0;
        break;}
    case Showing:
        if(m.updates>kShowChoice){next_phase(m.phase);m.updates=0;m.fading=1;}
        break;
    case Closing:
        if(++m.fade<=kFade)break;
        m.fade=kFade;
        if(m.leave++<=3)break;
        if(!(w.flags&kNewCard))w.route=kSelectionDone;
        else if(w.car!=kHiddenCar)w.route|=kNextMenu;
        else{
            if(!w.changing_course)w.tuning_course=0;
            w.route=jump_to(w.changing_course?w.done_menu:w.name_menu);
        }
        break;
    }
    ++m.updates;
}

namespace {
// Changing the course throws the fitted parts away, but not the engine levels. The last course of every car has engine steps only, no parts for the body: it
// counts as finished, unless the car has not finished any course yet.
void change_course(TuningCourseMenuWork& w){
    const TuningCourseMenu& m=w.menu;Parts& p=w.parts;
    for(int part:{FrontSpoiler,Bonnet,Mirrors,SideSkirts,RearBumper,RearWing,Muffler,Wheels,Sticker})p.fitted[part]=0;
    if(m.course!=m.courses-1){w.flags&=~(kCourseFinished|kEngineFinished);p.step=0;}
    else if(!(w.flags&kCourseFinished))p.step=p.fitted[Engine];
    p.visits=0;p.offer=0;
}
}   // namespace

void update_tuning_course_menu(TuningCourseMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing,GoingBack};
    TuningCourseMenu& m=w.menu;
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)w.out_of_time=1;
        ++m.updates_here;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.course!=now){w.out.sound(kMoveSound);m.course=now;m.updates_here=0;}
        if(in.confirm||w.out_of_time){w.out.sound(kConfirmSound);next_phase(m.phase);}
        break;}
    case Showing:
        if(++m.shown>kShowChoice){next_phase(m.phase);m.fading=1;m.leave=kFade;}
        break;
    case Closing:
        if(++m.fade<=kFade)break;
        m.fade=kFade;
        w.parts.course=static_cast<std::uint8_t>(m.course);
        if(!w.changing_course){w.route|=kNextMenu;break;}
        if(m.previous!=-1&&m.course!=m.previous)change_course(w);
        w.route=jump_to(w.flags&kChooseColour?w.colour_menu:w.done_menu);
        break;
    case GoingBack:
        if(++m.fade>kFade){m.fade=kFade;w.route=jump_to(w.done_menu);}
        break;
    }
    ++m.updates;
}

// ---- Course and opponent --------------------------------------------------------------------------------------------------

void update_course_menu(CourseMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing,Leaving};
    CourseMenu& m=w.menu;
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)w.out_of_time=1;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.selected!=now){w.out.sound(kMoveSound);m.selected=now;}
        if(!in.confirm&&!w.out_of_time)break;
        w.course=w.course_at[m.selected];w.steps_done=2;
        next_phase(m.phase);m.fading=1;w.out.sound(kConfirmSound);m.updates=0;
        break;}
    case Showing:
        if(m.updates++>kShowChoice){next_phase(m.phase);m.updates=0;}
        break;
    case Closing:
        if(++m.fade>kFade){m.updates=0;m.fade=kFade;next_phase(m.phase);}
        break;
    case Leaving:
        if(m.updates++>3)w.route|=kNextMenu;
        break;
    }
}

// Every opponent of a course can be raced from the start, in any order. The menu starts on the first one you have not beaten. Only the
// last three are held back: Keisuke's and Takumi's second race on Tsuchisaka and Bunta on Akina.
OpponentsOnOffer opponents_on_offer(int course,int beaten_in_a_row,std::uint32_t flags){
    constexpr int kOffered[9]={3,3,3,5,3,3,3,4,1};
    int extra=0;                                            // the place of the newest of the late opponents, which is also the last on offer
    if(course==Tsuchisaka){
        if(flags&kBeatRival28)extra=5;
        else if(flags&kAllRivalsBeaten)extra=4;
    }else if(course==Akina&&(flags&kBeatRival29))extra=5;
    if(extra)return {extra,extra+1};
    return {std::min(beaten_in_a_row,kOffered[course]-1),kOffered[course]};
}

int opponent_at(int course,int place){
    if(course==Tsuchisaka&&place==4)return Keisuke2;
    if(course==Tsuchisaka&&place==5)return Takumi2;
    if(course==Akina&&place==5)return Bunta;
    return kCourseRivals[course].first+place;
}

void open_opponent_menu(OpponentMenuWork& w,int course,const std::int32_t* beaten_in_a_row,std::uint32_t flags){
    OpponentMenu& m=w.menu;
    const OpponentsOnOffer offer=opponents_on_offer(course,beaten_in_a_row[course],flags);
    m.course=course;m.selected=offer.selected;m.count=offer.count;
    m.rival=opponent_at(course,m.selected);
    w.out.opponent(m.rival);
    m.updates=0;m.phase=0;m.fade=7;m.fading=1;
    w.out_of_time=0;w.clock=menu_time(15);
}

void update_opponent_menu(OpponentMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing,Leaving};
    constexpr int kShortFade=7;
    OpponentMenu& m=w.menu;
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;next_phase(m.phase);}
        break;
    case Choosing:{
        run_menu_clock(w.clock);
        if(w.clock==0)w.out_of_time=1;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.selected!=now){w.out.sound(kMoveSound);m.selected=now;}
        m.rival=opponent_at(m.course,m.selected);
        w.out.opponent(m.rival);w.out.play_music_of(m.rival);
        if(!in.confirm&&!w.out_of_time)break;
        next_phase(m.phase);w.out.sound(kConfirmSound);
        m.fading=1;w.out.opponent(m.rival);w.steps_done=3;w.out.settle_music();m.updates=0;
        break;}
    case Showing:
        if(++m.updates>kShowChoice){next_phase(m.phase);m.updates=0;}
        break;
    case Closing:
        if(++m.fade>kShortFade){m.updates=0;m.fade=kShortFade;next_phase(m.phase);}
        break;
    case Leaving:
        if(m.updates++>3)w.route|=kNextMenu;
        break;
    }
}
}   // namespace idas3
