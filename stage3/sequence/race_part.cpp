#include "race_part.h"

namespace idas3 {

RaceMode race_mode(RaceOwner owner,int course){
    switch(owner){
    case RaceOwner::Story:return kVersusComputer;
    case RaceOwner::TwoPlayers:return kVersusCabinet;
    case RaceOwner::TimeAttack:return kTimeAttack;                           // also for the attack on four passes, although the race has rules for it (mode 3): one reason why it cannot work, see time_attack/README.md
    case RaceOwner::Bunta:break;                             // except this, which is never made
    }
    return course==kAllCoursesNumber?kAllCourseAttack:kTimeAttack;
}

namespace {
void make_sure(RacePart& p,int course,RaceInside& race){
    if(p.exists)return;
    race.create(race_mode(p.owner,course));p.exists=true;
}
}   // namespace
void load_race(RacePart& p,int course,RaceInside& race){make_sure(p,course,race);race.load();}
void open_race(RacePart& p,int course,RaceInside& race){make_sure(p,course,race);race.open();}
bool update_race_part(RaceInside& race){race.update();return race.finished();}
void close_race(RacePart& p,RaceInside& race){
    if(!p.exists)return;
    race.close();race.destroy();p.exists=false;
}

void keep_result(RaceOutcome& kept,RaceTimes& kept_times,int outcome,float gap,const RaceTimes& times){kept={outcome,gap};kept_times=times;}
void after_linked_race(CabinetState& mine,bool host){if(host)mine.boost_off=0;}

// The original does not check for an empty list and would read low addresses then.
void pass_on(const ScreenList& list,NetworkNews news){if(!list.empty)list.running->read(news);}
}   // namespace idas3
