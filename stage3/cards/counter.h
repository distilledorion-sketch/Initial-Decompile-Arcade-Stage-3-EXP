// The card counter: buying a card, replacing an old one, and looking at what is on it. What the machine does meanwhile is in session.h.
//
// Worth knowing:
// - With coins nobody asks "are you sure": the card is bought as soon as there are enough credits, also with one left over from before. START
//   declines. In free play VIEW CHANGE buys.
// - The clock of the question shows 20 (28 real seconds) and starts again with every coin. When a used-up card is replaced, a coin in the second
//   slot does not count for that.
// - If the box of new cards is empty, the counter says so for 160 updates and goes on. A used-up card is then given back and the game is played
//   without it.
// - Refusing to replace a used-up card means playing without one: what was read from it is forgotten, and the game goes on at the makers.
// - The number a card gets for life, 0 to 999, is drawn here.
// - Five settings can only be changed on the last of the eight pages about a card: kind of music, navigator, steering, clock display, giving up.
//   (What the kinds are called on the screen was not looked at.)
//
// Not here: card_error_notice_factory (0C0C5EE0) only builds the text of a message, and sel_card_check_categories (0C10A580) only picks the pictures
// for the fitted parts.
#pragma once
#include "session.h"
#include "../story/selection.h"

namespace idas3 {

struct CounterInput {
    bool start,view;                    // newly pressed
    bool start_and_view_held;           // "try again" on every message of the card reader
    bool accelerator,brake;             // once per press
    int lever;                          // -1 pushed up, 1 pulled down, newly
    std::int32_t event;                 // next_event() in credits/credits.h: 1 and 2 are coins
};
struct Counter {                        // what the screens ask of the rest of the game
    virtual bool free_play()=0;         // 0C156B00
    virtual void ask_price()=0;         // 0C202B20
    virtual bool pay()=0;               // 0C202B60  takes the credits for a new card, if they are there
    virtual int coins_missing()=0;      // 0C156C40
    virtual void sound(int which,int channel)=0;                            // 0C141F80
    virtual int random()=0;             // 0C1F9E60
    // the card reader, see session.h; these return true when the machine has finished
    virtual bool has_reader()=0;        // 0C0B0AE0
    virtual bool first_save()=0;        // 0C0B1700
    virtual bool replace_card()=0;      // 0C0B1820
    virtual bool replace_old_version()=0;                                   // 0C0B1DA0
    virtual bool renew_in_place()=0;    // 0C0B1C20
    virtual bool give_card_back(bool report_missing)=0;                     // 0C0B15C0
    virtual bool go_on_without_card()=0;                                    // 0C0B2600
    virtual bool message()=0;           // 0C0AEFA0  something is wrong and the screen says what
    virtual Problem problem()=0;        // 0C0AEF80
    virtual void forget_fault()=0;      // 0C0AF860
    virtual void start_over()=0;        // 0C0B0B20
    virtual void go_to_step(int step)=0;// 0C0B0C00
    virtual void look()=0;              // 0C149A00
    // the player
    virtual void forget_player()=0;     // 0C133880  everything that was read from the card
    virtual int car_of_maker(int maker,int number)=0;                       // 0C133AA0
    virtual void choose_car(int maker,int number)=0;                        // 0C133A60
protected:
    ~Counter()=default;
};
constexpr int kTwentySeconds=menu_time(20),kThirtySeconds=menu_time(30);    // as shown: really 28 and 41 seconds
constexpr int kScreenFade=15;

// ---- Buying a card -------------------------------------------------------------------------------------------------------------------

enum class BuyStep : std::int32_t {FadeIn=0,Question=1,Making=2,Done=3,FadeOut=4,Leave=5,TryAgain=7};
struct BuyScreen {                      // iSelCardBuy, from +444
    std::int32_t updates;
    BuyStep step;
    std::uint32_t overlay;              // 452  iFader
    std::int32_t fading,fade;           // 456
    std::uint32_t unknown_464;
    std::int32_t coins_missing;         // 468
    std::uint32_t unknown_472;
    std::int32_t leaving;               // 476
    std::uint8_t bought,unknown_481[3];
    std::int32_t sold_out;              // 484  the box of new cards is empty: only the message, for two seconds
    std::uint32_t pictures[2];          // 488  two pictures that appear when the card has been bought; the first also when the box is empty
    std::uint32_t countdown;            // 496  iSelRemain
    std::int32_t message_seen;          // 500
};
struct CounterWork {
    std::uint32_t& next;                // what the selection does next, see sequence/selection_flow.h
    std::int32_t& clock;                // 0C31CE34
    std::uint32_t& flags;               // 0C31CE38
    Counter& counter;
};
void update_buy_screen(BuyScreen& s,CounterWork& w,std::int32_t& player_number,const CounterInput& in);          // 0C102B80

// ---- Replacing a card ----------------------------------------------------------------------------------------------------------------

enum class ReplaceKind {UsedUp,OldVersion};                                 // iSelCardRenew: all 51 games played; the other: a card from an earlier game
enum class ReplaceStep : std::int32_t {
    FadeIn=0,Message=1,Question=2,Bought=3,Making=4,
    GiveBack=5,FadeOut=6,Leave=7,
    TryAgain=8,GaveBack=9,CloseReader=10,SoldOut=11
};
struct ReplaceScreen {                  // from +444
    std::int32_t updates;
    std::uint32_t unknown_448;
    ReplaceStep step;                   // 452
    std::uint32_t unknown_456;
    std::int32_t fading,fade,coins_missing;                                 // 460
    std::uint8_t bought,unknown_473[3]; // 472
    std::uint32_t unknown_476[3];
    std::int32_t failed_step;           // 488
};
struct ReplaceWork {
    CounterWork& common;
    std::uint32_t next_menu,colour_menu;                                    // where to go with the new card
    bool box_empty;                     // 0C2FAD4C
    const std::int32_t& failed_step;    // 0C2FAE80, CardDesk::failed_step
    int maker,car;const std::int32_t& cars_of_maker;                        // 0C31CE28
};
void update_replace_screen(ReplaceKind kind,ReplaceScreen& s,ReplaceWork& w,const CounterInput& in);             // 0C104E40, 0C107A60

// ---- What is on the card -------------------------------------------------------------------------------------------------------------

constexpr int kCheckPages=8,kSettingsPage=7;
struct CheckScreen {
    std::int32_t step;                  // 0 fading in, 1 open, 2 fading out
    std::int32_t fading,fade,page;
    std::int32_t editing;               // on the settings page the accelerator belongs to the settings
    bool may_leave;
};
bool update_check_screen(CheckScreen& s,std::int32_t& clock,bool confirm,bool next_page,int fade_updates,Counter& counter);      // 0C109520; true: the selection is done

// The last page of an old card: five of the player's settings can be changed here.
enum class Editing : std::int32_t {No=0,ChoosingLine=1,ChangingValue=2};
constexpr int kSettings=5;
struct SettingsPage {
    std::int32_t shown;                 // the value under the wheel
    Editing editing;
    std::int32_t line;
    std::int32_t kept[kSettings],draft[kSettings];
};
struct SettingWheel {virtual int value(int line)=0;protected:~SettingWheel()=default;};                          // 0C09BC40
void update_settings_page(SettingsPage& s,int page,const CounterInput& in,std::uint8_t (&options)[7],SettingWheel& wheel,Counter& counter);      // part of 0C10C6C0

// The wheel that changes a value: iBound, 52 bytes. One step per turn of the wheel out of its middle; the picture then slides back over some updates.
struct WheelValueInMemory {
    std::uint32_t methods;
    std::int32_t values,value;          //   4  how many there are, and the chosen one
    float dead_zone;                    //  12  0.2: a wheel turned less than this does nothing
    float slowest,fastest;              //  16  0.06 and 0.4: bounds of the sliding speed
    float speed;                        //  24  of the slide, negative while it runs
    float per_turn;                     //  28  0.2: sliding speed for a wheel turned by 1 beyond the dead zone
    float slowing;                      //  32  added to the speed in every update
    std::int32_t moves;                 //  36  1 while the picture slides
    std::int32_t lowest,highest;        //  40
    std::uint8_t goes_round,unknown_49[3];                  //  48  past the last value it starts again at the other end
};
static_assert(sizeof(WheelValueInMemory)==52);
// `slide`: how far the picture still is from its place, 1 right after a step, 0 at rest. Returns the value.               0C09BC40
int turn_wheel_value(WheelValueInMemory& w,float& slide,float wheel);

// The same as it lies in memory.
struct CheckScreenInMemory {            // iSelCheck, from +444; also in the screens built on it
    std::int32_t unknown_444,updates;   // 444
    std::int32_t step,unknown_456,fading,fade;              // 452
    std::int32_t car,tuning_course;     // 468  both are handed to the routine that counts a car's tuning steps in a course (0C10A580)
    std::int32_t letters,maker,colour;  // 476  of the name; of the car
    std::uint32_t name_letters;         // 488  where the five letters of the name are
    std::int32_t page,editing;          // 492
    std::uint32_t car_sheets[3],unknown_512;                // 500  three more sheets of pictures
    std::int32_t confirm,next_page;     // 516  the buttons
    std::uint8_t may_leave,unknown_525[3];                  // 524
};
struct SettingsInMemory {               // iSelCardCheck, from +1432
    std::uint32_t wheels[kSettings];    // 1432  iBound
    std::int32_t shown,editing,line;    // 1452
    float line_place[kSettings][3];     // 1464
    std::int32_t kept[kSettings],draft[kSettings];          // 1524
};
static_assert(sizeof(CheckScreenInMemory)==84&&sizeof(SettingsInMemory)==132);

// The whole screens.
struct BuyScreenInMemory {MenuScreenInMemory screen;std::uint32_t unknown_440;BuyScreen buy;std::uint32_t unknown_504[2];};         // iSelCardBuy, 512 bytes
struct ReplaceScreenInMemory {MenuScreenInMemory screen;std::uint32_t unknown_440;ReplaceScreen replace;};                           // iSelCardRenew and iSelCardSucceed, 492 bytes
static_assert(sizeof(BuyScreenInMemory)==512&&sizeof(ReplaceScreenInMemory)==492&&offsetof(BuyScreenInMemory,buy)==444);

// Renewing a card in the slot takes a while, so this check begins with the machine at work.
struct RenewedCheck {std::int32_t step,updates;};
void update_renewed_check(RenewedCheck& s,bool& may_leave,int renewal,int failed_step,const CounterInput& in,Counter& counter);  // 0C10ECC0

// ---- Left over: a card after the race --------------------------------------------------------------------------------------------------
// Nothing found in the program opens these two.

struct SaveScreen {                     // iSelSave, from +444
    std::int32_t updates,fade,fading;
    std::uint32_t unknown_456;
    std::int32_t step;                  // 460
    std::uint8_t out_of_time,unknown_465[3];
};
void update_save_screen(SaveScreen& s,CounterWork& w,std::uint32_t name_menu,const CounterInput& in);            // 0C132F40

enum class BoxStep : std::int32_t {Start=0,TakingCard=1,Menus=2,Empty=6,Jammed=7};
struct CardBox {
    virtual int answer()=0;             // 0C0AF820  0 done, 3 failed, anything else: busy
    virtual bool take_new_card()=0;     // 0C0AF900
    virtual bool reader_is_empty()=0;   // 0C0B09C0
    virtual void run_menus()=0;         // 0C11B900
    virtual void show(BoxStep problem)=0;                                   // "NO CARD IN BOX!", "CARD CHOKED!"
protected:
    ~CardBox()=default;
};
void update_card_box(BoxStep& step,bool box_empty,CardBox& box,Counter& counter);                               // 0C123200

// ---- The cleaning card -----------------------------------------------------------------------------------------------------------------

struct CleaningReader {
    virtual int answer()=0;             // 0C0AF820  updates the reader, shows the card message and hands back the reader's status: 0 done; 2 the card waits in the slot to be taken out (ReaderStatus::WaitEject), which ends the cleaning
    virtual Shutter shutter()=0;
    virtual void open_shutter()=0;      // 0C0AF9A0
    virtual bool waiting_for_card()=0;
    virtual void clean()=0;             // 0C149940  asks for the cleaning card and runs it through
    virtual void look()=0;              // 0C149A00
    virtual bool empty()=0;             // 0C0B09C0
protected:
    ~CleaningReader()=default;
};
enum CleaningText : std::int32_t {kNoText=0,kCleaning=2,kGetCard=7};        // in CardDesk::display
enum CleaningState : std::int32_t {kCleaningNow=0,kInsertCard=1,kTakeCard=2,kCleaned=3};        // 0C4019A0, which the counter uses for a Problem
bool clean_reader(CardDesk& d,std::int32_t& state,CleaningReader& r);       // 0C0B2A00; true when finished
}   // namespace idas3
