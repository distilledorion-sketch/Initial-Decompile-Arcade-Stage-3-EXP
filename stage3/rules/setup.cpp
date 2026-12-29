#include "setup.h"
#include <algorithm>

namespace idas3 {

void start_race(ClockStart& s){
    RaceProgress& race=s.race;
    for(PlaceRecord* p:{&race.player_place[0],&race.player_place[1],&race.rival_place[0],&race.rival_place[1]})p->place={s.start_segment,0};
    race.player.segments=race.rival.segments=0;race.player.along=race.rival.along=0;
    race.sample=0;
    race.phases_done=race.next_checkpoint=race.next_extension=race.next_section=0;
    race.time_before_extension=0;race.extending=0;
    s.times.checkpoints=s.times.sections=0;s.times.goal=-1;

    // ---- Time. A rival you have beaten before gives seven seconds extra; in the other modes rain does.
    const TimeTables& t=s.tables;
    const bool bunta=s.setup.game_mode==kBuntaMode;
    const int mode=bunta?static_cast<int>(kTimeAttack):race.mode,difficulty=s.difficulty<=4?s.difficulty:0;
    const std::int32_t* extra;int seconds,left_over=0;
    bool grace=race.wet==1;
    if(mode==kVersusComputer){
        seconds=t.story[difficulty][s.setup.rival];extra=t.story_extra[s.setup.rival];
        grace=s.records.wins(s.setup.rival)!=0;
    }else if(mode==kAllCourseAttack){
        seconds=t.all_course[difficulty][race.course_number];extra=t.all_course_extra[race.course_number];
        left_over=s.time_left_over;
    }else{
        const bool versus=mode==kVersusCabinet;
        seconds=(versus?t.versus:t.attack)[difficulty][race.course_direction];extra=(versus?t.versus_extra:t.attack_extra)[race.course_direction];
    }
    const int limit=left_over+seconds*kSecond;
    if(limit>0)s.limit.time=limit+(grace?kGraceSeconds*kSecond:0);
    s.limit.step=-100;
    s.elapsed.time=0;s.elapsed.step=100;
    std::copy(extra,extra+6,s.extension_seconds);

    race.player_behind=1;                                   // until the first comparison
    race.finished=race.rival_finished=0;
    race.time_up=0;race.challenger=0;
    race.unknown_62c=0;race.unknown_63c[0]=0;race.sign=kNoSign;race.notice=0;race.wrong_way_updates=0;
}
}   // namespace idas3
