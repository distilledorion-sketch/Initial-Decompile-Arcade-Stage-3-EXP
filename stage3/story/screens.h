// After a race: the talk with the opponent, whether to go on, and what comes next.
#pragma once
#include "selection.h"
#include <cstddef>

namespace idas3 {

// ---- What the opponent says -------------------------------------------------------------------------------------------------

// Every opponent has a set of talks. Which one you hear depends only on your record against him, with this race already counted.
enum Talk : int {
    kFirstMeeting=0,kMeetAfterLosing=7,kMeetAfterWinning=14,
    kFirstWin=3,kWinAfterLosing=10,kWinAgain=17,
    kFirstLoss=4,kLossAgain=11,kLossAfterWinning=18,kTimeUpInTheLead=21
};
Talk talk_before(int rival,const RivalRecords& r);                          // part of 0C0F2240
Talk talk_after_win(int rival,const RivalRecords& r);                       // part of 0C0F1A40
Talk talk_after_loss(int rival,int outcome,const RivalRecords& r);          // part of 0C0F0B40
void find_first_unbeaten(std::int32_t* beaten_in_a_row,const RivalRecords& r);      // part of 0C0F1A40: where the opponent menu will start

// ---- Win and lose screens ---------------------------------------------------------------------------------------------------

// The clock of these screens shows real seconds, unlike the menus. The same 879 updates are 14 here.
constexpr int kResultSecond=60;
void hurry_clock(std::int32_t& clock);                                      // 0C1341C0: START skips to the next full second

struct AfterRace {                      // from +108
    std::int32_t phase,rival,credits_missing;
};
struct AfterRaceInput {
    float wheel;bool confirm,start;     // start: START newly pressed
    bool talk_over;                     // the opponent has said everything
    bool panel_gone;                    // and the talk window has closed
    bool more_to_say;                   // he has an answer ready for a rematch
};
struct AfterRaceOutput : MenuOutput {
    virtual void hurry_talk()=0;
    virtual void answer(int which)=0;                                       // 1: you race on, 2: you leave
    virtual void close_talk()=0;
    virtual void opponent(int rival)=0;                                     // sets up the race against him
    virtual void meet(int rival,Talk talk)=0;                               // a new screen with the next opponent
    virtual void stop_music()=0;
    virtual void play_music(int track)=0;
    virtual void show_conquered(int course)=0;                              // the course is cleared
    virtual void end_conquered()=0;
    virtual void fade_music()=0;
    virtual bool free_play()=0;
    virtual bool pay()=0;                                                   // takes the credits for a continue if they are there
    virtual void restart_session()=0;                                       // (?) bookkeeping of a continue
    virtual int music_group(int rival)=0;
    virtual void leave()=0;
protected:
    ~AfterRaceOutput()=default;
};
struct AfterRaceWork {
    AfterRace& screen;
    std::int32_t &choice,&waited,&shown;                                    // choice: 0 yes, 1 no; then 0 race, 1 other opponent
    WheelDial& dial;
    std::int32_t& clock;
    std::uint8_t& paid;NextAction& next;                                    // for next_scene
    std::uint8_t& steps_done;std::uint32_t& flags;std::int32_t& music;      // music: 0C31CE0C
    std::uint8_t& replay_ready;std::uint8_t music_chosen;                   // 0C2F4E24; 0C31CE3C
    std::uint8_t& conquered;            // this win completes the course
    std::int32_t& conquered_updates;
    int outcome,course;
    bool continue_allowed;                                                  // cabinet setting
    bool coin_inserted;                                                     // 0C2EFF1C is 1 or 2: a coin just went in, and the clock starts again
    bool finished_before;                                                   // 0C31CA30, times the story was finished: more than 0
    RivalRecords records;AfterRaceOutput& out;
};
// The screen as it lies in memory. Sega's names go by the rival: iRivalWon is the screen after you lost, iRivalLost the one after you won.
struct AfterRaceInMemory {              // iRivalAfter, 520 bytes, and the 24 bytes that iRivalWon and iRivalLost add: 544
    std::uint8_t unknown_0[12];
    std::uint32_t methods;              //  12
    std::uint8_t unknown_16[60];
    std::uint32_t visit,panel;          //  76  the part of the story it belongs to (NextAction and so on are read there); the talk, iRivalScene
    Address<DialInMemory> dial;         //  84
    std::uint8_t unknown_88[20];
    AfterRace screen;                   // 108
    std::uint8_t unknown_120[120];
    float wheel;std::int32_t confirm;   // 240  AfterRaceInput: read from the controls before the update
    std::int32_t choice;                // 248
    std::uint8_t unknown_252[240];
    std::int32_t waited,unknown_496[2],shown;               // 492
    std::uint32_t unknown_508[5];
    std::uint8_t conquered,unknown_529[3];                  // 528
    std::int32_t conquered_updates;     // 532
    std::uint32_t unknown_536[2];
};
static_assert(sizeof(AfterRaceInMemory)==544&&offsetof(AfterRaceInMemory,screen)==108&&offsetof(AfterRaceInMemory,choice)==248&&offsetof(AfterRaceInMemory,waited)==492&&offsetof(AfterRaceInMemory,conquered)==528);
void open_lost_screen(AfterRaceWork& w,const std::int32_t* lost_music);     // 0C0F0B40; by rival, 0C312A58
void update_lost_screen(AfterRaceWork& w,const AfterRaceInput& in);         // 0C0F12A0
void open_won_screen(AfterRaceWork& w,std::int32_t* beaten_in_a_row);       // 0C0F1A40
void update_won_screen(AfterRaceWork& w,const AfterRaceInput& in);          // 0C0F2240
}   // namespace idas3
