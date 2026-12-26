// A whole race of two linked cabinets, put together: link.h has the single decisions, this has the order in which one cabinet takes them. The phases, the loop and everything
// else are those of any other race (rules/race_flow.h, rules/rules.h).
#pragma once
#include "../rules/race_flow.h"
#include "../rules/setup.h"
#include "link.h"

namespace idas3 {

// The start, after start_race(): the host counts as being in front until the first comparison, where every other race begins with the player behind; and it sends the full time limit ahead. 0C0671A0
void start_linked_race(ClockStart& s,Cabinets& c);

// Both cars are shown where the last messages say they are, the own one too: it is drawn, and judged by the rules, from the copy that has come back over the cable (0C4007EC, second snapshot of
// the car object, 0C062FE8). Only the driving itself, and the collision with the other car, use the car as it really is. Part of 0C062DE0
void take_linked_cars(CarSnapshot& own_seen,CarSnapshot& other_seen,const CabinetState& own_received,const CabinetState& other);

// The rules for one update, instead of update_rules(). r.player_position and r.rival_position are the cars as shown. 0C05C040
void update_linked_rules(RaceRules& r,Cabinets& c,const CarSnapshot& own_seen,const CarSnapshot& other_seen);

// The standby, instead of update_standby(). 0C05B760
struct LinkedStandbyPhase {
    Standby& standby;
    std::int32_t& updates_together;
    Cabinets& cabinets;
    std::int32_t &opponent_level,&champion_streak;bool champion_known;
};
struct LinkedSounds {virtual void boost_off()=0;protected:~LinkedSounds()=default;};       // 0C1420C0(4, 1): both have voted against the boost
void update_linked_standby_phase(LinkedStandbyPhase& s,LinkedSounds& sounds);

// The finish, instead of update_finish(): the result is only kept when the other cabinet has arrived here, too. f.player_shown is the own car as
// it came back over the cable here, and the gap in Finish (rules/finish.h) is linked_gap(). 0C05C4A0
void update_linked_finish(FinishStage& f,MeetingPoint& meeting,const Cabinets& c,bool still_linked);
}   // namespace idas3
