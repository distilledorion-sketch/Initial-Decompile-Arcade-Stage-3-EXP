// Time attack: which screen follows, what counts as a record, what is saved, and the points.
#pragma once
#include "../garage/garage.h"
#include "../records/ranking.h"
#include "../story/rivals.h"

namespace idas3 {

// The run that has just been driven; part of the time attack object, from +50 (hexadecimal, like all offsets here).
struct AttackRun {
    std::uint32_t times,unknown_54[2];  // 50  game address of the RaceTimes
    std::int32_t outcome;               // 5C  an Outcome (rules/finish.h): 0 and 1 reached the goal, 2 and 3 ran out of time
    std::uint32_t look;                 // 60  see car_look()
    std::int32_t leg;                   // 64  in an all-course attack: the course number, 2 to 5
    struct {RaceTimes times;std::uint32_t methods;} legs[9];                    // 68  by course number
    std::int32_t place;                 // 218  in the cabinet's top ten, 10 = not in it
    std::uint8_t in_top_ten,best_for_car,personal_best,unknown_21f;             // 21C
    TimeRecord entry;                   // 220
    std::uint8_t unknown_230[16],again; // 230, 240  the player paid for another run
};
static_assert(offsetof(AttackRun,place)==0x1c8&&offsetof(AttackRun,entry)==0x1d0&&offsetof(AttackRun,again)==0x1f0);
inline bool ran_out_of_time(int outcome){return outcome>1;}

// The settings and records this part needs. Everything starting 0C31C is about the player and mostly lives on the card.
struct Player {                         // 0C31C9C8
    std::int32_t letter[5];             // name, in the game's own character codes
    std::int32_t colour,manual,points,letters;                                  // 14
};
constexpr std::uint8_t kNoLetter=0xdd;
constexpr int kSlots=36;                // nine courses, two directions, dry and wet: personal_best_slot() in rules/race_flow.h
struct PersonalRecords {
    std::int32_t* time;                 // 0C31CA4C  0 = none yet
    std::int32_t* night;                // 0C31CADC  was the best time driven at night
    std::int32_t (*at_line)[3];         // 0C31CB90  the clock at each section line of that run
};
constexpr int kAllCourses=9;            // the "course" of an all-course attack

// ---- Screens ------------------------------------------------------------------------------------------------------------------------
// Names as in the game's debug messages (A_TA_SELECT, ...). CourseResult is A_TA_RESULT_EX.
enum class AttackScreen : std::int32_t {
    Select=0,CourseLoad=1,Race=2,Result=3,Lecture=4,SessionClose=5,Check=6,NameEntry=7,Register=8,Ranking=9,Password=10,Continue=11,EjectCard=12,
    GameOver=13,CourseResult=14,Leave=15
};
// The screen `now` is over. After an all-course leg this also stores its times and counts on to the next. Of the next course only the direction is set; its number is missing (README.md).
AttackScreen next_attack_screen(AttackScreen now,AttackRun& run,RaceSetup& setup,const RaceTimes& times,const std::int32_t* leg_direction,
    bool has_card,bool may_continue);                                           // part of 0C07AB60; 0C07B1A0, 0C07B1E0. leg_direction: 0C246CC4

// ---- Sections -----------------------------------------------------------------------------------------------------------------------
int sections_of(int course);            // 3 at Myogi, 2 at Usui, 4 everywhere else
struct SectionComparison {              // 0C91FB0C, for the result screen and the lesson after it
    std::uint8_t unknown_0[12];
    std::int32_t checkpoints;           // C  crossed in this run
    std::uint8_t unknown_10[56];
    std::int32_t total,section[4];      // 48  this run
    std::int32_t best_total,best_section[4];                                    // 5C  the player's own best run before it
};
static_assert(sizeof(SectionComparison)==112);
void compare_sections(SectionComparison& c,const RaceTimes& times,int outcome,const RaceSetup& setup,const PersonalRecords& personal);  // part of 0C07CC60

// ---- Records ------------------------------------------------------------------------------------------------------------------------
void check_records(AttackRun& run,const RaceTimes& times,const RaceSetup& setup,const Player& player,int card_key,bool has_card,
    const CourseRecords& records,const PersonalRecords& personal);              // 0C07E300
struct Registration {
    AttackRun& run;
    const RaceTimes& times;
    const RaceSetup& setup;
    const Player& player;
    bool has_card;
    CourseRecords& records;             // for this course, direction and weather
    PersonalRecords personal;
    const std::int32_t (*slowest)[10];  // 0C261648  by weather and course: a slower time gets no password
    std::int32_t& password_time;        // 0C31CE20
    SaveRange& save;
};
void register_time(Registration& r);                                             // 0C07E7E0

// ---- Points ------------------------------------------------------------------------------------------------------------------------
struct AttackPoints {                   // part of the result screen's data
    std::int32_t unknown_0,sections;    // 0
    std::int32_t total,section[4];      // 8
    std::int32_t unknown_1c[2];         // 1C
    std::int32_t for_racing,for_finishing,for_records,earned,bank;              // 24
    std::int32_t unknown_38,fewer_sections;     // 38  1 at Myogi and Usui, which have 3 and 2 sections in place of 4
};
static_assert(sizeof(AttackPoints)==64);
struct AttackPrizes {
    const std::int32_t (*per_course)[2][2];     // 0C2A1194  by course and direction: for racing and for finishing. 1,000 and 2,000 everywhere
    const std::int32_t* per_record;     // 0C2A1224  a course record 1,000, best with this car 500, personal best 500
};
std::uint32_t car_look(const Parts& parts,int colour);                           // colour and parts in one word, for the record tables
void attack_points(AttackPoints& p,AttackRun& run,const RaceTimes& times,const RaceSetup& setup,const Player& player,const Parts& parts,
    const CourseRecords& records,const PersonalRecords& personal,const AttackPrizes& prizes);       // 0C07DD00

// ---- Which section times the card keeps --------------------------------------------------------------------------------------------
// The card has room for the section times of eight slots. `order` (0C31CDB0) lists all 36, most recently driven first; the first eight keep theirs.
constexpr int kSlotsWithSections=8;
enum class KeepSections : std::int32_t {
    No=0,Ask=1,                         // the eighth would lose its section times: the screen says which one
    Refused=2,                          // the player held the brake and pressed VIEW
    Yes=3
};
KeepSections keep_sections(const std::uint8_t (&order)[kSlots],const RaceSetup& setup,const PersonalRecords& personal,int goal_time,int outcome,bool has_card);    // part of 0C07D5C0
KeepSections answer_keep_sections(KeepSections now,int brake,std::uint8_t pressed);       // part of 0C07D960
void finish_keep_sections(std::uint8_t (&order)[kSlots],KeepSections answer,const RaceSetup& setup);    // part of 0C07D960, when the result screen closes
}   // namespace idas3
