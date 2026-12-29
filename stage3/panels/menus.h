// The flat parts of the menus before a race: signs, clock, credits, and the black for fading. The menus themselves are three-dimensional
// (panels3d/); what can be chosen in them is in story/selection.h.
#pragma once
#include "pictures.h"

namespace idas3 {

struct MenuScreen {
    virtual void sign(int picture,Spot moved)=0;
    virtual void sign(int picture)=0;                       // at its own place
    virtual void standing()=0;                              // the pictures that are always there
    virtual void menu()=0;                                  // the three-dimensional part, on top
    virtual void black(int opacity)=0;
protected:
    ~MenuScreen()=default;
};
struct MenuFade {std::int32_t on,updates,length;};
void draw_maker_menu(const MenuFade& f,bool old_version,int updates,MenuScreen& out);                 // 0C12CFA0
enum class ModeNotice {None,NotEnoughPoints,SecondNotice};                           // picture 0 "insufficient points", or 1. Only 0 and 1 are ever stored (0C125E20), so the second sign is never seen. It says "time error test1"
void draw_mode_menu(const MenuFade& f,ModeNotice notice,bool needs_card,MenuScreen& out);              // 0C1261C0
// While the tuning course of a used-up card is chosen again: which sign stands below, "this is your course now" or "you change it, the parts are reset"
void draw_course_sign(bool renewed_card,int course,int course_before,MenuScreen& out);                 // part of 0C12BA00

struct SmallNumber {virtual void number(bool two_digits,std::uint32_t packed)=0;virtual void unit(int picture)=0;protected:~SmallNumber()=default;};
void draw_menu_clock(int updates,SmallNumber& out);         // 0C111000  a menu second has 80 updates
void draw_credits(int credits,int unit,int unit_two_digits,SmallNumber& out);                         // 0C113EE0  -1 = no picture behind the number

// The opponent menu still works out the signs for the old row of faces (questions.h) and then does nothing with them (the word is written in 0C132380 and read nowhere): two bits each, 2 = beaten
// once,
// 3 = more often. How many opponents are looked at comes from a list that is wrong from Irohazaka on, which nobody can see any more.
struct Opponents {virtual int of_course(int course,int number)const=0;protected:~Opponents()=default;};                                // 0C133B40
std::uint32_t beaten_signs(const Opponents& rivals,int course,int selected,const std::uint8_t* wins_and_losses);                       // part of 0C132380

// The credits in a corner of the menus, as the object lies in memory.
struct CreditsInMemory {                // iCoinDisp, 36 bytes
    std::uint32_t methods;
    std::uint32_t sheet;                //  4  iSprPol
    std::uint32_t one_digit,two_digits; //  8  iPolNum: the number up to 9, and from 10 on
    std::int32_t unit,unit_two_digits;  // 16  the words around the number, "insert .. coin(s)", for one digit and for two; -1 = none
    Spot unit_place;                    // 24  where that picture is moved to
};
static_assert(sizeof(CreditsInMemory)==36);
}   // namespace idas3
