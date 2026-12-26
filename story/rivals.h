// The story: who you race, where, in what weather, for how many points, and what comes after.
#pragma once
#include "../rules/finish.h"

namespace idas3 {

// The numbers used everywhere for the opponents. Names as in the game's own test menu.
enum Rival : std::int32_t {
    Itsuki,Kenji,Shingo, Toru,Atsuo,Mako, Tokyo,Kenta,Keisuke1, Iketani,Nakazato,Sudo1,Ryosuke1,Takumi1, Seiji,Sudo2,Kai, Miki,
    Daiki,Sakai,Tomo, Nobuhiko,Sakamoto,Wataru, Kyoko,Ryosuke2,Evo5,Evo6, Keisuke2,Takumi2,Bunta
};
enum Course : std::int32_t {Myogi,Usui,Akagi,Akina,Happogahara,Irohazaka,Shomaru,Tsuchisaka,AkinaSnow};

struct RivalEntry {                     // 0C31D8A8, one per rival; 32 bytes
    std::int32_t night,direction,car,course;
    std::int32_t course_model;          // course * 2 + night: which scenery to load
    std::int32_t wet_first_time,wet_after_losing,wet_after_winning;
};
static_assert(sizeof(RivalEntry)==32);

struct RaceSetup {                      // 0C31C99C, what the next race will be
    std::int32_t game_mode;             //  0  a GameMode
    std::int32_t course,night,direction;//  4
    std::int32_t player_car,rival_car;  // 16
    std::int32_t rival;                 // 24
    std::int32_t course_model;          // 28  course * 2 + night
    std::int32_t wet;                   // 32
};
constexpr std::uint32_t kSpecialRival=0x10000000;                          // (?) in the result flags: Kyoko, Ryosuke's second race, Bunta

void set_up_rival(RaceSetup& s,int rival,const RivalEntry* rivals,const RivalRecords& records,std::uint32_t& flags);     // 0C133CA0
int next_rival(int beaten,std::uint32_t flags);                             // 0C134600
bool course_was_cleared_before(int course,int just_beaten,const RivalRecords& records);      // 0C1342C0

// ---- Points -----------------------------------------------------------------------------------------------------------
struct RacePoints {                     // part of the result screen's data, from +20 (hexadecimal)
    std::int32_t unfinished;            // 20  time ran out
    std::int32_t for_racing;            // 24
    std::int32_t for_winning;           // 28
    std::int32_t for_the_gap;           // 2C
    std::int32_t total;                 // 30
    std::int32_t bank;                  // 34  what the player will have
    std::uint8_t lost_points,unknown_39[3];                 // 38
};
struct PointTables {
    const std::int32_t (*per_rival)[4]; // 0C2A0F5C  for racing him, and for the first, second and every later win
    const float* per_metre;             // 0C2A114C  by course; Bunta Challenge 0C28FD90
    const std::int32_t* gap_limit;      // 0C2A1170  by course; Bunta Challenge 0C28FDB0
    const std::int32_t* bunta_prize;    // 0C28FD78  three, by level
    const std::int32_t* bunta_penalty;  // 0C28FD84  three, negative
};
void story_points(RacePoints& p,const PointTables& t,const RaceSetup& s,int outcome,float gap,const RivalRecords& records,int bank);     // end of 0C0915C0
void bunta_points(RacePoints& p,const PointTables& t,const RaceSetup& s,int outcome,float gap,const std::int32_t* bunta_level,int bank); // end of 0C187FA0
struct VersusStanding {bool won,challenger;std::int32_t wins_in_a_row,champions_wins,streak_limit;};     // 0C31CB88, 0C32003C, cabinet setting
void versus_points(RacePoints& p,const VersusStanding& v,int outcome,float gap,int bank);     // end of 0C177A60
bool can_afford_another(const std::int32_t* bunta_level,int bank);          // 0C185F00  nothing found that calls it

// ---- Bunta Challenge --------------------------------------------------------------------------------------------------
int bunta_menu_course(int item,int level);                                  // 0C1347C0
void set_up_bunta_race(RaceSetup& s,int course,const std::int32_t* bunta_level,const RivalEntry* rivals,const RivalRecords& records,std::uint32_t& flags);    // part of 0C184240

// ---- What comes next --------------------------------------------------------------------------------------------------
// The scenes of the story, with the names the developers left in their debug messages (A_VISIT_...).
enum class Scene : std::int32_t {
    Select=0,RivalAppear=1,CourseLoad=2,Race=3,SessionClose=4,Result=5,RivalWin=6,RivalLose=7,ConquestPass=8,Continue=9,
    RivalChallenge1=10,RivalChallenge2=11,RivalChallenge3=12,ActionSelect=13,Ending=14,BuyCard=15,EjectCard=16,GameOver=17,
    Leave=18
};
enum class NextAction : std::int32_t {None=0,RaceNext=1,ChooseRival=2,Ending=3};       // chosen on the win or lose screen
Scene next_scene(Scene now,int outcome,bool paid,NextAction action,bool has_card);     // part of 0C08E400

// The Bunta Challenge has its own, shorter list.
enum class BuntaScene : std::int32_t {ChooseCourse=0,RivalAppears=1,CourseLoad=2,Race=3,SessionClose=4,Result=5,Win=6,Lose=7,EjectCard=8,GameOver=9,Leave=10};
BuntaScene next_bunta_scene(BuntaScene now,int outcome,bool has_card);                                  // part of 0C185C60
}   // namespace idas3
