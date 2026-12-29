#include "linked_race.h"

namespace idas3 {

void start_linked_race(ClockStart& s,Cabinets& c){
    start_race(s);
    if(!c.host)return;
    s.race.player_behind=0;
    c.mine.beep=0;c.mine.shown_limit=s.limit.time;
}

void take_linked_cars(CarSnapshot& own_seen,CarSnapshot& other_seen,const CabinetState& own_received,const CabinetState& other){
    own_seen=own_received.own_car;other_seen=other.own_car;
}

void update_linked_rules(RaceRules& r,Cabinets& c,const CarSnapshot& own_seen,const CarSnapshot& other_seen){
    r.player_seen=&own_seen;
    update_progress(r);
    if(c.host){c.mine.host_travelled={r.race.player.segments,r.race.player.along};c.mine.guest_travelled={r.race.rival.segments,r.race.rival.along};}
    watch_direction(r);
    const LinesCrossed l=linked_lines(r.race,r.marks,c.other,r.clock_option);
    cross_lines(r,l);
    if(l.extension)c.mine.extensions=r.race.next_extension;
    if(l.goal)c.mine.at_goal=1;
    linked_places(r.race,c);
    update_linked_clocks(r,c,other_seen);
}

void update_linked_standby_phase(LinkedStandbyPhase& s,LinkedSounds& sounds){
    Standby& y=s.standby;const int updates=y.updates;
    if(updates==1){standby_sounds(y);if(s.cabinets.mine.boost_vote)sounds.boost_off();}
    LinkedStandby waiting{y.updates,s.updates_together};
    const StandbyStep step=update_linked_standby(waiting,s.cabinets,s.opponent_level,s.champion_streak,s.champion_known);
    if(step!=StandbyStep::Waiting)standby_pictures(y,updates,step==StandbyStep::Done);
}

void update_linked_finish(FinishStage& f,MeetingPoint& meeting,const Cabinets& c,bool still_linked){
    if(f.race.challenger||f.phase.result_kept||linked_result(f.race,meeting,c,still_linked))update_finish(f);
    else draw_views(f.race,f.outside_view,f.stage);
}
}   // namespace idas3
