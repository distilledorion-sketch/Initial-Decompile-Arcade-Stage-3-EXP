// From switching on to a picture, and what lies around every update: the settings of the test menu, the loop of the program, the test button, and starting over.
#pragma once
#include "../attract/attract.h"

namespace idas3 {

// ---- The settings of the test menu -----------------------------------------------------------------------------------------------------------------------
// 36 bytes in the EEPROM of the cabinet; in memory: 0C04FCC0. The test menu itself is another program.
struct Settings {
    std::uint32_t game,revision;        //  0  "BHRA", 0
    std::uint32_t play;                 //  8  bits 0-3 how hard (0 to 4, 2 is normal), bits 4-5 seat of this cabinet (SeatRole in ../hardware/network.h). The upper three
                                        //     bytes are 128, 32 and 32 from the factory (?)
    std::uint32_t switches;             // 12  bits 0-1 for testing: 1 and 2 stop the time limit. Bit 4 a card reader is there. Bits 6-7: 1 gives a challenged player only 3
                                        //     seconds to answer. Bits 8-11 how many wins in a row a player may have: 0, 1, 3, 5, 10, 20, 30, no limit (7, as
                                        //     delivered); 0C050160. Bit 16 endurance test. The rest is unknown
    ClosingTimes closing;               // 16
};
static_assert(sizeof(Settings)==36);
constexpr std::uint32_t kNormalSwitches=0x734,kSwitches=0x3ffff,kEnduranceTest=0x10000;
constexpr std::int8_t kNeverCloses=24;  // o'clock

constexpr std::uint32_t kSettingsOfThisGame=0x42485241;      // "BHRA"
enum class SettingsFound {Both=0,First=1,Second=2,Neither=3};               // kept twice, like the best times. Which copies were good

struct SettingsMemory {
    virtual bool too_small()=0;                             // 0C203100 below 36 bytes. Then the program stops for good
    virtual void wait_for_board()=0;                        // 0C200B40
    virtual SettingsFound read(Settings& s)=0;              // 0C203000
    virtual void write()=0;                                 // 0C203060, with all interrupts off, and a pause after it
protected:
    ~SettingsMemory()=default;
};
// Returns false if the program must stop. 0C04FF20
bool load_settings(Settings& s,SettingsMemory& m);
void reset_settings(Settings& s,SettingsMemory& m);         // 0C04FE20

// ---- The program -----------------------------------------------------------------------------------------------------------------------------------------
struct Program {                        // from 44 bytes into the object
    std::uint32_t drawn;                // 44  the answer of the drawing code after the last picture
    std::uint32_t updates;              // 48
    std::uint32_t started;              // 52  a time, taken when the loop begins
    std::uint8_t unknown_56,runs,unknown_58[2];             // 57  runs: 0 leaves the loop, and everything is built anew
};
struct ProgramHelp {
    virtual std::uint32_t now()=0;                          // 0C1F7100
    virtual void read_buttons()=0;                          // 0C2050A0, 0C1F8320, 0C1F8CE0
    virtual bool shows_pictures()=0;                        // 0C99A8C8  always 1. Only a leftover routine could change it, see FrameGate in hardware/diagnostics.h
    virtual void begin_picture()=0;                         // 0C1F8F80, 0C1FBC60
    virtual void update()=0;                                // 0C023480  everything that is on the screen
    virtual void exchange_with_other_cabinet()=0;           // 0C05A3A0
    virtual std::uint32_t end_picture()=0;                  // 0C1F9000
    virtual bool board_is_ready()=0;                        // 0C200B40
    virtual bool board_is_busy()=0;                         // 0C1FEB00
    virtual void tell_board(std::uint8_t updates)=0;        // 0C2029A0  sign of life for the watchdog (?)
    virtual void wait_for_picture()=0;                      // 0C1DB8C0
    virtual bool test_button()=0;                           // 0C92ECC1 bit 7, 0C92F102 bit 4
    virtual void leave_for_test_menu()=0;                   // the program's method +88, 0C0218E0, and then 0C201920
protected:
    ~ProgramHelp()=default;
};
void run(Program& p,ProgramHelp& h);    // 0C021440  until `runs` is 0

// Around it: 0C0206E0 takes 13 MB of memory for models and calls 0C030560. That one loads the settings and the best times, notes the seat, and then repeats for ever: join the
// other cabinet with an empty packet of 720 bytes (0C05A340), set `runs`, run(). So a game that "starts over" begins here again, without a look at the settings.

// Before the test menu: the drawing is stopped, then the program counts to 16.5 million and waits until the board is ready. 0C0218E0
constexpr int kPauseBeforeTestMenu=16500001;

// ---- The attract mode begins (A_GSEQ_ADVERTISE) -------------------------------------------------------------------------------------------------------------
enum class ReaderAnswer : std::int32_t {CardInside=4,CannotReturn=20};
struct AttractBegin {
    virtual void first_screen()=0;                          // the sequence's own method +56, with 0
    virtual bool has_card_reader()=0;                       // 0C0B0AE0
    virtual void return_card()=0;                           // 0C0B0B20
    virtual bool reader_is_done()=0;                        // 0C0B0C40
    virtual ReaderAnswer reader_answer()=0;                 // 0C0B0BC0
    virtual void ask_for_card()=0;                          // PLEASE GET CARD!
    virtual void report_reader()=0;                         // CAN'T EJECT!
    virtual void wait_for_picture()=0;
    virtual void silence()=0;                               // 0C1416A0 with 0
    virtual void clear_packet()=0;                          // what the other cabinet reads, 720 bytes
    virtual bool endurance_test()=0;                        // the setting above
    virtual void restart_endurance_test()=0;                // 0C15A1A0, 0C0B0B80
protected:
    ~AttractBegin()=default;
};
void begin_attract_mode(AttractBegin& h);                   // 0C04F7A0
}   // namespace idas3
