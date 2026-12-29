// What every screen of a play starts with: its clock, its sounds, its tune, where the cursor stands, and what it tells the other cabinet.
//
// Opening a screen is mostly creating pictures. The few numbers that decide something are here in one table; where an opening has to think, it is a
// routine of its own: story/opening.h, time_attack/opening.h, versus/opening.h. STARTS.md explains the table; the raw list of what each opening calls is ../OPENINGS.md.
#pragma once
#include "../hardware/sound.h"
#include "../versus/link.h"

namespace idas3 {

enum Tune39 : std::int8_t {             // of the 39 tunes in 0C31DF04; the names are those of the files
    kSameTune=-1,kTuneType=0,kTuneSelect=1,kTuneResult=2,kTuneBunta=33,
    kTuneAfterLoss=34,kTuneAfterWin=35,                                     // AFTER_L, AFTER_W: seen from the rival. AFTER_L is what you hear when *he* has lost
};
enum class Cursor : std::int8_t {
    None,
    List,                               // turning the wheel moves on, holding it straight stays: turn_list()
    Dial                                // every choice has its own part of the wheel's travel; `first` is where a straight wheel points: turn_dial()
};
constexpr std::int8_t kDepends=-1;      // on the car, the course, the last game ...

struct ScreenStart {
    std::uint32_t original;             // the routine that opens it
    const char* name;                   // in capitals: from the developers' own debug message
    std::int16_t clock;                 // updates. 0 = no clock, or the one before runs on
    std::int8_t second;                 // how many of them the screen counts as a second: 80 in the menus, 60 after a race
    std::int8_t sounds;                 // a set of Sounds, -1 = the same as before
    std::int8_t tune;                   // a Tune39
    Cursor cursor;std::int8_t choices,first;
    const char* tells;                  // CabinetState::step, four letters for the other cabinet. Null = nothing new
};
extern const ScreenStart kScreenStarts[];
extern const int kScreenStartCount;
constexpr int seconds_shown(const ScreenStart& s){return s.clock/s.second;}
}   // namespace idas3
