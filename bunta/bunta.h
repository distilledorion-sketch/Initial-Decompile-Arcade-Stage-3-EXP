// The Bunta Challenge: eight courses, each with its own level from 0 to 15.
#pragma once
#include "../story/selection.h"

namespace idas3 {

// Who waits on which course at which level, the weather, the points and the order of the screens are in story/rivals.cpp. How fast he
// drives at each level is in rival/rival.cpp, and the level goes up in rules/finish.cpp.

struct ChallengeMenu {                  // from +436
    std::int32_t selected,courses;
    std::int32_t updates,phase,unknown_452,fade;
    std::uint32_t fading;
};
struct ChallengeMenuOutput : MenuOutput {
    virtual void play_music_of(int course)=0;
    virtual void settle_music()=0;
protected:
    ~ChallengeMenuOutput()=default;
};
struct ChallengeMenuWork {
    ChallengeMenu& menu;std::int32_t& clock;WheelList& list;
    std::uint8_t &out_of_time,&closed;
    RaceSetup& setup;const std::int32_t* bunta_level;                       // 0C31CDD4
    const RivalEntry* rivals;RivalRecords records;std::uint32_t& flags;     // for set_up_bunta_race
    const WheelRepeat* repeat;ChallengeMenuOutput& out;
};
void update_challenge_menu(ChallengeMenuWork& w,const MenuInput& in);       // 0C184240

// ---- What Bunta says --------------------------------------------------------------------------------------------------------

// He has 48 talks: one before the race, one after your win and one after your defeat, for each level.
int bunta_talk_before(int course,const std::int32_t* bunta_level);          // part of 0C182C00
int bunta_talk_after_win(int course,std::int32_t* bunta_level);             // part of 0C182760
int bunta_talk_after_loss(int course,const std::int32_t* bunta_level);      // part of 0C182A60

struct ChallengeEnd {std::int32_t phase;};                                  // 0 talking, 2 over
struct ChallengeEndOutput {
    virtual void hurry_talk()=0;
    virtual void close_talk()=0;
    virtual void stop_music()=0;
    virtual void leave()=0;
protected:
    ~ChallengeEndOutput()=default;
};
void update_challenge_end(ChallengeEnd& e,bool start_pressed,bool talk_over,bool panel_gone,ChallengeEndOutput& out);          // 0C182840
}   // namespace idas3
