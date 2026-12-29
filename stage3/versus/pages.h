// What you see while two cabinets find each other: who the other player is, the two questions, the race that is coming, and the car you can play with while
// you wait. What is decided on these pages is in lobby.h.
#pragma once
#include "link.h"
#include <cstddef>
#include "../panels/numbers.h"
#include "../panels3d/courses.h"

namespace idas3 {
constexpr auto kWaitingParts=static_cast<ModelSet>(28),kQuestionParts=static_cast<ModelSet>(29),kBoostParts=static_cast<ModelSet>(30);              // v3sV00wait, v3sV01challenge, v3sV10boost

// ---- The other player's card ----------------------------------------------------------- classes D2S_EnemyInfo (0C1685A0 ...) and iSelVsWait (0C13B6A0 ...)
// Both classes contain the same page twice, down to the last number.
constexpr int kKnowsHisCar=7,kKnowsHisCard=9;               // CabinetState::mode from which on there is something to show; before that, question marks
constexpr int kQuestionMarkLetter=202;
struct OtherPlayer {
    std::int32_t run,points,won_per_mille,level,letters,letter[7];
};
// `last` is the seventh letter of the word that stands for a player without a name.
void look_at_other_player(OtherPlayer& p,int& car,const CabinetState& other,int last);              // 0C13C700, 0C169620

enum class CardRow {Run,Points,PointsAbove,Won,Level};      // PointsAbove: the digits beyond the eighth
struct CardPlaces {                                         // from right to left
    Spot run[8],points[10],won[4],level[2];
    Spot name;                                              // the first letter
};
CardPlaces card_places(Spot zero,float down);               // 0C13B6A0, 0C168600. zero: where the sheet has its digit 0
struct TimePlaces {Spot digit[7];};
TimePlaces card_time_places(Spot zero,float down,int row,bool backwards,bool wet);                  // 0C13C180, 0C1690A0

struct CardStage : MenuStage {
    virtual void number(CardRow row,std::uint32_t packed,int digits)=0;             // draw_number (panels)
    virtual void no_number(CardRow row,int digits)=0;
    virtual void time(int place_in_list,std::uint32_t packed,float width,float height)=0;           // draw_time. The list has 4 per course: there dry, there wet, back dry, back wet
    virtual void no_time(int place_in_list,float width,float height)=0;
protected:
    ~CardStage()=default;
};
struct CardSheets {Sheet &numbers,&cars,&letters_a,&letters_b,&letters_c;};
void draw_other_player(const OtherPlayer& p,int car,int mode,float down,const CardSheets& s,CardStage& out);        // 0C169B00, 0C13C8E0
void draw_other_times(const CabinetState& other,int page,float down,const CardSheets& s,CardStage& out);           // 0C16A100, 0C13CEE0. page 0 or 1

// ---- Two questions ------------------------------------------------------------------------------------------------------------------------------
// "Do you accept challenges?" 0C172A80, class D2S_SelReceive. "Do you challenge him?" 0C16FAA0, class D2S_SelChallenge.
struct Question {std::int32_t choice;bool confirmed;std::int32_t updates;};
void draw_accept_question(const Question& q,int setting,Sheet& words,MenuStage& out);              // setting: bits 6 and 7 of the test menu's settings, who may be challenged (cable.cpp); with 1 the words are left out
void draw_challenge_question(const Question& q,MenuStage& out);
int next_card_page(int page,bool view_button);              // VIEW CHANGE turns the pages of his card

// ---- The race that is coming: course, direction, time of day, weather ----------------------------------------------------- class iSelVsConfirm
struct ComingRace {int course;bool backwards,night,wet;};
void draw_coming_race(const ComingRace& r,MenuStage& out);  // 0C1394A0

// ---- Waiting ----------------------------------------------------------------------------------------------------------------- class iSelVsWait
// Your car stands behind the other player's card, and you can play with it: the accelerator brings it closer, the wheel turns it, the lever tilts the camera,
// the brake hides the card and VIEW CHANGE turns its pages. The screen names only VIEW CHANGE.
struct WaitingControls {std::uint8_t wheel,accelerator,brake,lever;};               // lever: 16 pulled, 32 pushed
struct WaitingCar {                                         // from +232
    float turn_wanted,turn,tilt_wanted,tilt;                // radians
    float depth_wanted,depth;
};
void move_waiting_car(WaitingCar& c,const WaitingControls& in);                     // part of 0C13AAA0
struct SlidingWord {std::int32_t going_back[2],place[2];};  // from +192: two words that wander from left to right and back, a step of 0.45 every five updates, 14 places
void slide_words(SlidingWord& w,int updates);               // part of 0C13A880
struct WaitingScreenInMemory {          // iSelVsWait, 1,516 bytes
    std::uint8_t unknown_0[40];
    std::int32_t step,updates;          //  40  step: 0 fading in, 1 open (updates start again above 1,200), 2 and 4 nothing moves, 3 fading out (0C13A880)
    std::int32_t fade,fading;           //  48  fade counts down to 0 in step 0 and up to 15 in step 3
    std::uint8_t unknown_56[136];
    SlidingWord words;                  // 192
    std::uint32_t unknown_208[6];
    WaitingCar car;                     // 232
    std::uint8_t unknown_256[36];
    std::int32_t card_page;             // 292  0: the other player's card, else the page of his times plus one
    std::uint8_t unknown_296[1220];
};
static_assert(sizeof(WaitingScreenInMemory)==1516&&offsetof(WaitingScreenInMemory,words)==192&&offsetof(WaitingScreenInMemory,car)==232&&offsetof(WaitingScreenInMemory,card_page)==292);
}   // namespace idas3
