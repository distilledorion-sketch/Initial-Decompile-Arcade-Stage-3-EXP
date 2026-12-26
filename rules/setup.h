// How a race is set up: time limit, extensions, starting order.
#pragma once
#include "race_flow.h"
#include "../story/rivals.h"

namespace idas3 {

struct TimeTables {                     // seconds, by the cabinet's difficulty setting (0 to 4) and then
    const std::int32_t (*story)[31];    // 0C29F180  by rival
    const std::int32_t (*versus)[18];   // 0C29F3EC  by course and direction
    const std::int32_t (*attack)[18];   // 0C29F554  time attack and Bunta Challenge
    const std::int32_t (*all_course)[9];// 0C29F6BC  by course
    // Seconds gained at each extension line, up to six
    const std::int32_t (*story_extra)[6],(*versus_extra)[6],(*attack_extra)[6],(*all_course_extra)[6];      // 0C29F770, 0C29FA58, 0C29FC08, 0C29FDB8
};
constexpr int kGraceSeconds=7;
struct ClockStart {
    RaceProgress& race;
    RaceClock &limit,&elapsed;
    RaceTimes& times;
    std::int32_t* extension_seconds;    // 0C2F4BD8
    int difficulty;
    int time_left_over;                 // 0C2F4BD4  from the course before, in an all-course attack
    const RaceSetup& setup;
    const RivalRecords& records;
    int start_segment;                  // CourseMarks::start
    const TimeTables& tables;
};
void start_race(ClockStart& s);          // 0C0671A0; two cabinets add a little, see start_linked_race() in versus/linked_race.h
}   // namespace idas3
