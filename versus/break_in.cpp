#include "break_in.h"
#include "../camera/turns.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

void draw_frozen_picture(const BreakIn& b,BreakInScreen& screen){
    constexpr int kCorners=100,kPairs=kCorners/2,kFade=60;
    constexpr float kWidth=1024,kHeight=512,kSlant=160;     // the size of a texture that holds a screen of 640 by 480
    FrozenCorner corner[kCorners];
    for(int i=0;i<kCorners;++i){
        const int pair=i/2,lower=i%2;
        FrozenCorner& c=corner[i];
        c.x=static_cast<float>(pair)/static_cast<float>(kPairs)*kWidth;c.x+=c.x;    // up to 2048, far beyond the right edge: only every 41 pixels one pair
        c.y=lower?kHeight:0;c.z=1;
        if(lower)c.x-=kSlant;
        c.u=std::fma(c.x*(1.0f/kWidth)-0.5f,1.0f,0.5f);c.v=std::fma(c.y*(1.0f/kHeight)-0.5f,1.0f,0.5f);
        const int left=std::clamp(pair+kFade-b.updates,0,kFade);                     // a pair begins to go dark one update after its neighbour
        // Meant was perhaps "not below 192". But this is an "or": below 192 it starts again at 255, so every strip flares up three times before it stays at 192.
        c.colour=static_cast<std::uint32_t>((255*left/kFade&255)|0xc0)*0x01010101u;
        c.glow=0;
    }
    screen.band(corner,kCorners);
}

void draw_challenger_sign(const BreakIn& b,BreakInScreen& screen){
    enum {Sign,Flash};
    constexpr int kSwings=40;
    // It comes to rest within two thirds of a second. The first swing is 800 pixels wide, and one there and back takes 25 updates.
    const float force=b.updates<kSwings?static_cast<float>(kSwings-b.updates)/40.0f:0;
    const float swing=cosine_of_turns((b.updates<<16)/25)*8.0f*force*force;
    const Spot at{std::fma(swing,force,0.6f),-1.8f,0};
    const int t=b.updates-kSwings;                          // the flash: quickly there, slowly gone
    screen.sign_opacity(Flash,std::clamp(t>7?(24-t)*16:t*32,0,255));
    screen.show_moved(Flash,at);
    screen.show_moved(Sign,at);
    if(b.updates==0)screen.sound();
}

void update_break_in(BreakIn& b,bool picture_taken,BreakInScreen& screen){
    if(picture_taken)draw_frozen_picture(b,screen);
    draw_challenger_sign(b,screen);
    if(b.updates>kBreakInUpdates)screen.leave();
    ++b.updates;
}
}   // namespace idas3
