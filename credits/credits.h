// Coins and credits, what they buy, and the "Continue?" screens.
#pragma once
#include "../story/selection.h"
#include <cstddef>
#include "../versus/versus.h"

namespace idas3 {

// ---- Money ---------------------------------------------------------------------------------------------------------------------------
// The arcade board's own software counts the coins. The game asks it for credits, and hears about each coin.

enum class Purchase : std::int32_t {Start=0,Continue=1,NewCard=2};          // each has its own price
struct CreditSettings {                 // 0CB11E84, from the operator's test menu
    std::uint32_t unknown_0[2];
    std::int32_t separate_slots;        //  8  every coin slot has credits of its own. The game always looks at the first
    std::int32_t free_play;             // 12  1 = free play
    std::int32_t coin_setting;          // 16  one of 27 fixed combinations, the last one is "choose yourself"
    std::int32_t price[8];              // 20  by Purchase. The game asks only for 0, 1 and 2, always at slot 0 (all 23 calls in the pages). The test menu has only the first two; everything else costs 1 (?)
    std::int32_t credits_given;         // 52  this many credits
    std::int32_t unknown_56[2];
    std::int32_t coins_taken;           // 64  for this many coins
};
struct CreditState {                    // 0CB11EC8
    std::int32_t request[4];            //  0  by slot: a Purchase. The board's software answers whether there are enough credits for it
    std::int32_t credits[4];            // 16
    std::uint32_t unknown_32[4];
    std::int32_t last_payment[4];       // 48  set back to 0 by every purchase (0C202B60)
    std::uint32_t unknown_64[13];
    std::int32_t event[16];             // 116 what the coin slots did: 1 and 2 are coins
    std::int32_t event_end,event_next;  // 180
};
struct CreditStatus {std::uint8_t credits,coins,coins_per_credit,answer;};  // 0CB11FA4, by slot. answer 2: enough
static_assert(offsetof(CreditSettings,coins_taken)==64&&offsetof(CreditState,event)==116&&offsetof(CreditState,event_next)==184);
struct CreditBoard {
    virtual void ask()=0;               // 0C2017C0  the board's software looks at the request and brings the status up to date
    virtual void save()=0;              // 0C202360, 0C1FF880  0C202360 copies the credits, 0C1FF880 puts a checksum behind them and writes them into the board's backup memory
protected:
    ~CreditBoard()=default;
};
struct Credits {
    const CreditSettings& settings;
    CreditState& state;
    const CreditStatus* status;
    std::int32_t* kept;                 // 0CB11FCC  a copy of the credits that goes into the backup memory, with a checksum
    std::uint32_t (*sold)[8];           // 0CB1200C  how often each thing was bought, by slot: the operator's bookkeeping
    CreditBoard& board;
};
void ask_for(Credits& c,int slot,Purchase what);                            // 0C202B20
bool pay(Credits& c,int slot,Purchase what);                                // 0C202B60  true: paid, or it is free
std::int32_t next_event(CreditState& s);                                    // 0C202AE0  0 = nothing
int coins_missing(const CreditSettings& s,const CreditStatus& now,Purchase what);        // 0C156C40  for the number on the screen

// ---- "Continue?" ---------------------------------------------------------------------------------------------------------------------
// The screens after a story race are in story/screens.cpp and work the same way.

enum class ContinueKind {TimeAttack,TwoPlayers,Bunta};                      // nothing found that ever creates the one for the Bunta Challenge
enum class ContinueStep {
    OtherChoosing,                      // two players: the other one has not decided yet whether to stay (?)
    Opening,Choosing,Chosen,Coins,
    ForChampion,ChampionGone,           // the loser has paid for another race and waits for the winner
    Closing
};
constexpr int kAnswerShown=40,kStartHurriesAfter=180,kGoneShown=180;
struct ContinueScreen {
    ContinueStep step;
    std::int32_t choice;                // 0 yes, 1 no
    std::int32_t shown,waited;
};
struct ContinueInput {
    bool confirm,start;                 // confirm: accelerator, or START; start: START alone
    bool curtain_open,curtain_closed;
    std::int32_t event;                 // of this update, see next_event()
};
struct ContinueHost {
    virtual int choice_under_wheel()=0; // 0C09C580, 0C1B39C0
    virtual void sound(int which)=0;    // 0C141F80
    virtual void welcome()=0;           // 0C141F40, 0C1416A0  a sound, and the music of the menus
    virtual bool free_play()=0;         // 0C156B00
    virtual bool pay()=0;
    virtual void enter_session()=0;     // two players: 0C164040, 0C164320
    virtual void playing_alone()=0;     // two players: 0C16DB80
    virtual void leave()=0;
protected:
    ~ContinueHost()=default;
};
struct ContinueWork {
    ContinueScreen& screen;
    std::int32_t& clock;                // 0C31CE34
    std::uint8_t& paid;                 // the result
    std::uint32_t& flags;               // 0C31CE38
    std::int32_t& name_length;          // 0C31C9E8
    const CabinetState* other;ModeFlags* mode_flags;                        // two players only
    ContinueHost& host;
};
// The screens as they lie in memory.
struct ContinueInMemory {               // AContinueTA, 512 bytes; HContinueBunta has the same fields in the same places
    std::uint8_t unknown_0[12];
    std::uint32_t methods;              //  12
    std::uint8_t unknown_16[64];
    std::uint32_t owner;                //  80  the part of the game that asked; `paid` is written there
    std::uint8_t unknown_84[24];
    std::int32_t step;                  // 108  a number in the order of the steps this kind has
    std::uint8_t unknown_112[116];
    std::int32_t choice;                // 228
    std::uint8_t unknown_232[248];
    std::int32_t waited;                // 480
    std::uint8_t unknown_484[16];
    std::int32_t shown;                 // 500
    std::uint8_t unknown_504[8];
};
struct VersusContinueInMemory {         // D2S_VersusContinue, 544 bytes: the same, 20 bytes further on
    std::uint8_t unknown_0[12];
    std::uint32_t methods;              //  12
    std::uint8_t unknown_16[64];
    std::uint32_t owner;                //  80
    std::uint8_t unknown_84[44];
    std::int32_t step;                  // 128
    std::uint8_t unknown_132[116];
    std::int32_t choice;                // 248
    std::uint8_t unknown_252[248];
    std::int32_t waited;                // 500
    std::uint8_t unknown_504[16];
    std::int32_t shown;                 // 520
    std::uint8_t unknown_524[20];
};
static_assert(sizeof(ContinueInMemory)==512&&offsetof(ContinueInMemory,step)==108&&offsetof(ContinueInMemory,choice)==228&&offsetof(ContinueInMemory,waited)==480&&offsetof(ContinueInMemory,shown)==500);
static_assert(sizeof(VersusContinueInMemory)==544&&offsetof(VersusContinueInMemory,step)==128&&offsetof(VersusContinueInMemory,choice)==248&&offsetof(VersusContinueInMemory,waited)==500&&offsetof(VersusContinueInMemory,shown)==520);
void update_continue(ContinueKind kind,ContinueWork& w,const ContinueInput& in);         // 0C081060, 0C179500, 0C188F60

// ---- GAME OVER -----------------------------------------------------------------------------------------------------------------------

struct GameOver {std::int32_t updates,letters;};                            // letters: how far the picture has got
bool update_game_over(GameOver& g,bool start);                              // 0C081F40, 0C095780, 0C189C20; true when it is over
struct LinkedGameOver {std::int32_t step,updates;};
bool update_linked_game_over(LinkedGameOver& g,bool other_is_here);         // 0C08CB20
}   // namespace idas3
