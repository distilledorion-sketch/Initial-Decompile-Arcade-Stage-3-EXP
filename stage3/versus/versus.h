// A race against another player from the challenge to the rematch: which screen follows, who stays and who has to pay.
#pragma once
#include "link.h"
#include "../story/rivals.h"

namespace idas3 {

// Switches of this cabinet, 0C320038. Two of them are also shown to the other cabinet, and three are the other cabinet's.
enum ModeFlag : int {
    kMayBeChallenged=1,                 // set by the screens of a game against the computer, the standby and the finish; cleared by the countdown, at the end of a time attack and when a race against a player begins
    kScreenClear=2,kRaceShown=6,        // 2: the cover that fades the screen is fully clear (0C0C5200 sets and clears it). 6: from the standby (0C05B680) until the race is over (0C05C280)
    kChallenger=3,                      // came as the challenger; without it the player is the champion
    kWonLast=4,                         // won the race that just ended
    kAskAgain=7,                        // only asked for and cleared in challenge_accepted(); no routine of the game sets it
    kOpen=10,kWantsRace=11,             // the player accepts challenges; he wants a race now. Copied to CabinetState
    kOtherOpen=13,kOtherWantsRace=14,kOtherUnknown=15                         // read from there
};
struct ModeFlags {
    std::uint32_t& bits;
    CabinetState& mine;
    const CabinetState& other;
    bool linked_cabinet;                // there is one
    bool on(int flag);                  // 0C16D1E0
    void set(int flag);                 // 0C16D440
    void clear(int flag);               // 0C16D500
};
bool challenge_accepted(ModeFlags& f,std::uint32_t& result_flags);              // 0C16DE80: leave whatever is going on and race

// How often the champion may win before he has to pay again. A test menu setting, 0 to 7.
constexpr std::int32_t kStreakLimits[8]={0,1,3,5,10,20,30,99999999};            // 0C050160

// The names in the debug messages are A_VERSUS_SELECT, A_VERSUS_CONFIRM and so on.
enum class VersusScreen : std::int32_t {
    Select=0,Waiting=1,EnemyInfo=2,Confirm=3,CourseLoad=4,Race=5,SessionClose=6,Result=7,LoserWait=9,Continue=10,EjectCard=11,GameOver=12,
    Leave=13                            // back to a game against the computer
};
inline VersusScreen first_versus_screen(bool host){return host?VersusScreen::Select:VersusScreen::EnemyInfo;}      // 0C088F60: only the host chooses the course
struct VersusGame {
    ModeFlags& flags;
    PlayerRecord& record;               // the streak on the linked cabinets is record.second_run
    int streak_limit;
    bool may_continue;                  // test menu
    bool paid;                          // on the continue screen
};
VersusScreen next_versus_screen(VersusScreen now,VersusGame& g);                 // 0C089140

// The host's choice becomes the race on both cabinets. loading_picture: 0 to 11, drawn by lot by the host.
void agree_on_race(Cabinets& c,RaceSetup& s,std::int32_t& music,int loading_picture);        // part of 0C08A8A0
bool opponent_ready(const CabinetState& other,int updates);                      // part of 0C08A580: the guest leaves the screen about the opponent
bool loser_may_leave(const CabinetState& other);                                 // part of 0C17A500
// The loser has paid and the winner has not decided yet.
enum class Rematch {Wait,Race,OpponentGone};
bool opponent_gone(const CabinetState& other,ModeFlags& f);
Rematch rematch(const CabinetState& other,ModeFlags& f);                         // part of 0C179500

// ---- Before the first race: ten seconds in which someone can join ------------------------------------------------------------------------
constexpr int kJoinUpdates=599;
bool stop_waiting(int updates_left,bool start_pressed,const CabinetState& other,int players);      // 0C031320, only the host decides
}   // namespace idas3
