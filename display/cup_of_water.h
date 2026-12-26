// The cup of water on the dashboard. Players choose what sits beside the race: the course map (0), nothing (1) or this (2): with any other number than 0 and 2 nothing is drawn there (0C05B580).
#pragma once
#include "../contact/contact.h"

namespace idas3 {

enum CupState : std::int32_t {kStill,kRippling,kShaking,kTiltingUp,kTiltingDown};       // up and down in frame numbers: the car's two sides
struct CupOfWater {                     // 4 bytes into the object
    std::int32_t tick,frame;            // frame 0 to 59: how the water stands. 29 and 30 are level
    std::int32_t splash_up,splash_down;                     // -1 = none, otherwise 0 to 2
    std::int32_t state,unknown_24;
    std::int32_t strength;              // 0 the gutter, 1 and 2 a light and a hard hit on a wall
};
struct Tilt {std::int32_t furthest_frame,turn,end,step;};
void update_cup(CupOfWater& cup,const ContactEvents& events,float movement,const Tilt (&tilts)[2][3]);         // 0C17D2A0, table 0C323BE4
}   // namespace idas3
