// The first moment of a race: what the driving code is told, and what it starts from (original routine 0C159720).
#pragma once
#include "../cards/player_data.h"
#include "../contact/contact.h"
#include "../race/race.h"
#include "../rival/rival.h"

namespace idas3 {

// Everything the driving code knows about the race. It copies this from the player's data and never looks there again, so whatever happens to the card
// during a race cannot change how the car drives.
struct RaceFacts {
    std::int32_t *course_direction;     // 0C9015CC  course * 2 + direction
    std::int32_t *raining;              // 0C9015FC
    std::int32_t *snow_course;          // 0C9015C0
    std::int32_t *opponent;             // 0C9015E0
    std::int32_t *driver;               // 0CAA9868  the same for the code that drives him; only set when the program does
    std::int32_t *car,*rival_car;       // 0C901654, 0C9015F8
    std::int32_t *past_results;         // 0C901644  the byte of this opponent: wins and losses
    std::int32_t *difficulty;           // 0C9015D0  how often the story was finished
    std::int32_t *engine_level;         // 0C9015F0
    std::int32_t *tuning_course;        // 0C901600  written, never read by the driving code
    std::int32_t *automatic;            // 0C9015C4
    std::int32_t *versus,*boost_off;    // 0C9015E4, 0C9015D4
    std::int32_t *high_rev_engine;      // 0C9015F4
    std::int32_t *wheel_weight;         // 0C9015EC  the player's own setting, for the force in the steering wheel
    std::int32_t *navigator;            // 0C9015DC  written, never read by the driving code
    std::int32_t *game_mode;            // 0C901648
    std::int32_t *bunta_levels;         // 0C901604, 8 of them
    std::int32_t *unknown_c901640;      //           written, never read
    std::int32_t *wheel_power;          // 0C9015D8
};

struct StartingPlace {Vec3 position,rotation;};             // rotation: pitch, facing, roll
struct RaceStart {
    int course_direction,unknown;
    StartingPlace own;
    int rival;                          // kNoOpponent, kOtherCabinet or somebody the program drives (loading/race.h)
    StartingPlace rival_place;
    std::int32_t line,line_of_evo5;     // the game's address of the opponent's driving line, and of the one for the driver of the Evolution V
};
// All that is remembered for the advice after the race. It starts as a copy of a template in the program, which is empty except for the addresses of the lists.
struct RaceReport {
    DriveReport driving;                // 0C91FB0C
    std::int32_t unknown_68;
    std::int32_t section_times[2][5];   // 0C91FB54  SectionTimes in story/screens_lesson.h
    std::uint32_t bends[9];             // 0C91FB7C  BendLog in display/advice_map.h
};
static_assert(sizeof(RaceReport)==148);
struct StartTables {                    // by car, and by opponent
    const std::int32_t *layout;         // 0C284EF4
    const std::int32_t *accelerator_history;                // 0C285098  how many updates the accelerator is averaged over: 16 to 128
    const std::int32_t *turn_in_interval;                   // 0C283E08  by opponent (!), see DrivingWork::turn_in_interval_mask
    const std::int32_t *model_of;       // 0C31FE9C  the car of each opponent
    const RaceReport* empty_report;     // 0C270B08
};
struct DrivingKnobs {float *used[9],*unused[12];std::int32_t* unknown_c900efc;};    // see reset_knobs
struct WholeRace {
    const RaceFacts& facts;const DrivingKnobs& knobs;const StartTables& tables;
    PlayerCar& car;CarSnapshot& shown;Drivetrain& engine;DrivingWork& work;ContactWork& contact;RaceReport& report;
    RivalCar* rivals;CarSnapshot* rivals_shown;RoadProbe* rival_probes;             // 8 rivals, although only number 1 is ever used
    CarSnapshot* shared;PlayerCar& safe_car;                // copies for the other parts of the game
    std::int32_t &update_counter,&race_updates,&line,&crash_sound_ready,&unknown_c8ff37c;
};
// `random` is one number from 0 to 32767; it is only used for one value nobody was found to read.
// Its parts: the player's data 0C133240, his car 0C1595C0 and 0C15EE00, no rivals 0C15ADC0, the rival 0C15AE00, copies for the others 0C157A80.
void start_driving(WholeRace& w,const RaceStart& s,const PlayerData& player,int operator_wheel_power,int boost_off,int random);        // 0C159720
}   // namespace idas3
