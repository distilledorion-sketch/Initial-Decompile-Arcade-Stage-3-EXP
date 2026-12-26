// The rankings on the screen: the ones shown while nobody plays, and the one after a time attack that made the top ten.
#pragma once
#include "course_choice.h"
#include <cstddef>

namespace idas3 {

// ---- While nobody plays -------------------------------------------------------------------------------------------------------------------
struct RankingShow {                    // part of the screen object, from +58 (hexadecimal)
    std::int32_t item;                  // 58  course, by its place in kCourseMenu
    std::int32_t time_left;             // 5C  updates until the next table
    std::int32_t table;                 // 60  item * 2 + direction
    std::int32_t unknown_64,wet;        // 64
    std::int32_t by_car,page;           // 6C  the best time of every car instead of the top ten; four pages
    std::int32_t car_delay;             // 74  updates before the record holder's car drives in
    std::uint32_t car;                  // 78
};
struct RankingPage {bool by_car;int course,direction,wet,page;};
enum RankingButtons : std::uint8_t {kTurnPage=0x30};        // the gear lever moved up or down (kShiftDown, kShiftUp in driving/driving.h); 0C92ED40 is what was newly pressed on the lever's panel
constexpr int kTableUpdates=900;        // 15 seconds
// Returns what to show now. `last_item` (0C2EF2A0) is the course this screen started with: when the time runs out and another course comes up,
// `leave` is set and the title screen can go on. A player who presses VIEW stays as long as he likes, up to three minutes.
RankingPage update_ranking_show(RankingShow& s,std::int32_t& last_item,std::int32_t& total_left,bool& changed,std::uint8_t turned,std::uint8_t pressed,bool& leave);      // part of 0C02F1C0

// ---- After a time attack --------------------------------------------------------------------------------------------------------------------
// The rows appear one after the other, eight updates apart. The player's own row then blinks, lit a quarter of a second in every second.
bool own_row_lit(int updates,int place);                                         // part of 0C07F340

// The screen of the ranking shown while nobody plays, as it lies in memory.
struct RankingScreenInMemory {          // AAdvRanking, 192 bytes
    std::uint32_t unknown_0[21];
    std::uint32_t page;                 //  84  the three-dimensional page with the rows and the page marks (d3yRanking, 268 bytes, made at 0C02EA60)
    RankingShow show;                   //  88
    std::uint8_t changed,unknown_125[3];                    // 124  a button asked for another page
    std::int32_t car_number;            // 128  the record holder's car, from the record's word; with fitted_parts given to the car that is shown
    std::uint32_t fitted_parts,unknown_136[2];
    std::int32_t turned;                // 144  the car's angle: begins at -8192 and loses 80 per update (0C02EA60, 0C02F8E0)
    std::uint32_t times;                // 148  the cabinet's memory, where the tables of best times are looked up
    std::int32_t step;                  // 152
    std::uint32_t unknown_156;
    std::int32_t total_left;            // 160  updates until the screen gives up: three minutes
    std::uint32_t unknown_164[7];
};
static_assert(sizeof(RankingScreenInMemory)==192&&offsetof(RankingScreenInMemory,show)==88&&offsetof(RankingScreenInMemory,total_left)==160);
}   // namespace idas3
