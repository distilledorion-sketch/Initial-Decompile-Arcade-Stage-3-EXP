// The screens of the card counter: which pictures are up at which step, and the eight pages about what is on a card. What the counter does is in
// cards/counter.h.
//
// Two sheets are used. `own` is the counter's: the questions and messages. `shared` belongs to all menus: the background (two halves that are
// bitmaps), and the digits of the clock. The names of the pictures say what is on them; they were looked at.
//
// The pages about a card, turned with VIEW CHANGE:
//   0  name, maker, car, colour, transmission, points, how often the card can still be used
//   1  tuning course, engine level, and a drawing of the car on which every fitted part lights up, with a list of their names
//   2  best times on Myogi, Usui, Akagi, Akina and Irohazaka, both directions, dry and wet, each with a sun or a moon for the time of day
//   3  the same for snowy Akina, Happogahara, Shomaru and Tsuchisaka
//   4  races on two cabinets: how many, won, lost, the share won in tenths of a percent and as a gauge of 21 steps, level, wins in a row
//   5  the passwords for the ranking page that belong to the times of page 2: 14 characters in groups of 3, 4, 4 and 3
//   6  and of page 3
//   7  five settings. A small gear lever shows how to choose
#pragma once
#include "numbers.h"
#include "../cards/counter.h"
#include "../garage/garage.h"

