// The mathematics of drawing that ../driving/game_math.h and ../camera/turns.h do not have: where a camera looks, and how the world becomes a flat picture.
//
// The chip multiplies every corner by one matrix. The program builds it in the processor's own matrix registers, step by step: each step below changes `now`, the
// place where the next thing is drawn. A stack remembers it: push, move and turn, draw, pop (0C1F6610, 0C1F65C0). Angles are 65,536 to a turn.
#pragma once
#include "../camera/turns.h"

namespace idas3 {

float tangent_of_turns(int turns);                                          // 0C1FA280
// Turn and move so that things are seen from `eye` in the direction of `target`. The camera looks along -z, +y is up.       0C1FC2A0
void look_at(Pose& now,const Vec3& eye,const Vec3& target,int roll);

// A view: 192 bytes in the program. The world is moved by the inverse of the camera's own place (0C1D0880), then this makes the picture.
struct Perspective {
    float matrix[4][4];                 // by columns, as the chip wants it. The common one: depth ends up between -1 and 1 and is divided by -z
    float width,height,largest;         // 0C98AF18, 0C98AFA0, 0C37C8B0  how many pixels a ball of radius 1 covers at distance 1, at most. For small and distant things
    Vec3 edge[4];                       // 0C98AF60  the sides of the visible space: right, left, top, bottom, pointing outwards. A ball is invisible if one of them is
                                        //           further from its centre than its radius
};
// `angle` from the bottom to the top edge, 8192 (45 degrees) if nobody says otherwise. `aspect`: width by height.      0C1FD540
Perspective make_perspective(int angle,float aspect,float nearest,float farthest);
}   // namespace idas3
