// How the sheets of smoke (smoke.h) get into the picture: which numbers a course uses, whether a wheel's smoke is in front of the car or behind it, and how large
// the sheet is drawn. Classes SmokeMgr, SmokeDisp, CarSmokeDisp.
#pragma once
#include "smoke.h"

namespace idas3 {

// 0C31DD30: tyre smoke, spray, and, with the flag for snow, one set for everything. Chosen once, when the course is loaded.                    part of 0C13E960
inline int smoke_settings_for(bool wet,bool snow){return snow?2:wet?1:0;}
constexpr int kMostPuffs=60,kSmokingWheels=8;               // 0C26C858, 0C26C85C

// Smoke must not hang in front of a car that hides the wheel. The car is taken as a flat rectangle, 2 by 4.2 metres. A corner is in view if one of the two sides that
// meet there faces the camera. Smoke of such a wheel hangs at the distance of its nearest puff, any other at that of its farthest: paint_smoke(..., behind_car).   0C140BC0
struct SmokingCar {
    Pose place;                         // of the car, as given to move_smoke()
    float half_width,half_length;       // 1 and 2.1 (0C140660)
};
bool wheel_faces_camera(const SmokingCar& car,const Pose& camera,int wheel);        // wheel: front, front, rear, rear, +x first. The world -> the camera

struct SheetPlace {Vec3 at;float width,height;};            // the picture of the sheet is 1 by 1
SheetPlace hang_sheet(const SmokeSheet& s,float zoom,float scale);                 // 0C1401E0
}   // namespace idas3
