// The first moment of every menu before a race: what the clock shows, what is selected, what was forgotten. selection.cpp goes on from here.
// The table of all screens is ../sequence/STARTS.md.
#pragma once
#include "../cards/counter.h"
#include "selection_colour.h"
#include "selection_name.h"

namespace idas3 {

// Two lengths of fading in: the menus with cars and faces need half as long as the plain ones.
constexpr int kLongFade=kFade,kShortFadeIn=kFade/2;

// ---- Before the race ------------------------------------------------------------------------------------------------------------------

// The maker menu opens on the maker of the car you had. The way to the hidden Impreza is open again, and starts at its first step.
void open_maker_menu(MakerMenu& m,int maker,const std::int32_t* position_of,const SecretCode& code);      // 0C12C800; 0C26A72C by Maker
void open_transmission_menu(TransmissionMenu& m,std::int32_t& clock,int manual);                           // 0C124440
// Seven menus of tuning courses look the same, but an old card at the shop remembers the course it had: choosing another one costs its parts.
void open_tuning_course_menu(TuningCourseMenu& m,std::int32_t& clock,std::uint8_t& out_of_time,int car,int course,bool changing_course,int courses,
    const std::int32_t* rival_with_car);                                     // part of 0C129CC0; 0C26B790 by car
void open_colour_menu(ColourMenu& m,std::int32_t& clock,int colour);         // 0C1703C0
struct NameFades {std::int32_t updates,fade;std::uint32_t overlay;std::int32_t unknown_584,phase,unknown_592;std::uint8_t fading;};      // from +572
int open_name_entry(NameEntry& n,NameFades& f,std::int32_t& clock,const std::int32_t* old_name,int old_length,bool changing_name);       // 0C126C20  returns the key under the cursor
void open_save_screen(SaveScreen& s,std::int32_t& clock);                    // 0C132C20

// The menu always starts on the story. Two more things are worked out here that nothing found looks at:
// - an entry price for the Bunta Challenge: 1,000 points, from level 10 on every course 2,000, from level 20 on 4,000. The menu asks for 4,000 anyway, and no level goes beyond 15.
// - whether the player has any time attack record at all (has_a_time).
int open_mode_menu(ModeMenu& m,std::int32_t& clock,const std::int32_t* best_time,const std::int32_t* bunta_level);                      // 0C1259C0  returns that price, +540; 0C31CA4C, 0C31CDD4
// The story's course menu, always from the first course. In a time attack, which has a menu of its own, it would have a tenth entry: (?) the attack on four courses in a row that no
// menu leads to. The list of courses has nothing for it today; the word after it happens to be 0, Myogi.
struct CourseMenuStart {std::uint8_t time_attack,unknown_493,out_of_time;};  // from +492
void open_course_menu(CourseMenu& m,CourseMenuStart& s,std::int32_t& clock,int game_mode);                 // 0C114B20
}   // namespace idas3
