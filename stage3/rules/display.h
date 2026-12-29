// The numbers handed to the race display every update, and the two things the game notices about your driving on the side.
#pragma once
#include "race_flow.h"

namespace idas3 {

struct TimesToBeat {std::int32_t course_record,car_record,personal_best,has_card;};     // time attack only. personal_best 0 = none
struct RaceDisplay {                    // race object + 57C points to it
    std::int32_t unknown_0;             //  0
    std::int32_t time_limit;            //  4
    std::int32_t player_behind;         //  8
    std::int32_t gear;                  // 12
    std::int32_t manual;                // 16  1 = manual gearbox
    std::int32_t dial;                  // 20  which tachometer
    std::int32_t unknown_24;            // 24
    std::int32_t total_time;            // 28  with the courses before it in an all-course attack
    std::int32_t split[4];              // 32  between checkpoints; the last one is still running
    TimesToBeat to_beat;                // 48
    std::int32_t to_course_record;      // 64  negative = you are faster
    std::int32_t to_personal_best;      // 68
    std::int32_t unknown_72;            // 72  copied from 0C400948
    std::int32_t no_section_yet;        // 76
    std::int32_t no_personal_best;      // 80
    float speed_kmh;                    // 84
    float tachometer;                   // 88
    float player_progress;              // 92  0 to 1 along the course, for the bar
    float rival_progress;               // 96  -1 = not shown
    float gap;                          // 100 metres, positive = player in front
    std::uint32_t show;                 // 104 which parts to draw
};
static_assert(offsetof(RaceDisplay,split)==32&&offsetof(RaceDisplay,show)==104);
enum ShowBits : std::uint32_t {
    kShowMirror=1,kShowDistance=2,kShowTimes=4,kShowSectionsShort=8,kShowSectionsLong=16,kShowSection1=0x20,kShowSplit2=0x40,kShowSplit3=0x80,kShowSplit4=0x100,
    kShowTimeLeft=0x400,kShowNames=0x800,kShowTachometer=0x1000,kShowRace=0x2000,kShowSpeed=0x4000,kShowTimesToBeat=0x8000,kShowDifference=0x20000,kShowSigns=0x7e00000,
    kHideEverything=0x80000000
};

// Passing with the headlights off. The rivals have extra lines for it, and so does the game's own test menu ("BLIND").
struct BlindAttack {std::int32_t state;};               // 0C2F4DD0
struct OilCrash {std::int32_t state,updates_left,wall_hits;};       // 0C2F4DD4
enum : std::uint32_t {kOilCrash=0x1000000,kBlindAttack=0x2000000};      // in the result flags

struct DisplayInputs {
    RaceProgress& race;
    const CoursePath& path;
    int time_limit,race_time,attack_time,unknown_400948;
    const RaceTimes& times;
    float speed,tachometer;
    int gear;
    bool outside_view,player_lights,rival_lights,has_card;
    const CarSnapshot& player_shown;
    int wall_hits;
    const CourseRecords& records;
    const std::int32_t* personal_best;                  // 0C31CA4C
    const std::int32_t (*personal_section)[3];          // 0C31CB90
    BlindAttack& blind;
    OilCrash& oil;
    std::uint32_t& result_flags;
    std::int32_t& extension_updates;                    // race object + 578
};
int update_display(RaceDisplay& out,DisplayInputs& in);     // 0C0654E0; returns 1 to play the counting-up sound
}   // namespace idas3
