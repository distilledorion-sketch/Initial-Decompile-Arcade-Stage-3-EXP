// How a play hangs together: which part of the game follows which, from the first credit to GAME OVER.
//
//   attract ──► play ──► a pause of five updates ──► attract
//   play:       [wait for the other cabinet] ──► alone ◄──► a race between two players
//   alone:      card and car ──► game mode ──► story, time attack or Bunta Challenge
//
// Every part is a list of smaller parts with one of them running. A part only reports "finished"; the one above it decides what comes next.
// The names are the developers' own, from debug messages such as "a_gamemain: jumpseq A_GMSEQ_INTERRUPT".
#pragma once
#include "../rules/race_flow.h"
#include "../versus/cable.h"
#include "../versus/lobby.h"

namespace idas3 {

// ---- The whole program --------------------------------------------------------------------------------------------------------------

enum class ProgramPart : std::int32_t {Attract=0,Play=1,Pause=2};                                       // 0C04F060
constexpr int kPauseUpdates=5;                                                                          // 0C077880
struct ProgramHost {
    virtual std::int32_t next_event()=0;                                    // 0C202AE0  0 = nothing happened; 1 and 2: a coin went into that slot
    virtual void run_part()=0;
    virtual void next_part()=0;                                             // and after the last one the first again
    virtual void forget_play()=0;                                           // 0C077940  the notes for the operator's statistics
    virtual void coin_sound()=0;
protected:
    ~ProgramHost()=default;
};
struct Program {
    std::int32_t& event;                // 0C2EFF1C  of this update; attract mode and the continue screens look at it
    std::uint8_t& coin_shown;           // CabinetState::coin: the other cabinet hears about the coin, too
};
void update_program(Program& p,ProgramHost& host,ProgramPart now,bool& finished);                       // part of 0C04F900

// ---- One play ----------------------------------------------------------------------------------------------------------------------

enum class Part : std::int32_t {        // "A_GMSEQ_..."
    None=-1,
    Unnamed0=0,                         // a part is made for it (AHosting, 80 bytes, in 0C0501A0), which only prints "[hosting init]" and "[hosting exit]"; the game changes to 1, 2, 3, 4 or -1, never to it (0C050B60, 0C050D20)
    Awaiting=1,                         // ten seconds in which a second player can join
    Single=2,                           // against the computer
    Link=3,                             // against each other
    Interrupt=4,                        // "a challenger has come"
    Select1=5,Select2=6,Visit=7,TimeAttack=8,Bunta=9                        // parts of Single. The story is a "visit"
};
enum SoundSet : int {kAttractSounds=0,kMenuSounds=1,kInterruptSounds=3};    // 0C1416A0  three of the six sets in Sounds, hardware/sound.h (2 after a race, 4 the race, 5 the ending)
struct PlayHost {
    virtual bool flag(ModeFlag f)=0;                                        // 0C16D1E0
    virtual void set_flag(ModeFlag f)=0;                                    // 0C16D440
    virtual void clear_flag(ModeFlag f)=0;                                  // 0C16D500
    virtual bool linked_cabinet()=0;                                        // 0C160160
    virtual void mode(CabinetMode m)=0;                                     // 0C16DB80  told to the other cabinet
    virtual void show(Part p)=0;
    virtual void sounds(SoundSet s)=0;
    virtual void forget_player()=0;                                         // 0C133800  name, car, records, flags: an empty player
    virtual void clear_flags()=0;                                           // 0C16D600
    virtual void keep_choice()=0;                                           // 0C1346C0
    virtual void restore_choice()=0;                                        // 0C134700
    virtual void open_session()=0;                                          // 0C164040, 0C164320  a two-player session, and this player is in it
    virtual void leave()=0;                                                 // this play is over
protected:
    ~PlayHost()=default;
};
struct Play {
    std::uint8_t& taking_part;          // CabinetState::taking_part
    std::uint32_t& flags;               // 0C31CE38
    AttackTotals attack;                // left over from an all-course attack
    std::int32_t& unknown_total;        // 0C400894
    std::int32_t& unknown_carried;      // 0C400948
    std::uint8_t& play_over;            // 0C3796E4
};
void open_play(Play& p,const TestMenu& menu,PlayHost& host);                                            // 0C050B60
void update_play(Play& p,Part finished,PlayHost& host);                                                 // 0C050D20, when a part has finished

// How far the player has come with his choices. A challenger can interrupt at any time, and afterwards the game goes on from here.
enum StepsDone : std::uint8_t {         // 0C31CE43
    kNothingChosen=0,kCarChosen=1,kModeChosen=2,kRaceChosen=3,kRaceLoaded=4
};
void open_single(StepsDone done,std::int32_t game_mode,PlayHost& host);                                 // 0C076980
void update_single(Part finished,std::int32_t game_mode,PlayHost& host);                                // 0C076A40, 0C076B80

struct Choice {RaceSetup& race;std::uint8_t& steps_done;std::int32_t& music;};                          // 0C31C99C, 0C31CE43, 0C31CE0C
void restore_choice(Choice& now,const RaceSetup& kept,std::uint8_t kept_steps,std::int32_t kept_music); // 0C134700; kept at 0C31D334

// ---- The story ---------------------------------------------------------------------------------------------------------------------
// next_scene() in story/rivals.cpp is the order of the scenes. This is what happens on the way.

struct StoryHost {
    virtual void show(Scene s)=0;
    virtual void leave()=0;
    virtual void set_up_race()=0;                                           // 0C133CA0  against the opponent chosen earlier
    virtual void mode(CabinetMode m)=0;
    virtual void set_flag(ModeFlag f)=0;
    virtual void clear_flag(ModeFlag f)=0;
    virtual void count_continue()=0;                                        // 0C077BC0  the operator's statistics
    virtual void count_play()=0;                                            // 0C077980
protected:
    ~StoryHost()=default;
};
struct Story {                          // from +80
    std::int32_t outcome;               // of the last race: an Outcome (rules/finish.h)
    float gap;                          // how far ahead the winner was, in metres; the points for the gap come from it (story/rivals.h)
    std::uint32_t catcher;              // the object with the times, which the race hands its result to
    std::uint8_t paid,unknown_93[3];    // may go on: no after "Continue? No"
    NextAction next;
};
void open_story(Story& s,StepsDone done,StoryHost& host);                                               // 0C08E1C0
void update_story(const Story& s,Scene finished,std::uint8_t& steps_done,std::uint32_t flags,StoryHost& host);      // 0C08E400

// ---- Two cabinets ------------------------------------------------------------------------------------------------------------------

// Before the first race one cabinet can wait ten seconds for a second player. Each coin over there starts the ten seconds again.
struct JoinScreen {                     // from +80
    std::int32_t over,unknown_84[3];
    std::int32_t phase,updates;         // 0 fading in, 1 waiting, 2 fading out
};
struct JoinHost {
    virtual void restart_timer(int updates)=0;                              // 0C1642C0
    virtual void close_list()=0;                                            // 0C164300  nobody else can join; the session begins
    virtual void leave()=0;
protected:
    ~JoinHost()=default;
};
struct JoinView {
    CabinetState& mine;
    const CabinetState& other;
    int updates_left;bool start_pressed;int players;
    bool host,player_ready;             // this cabinet decides; its own player has been entered
};
void update_join_screen(JoinScreen& s,JoinView& v,JoinHost& host);                                      // 0C030E80, 0C0312A0
bool still_invited(CabinetState& mine,const CabinetState& other);                                       // 0C030040: the attract screen over there
bool relay_goes_on(std::uint32_t step_of_other);                                                        // 0C06EC00: watching the other cabinet's race

// The host still has to choose a card and a car (SelectionKind::TwoPlayers), because a challenger is asked before that. The other one is torn out
// of his game, has a car, and goes straight to the part about his opponent.
enum class LinkPart : std::int32_t {Select1=5,Versus=10};                                               // "a_linkseq.cc : seq jump A_GMSEQ_VS"
LinkPart open_link(std::int32_t& game_mode,bool host);                                                  // 0C055920
constexpr std::uint32_t kStillSelecting=step_name("SLCT"),kBuyingCard=step_name("CARD");
std::uint32_t link_step(int step,int menu);                                                             // part of 0C0559E0; see selection_flow.h
// It tells the other cabinet that somebody is buying a card. But the menus for two players have no counter for that, so it never does.
}   // namespace idas3
