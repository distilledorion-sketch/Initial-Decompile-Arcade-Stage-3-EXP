// Two cabinets: the first moment of the screens around a linked race, and the pages on which one player waits for the other.
#pragma once
#include "cable.h"
#include "pages.h"
#include "../credits/credits.h"

namespace idas3 {

// ---- The two questions: "challenge him?" and "accept challenges?" ----------------------------------------------------------------------------
// 15 seconds on the clock; only 3 if the test menu's setting in bits 6 and 7 is 1: then the dial is turned for the player (0C16F640, 0C172880) and challenges are always open (cable.cpp).
std::int32_t question_clock(const TestMenu& menu);                           // part of 0C16F2E0 and 0C171E20

// ---- Your car behind his card ------------------------------------------------------------------------------------------------------------------
// It does not swing in from a rest position: the page opens as if wheel and accelerator had been where they are for a long time.
struct WaitingPageStart {               // iSelVsWait, from +192
    SlidingWord words;                  // one from each side
    std::int32_t unknown_208;
    float unknown_212[3];
};
void open_waiting_page(WaitingCar& car,SlidingWord& words,std::int32_t& clock,const WaitingControls& in);              // 0C139E80

// Two pages wait on it. The host's opponent sees WAITING while nothing is decided, or ENEMY INFO for at least three seconds. Both end when the other cabinet has reached CONFIRM.
struct WaitingPage {
    std::int32_t& buying_card;          // iSelVsWait +28: he is still at the card counter, and the page says so
    std::int32_t& phase;                // +40: 3 fades out, 4 is over
    std::int32_t& fading;               // +52
};
struct WaitForHim {std::int32_t called,updates;};                            // called: he is ready
enum class WaitKind {Waiting,EnemyInfo};
bool update_wait_for_him(WaitKind kind,WaitForHim& w,WaitingPage page,std::uint32_t his_step);                         // 0C08A040, 0C08A580  true: go on

// ---- The race that is coming -------------------------------------------------------------------------------------------------------------------
// Both cabinets meet at CONFIRM. The three seconds start when the slower one is there, because until then they are started again in every update.
struct ComingRacePage {                 // iSelVsConfirm, from +380
    std::int32_t phase;                 // 0 fades in, 1 shown, 2 fades out, 3 over
    std::int32_t updates,fade,fading;
};
struct ConfirmHost {
    virtual void draw()=0;
    virtual void restart_timer(int updates)=0;                               // 0C1642C0  the session's own, the same on both sides
    virtual int time_left()=0;                                               // 0C1642E0
    virtual void settle_music()=0;                                           // 0C1431E0  fade the tune out
protected:
    ~ConfirmHost()=default;
};
bool update_confirm(ComingRacePage& page,std::int32_t& closing,bool both_here,ConfirmHost& host);                      // 0C08AD00  true: load the race
struct ConfirmPageHost {virtual void draw()=0;virtual void stop_tune()=0;protected:~ConfirmPageHost()=default;};
void update_confirm_page(ComingRacePage& page,ConfirmPageHost& host);                                                  // 0C139380

// ---- After the race -----------------------------------------------------------------------------------------------------------------------------
// The loser has to wait until the winner has made up his mind; the winner is asked at once.
ContinueStep first_continue_step(bool won);                                  // part of 0C178360
}   // namespace idas3
