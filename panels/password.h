// The screen with the password for Sega's ranking page, after a time attack (iSelPassword). What the password contains is in records/.
//
// The car stands on the shiny floor of the menus behind the 14 characters. A bar of light behind them breathes: it grows by a fifth in width and
// goes from a tenth to nine tenths of its brightness, once in a second and a half. The password itself never changes while it is shown.
#pragma once
#include "pictures.h"

namespace idas3 {

struct PasswordScreen {
    virtual void background()=0;                            // two sprites (the plate with Sega's address, www.segarosso.com/INITIALD) and four pictures from three sheets
    virtual void letter(int picture,Spot at)=0;
    virtual void clock()=0;
    virtual void car_and_floor()=0;                         // 0C10F480, 0C10FB40
    virtual void light(Spot at,float width,std::uint32_t colour)=0;
    virtual void black(int opacity)=0;
protected:
    ~PasswordScreen()=default;
};
struct PasswordPanel {                                      // screen object + 444
    std::uint32_t unknown_0[9];
    std::int32_t fade,black;                                //  36
    std::uint32_t updates;                                  //  44
    std::int32_t letters[14];                               //  48
};
static_assert(sizeof(PasswordPanel)==104);
struct PasswordLetters {const std::int32_t *codes,*pictures;};                       // 0C261518, 0C261548, 64 entries
int password_picture(const PasswordLetters& l,int letter);  // 0C0DDBE0  0 if there is none
void draw_password(PasswordPanel& p,const PasswordLetters& l,PasswordScreen& out);   // 0C130980
}   // namespace idas3
