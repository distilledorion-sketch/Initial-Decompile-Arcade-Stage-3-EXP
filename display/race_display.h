// What the player reads on the screen during a race, and when each part is there. rules/display.h works out the numbers, this decides what is shown of them.
#pragma once
#include "../cars/street_lights.h"
#include "../rules/display.h"

namespace idas3 {

// 9'59"999. The screen leaves out the tens of minutes when they are zero.
struct ClockDigits {std::int32_t tens_of_minutes,minutes,tens,seconds,tenths,hundredths,thousandths;};
ClockDigits clock_digits(int time);                         // 0C1568A0

struct Swing {float older_share,last_share,total,wish_share,wanted,value,older_wanted,older_value;std::int32_t unknown_32[2];};      // 0C1AE6A0, slides past and comes back (?)

struct RaceDisplayObject {                                  // 220 bytes, 288 in time attack
    std::uint32_t methods,section_times[5],unknown_24;      //   0  five clocks (iPolTime): the first at 4, four more at 8 to 20. The small display shows the times of the sections with those at 8, 12 and 16 (0C0C9540)
    std::uint32_t number;               //  28  iSprRealNum
    std::uint32_t unknown_32[8];
    std::int32_t section_shown[4];      //  64  small display: -1 = this section's time was not shown yet. The last one is never used
    std::uint8_t unknown_80[16];
    std::int32_t small;                 //  96  the player's choice, "timedisp" on the card: 1 = only the most important numbers, at the edge
    std::uint32_t speed_and_gear;       // 100  iSprSpr, sprite/game2d: 0 km/h, 1 to 3 the digits, 4 to 6 an unlit 8 for each, 7 AT, 8 MT, 9 to 14 the gears. The tachometer is on `sheet`
    std::uint32_t sheet;                // 104  iSprPol: everything else
    std::uint32_t view,events;          // 108  events: RaceEvents and the banners (0C16B640)
    std::uint32_t unknown_116[2];
    Swing left;                         // 124
    Fader right,zoom;                   // 164
    std::int32_t updates;               // 204  since the start signal began
    float left_away,right_away,signal_size;                 // 208  how far the panels still are from their places, 3 = out of sight
    std::uint32_t time_sheet,unknown_224,face;              // 220  beyond iGame2D itself. Time attack: one more sheet at 220. Story: the sheet with the rival's face at 228
    std::uint32_t unknown_232[12];
    std::int32_t checkpoint_passed,unknown_284;             // 280  time attack only
};
static_assert(offsetof(RaceDisplayObject,updates)==204&&sizeof(RaceDisplayObject)==288);

enum class ShownTime {Total,Section1,Section2,Section3,Section4,CourseRecord,CarRecord,PersonalBest};
enum class Compared {ToCourseRecord,ToPersonalBest};
enum class Verdict {Faster,Slower,Same};                    // faster has its own sign and its own set of digits, slower and same share the normal ones
enum class Side {Front,Behind,Level};                       // of you, seen from the rival. Behind has its own set of digits
enum class Label {CourseRecord,CarRecord,PersonalBest,ToCourseRecord,ToPersonalBest};

// Puts the parts on the screen. The original's pictures and their places are left out.
struct RaceScreen {
    virtual void times_panel()=0;                           // the frame on the left; slides in during the start signal
    virtual void small_panel()=0;
    virtual void sections_heading(bool long_course)=0;      // on the panel, one design for the circuits and one for the other courses
    virtual void section_label(int section)=0;
    virtual void time_left_panel(bool last_seconds)=0;
    virtual void sections_heading_right()=0;
    virtual void time(ShownTime which,int time)=0;
    virtual void no_time(ShownTime which)=0;                // -'--"---
    virtual void difference(Compared with,Verdict v,int time)=0;
    virtual void no_difference(Compared with)=0;
    virtual void time_left(int seconds,bool last_seconds)=0;
    virtual void tachometer(int dial,float needle)=0;       // the needle's angle in radians, clockwise from zero
    virtual void gear(int gear)=0;
    virtual void transmission(bool manual)=0;
    virtual void speed(int kmh)=0;
    virtual void sign(Sign s)=0;
    virtual void notice(Notice n)=0;
    virtual void events()=0;                                // draw_events() below
    virtual void invitation()=0;                            // draw_invitation() below
    // against somebody
    virtual void rival_view_frame()=0;
    virtual void drivers(bool drawn_face)=0;                // the word DRIVER on a bar, for your name. Computer opponents have a portrait
    virtual void names()=0;
    virtual void advantage(bool player_in_front,bool drawn_face)=0;                  // the word ADVANTAGE on a blue bar, orange while you are behind; under it OPPONENT on a bar, with a dark field for the portrait
    virtual void gap(Side side,int tenths_of_a_metre)=0;
    virtual void no_gap()=0;                                // ----.-
    // time attack
    virtual void time_attack_panels(bool personal)=0;
    virtual void label(Label l)=0;
    virtual void move_invitation()=0;                       // makes room for the differences: sets Invitation::place_to_be_set
protected:
    ~RaceScreen()=default;
};
// What is chosen once, before the race (race_display_setup.cpp). 0C064820; two cabinets also exchange names and marks there, which is left out.
struct DisplaySetup {
    int race_mode,car;
    bool manual,has_card;
    int engine_level,tuning_course;     // 0C31CA40, 0C31CA34
    const std::int32_t* dial_of_car;    // 0C2F4E48
    std::int32_t course_record,car_record,personal_best;    // of this course, direction and weather, or for all courses in a row. Only read in time attack
    int beside_the_race;                // 0C31CE3E, "navi" on the card
};
enum class SidePicture {Map=0,Nothing=1,CupOfWater=2};
SidePicture prepare_display(RaceDisplay& now,const DisplaySetup& s);

// 3, 2, 1, GO: four seconds. `number` is 3, 2, 1 or 0. The panels slide in at the same time.
struct StartSignal {std::int32_t picture;float size;std::int32_t opacity;};          // pictures 0 to 2 are the numbers 1 to 3, picture 3 is what comes after 1: GO
StartSignal update_start_signal(RaceDisplayObject& d,int number);                    // 0C0C8A80

void draw_race_display(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,RaceScreen& screen);                                        // 0C0C96A0, small 0C0C8D80
void draw_race_with_rival(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,std::int32_t& blink,RaceScreen& screen);                 // 0C0CAE20, blink 0CA9B548
void draw_time_attack(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,bool retired_card,RaceScreen& screen);                       // 0C0CEB20

// ---- What happened, over the result sign --------------------------------------------------------------------------------------------------
enum class EventSign {VersusLevelUp,VersusLevelDown,Streak,BuntaLevelUp,DriverLevelUp};
struct RaceEvents {std::int32_t updates,first_shown,second_shown;};                 // object + 2C
struct EventScreen {
    virtual void event(EventSign s)=0;
    virtual void streak(int wins,int points)=0;             // the two numbers on the streak sign
protected:
    ~EventScreen()=default;
};
void draw_events(RaceEvents& e,int game_mode,std::uint32_t result_flags,int wins_in_a_row,int streak_limit,EventScreen& screen);             // 0C16C080

// The banner that slides in while the player lets the linked cabinet interrupt his game ("interrupt" in the original). It takes a quarter of a second
// each way. It is part of the same object as the events, which begins with it.
struct Invitation {
    std::int32_t kind;                  //  0  1 or 3, and 2 or 4 in a race between two cabinets, which has no banner
    std::int32_t updates,unknown_8,place_to_be_set;         //  4
    std::uint32_t pictures[3];          // 10
    std::int32_t progress;              // 1C  0 out of sight, 15 in place
    float x,y,z;                        // 20  where it ends
};
struct Banner {bool shown;float x,y;};
Banner draw_invitation(Invitation& i,bool open,int game_mode);                       // 0C16BF40, 0C16BFA0
}   // namespace idas3
