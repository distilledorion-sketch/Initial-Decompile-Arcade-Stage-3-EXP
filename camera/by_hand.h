// Cameras that somebody steers with the joystick of the developers' desk (../devtools/desk.h). No screen of the finished game uses them. Two are built like the
// other cameras; the third is older and simpler and belongs to test screens.
#pragma once
#include "../devtools/desk.h"
#include "camera.h"

namespace idas3 {

// Left, right, up and down turn by 0.05 radians (2.9 degrees) per update, SHOT1 and SHOT2 move by one metre per update, along the line of sight.
// Both follow the stick at once: `now` is overwritten with `wanted`, nothing glides.

// ---- iLCControl ------------------------------------------------------------------------------------------------------------------------------------------
// Steered with the second joystick. It writes its place and its angles on the screen.
void update_by_hand(FixedCamera& c,DeskPanel second);       // 0C09E160

// ---- iLCControl2 -----------------------------------------------------------------------------------------------------------------------------------------
// Steered with the first one. It hangs at a point that the camera tool moves along the course (../devtools/camera_tool.h) and keeps its distance from it.
struct HandCamera {                     // 312 bytes
    FixedCamera fixed;
    Vec3 away;                          // 288  from the point to the camera
    Vec3 point;                         // 300
};
static_assert(sizeof(HandCamera)==312);
void hang_at(HandCamera& c,const Vec3& point);              // 0C09E380
void update_by_hand(HandCamera& c,DeskPanel first);         // 0C09E3C0  SHOT1 and SHOT2 together: back to the point
// Its shot is that of a fixed camera. Before it is given back (shots.h), the place where the camera is now is written into it: this is how "ADD" in the camera tool
// leaves a fixed camera behind.
void write_place_into_shot(HandCamera& c);                  // 0C0A3FC0

// ---- CSampleCamera ---------------------------------------------------------------------------------------------------------------------------------------
// The camera of the test screens. The stick turns it; while SHOT3 is held, the stick slides it instead. SHOT1 forwards, SHOT2 backwards.
constexpr int kShot6=0x1000;                                // (?) the button behind SHOT4 and SHOT5
struct SampleCamera {                   // 96 bytes in the original
    Pose place;                         //   0
    std::int32_t turn;                  //  64  per update: 128 = 0.7 degrees
    Vec3 speed;                         //  68  to the right, up, backwards: metres per update, at most 1
    std::int32_t desk;                  //  80  0 = first joystick, 1 = second
    std::int32_t updates_home;          //  84  how long SHOT6 has been held since the camera went home
    std::int32_t rolls;                 //  88  0 = left and right turn about the vertical of the world, so that the horizon stays level. 1 = about the camera's own
};
void set_up(SampleCamera& c,int desk);                      // 0C033160
// `slow`: the attract mode flag. 0C033220
void update(SampleCamera& c,DeskPanel k,bool slow);
Pose upright(const Vec3& back,const Vec3& position);        // 0C033760  the camera that looks away from `back` with a level horizon
}   // namespace idas3
