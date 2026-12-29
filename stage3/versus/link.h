// Two cabinets, one race: what each cabinet tells the other, and who decides what.
//
// Every cabinet keeps a block of 720 bytes that is sent to the other one all the time. Nothing is asked for and nothing is confirmed: a
// cabinet writes its own block and reads the last one it received. One of the two is the host. Both simulate their own car only; the host
// decides everything that has to be the same on both screens.
#pragma once
#include "../garage/garage.h"
#include "../rules/experience.h"
#include "../rules/rules.h"

namespace idas3 {

constexpr std::uint32_t step_name(const char (&s)[5]){return static_cast<std::uint32_t>(s[0])<<24|static_cast<std::uint32_t>(s[1])<<16|static_cast<std::uint32_t>(s[2])<<8|static_cast<std::uint32_t>(s[3]);}

struct CabinetState {                   // 720 bytes
    std::uint32_t settings;             // 0    cabinet 0 sends its test menu settings when the game starts, and they count for both. See share_settings()
    std::int32_t scene;                 // 4    set while the course loads: 0 in the story (0C090040), 2 in a time attack, 3 if its course is number 9 (0C07C2E0)
    std::int32_t course,course_model,direction,night,wet;                       // 8
    std::int32_t music,unknown_32;      // 28
    // Written by the host during a race
    std::int32_t player_behind;         // 36   the host's own car is behind
    std::int32_t limit,elapsed;         // 40   both clocks
    Place host_travelled,guest_travelled;                                       // 48   how far along the course the two cars are (end of 0C0680C0)
    std::int32_t beep,shown_limit;      // 64   for the display of the time limit
    std::uint8_t boost_off,unknown_73[3];                                       // 72
    float lead;                         // 76   metres the host's car is ahead
    std::int32_t standby_updates;       // 80   before the race: which of the twelve loading pictures to show
    std::uint8_t unknown_84[4];
    // Who is playing
    std::int32_t cabinet;               // 88
    std::uint8_t absent,taking_part,unknown_94[2];      // 92   absent: a cabinet with this set is passed over when the other one is looked for (0C16DCA0); the game itself only ever stores 0. taking_part: somebody plays here
    std::int16_t mode;                  // 96   what the cabinet is doing, 0 to 16
    std::uint8_t drifted,coin,inviting; // 98   drifted: the frame counters have moved against each other since the last update. coin: one just went in. inviting: shows "come and join"
    std::uint8_t open_to_challenge,wants_race;    // 101  mode flags 10 and 11 (versus.h). While a cabinet waits for a second player the first means that
    std::uint8_t unknown_103,boost_vote,unknown_105;                            // 103
    std::uint8_t name[6],letters,unknown_113[3];                                // 106
    std::int32_t car,parts[9],colour,extra[2];                                  // 116
    std::int32_t wins,losses,level,run,streak,points,story_progress;            // 168  streak: wins in a row on the linked cabinets
    CarSnapshot own_car,other_car;      // 196  other_car: the other one's car as this cabinet last received it
    // Written by each cabinet about its own car
    std::int32_t extensions;            // 532  time extension lines crossed
    std::int32_t at_goal;               // 536
    std::uint8_t car_active,unknown_541[3];                                     // 540
    std::uint32_t step;                 // 544  a four-letter name: where in the program this cabinet is waiting
    std::int32_t frames,frames_ahead;   // 548
    std::uint32_t unknown_556;
    std::int32_t best[9][2][2];         // 560  personal bests by course, direction, weather
    std::int32_t best_at_night[2];      // 704  a bit per course and direction, dry and wet
    std::uint32_t region;               // 712  the first word of the board's own record (0C202140), the same word the warning screen reads as the country (attract/first_screens.h). Machines with different ones refuse to play each other
    std::uint8_t bunta_challenge,unknown_717[3];                                // 716
};
static_assert(sizeof(CabinetState)==720&&offsetof(CabinetState,lead)==76&&offsetof(CabinetState,car)==116&&offsetof(CabinetState,wins)==168&&offsetof(CabinetState,own_car)==196&&
    offsetof(CabinetState,extensions)==532&&offsetof(CabinetState,step)==544&&offsetof(CabinetState,best)==560&&offsetof(CabinetState,bunta_challenge)==716);

struct Cabinets {
    bool host;                          // this cabinet is the host
    CabinetState& mine;                 // about to be sent
    const CabinetState& other;          // the last one received from the first other cabinet that is not absent
    const CabinetState& of_host;        // the last one received from the host. The host receives its own as well, a little later than it was written
};

// ---- Meeting points -----------------------------------------------------------------------------------------------------------------
// Before anything that both have to start together, a cabinet writes a name into `step` and waits until it reads the same name from the
// other one, plus a few updates so that the other one has seen it too.
struct MeetingPoint {std::uint32_t methods,updates_since,name;};                 // 12 bytes
void arrive(MeetingPoint& p,CabinetState& mine,std::uint32_t name);              // 0C05A240
bool both_here(MeetingPoint& p,const CabinetState& other);                       // 0C05A280, once per update; true from the fifth on
bool both_at(const CabinetState& own_received,const CabinetState& other,std::uint32_t name);      // 0C05A6A0, without the extra updates

// ---- The race -----------------------------------------------------------------------------------------------------------------------
void share_cars(CabinetState& mine,const CarSnapshot& own,const CarSnapshot& other,bool own_active);    // 0C069E40
void share_race(Cabinets& c,const RaceClock& limit,const RaceClock& elapsed,float lead);                // end of 0C05FDC0
void update_linked_clocks(RaceRules& r,const Cabinets& c,const CarSnapshot& other_shown);               // 0C067D00
LinesCrossed linked_lines(const RaceProgress& race,const CourseMarks& marks,const CabinetState& other,int clock_option);       // 0C067A80
void linked_places(RaceProgress& race,Cabinets& c);                              // 0C068A60
float linked_gap(const Cabinets& c);                                             // 0C06A420, positive = player in front

constexpr std::uint32_t kStandbyStep=step_name("RSTB");
enum class StandbyStep {Waiting,Running,Done};
struct LinkedStandby {std::int32_t &updates,&updates_together;};
StandbyStep update_linked_standby(LinkedStandby& s,Cabinets& c,std::int32_t& opponent_level,std::int32_t& champion_streak,bool champion_known);    // part of 0C05B760
bool linked_result(RaceProgress& race,MeetingPoint& finish,const Cabinets& c,bool still_linked);     // part of 0C05C4A0; true when the result stands

// The frame counters of the two cabinets are compared. One place acts on the result (`drifted`): the wait for a second player counts its patience only while it is 0 (0C175BA0, lobby.cpp).
void count_frame(Cabinets& c);          // 0C16DCA0

// ---- Loading, and the vote against the boost --------------------------------------------------------------------------------------
constexpr std::uint32_t kLoadingStep=step_name("LD01"),kLoadedStep=step_name("LD02");
enum class LoadingEvent {None,Load,StartRace};
LoadingEvent update_linked_loading(std::int32_t& updates,std::uint8_t& loaded,MeetingPoint& meeting,Cabinets& c,int brake,int& curtain);  // part of 0C08B500
void count_boost_votes(Cabinets& c);    // 0C16DD40

// ---- What the other cabinet is told about the player -----------------------------------------------------------------------------------
struct LinkedPlayer {
    const std::int32_t* letter;         // 0C31C9C8
    std::int32_t letters,points,car;    // 0C31C9E8, 0C31C9E4, 0C31C9AC
    const PlayerRecord& record;         // 0C31CB6C
    std::int32_t story_progress;        // 0C31CB8C
    bool bunta_challenge;
    const std::int32_t *best,*night;    // 0C31CA4C, 0C31CADC
};
void share_standing(CabinetState& mine,const LinkedPlayer& p);                   // 0C16D740
void share_player(CabinetState& mine,const LinkedPlayer& p,int mode);            // 0C16DB80
void share_car(CabinetState& mine,const LinkedPlayer& p,int cabinet,const Parts& parts,int colour);     // part of 0C08B500, while loading: a clean start
}   // namespace idas3
