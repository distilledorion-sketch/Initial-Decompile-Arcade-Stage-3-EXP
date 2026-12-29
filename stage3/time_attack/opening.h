// The first moment of the time attack's screens: which are left out, how long the lesson stays, where the course menu starts. And the special result page.
#pragma once
#include "course_choice.h"
#include "time_attack.h"
#include "../story/screens_lesson.h"
#include "../story/selection.h"

namespace idas3 {

// ---- The course screen (iSelVsCrs), also for two players ------------------------------------------------------------------------------------
struct LastCourse {std::int32_t course,direction,night,wet;};                // 0C31CE50: what was raced last. Kept until the cabinet is switched off (?), whoever plays
struct CourseScreenStart {              // from +440
    std::int32_t fade;std::uint32_t fading,overlay;
    std::int32_t phase,updates;         // 452
    std::int32_t question_updates;      // 460  the answer to one question is shown for this long: half a second
    std::int32_t place;                 // 464  in the menu
    std::int32_t question,asked;        // 468  a CourseQuestion
    std::uint8_t show_again,unknown_477[3];                                 // 476
    std::int32_t courses;               // 480
    std::uint32_t unknown_484,list;
    std::uint8_t out_of_time;           // 492
};
// A time attack starts on the course of the one before, with all its answers. Two players always start at Myogi, by day and dry.
void open_course_screen(CourseScreenStart& s,RaceSetup& setup,std::int32_t& clock,const LastCourse& last);         // 0C1375E0

// ---- After the race --------------------------------------------------------------------------------------------------------------------------
// The lesson is left out for whoever gave up. It stays 20 instead of 15 (long) seconds after a clean run, which has the most to look at (?).
struct LessonStart {bool shown;std::int32_t clock;};
LessonStart open_lesson(std::uint32_t result_flags,LessonKind kind);         // part of 0C18ACE0
// The ranking opens only for a run that is in it and reached the goal; without one the page closes itself at once.
struct OwnRankingStart {bool shown;std::int32_t row,updates,car_delay;};     // the record holder's car drives in after a second and a half
OwnRankingStart open_own_ranking(int outcome,int place);                     // 0C07EE00
// The password for Sega's ranking page: only for a time below the limit of the course (`slowest`, 0C261648, by weather and course).
bool shows_password(std::uint32_t time,const std::uint32_t (&slowest)[2][10],int course,int wet);                  // part of 0C07F860

// ---- The page with the password -----------------------------------------------------------------------------------------------------------------
// It draws itself with draw_password() in ../panels/password.h.
struct PasswordPage {                   // from 28 into PasswordPanel
    enum Phase : std::int32_t {Opening,Reading,Closing,Closed} phase;
    std::int32_t unknown_4,fade;        // fade: 15 = black
    std::int32_t closing;               // 12  the whole screen goes black at the end. At the beginning it is only this page
    std::int32_t pictures;              // 16  counted by the drawing code
};
// `clock` is left alone except by `tick`, the clock of all menus. Returns true when the page is over. 0C1307E0
struct PageClock {virtual std::int32_t tick()=0;protected:~PageClock()=default;};       // 0C1341A0, 0C134680: what is left
bool update_password_page(PasswordPage& p,bool confirm,PageClock& clock);

// ---- "RESULT SP" ------------------------------------------------------------------------------------------------------------------------------
// The page after all courses of an attack on four, which no menu leads to. The Bunta Challenge has the same page,
// down to the last instruction, and nothing creates that one either.
enum class Curtain : std::int32_t {None=0,Opening=1,Open=2,Closing=3,Closed=4};                                 // the state of a fade, +16
struct SpecialResult {std::int32_t updates,phase;};                          // from +84. phase: 0 opening, 1 four seconds, 2 closing
// `gone`: the fade says that it has finished. Returns true when the page is over.
bool update_special_result(SpecialResult& r,Curtain& curtain,bool gone,bool start_pressed);                     // 0C0829E0, 0C18A480
}   // namespace idas3