namespace idas3 {

// ---- The counter
// -------------------------------------------------------------------------------------------------------------------------------------
struct StandingPictures {                                   // pictures that are there as long as the screen is
    virtual void shared_background(int half)=0;             // a bitmap: 0 and 1, and 2 and 3 in front of them
    virtual void shared(int picture)=0;
    virtual void own(int picture)=0;
protected:
    ~StandingPictures()=default;
};
void open_buy_screen(bool free_play,StandingPictures& out); // 0C100420
void open_renew_screen(StandingPictures& out);              // 0C1037E0  a used-up card
void open_old_card_screen(StandingPictures& out);           // 0C105F20  a card of the version before (iSelCardSucceed)

struct CounterScreenOut : Sheet {                           // the sheet is `own`
    virtual void standing(Spot moved)=0;                    // what open_...() listed
    virtual void background(int half)=0;
    virtual void credits(int coins)=0;                      // the number
    virtual void clock()=0;
    virtual void reader_message()=0;                        // whatever the card reader has to say, see cards/session.h
    virtual void beep()=0;
    virtual void black(int opacity)=0;
protected:
    ~CounterScreenOut()=default;
};
struct CounterPicture {
    std::int32_t step;                                      // BuyStep or ReplaceStep, not used while buying
    std::int32_t fading,fade;                               // 15 = black
    std::int32_t coins_missing;
    bool free_play;
    int reader;                                             // the step of the card desk, 0C0B0BC0: 4 and 19 matter
};
enum : int {kReaderPutsOut=4,kReaderDone=19};               // steps of the card desk (set by the desk's own routines): 4 it asked the reader to put the card out and waits, 19 the last step of every job
void draw_buy_screen(const CounterPicture& p,bool sold_out,CounterScreenOut& out);                                   // 0C102F40
void draw_renew_screen(const CounterPicture& p,std::int32_t& waited,CounterScreenOut& out);                          // 0C105560
void draw_old_card_screen(const CounterPicture& p,std::int32_t& waited,CounterScreenOut& out);                       // 0C108060

// ---- What is on the card
// -----------------------------------------------------------------------------------------------------------------------------
enum Models {kCarOutline=15,kPageModels=18};                // sets of models that all menus share
struct CardPagesOut : Sheet {                               // the sheet: digits and words
    virtual void model(int set,int number,Spot at)=0;
    virtual void name_letter(int sheet,int letter,Spot at)=0;                        // three sheets with 81 letters each
    virtual void car_name(int car,float higher)=0;
    virtual void points(std::uint32_t value)=0;
    virtual void uses_left(int value)=0;
    virtual void time(int cell,std::uint32_t packed,float width,float height)=0;     // cell: 4 for every course
    virtual void no_time(int cell,float width,float height)=0;
    virtual void statistic(int which,int value)=0;
    virtual void password_letter(int picture,Spot at)=0;
    virtual void password_size(float width,float height)=0;
    virtual void lever()=0;
    virtual void text(int line,float x,bool first)=0;       // a line of the explanations, 0C31BB94
    virtual void end_of_text()=0;
    virtual void arrow(Spot at,float width)=0;              // picture 90, a yellow glow
protected:
    ~CardPagesOut()=default;
};
struct NameAndCar {std::int32_t car,letters,maker,colour;const std::int32_t* name;bool manual;};
void draw_name_and_car(const NameAndCar& n,float higher,CardPagesOut& out);          // 0C109300  also on two other screens
void draw_summary_page(const NameAndCar& n,std::uint32_t points,int uses_left,CardPagesOut& out);                    // 0C10D080

// Which parts are lit. Some slots hold something else on some cars, and the list says so: the front spoiler of the AE86 and the 180SX on their first course is a pair of
// fog lamps, the bonnet of the Roadster NA a hard top, one rear bumper of the Evo V, VI and VII a carbon trunk, and one rear wing of the Evo VI is no wing at all.
enum PartShown {
    kBonnet,kCarbonTrunk,kFrontSpoiler,kFogLamps,kHardTop,kMirrors,kMuffler,kRearBumper,kUnused8,kRearWing,kNoRearWing,kSideSkirts,
    kUnused12,kSticker,kSecondSticker,kWheels,kPartsShown
};
void light_part(bool (&lit)[kPartsShown],PartKind part,int fitted,int car,int tuning_course);                        // 0C10A700
void draw_tuning_page(const bool (&lit)[kPartsShown],int tuning_course,int courses,int engine_level,CardPagesOut& out);                     // 0C10D1E0

constexpr int kCells=36;                                    // 9 courses in the order of the screen, 2 directions, dry and wet
struct TimesPage {
    const std::int32_t *course_order,*best_time;            // 0C26573C; by course variant, see PlayerData::best_time
    const std::uint32_t *times,*no_times;                   // the TimeRow or NoTimeRow of every cell, one of them 0
    const std::int32_t* at_night;
};
void draw_times_page(const TimesPage& p,int page,CardPagesOut& out);                 // 0C10D620
struct VersusStatistics {std::int32_t races,wins,losses,share,level,run;};           // share: 0 to 1000
VersusStatistics versus_statistics(int wins,int losses,int level,int run);           // from 0C10B000
void draw_versus_page(const VersusStatistics& s,CardPagesOut& out);                  // 0C10D900
struct PasswordsPage {
    const std::int32_t* course_order;const std::int32_t (*password)[16];const std::uint8_t* there;
    const std::int32_t *letters,*pictures;                  // 0C261518, 0C261548
};
void draw_passwords_page(const PasswordsPage& p,int page,CardPagesOut& out);         // 0C10DA00

struct SettingsPicture {std::int32_t editing,line,chosen[5];int updates;const Spot *line_at,*choice_at;};            // choice_at: 9 for every line
void draw_settings_page(const SettingsPicture& s,CardPagesOut& out);                 // 0C10DD00

// The screen that shows what is on a card, as it lies in memory.
struct CardCheckInMemory {              // iSelCardCheck, 4,720 bytes
    MenuScreenInMemory screen;
    std::uint32_t name_sheet;           // 440
    CheckScreenInMemory check;          // 444
    std::uint32_t remaining;            // 528  iSelRemain: how often the card can still be used
    std::uint32_t summary_row;          // 532  a NumberRow of the summary page (points or uses left; which was not looked at)
    std::uint32_t statistic_rows[6];    // 536  NumberRows of the versus page
    std::int32_t kinds_of_parts;        // 560  how many parts are lit: one for every step of the car's tuning course whose part is fitted (0C10A580 counts; the tuning-course menu, iSelOptCrs, asks)
    std::uint32_t unknown_564[43];
    std::uint32_t unknown_736;          // 736  an object that is only deleted
    std::uint32_t times[kCells],no_times[kCells];           // 740  TimesPage
    VersusStatistics statistics;        // 1028
    std::uint32_t summary_rows[2];      // 1052 two more
    std::uint32_t unknown_1060[39];
    std::int32_t at_night[kCells];      // 1216
    std::uint32_t password_sheet;       // 1360
    std::uint32_t unknown_1364[17];
    SettingsInMemory settings;          // 1432
    Spot choice_at[45];                 // 1564 nine for every line of the settings
    std::int32_t password[kCells][16];  // 2104
    std::uint8_t password_there[kCells];// 4408
    std::uint32_t lever;                // 4444 the picture of the gear lever
    std::uint32_t unknown_4448[2];
    bool lit[kPartsShown];              // 4456
    std::uint32_t unknown_4472[38];
    std::uint32_t settings_text;        // 4624 handed to the font when the settings are drawn
    std::uint32_t unknown_4628[21];
    std::uint32_t font;                 // 4712 iFont
    std::int32_t unknown_4716;
};
static_assert(sizeof(CardCheckInMemory)==4720&&offsetof(CardCheckInMemory,times)==740&&offsetof(CardCheckInMemory,statistics)==1028&&offsetof(CardCheckInMemory,settings)==1432&&offsetof(CardCheckInMemory,password)==2104&&offsetof(CardCheckInMemory,lit)==4456&&offsetof(CardCheckInMemory,font)==4712);
int lever_angle(int updates);                               // 0C113700  65,536 is a full turn. Pushed, back, pulled, back, in 100 updates
}   // namespace idas3
