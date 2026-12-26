// The race as one screen among others, and news from the network that every list of screens hands down to the screen that is running.
//
// The race is built for all modes in the same way; story, time attack and two players each have a small screen around it. They differ in one number, the
// RaceMode, and in what they do with the result. (Classes ARivalRace, ARaceTA, ARaceVS.)
#pragma once
#include "../rules/rules.h"
#include "../versus/link.h"

namespace idas3 {

enum class RaceOwner {
    Story,                              // also the Bunta Challenge
    TwoPlayers,
    TimeAttack,
    Bunta                               // HRaceBunta. Nothing creates it. It is a copy of the time attack's, down to the attack on four courses, so there would be nobody to race against:
};                                      // (?) the challenge was begun as a copy of the time attack, and then the story's race was taken
constexpr int kAllCoursesNumber=9;      // the "course" that stands for four in a row
RaceMode race_mode(RaceOwner owner,int course);                              // part of 0C0907E0, 0C08BCA0, 0C07C8A0, 0C1871C0

struct RaceInside {                     // the race itself, 1,748 bytes; its rules are in ../rules, its loading in ../loading
    virtual void create(RaceMode mode)=0;                                    // 0C05D240
    virtual void load()=0;              // 0C061B00
    virtual void open()=0;virtual void update()=0;virtual void close()=0;    // Init, Exec, Exit
    virtual void destroy()=0;
    virtual bool finished()=0;          // it says so once
protected:
    ~RaceInside()=default;
};
struct RacePart {RaceOwner owner;bool exists;};
// The loading screen calls load_race() before this screen opens, so the race usually exists already.
void load_race(RacePart& p,int course,RaceInside& race);                     // 0C090A80, 0C08BF60, 0C07CC20, 0C1876A0
void open_race(RacePart& p,int course,RaceInside& race);                     // 0C090960, 0C08BE20, 0C07CA40, 0C1874C0
bool update_race_part(RaceInside& race);                                     // 0C0909A0, 0C08BE80, 0C07CB00, 0C187580  true: leave
void close_race(RacePart& p,RaceInside& race);                               // 0C090A00, 0C08BEE0, 0C07CB60, 0C1875E0

// At the goal the race hands its result to that screen, which keeps it for the ones that follow. (The time attack also compares sections: time_attack.h.)
struct RaceOutcome {std::int32_t outcome;float gap;};                        // an Outcome (rules/finish.h); metres
void keep_result(RaceOutcome& kept,RaceTimes& kept_times,int outcome,float gap,const RaceTimes& times);                // 0C090AC0, 0C08BFA0, 0C1876E0
// Two players: the host also calls the boost vote off, so that the next race starts with the boost on.
void after_linked_race(CabinetState& mine,bool host);                        // part of 0C08BFA0

// ---- News from the network -------------------------------------------------------------------------------------------------------------------------
// Whoever runs a list of screens passes each piece of news to the screen that is on, unread: seven classes, six routines each. Attract mode 0C02E6A0 to
// 0C02E7E0, the game 0C04FB00 to 0C04FC40, one play 0C0514A0 to 0C0515E0, alone 0C076C20 to 0C076D60, two players 0C055BA0 to 0C055CE0; the time attack
// 0C07B540, 0C07B580 and the linked race 0C0895C0, 0C089600 only have the last two.
enum class NetworkNews {Ready=1,Hosting,Invited,Joined,Closed,Command};      // methods of ambNetworkIF, 8 bytes apart; the last (?)
struct NewsReader {virtual void read(NetworkNews n)=0;protected:~NewsReader()=default;};
struct ScreenList {bool empty;NewsReader* running;};
void pass_on(const ScreenList& list,NetworkNews news);
}   // namespace idas3
