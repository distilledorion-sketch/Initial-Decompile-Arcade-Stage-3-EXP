// What the machine does with a card: reading it, saving, selling a new one, printing on it, and the messages when something is wrong.
//
// The card reader is slow. Every procedure here is called once per update, asks the reader for one thing, and goes on when that is done.
#pragma once
#include "player_data.h"
#include "../rules/finish.h"

namespace idas3 {

// The reader's answers. The names come from the original's diagnostic screen.
enum class CardPlace : std::int32_t {None=0,Inside=1,AtSlot=2,Other=3};
enum class Shutter : std::int32_t {Error=0,Closed=1,Open=2,Moving=3};
enum class ReaderFault : std::int32_t {
    Ok=0,Read=1,Write=2,Stuck=3,Print=4,ReadTrack1=5,ReadTrack2=6,ReadTrack3=7,ReadTracks12=8,ReadTracks13=9,ReadTracks23=10,ShutterFault=11,Unknown=12
};

struct CardReader {
    virtual void update()=0;            // 0C0AF820
    virtual bool busy()=0;              // 0C2FA3C8
    virtual CardPlace card()=0;         // 0C2FAD34
    virtual Shutter shutter()=0;        // 0C2FAD40
    virtual bool failed()=0;            // 0C40199C is 3
    virtual bool waiting_for_card()=0;  // 0C2FAD3C is 3
    virtual bool empty()=0;             // 0C0B09C0  no card, no fault, nothing to do
    virtual void forget_fault()=0;      // 0C0AF860  also takes the message off the screen
    virtual void look()=0;              // 0C149A00  where is the card?
    virtual void cancel()=0;            // 0C149860
    virtual void reset_shutter()=0;     // 0C1481A0
    virtual void open_shutter()=0;      // 0C0AF9A0
    virtual void close_shutter()=0;     // 0C0AFA20
    virtual void take_in()=0;           // 0C0AFAA0
    virtual bool read()=0;              // 0C0AFF20  false: no card to read
    virtual void write()=0;             // 0C0AFF80
    virtual void eject()=0;             // 0C0AF960
    virtual void new_card()=0;          // 0C0AF900  from the stack in the cabinet
    virtual void cross_out()=0;         // 0C0B0580  sends the printer one line: 22 spaces, the two codes ESC g 2 and ESC g 3 (0C25FDD0) and a carriage return, if a card is ready. What the codes do to the print is not known
    virtual void print_front()=0;       // 0C0B02A0  see printing.h
    virtual void print_courses()=0;     // 0C0B0620
    virtual bool print_stars()=0;       // 0C0B0780
protected:
    ~CardReader()=default;
};
struct CardData {
    virtual bool load(int version)=0;   // 0C0AFD00, 0C0AFDC0, 0C0AFE80  for versions 1 to 3: is it one, and if so unscramble it
    virtual void use(int version)=0;    // 0C0AFB80, 0C0AFB20, 0C0AFB60  hand it to the player data
    virtual void pack()=0;              // 0C0AFB00  write_card()
    virtual void scramble()=0;          // 0C0AFC60  make_stripe()
    virtual void remember()=0;          // keeps a copy of the stripe
    virtual bool unchanged()=0;         // and compares it with what was read now
    virtual bool prepare_star()=0;      // 0C0AEAA0  see printing.h; false: not yet
protected:
    ~CardData()=default;
};

enum CardError : std::uint32_t {kWrongCard=1,kNoCard=2,kReaderError=4,kShutterOpen=8};        // one bit each
struct CardDesk {                       // 0C2FAE64
    std::int32_t star_step;             //      see printing.h
    std::int32_t unknown_4;
    std::uint32_t enabled;              // AE6C
    std::int32_t step;                  // AE70  what is being waited for, 19 = finished, 20 = failed
    std::int32_t display;               //      for the test screens
    std::int32_t waited;                // AE78
    std::uint32_t error;                // AE7C  a CardError
    std::int32_t failed_step;           // AE80
    std::int32_t unknown_32;
    std::int32_t stars_at_once;         // AE88  1, 2 or 4
    std::uint8_t star_slot,unknown_41[3];
    std::int32_t star_row,star_column;  // AE90
    std::int32_t print_row,print_column;// AE98
    std::int32_t single_star;           // AEA0
};
static_assert(sizeof(CardDesk)==64);

enum : std::uint32_t {                  // in PlayerData::flags
    kNotSaved=0x100,                    // the card is used up and was not replaced: this game is not saved
    kBlankFront=0x40                    // a card from the stack that has nothing printed on it yet
};
struct CardJob {CardDesk& desk;CardReader& reader;CardData& data;PlayerData& player;};

// Each returns true when it is finished.
bool take_card(CardJob& j);             // 0C0B1220
bool read_card_data(CardJob& j);        // 0C0B1380
bool give_card_back(CardJob& j,bool report_missing);        // 0C0B15C0
bool go_on_without_card(CardJob& j,bool open);              // 0C0B2600
bool first_save(CardJob& j);            // 0C0B1700  of a card that was just bought
bool replace_card(CardJob& j);          // 0C0B1820
bool replace_old_version(CardJob& j);   // 0C0B1DA0
bool renew_in_place(CardJob& j);        // 0C0B1C20
bool finish_game(CardJob& j,bool blank_front);              // 0C0B2160
bool finish_without_saving(CardJob& j); // 0C0B2720

// Which of the twelve messages goes on the screen, or -1, and what the screens ask about.
struct ReaderState {ReaderFault fault;bool failed,answers,no_stock,line_error,controller_failed;};
enum class Problem : std::int32_t {     // 0C4019A0  what the screens ask about; from Read on it needs an answer
    None=0,Other=3,Read=4,Save=5,Print=6,Jam=7,Shutter=8,WrongCard=9,NoNewCards=10,NoAnswer=11,Line=12,Reader=13
};
struct CardMessage {int message;Problem problem;};          // Problem::None: leave it as it was
CardMessage card_message(CardDesk& d,const ReaderState& r); // 0C0AF440

// The screen that returns the card after the game. Most problems are tried again by themselves first.
struct ReturnScreen {
    std::int32_t unknown_0,updates;
    std::uint8_t unknown_8[256];
    std::uint8_t done,unknown_265[3];
    std::int32_t prompt;                // 268  not 0: the reader's notice is drawn. The number only says which problem asked for it: 1 writing or printing failed five times, 2 problem 8, 3 problem 7 after five tries, 4 problem 4 or 9, 5 the others
    std::int32_t waiting_for_player;    // 272
    std::int32_t retries,since_failure; // 276
};
static_assert(sizeof(ReturnScreen)==284);
struct ReturnHelp {
    virtual bool has_reader()=0;        // 0C0B0AE0  switched off in test mode?
    virtual void start_over()=0;        // 0C0B0B20
    virtual void draw_message()=0;      // 0C0AF3E0
    virtual void draw(int picture)=0;   // 1 and 2 always, 0 and 3 while the card waits in the slot
    virtual void draw_background()=0;   // 0C112E60  the game's logo on blue, repeated in a grid (see attract/station_page.h)
    virtual void alarm()=0;             // 0C141F40
protected:
    ~ReturnHelp()=default;
};
struct ReturnButtons {bool confirm,skip;};                  // confirm: VIEW CHANGE held and START pressed.  skip: SHOT1 of the first joystick (devtools/desk.h). A finished cabinet has no such button
void return_card(ReturnScreen& s,CardJob& j,Problem& problem,ReturnButtons b,ReturnHelp& help);     // 0C047E80

// The screen that asks for the card before the game.
enum class InsertStage : std::int32_t {FadeIn=0,Read=1,WithoutCard=2,Leave=3,Return=4,LinkLost=5};                   // LinkLost: three seconds, then the card is left out
struct InsertScreen {
    std::uint8_t unknown_0[64];
    std::uint32_t next;                 //  64  which screen follows: its number * 65536 + 4, or 1 or 32 for "nothing"
    std::uint8_t unknown_68[8];
    std::uint32_t after_normal,after_used_up,after_old_version,after_colour;     //  76  numbers of screens
    std::uint8_t unknown_92[352];
    std::int32_t updates;               // 444
    std::uint8_t unknown_448[16];
    InsertStage stage;                  // 464
    std::uint8_t unknown_468[4];
    std::int32_t leaving,fade,no_card;  // 472
    std::uint8_t unknown_484[4];
    std::uint8_t card_error,unknown_489[3];
    std::int32_t reason;                // 492  why the card comes back: 1 it cannot be used, 2 it could not be read, 3 the reader has a problem
    std::uint8_t link_lost,unknown_497[1239];
    std::int32_t card_is_in;            // 1736
};
static_assert(sizeof(InsertScreen)==1740&&offsetof(InsertScreen,reason)==492&&offsetof(InsertScreen,updates)==444);
struct InsertHelp {
    virtual bool has_reader()=0;        // 0C0B0AE0
    virtual bool card_in_place()=0;     // 0C0B0A20
    virtual void start_over()=0;        // 0C0B0B20
    virtual void restore_player()=0;    // 0C133880  forgets everything that was read from the card
    virtual void keep_player()=0;       // 0C133840
    virtual void refuse_sound()=0;      // 0C141F80
    virtual void show_reading(bool on)=0;
    virtual int full_menu_time()=0;     // 0C192780
    virtual void draw(bool card_error)=0;
protected:
    ~InsertHelp()=default;
};
struct InsertButtons {bool view_held,start_held,start_pressed,wheel_or_pedal;};
void insert_card(InsertScreen& s,CardJob& j,Problem& problem,InsertButtons b,InsertHelp& help);    // 0C0FE660

enum class CardStart {Normal,Replace,TakeOver};             // go on, sell a new card because this one is used up, or because it is from an older game
CardStart use_card_once(PlayerData& p);                     // part of 0C0FE660
}   // namespace idas3
