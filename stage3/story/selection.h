// The menus before a race: what can be chosen, for how long, and what each choice changes.
#pragma once
#include "rivals.h"
#include "../garage/garage.h"
#include "../sequence/address.h"
#include <cstddef>

namespace idas3 {

// ---- What all menus share --------------------------------------------------------------------------------------------------

struct Pedals {std::uint8_t now[3],before[3],down[3];};                     // 0C2FC494  wheel, accelerator, brake: 0 to 255
void start_pedals(Pedals& p,const std::uint8_t (&raw)[3]);                    // 0C0D4260  when a screen opens: a pedal that is held down already does not count as pressed
bool pressed(Pedals& p,int which);                                          // 0C0D4300  once per press: down past 80, up again below 49
float wheel_position(std::uint8_t raw,std::int32_t centre);                 // 0C0D43A0  centre: from the test menu, 128 if untouched
struct MenuInput {
    float wheel;                        // 0.5 = straight, a little below 0 = full left, a little above 1 = full right
    bool confirm;                       // accelerator pressed past a third (once per press), or START
    bool back;                          // the same with the brake, or VIEW CHANGE
    int shift;                          // 1 while the lever is pulled down, -1 while it is pushed up; newly this update
};
enum MenuSound : int {kMoveSound=2,kConfirmSound=3,kRefusedSound=8,kCodeSound=14};
struct MenuOutput {
    virtual void sound(int which)=0;    // a MenuSound
    virtual void ready_for_a_challenge(){}                                  // the other cabinet may call from now on
protected:
    ~MenuOutput()=default;
};

// The clock of a menu is one number for all of them, 0C31CE34. It shows its value divided by 80, but there are only 60 updates in a
// second: every second on the screen lasts a third longer than a real one.
constexpr int kMenuSecond=80;
constexpr int menu_time(int shown){return (shown+1)*kMenuSecond-1;}         // starts on `shown` (with the fraction, just below the next)
constexpr int kCarTime=menu_time(10);   // at least this much is left when a new menu opens after the first (879 updates)
inline void run_menu_clock(std::int32_t& clock){clock=clock>0?clock-1:0;}   // 0C1341A0

// A list turned with the wheel: hold it a little to one side to move slowly, further to move faster. (The developers' krBoundSelect.)
struct WheelRepeat {float below;std::int32_t direction,wait;};              // 0C2A7AA4: the first row whose limit the wheel does not exceed
struct WheelList {                      // 24 bytes
    std::uint32_t unknown_0;
    std::int32_t selected,count;
    std::int32_t wait;                  // updates until the next step
    std::int32_t wraps,direction;
};
static_assert(sizeof(WheelList)==24);
int turn_list(WheelList& l,float wheel,const WheelRepeat* repeat);          // 0C1B39C0

// A dial: every item has its own part of the wheel's travel, with a little overlap so that it does not flicker. The item in the middle
// is the one a straight wheel points at; it gets the most room.
struct WheelDial {
    std::int32_t& selected;
    int count;
    float *leave_up,*leave_down;        // turn past these to go to the next or the previous item
};
void lay_out_dial(WheelDial& d,int middle);                                 // 0C09C200
int turn_dial(WheelDial& d,float wheel);                                    // 0C09C580

// After its choice every menu shows the result for two seconds (120 updates), fades out, and says where to go next.
constexpr int kShowChoice=120,kFade=15;
enum MenuRoute : std::uint32_t {kNextMenu=1,kJumpToMenu=4,kSelectionDone=8,kNextStep=32};      // kJumpToMenu: which one is in the upper half
constexpr std::uint32_t jump_to(std::uint32_t menu){return menu<<16|kJumpToMenu;}

// ---- Game mode ------------------------------------------------------------------------------------------------------------

struct ModeMenu {                       // iSelGameMode, from +444
    std::int32_t updates,fade,shown;
    std::uint32_t fading,confirmed,overlay;
    std::int32_t phase;
    std::uint32_t unknown_472[12];
    std::int32_t too_few_points,too_few_points_updates;                     // notices, each for two seconds
    std::int32_t no_card,no_card_updates;
    std::uint8_t has_a_time,unknown_537[3];                                 // any time attack record at all. Nothing found reads it
    std::uint32_t unknown_540[2],dial,unknown_552[3];
    std::int32_t choice;                // a GameMode: story, time attack, Bunta Challenge
    std::uint32_t unknown_568;
    std::uint8_t out_of_time;
};
struct ModeMenuWork {
    ModeMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelDial& dial;
    std::int32_t& game_mode;            // 0C31C99C
    std::uint8_t& steps_done;           // 0C31CE43  where a session picks up when it starts (AVisit::Init, 0C08E000 on): 0 to 2 the selection, 3 the rival appears, 4 the rival's second scene; the same switch is in two more sessions (0C0754E0 on, 0C078560 on)
    std::int32_t bank;std::uint32_t flags;
    bool called_away;                   // the other cabinet wants a race
    MenuOutput& out;
};
void update_mode_menu(ModeMenuWork& w,const MenuInput& in);                 // 0C125F40, 0C125E20

// ---- Maker and car --------------------------------------------------------------------------------------------------------

enum Maker : std::int32_t {Toyota,Nissan,Honda,Mitsubishi,Mazda,Subaru,Suzuki};
constexpr int kMakers=7,kHiddenCar=ImprezaV;                                // the last Subaru, unless the code has been entered

struct MakerMenu {                      // iSelMaker, from +440
    std::int32_t position;              // on the screen, not a Maker
    std::int32_t updates,phase;
    std::uint32_t overlay;
    std::int32_t fade;
    std::uint32_t fading,list,unknown_468[4];
    std::uint8_t out_of_time,unknown_485[3];
    std::int32_t code_open,code_matched;
};
struct ChosenCar {
    std::int32_t& car;                  // 0C31C9AC
    std::int32_t& maker;                // 0C31C9C4
    std::int32_t& colour;               // 0C31C9DC
    std::int32_t& manual;               // 0C31C9E0  1 = manual transmission
    std::int32_t& number;               // 0C31CE2C  its place in the maker's list
    std::int32_t &cars_of_maker,&first_car;                                 // 0C31CE28, 0C31CE30
};
struct SecretCode {
    std::int32_t& found;                // 0C31CE4C
    std::int32_t &unknown_a,&unknown_b; // 0C31C634, 0C31C688: become 4 and 2
};
struct MakerMenuWork {
    MakerMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    ChosenCar car;SecretCode code;
    std::uint32_t& flags;               // 0C31CE38
    const WheelRepeat* repeat;const std::int32_t* maker_at;                 // 0C26A710  screen position to Maker
    const std::int32_t* const* cars;    // 0C31D88C  the cars of each maker
    MenuOutput& out;
};
struct CodeInput {std::uint8_t lever,buttons,other_buttons,other_lever;std::uint8_t brake;};                   // all newly pressed, except the pedal: how far it is down now, 0C92F0E5
void read_code(MakerMenuWork& w,const CodeInput& in);                       // 0C12CB80
void update_maker_menu(MakerMenuWork& w,const MenuInput& in,const CodeInput& code);     // 0C12CCC0
constexpr std::uint32_t kNoWayBack=8;   // in the result flags: the time for the maker is up, so the car menu does not offer to go back

struct CarMenu {                        // iSelCar, from +444
    std::uint32_t model,camera;
    std::int32_t shown,phase,unknown_460,fade,fade_length;
    std::uint32_t fading;
    std::int32_t updates,selected,cursor,cars,maker;
};
struct CarMenuWork {
    CarMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    std::uint8_t& out_of_time;
    std::int32_t *colour_of,*colours;   // by place in the list: the colour last chosen, and how many there are
    std::int32_t& colour;
    ChosenCar car;std::uint32_t flags;std::uint32_t back_to;                // the maker menu
    const WheelRepeat* repeat;const std::int32_t* const* cars;
    MenuOutput& out;
};
int cars_on_offer(int maker,int cars,bool code_found);
struct ColourCount {virtual int colours_of(int car)=0;protected:~ColourCount()=default;};
void open_car_menu(CarMenuWork& w,bool code_found,ColourCount& colours);    // part of 0C12DC60
void update_car_menu(CarMenuWork& w,const MenuInput& in);                   // 0C12E520

// ---- Transmission and tuning course -----------------------------------------------------------------------------------------

struct TransmissionMenu {               // from +452
    std::int32_t updates,leave,fade;
    std::uint32_t fading,confirmed,overlay;
    std::int32_t phase;
    std::uint32_t unknown_480,list,unknown_488[6];
    std::int32_t choice;                // 0 automatic, 1 manual
    std::uint8_t out_of_time;
};
struct TransmissionMenuWork {
    TransmissionMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    std::int32_t& manual;               // 0C31C9E0
    std::uint8_t& tuning_course;        // 0C31CA34
    std::uint32_t flags;int car;bool changing_course;                       // 0C31CE44 is 1
    std::uint32_t name_menu,done_menu;
    const WheelRepeat* repeat;MenuOutput& out;
};
void update_transmission_menu(TransmissionMenuWork& w,const MenuInput& in);  // 0C1249A0

struct TuningCourseMenu {               // iSelOptCrs, from +456
    std::uint32_t default_display;
    std::int32_t shown,phase;
    std::uint32_t overlay;
    std::int32_t fade,leave;
    std::uint32_t fading;
    std::int32_t car,updates_here,updates,course;
    std::int32_t previous;              // the course the card had, or -1 for a new card
    std::int32_t courses;
};
struct TuningCourseMenuWork {
    TuningCourseMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    std::uint8_t& out_of_time;
    Parts& parts;std::uint32_t& flags;
    bool changing_course;               // an old card at the shop, not a new one
    std::uint32_t done_menu,colour_menu;
    const WheelRepeat* repeat;MenuOutput& out;
};
void update_tuning_course_menu(TuningCourseMenuWork& w,const MenuInput& in);        // 0C12AD80
constexpr std::uint32_t kChooseColour=0x400000;                                     // in the result flags

// ---- Course and opponent --------------------------------------------------------------------------------------------------

struct CourseMenu {                     // from +444
    std::int32_t selected,courses,updates,phase;
    std::uint32_t overlay;
    std::int32_t fade;
    std::uint32_t fading,list;
};
struct CourseMenuWork {
    CourseMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    std::uint8_t& out_of_time;
    std::int32_t& course;std::uint8_t& steps_done;const std::int32_t* course_at;     // 0C26BBB0
    const WheelRepeat* repeat;MenuOutput& out;
};
void update_course_menu(CourseMenuWork& w,const MenuInput& in);             // 0C114EE0

// Which of a course's opponents the menu starts on, and how many it offers.
struct OpponentsOnOffer {int selected,count;};
OpponentsOnOffer opponents_on_offer(int course,int beaten_in_a_row,std::uint32_t flags);        // part of 0C131AE0
int opponent_at(int course,int place);                                      // 0C133B40

struct OpponentMenu {                   // from +444
    std::int32_t selected,rival,course,count;
    std::uint32_t unknown_460[2],music;
    std::int32_t updates,phase;
    std::uint32_t overlay;
    std::int32_t fade;
    std::uint32_t fading,list;
};
struct OpponentMenuOutput : MenuOutput {
    virtual void opponent(int rival)=0;                                     // sets up the race against him: set_up_rival
    virtual void play_music_of(int rival)=0;
    virtual void settle_music()=0;
protected:
    ~OpponentMenuOutput()=default;
};
struct OpponentMenuWork {
    OpponentMenu& menu;std::uint32_t& route;std::int32_t& clock;WheelList& list;
    std::uint8_t &out_of_time,&steps_done;
    const WheelRepeat* repeat;OpponentMenuOutput& out;
};
void open_opponent_menu(OpponentMenuWork& w,int course,const std::int32_t* beaten_in_a_row,std::uint32_t flags);       // part of 0C131AE0
void update_opponent_menu(OpponentMenuWork& w,const MenuInput& in);         // 0C1320C0

// ---- The screens as they lie in memory ----------------------------------------------------------------------------------------------
// For reading memory, a debugger's window. Every menu screen begins the same way; its own part follows from 440 on.
struct MenuScreenInMemory {             // 440 bytes: a part of a sequence, and iSelCmn from +96
    std::uint32_t unknown_0[16];
    std::uint32_t route;                //  64  what the selection does next: 0 stay, or the number of a menu << 16 | 4
    std::uint32_t unknown_68[2];
    std::uint32_t done_menu,other_menu; //  76  where to go when the screen is done, and its second way out (the colour menu, the menu before)
    std::uint32_t unknown_84[87];
    std::uint32_t common_methods;       // 432
    std::uint32_t sheet;                // 436  iSprPol: the screen's own pictures
};
struct ModeScreenInMemory {MenuScreenInMemory screen;std::uint32_t unknown_440;ModeMenu menu;std::uint32_t unknown_576[2];};             // iSelGameMode, 584 bytes
struct MakerScreenInMemory {MenuScreenInMemory screen;MakerMenu menu;std::uint32_t unknown_496[3];};                                    // iSelMaker, 508 bytes
struct CarScreenInMemory {              // iSelCar, 700 bytes
    MenuScreenInMemory screen;
    std::uint32_t unknown_440;
    CarMenu menu;                       // 444
    std::uint32_t unknown_496;
    Address<WheelList> list;            // 500
    std::uint8_t unknown_504[168];
    std::uint8_t out_of_time,unknown_673[3];                // 672
    Address<std::int32_t> colour_of,colours;                // 676  CarMenuWork::colour_of, colours
    std::int32_t colour;                // 684
    std::uint32_t unknown_688[3];
};
struct TuningCourseScreenInMemory {     // iSelOptCrs, 1,060 bytes
    MenuScreenInMemory screen;
    std::uint32_t unknown_440[4];
    TuningCourseMenu menu;              // 456
    std::uint8_t unknown_508[92];
    Address<WheelList> list;            // 600
    std::uint8_t unknown_604[32];
    std::uint8_t out_of_time,unknown_637[423];              // 636
};
static_assert(sizeof(MenuScreenInMemory)==440&&sizeof(ModeScreenInMemory)==584&&sizeof(MakerScreenInMemory)==508&&sizeof(CarScreenInMemory)==700&&sizeof(TuningCourseScreenInMemory)==1060);
static_assert(offsetof(CarScreenInMemory,colour)==684&&offsetof(TuningCourseScreenInMemory,list)==600);
struct DialInMemory {                   // iBoundSelect2, 36 bytes: the WheelDial of a menu
    std::uint32_t methods;
    std::int32_t selected;              //  4
    float unknown_8[2];
    std::int32_t middle,count;          // 16  the item it starts at, and how many there are
    float unknown_24;
    Address<float> leave_up,leave_down; // 28  one number for each item
};
static_assert(sizeof(DialInMemory)==36);
}   // namespace idas3
