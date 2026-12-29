// The buttons the developers used: two joysticks, each with a START button and several SHOT buttons, the usual panel for a NAOMI board. Their texts on the test
// screens name them: "SHOT2:Change Mode", "L / R:Change Track", "Press 1P SHOT3 to set detail", "2P Start to Exit".
//
// A finished cabinet connects only a few of these: its START is 1P START, VIEW CHANGE is 1P down, and the gear lever is 2P up and down (driving/driving.h).
// So most of the test screens cannot be worked, or even left, with a cabinet's own controls.
#pragma once
#include <cstdint>

namespace idas3 {

enum DeskKey : std::uint16_t {kShot2=0x01,kShot1=0x02,kRight=0x04,kLeft=0x08,kDown=0x10,kUp=0x20,kStart=0x80,kShot4=0x4000,kShot3=0x8000};
struct DeskPanel {                      // low byte and high byte as the board delivers them
    std::uint16_t held,pressed;         // pressed: went down since the last update
    bool holds(int keys)const{return (held&keys)!=0;}
    bool hits(int keys)const{return (pressed&keys)!=0;}
};
struct Desk {DeskPanel first,second;};  // 1P: 0C92ECE0 held, 0C92ED00 pressed. 2P: 0C92ED20, 0C92ED40

// Up and down on the condition pages: one step when the key goes down, and after half a second one step in every second update. `held` counts updates, upwards for
// down and downwards for up. Returns -1, 0 or 1.
inline int condition_step(std::int32_t& held,DeskPanel k){
    if(k.holds(kUp))held=held>0?-1:held-1;
    else if(k.holds(kDown))held=held<0?1:held+1;
    else held=0;
    const auto fires=[](int n){return n==1||(n>30&&n%2==1);};
    return fires(held)?1:fires(-held)?-1:0;
}
}   // namespace idas3
