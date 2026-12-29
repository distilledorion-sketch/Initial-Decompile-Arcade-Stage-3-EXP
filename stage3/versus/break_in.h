// "A challenger has come": the three seconds in which a game in progress is taken off the screen because somebody at the other cabinet wants to race. Class
// D2S_Interrupt. When it happens is in sequence/session.h; this is how it looks.
//
// The last picture of the game is taken from the screen and kept as one large texture (0C16C720). Behind a slanted edge that crosses it from left to right it
// flickers and goes a quarter darker, one strip of 41 pixels after the other. At the same time the sign swings into place, and then flashes once.
#pragma once
#include "../panels/pictures.h"

namespace idas3 {

struct BreakIn {                        // from +80 of the original's object
    std::uint32_t sign;                 // 80   the sheet with the sign
    std::int32_t updates;
    std::uint32_t picture;              // 88   the number of the texture
};
struct FrozenCorner {float x,y,z,u,v;std::uint32_t colour,glow;};                    // 28 bytes; the graphics chip gets 100 of them, a band that goes up and down
struct BreakInScreen : Sheet {
    virtual void band(const FrozenCorner* corners,int count)=0;                      // 0C1F5920
    virtual void sign_opacity(int picture,int opacity)=0;   // 0 to 255
    virtual void sound()=0;             // 0C141F40(3, 1)
    virtual void leave()=0;
protected:
    ~BreakInScreen()=default;
};
constexpr int kBreakInUpdates=180;
void draw_frozen_picture(const BreakIn& b,BreakInScreen& screen);                   // 0C16C980
void draw_challenger_sign(const BreakIn& b,BreakInScreen& screen);                  // 0C16CBA0
void update_break_in(BreakIn& b,bool picture_taken,BreakInScreen& screen);          // 0C16C860, 0C16C940. If no megabyte is free for the picture (0C16C720, "InitFrameBuffer False"), the frozen picture is not drawn at all, only the sign
}   // namespace idas3
