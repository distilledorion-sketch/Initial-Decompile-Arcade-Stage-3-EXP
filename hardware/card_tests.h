// Starting the card reader, and the programs that test it: the developers' screen "Card Test" and the endurance test of a whole cabinet.
// They use the same desk and the same steps as the procedures of a game (cards/session.h).
#pragma once
#include "card_reader.h"

namespace idas3 {

struct TestReader : CardReader {        // what the tests need beyond a game
    virtual bool wait_eject()=0;        // ReaderStatus::WaitEject
    virtual void start()=0;             // 0C147FC0  opens the port at 9600 baud, 8 bits, even parity, and calls start_unit(true)
    virtual void load_letter(int n)=0;  // 0C149BC0  n: which of the 20 pictures, stored as number n+1
    virtual void set_print()=0;         // 0C149E20
    virtual bool box_empty()=0;         // 0C2FAD4C
protected:
    ~TestReader()=default;
};
struct TestJob {CardDesk& desk;TestReader& reader;CardData& data;Problem& problem;};

// Every one is called once per update and returns true when it is finished.
bool start_card_reader(TestJob& j);     // 0C0B2880  after switching on
bool check_card_reader(TestJob& j,bool endurance_test);     // 0C0B3140  once per round of the attract film

bool return_any_card(TestJob& j);       // 0C0B0C40
bool test_reading(TestJob& j);          // 0C0B0DE0
bool test_writing(TestJob& j);          // 0C0B0F40
bool test_printing(TestJob& j,bool from_box);               // 0C0B1080
bool test_everything(TestJob& j);       // 0C0B2C00  new card, write, print, read back, compare, return
void endurance_step(TestJob& j);        // 0C0B2EE0  never ends

struct CardTestScreen {                 // "Card Test" in the developer menu
    std::uint8_t unknown_0[24];
    std::int32_t unknown_24,running,selected,step;          // selected and step are shown as MODE and EXEC SEQ
};
enum CardTest : std::int32_t {kReadTest=0,kWriteTest,kPrintTestFromBox,kPrintTestInserted,kCleaningTest,kFullTest};     // READ TEST, WRITE TEST, PRINT TEST (STOCKER Ver.), PRINT TEST (INSERT Ver.), CLEANING, TEST
struct CardTestHelp {
    virtual void start_over()=0;        // 0C0B0B20
    virtual bool clean()=0;             // 0C0B2A00  see cards/counter.h
    virtual void next_player()=0;       // the next made-up player, with the next number
protected:
    ~CardTestHelp()=default;
};
void update_card_test(CardTestScreen& s,TestJob& j,bool start_pressed,bool view_pressed,CardTestHelp& help);            // 0C151D60
}   // namespace idas3
