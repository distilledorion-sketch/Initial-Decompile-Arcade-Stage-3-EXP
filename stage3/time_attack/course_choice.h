// Choosing course, direction, weather and time of day, for a time attack and for a race between two cabinets.
#pragma once
#include "../story/rivals.h"

namespace idas3 {

constexpr std::int32_t kCourseMenu[9]={Myogi,Usui,Akagi,Akina,Irohazaka,AkinaSnow,Happogahara,Shomaru,Tsuchisaka};      // 0C26BBB0, the order on the screen

// The questions, one after the other. Choosing a course again keeps the other answers from last time; a different one resets them.
enum class CourseQuestion : std::int32_t {Course=0,Direction=1,Weather=2,Night=3,Done=4};
void choose_course(RaceSetup& s,int course);                                     // part of 0C137C40
CourseQuestion next_question(CourseQuestion answered,RaceSetup& s);              // part of 0C138540
}   // namespace idas3
