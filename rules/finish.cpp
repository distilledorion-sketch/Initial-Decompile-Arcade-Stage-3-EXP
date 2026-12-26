#include "finish.h"
#include <algorithm>

namespace idas3 {

// The count goes down once per update. GO appears with 60 left, so the race starts a second before the countdown is over.
bool update_countdown(std::int32_t& remaining,CountdownEvents& events){
    if(--remaining==0)return true;
    events.show(remaining/60);
    if(remaining%60==59)events.beep();
    if(remaining==70)events.race_under_way();
    if(remaining==60)events.go();
    return false;
}

namespace {

constexpr int kStoryRivals=28;                  // numbers 0 to 27; the last ones open up afterwards

void beat_rival(Finish& f){                     // 0C1343A0
    Career& c=f.career;std::uint8_t& record=c.rivals.record[f.rival];
    if(c.rivals.wins(f.rival)<15)record=static_cast<std::uint8_t>(record+0x10);
    int beaten=0;
    for(int i=0;i<kStoryRivals;++i)beaten+=c.rivals.wins(i)!=0;
    if(beaten==kStoryRivals){f.flags|=kAllRivalsBeaten;c.course_choice[7]=4;}      // everyone beaten: rival 28 appears...
    if(f.rival==28){f.flags|=kBeatRival28;c.course_choice[7]=5;}                   // ...then 29...
    else if(f.rival==29){f.flags|=kBeatRival29;c.course_choice[3]=5;}              // ...then Bunta, on Akina
}
void lose_to_rival(Finish& f){                  // 0C134480
    if(f.career.rivals.losses(f.rival)<15)++f.career.rivals.record[f.rival];
}

void count_levels(Finish& f,bool won){          // 0C16E020
    f.won_last=won;
    const LevelChange change=record_result(f.career.versus,won);
    f.flags&=~(kLevelUp|kLevelDown);
    if(change.up)f.flags|=kLevelUp;
    if(change.down)f.flags|=kLevelDown;
}

void raise_bunta_level(Finish& f){
    std::int32_t& level=f.career.bunta_level[f.course==8?3:f.course];              // snowy Akina counts as Akina
    if(level<=14){++level;f.flags|=kChallengeLevelUp;}
    else if(level==15)level=16;
}

// How many wall hits were only a touch. The harder ones are left out, not counted extra.
int light_wall_hits(const Finish& f){           // 0C190F00
    int count=0;
    for(int i=0;i<f.report.wall_hits&&i<100;++i){
        const float depth=f.wall_depth[i];
        if(depth>f.light_hit&&!((depth-f.light_hit)*0.2f/0.05f+0.5f>2.0f))++count;
    }
    return count;
}

}   // namespace

// Three things of up to ten each: courses cleared, the lowest Bunta level, and the best versus level in threes.
int career_progress(const Career& c){
    int courses=0;
    for(int group=1;group<=8;++group)courses+=course_cleared(c.rivals,group);                // the first course is not counted
    if(c.round){
        const bool met_bunta=courses==8&&(c.rivals.wins(30)||c.rivals.losses(30));
        courses=std::min(c.round+(met_bunta?8:7),10);
    }
    int lowest=15;
    for(int i=0;i<8;++i)lowest=std::min(lowest,c.bunta_level[i]);
    lowest=std::min(lowest,10);
    int threes=0;
    for(int level=3;level<=30&&c.versus.best_level>=level;level+=3)++threes;
    return std::min(courses+lowest+threes,30);
}

int finish_race(Finish& f){
    const RaceProgress& race=f.race;Career& c=f.career;int music=0;
    f.notes.light_wall_hits=static_cast<std::uint8_t>(light_wall_hits(f));
    f.notes.far_behind=f.gap<-25.0f;
    f.notes.jumps=static_cast<std::uint8_t>(f.report.jumps);
    f.flags&=~(kChallengeLevelUp|kProgressUp);

    const bool won=race.finished&&!race.player_behind;
    if(race.finished){
        f.outcome=static_cast<std::int32_t>(won?Outcome::Won:Outcome::Lost);
        music=won?kMusicWon:kMusicLost;
        if(f.game_mode==kTwoCabinets)count_levels(f,won);
        if(won&&f.game_mode==kBuntaMode)raise_bunta_level(f);
    }else if(race.time_up){
        // Out of time. Between two players, whoever was in front still wins.
        f.outcome=static_cast<std::int32_t>(race.player_behind?Outcome::TimeUpBehind:Outcome::TimeUpInFront);
        music=kMusicTimeUp;
        if(f.game_mode==kTwoCabinets)count_levels(f,!race.player_behind);
    }

    // In the story only reaching the goal in front counts as a win. Being in front when time runs out is a loss.
    if(f.game_mode==kStory){if(won)beat_rival(f);else lose_to_rival(f);}

    const int progress=career_progress(c);
    if(progress>c.progress){c.progress=progress;f.flags|=kProgressUp;}
    if(!(f.flags&kHasCard)){                                                        // no card: nothing to keep
        c.versus.points=0;
        f.flags&=~(kLevelUp|kLevelDown|kChallengeLevelUp|kProgressUp);
    }
    return music;
}
}   // namespace idas3
