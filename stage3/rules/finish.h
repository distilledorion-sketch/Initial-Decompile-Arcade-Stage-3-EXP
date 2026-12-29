// The start countdown, and what a race result does to the player's records.
#pragma once
#include "experience.h"
#include "rules.h"
#include "../driving/driving.h"

namespace idas3 {

struct CountdownEvents {
    virtual void show(int number)=0;            // 3, 2, 1, then 0 for GO
    virtual void beep()=0;
    virtual void race_under_way()=0;            // clears this cabinet's switch 1 (kMayBeChallenged, versus/versus.h; 0C16D500): from now on a challenger does not interrupt
    virtual void go()=0;                        // the race itself starts
protected:
    ~CountdownEvents()=default;
};
constexpr int kCountdownUpdates=240;            // four seconds: 3, 2, 1, GO
bool update_countdown(std::int32_t& remaining,CountdownEvents& events);       // 0C05AE20; true when it is over

// One byte per rival at 0C31CA10: wins against him in the high half, losses in the low half, up to 15 each.
struct RivalRecords {
    std::uint8_t* record;
    int wins(int rival)const{return record[rival]>>4;}
    int losses(int rival)const{return record[rival]&15;}        // the rival drives slower the higher this is
};
// The rivals of each course: numbers `first` to `first+count-1`. Tsuchisaka's six include Keisuke's and Takumi's second race.
struct CourseRivals {int first,count;};
constexpr CourseRivals kCourseRivals[9]={{0,3},{3,3},{6,3},{9,5},{18,3},{14,3},{21,3},{24,6},{17,1}};
inline bool course_cleared(const RivalRecords& r,int course){       // 0C134200
    for(int i=0;i<kCourseRivals[course].count;++i)if(!r.wins(kCourseRivals[course].first+i))return false;
    return true;
}
enum class Outcome : std::int32_t {Won=0,Lost=1,TimeUpInFront=2,TimeUpBehind=3};
enum GameMode : std::int32_t {kStory=0,kTimeAttackMode=1,kBuntaMode=2,kTwoCabinets=3};
enum : std::uint32_t {kHasCard=3,kLevelUp=0x40000,kLevelDown=0x80000,kChallengeLevelUp=0x100000,kProgressUp=0x200000,kAllRivalsBeaten=0x8000000,kBeatRival28=0x4000,kBeatRival29=0x8000};
enum RaceMusic : int {kMusicWon=13,kMusicLost=14,kMusicTimeUp=15};

struct Career {                                 // saved on the player's card
    RivalRecords rivals;
    std::int32_t* bunta_level;                  // 0C31CDD4  one per course, 0 to 15; 16 = beaten at the top level
    std::int32_t* course_choice;                // 0C31C9EC  per course: opponents beaten in a row from the first. The opponent menu starts there
    std::int32_t& round;                        // 0C31CA30  the card's round: times the whole story was finished (cards/player_data.h)
    PlayerRecord& versus;                       // 0C31CB6C
    std::int32_t& progress;                     // 0C31CB8C  0 to 30: the stars printed on the card
};
struct FinishNotes {std::uint8_t cheer,far_behind,jumps,light_wall_hits;};      // 0C31CE45, for the lines spoken afterwards

struct Finish {
    const RaceProgress& race;
    float gap;                                  // metres the player is ahead: gap_in_metres(), with two cabinets linked_gap() (versus/link.h)
    Career& career;
    FinishNotes& notes;
    std::uint32_t& flags;                       // 0C31CE38
    std::int32_t& outcome;                      // race object + 638
    const DriveReport& report;
    const float* wall_depth;                    // the depth of each wall hit
    float light_hit;                            // 0C2909B4  by course; 0.01 everywhere
    std::int32_t game_mode,course,rival;        // 0C31C99C, +4, +24
    std::int32_t won_last=-1;                   // result: after a race of two cabinets the new value of this cabinet's switch kWonLast (versus/versus.h), 0 or 1; -1: leave it
};
int career_progress(const Career& c);           // 0C18A940
int finish_race(Finish& f);                     // 0C05CE60; returns the music to play, or 0. For the winner's music the original also sets the volume to 98, before and after starting it

}   // namespace idas3
