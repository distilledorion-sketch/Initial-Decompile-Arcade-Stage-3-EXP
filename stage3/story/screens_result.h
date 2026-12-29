// The points after a race: how they are counted onto the screen, and the shop that may follow.
#pragma once
#include "selection.h"

namespace idas3 {

struct ShownPoints {                    // part of the result screen's data, from +52
    std::int32_t points;                // counts up to what the player really has
    std::int32_t unknown_56[2];
    std::int32_t goal_reached;          // the total for the next tuning step
    std::int32_t special;               // 1 where the result makes the page that offers a dress-up part (points reach the part's price on the third visit; pages 0C06C000.txt 1465-1510). Then sound 14 half a second in
};
// How the page opens (0C06FA00). First the sheet is filled in: the section times here, the points by story_points() and its sisters. Then the points are banked, and choose_offer()
// (garage/garage.h) decides about the shop. So everything is on the card before the first number moves; the page only shows it.
struct SectionTimes {                   // the start of the sheet
    std::int32_t outcome,sections;      // 0
    std::int32_t total,section[4];      // 8   0 where the player did not get that far
    float gap;                          // 28  metres
};
// The loser of a race between two cabinets sees no total, although he may have reached the goal; against the computer only running out of time hides it.
void fill_section_times(SectionTimes& s,std::int32_t& fewer_sections,const RaceTimes& times,int course,int outcome,float gap,bool two_cabinets);     // the start of 0C0915C0, 0C187FA0, 0C177A60
// The page has a tune of its own, number 2. After a time attack it is only started for a player who gave up; otherwise the tune from the goal is left alone (?).
bool result_has_music(int game_mode,std::uint32_t result_flags);
struct Banked {std::int32_t earned,points_before;};                          // earned: negative after a defeat in the Bunta Challenge
Banked bank_points(ShownPoints& shown,std::int32_t total,bool lost_points,std::int32_t& bank);       // part of 0C06FA00

// What the shop's own display asks for. It runs its own little show and returns one of these every update.
enum ShopEvent : int {
    kNoEvent=0,kFitStep=1,kRaiseEngine=2,kBuyPart=3,kDeclinePart=4,kShowPart=5,kTakePartOff=6,
    kNextStepAtOnce=7,kListCompleteSound=8,kEngineCompleteSound=9,              // the result screen does nothing for these three: its switch has an empty case for them (0C0709E0, pages 0C070000.txt line 88), and the test feeds all of them
    kCountMoney=10,kLookAtPart=11,kTextSound=12,kNextGoalSound=13,kShopCloses=14
};
struct ResultScreen {                   // from +0 and +276
    std::int32_t &updates,&phase;
    std::int32_t earned,points_before,goal;
    std::int32_t& shop_open;            // the shop's display instead of the points
    std::uint8_t& part_in_view;
    std::int32_t& turn_back;            // updates until the car turns back from the part to its usual view
    std::uint8_t& finished_view;        // (?) once the tuning course is complete, the car stays as it is
};
struct ResultOutput : MenuOutput {
    virtual ShopEvent shop()=0;
    virtual void fit_step()=0;          // the routines of garage/garage.cpp
    virtual void raise_engine()=0;
    virtual void buy_part()=0;
    virtual void next_part()=0;
    virtual void show_part(bool fitted)=0;
    virtual void look_at_part()=0;
    virtual void stay()=0;
    virtual void look_at_car()=0;
    virtual void leave()=0;
protected:
    ~ResultOutput()=default;
};
struct ResultWork {
    ResultScreen screen;ShownPoints& shown;
    std::int32_t bank;std::uint32_t flags;
    bool has_shop;                      // the shop has something to say after this race
    const Parts& parts;ResultOutput& out;
};
void update_result_screen(ResultWork& w,bool start_pressed);                // 0C0709E0

struct PartCounter {                    // "Do you want this part?", from +12; dress-up parts only
    std::int32_t updates,phase;
};
struct PartCounterWork {
    PartCounter& counter;WheelDial& dial;std::int32_t& clock;
    std::int32_t &choice;               // 0 buy, 1 leave it
    std::int32_t &money,&money_before;  // the number on the screen
    std::int32_t price,bank;
    MenuOutput& out;
};
void open_part_counter(PartCounterWork& w);                                  // 0C1175A0; "no" is marked until the wheel is turned
ShopEvent update_part_counter(PartCounterWork& w,float wheel,bool confirm); // 0C117F40
}   // namespace idas3
