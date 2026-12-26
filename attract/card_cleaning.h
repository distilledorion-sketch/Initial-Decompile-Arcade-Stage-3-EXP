// CARD CLEAN, the second screen after switching on: asks somebody to put the cleaning card into the card reader. It comes when enough cards have been read, see
// cleaning_due() in ../cards/cabinet.h. The cleaning itself: clean_reader() in ../cards/counter.h.
#pragma once
#include <cstdint>

namespace idas3 {

struct CardCleaningScreen {
    std::int32_t updates;               // 84   for the row of dots
    std::uint8_t wanted;                // 88   the screen is worth showing. 1 from the start; 0 once it has been seen
};
enum class CleaningLine {None,InsertCard,Cleaning,GetCard};                 // "PLEASE INSERT CLEANING CARD", "NOW CLEANING" and dots, "PLEASE GET CLEANING CARD"
struct CleaningHost {
    virtual bool due()=0;                                   // 0C035960
    virtual void begin()=0;                                 // 0C0B0B20  the job of the reader
    virtual bool finished()=0;                              // 0C0B2A00  one step of the cleaning
    virtual int text()=0;                                   // 0C0B0BE0  a CleaningText of counter.h
    virtual bool waits_for_card()=0;                        // 0C0AEF80
    virtual void show(CleaningLine line,int dots)=0;
    virtual void forget_cards()=0;                          // 0C032B80  no card since the last cleaning
    virtual void save_mark()=0;                             // 0C032BC0  reads the clock and saves the date and time as CabinetMemory::cleaned_at (EE14, ten bytes); the name save_mark is misleading
    virtual void leave()=0;
protected:
    ~CleaningHost()=default;
};
struct CleaningMarks {std::uint32_t cleaned,asked_for;};    // 0CBFBF04, 0CBFBF08: near the end of the memory, where they survive the test menu (?)
constexpr std::uint32_t kCleanedSinceStart=0x87654321;

void open_card_cleaning(CardCleaningScreen& s,CleaningHost& h);             // 0C035760
void update_card_cleaning(CardCleaningScreen& s,CleaningMarks& m,CleaningHost& h);          // 0C0357A0
}   // namespace idas3
