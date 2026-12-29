// The shadow of a car. It is not a dark picture on the road: the program builds a closed body of shadow below the car, and the graphics chip darkens
// everything inside it, the road, a wall, another car. So a shadow follows every slope and kerb without a single question about the road.
//
// A car has a file with two simple shapes, SHADOW_pol (car_files in assembly.h): 0 is a wheel, 1 the body. Neither is ever visible itself.
#pragma once
#include "../models/model_file.h"
#include "../driving/game_math.h"
#include <vector>

namespace idas3 {

constexpr int kWheelShadow=0,kBodyShadow=1;
constexpr float kBodyShadowLength=2.5f,kWheelShadowLength=0.5f;             // metres along the light. A car that is higher in the air has no shadow
enum ShadowBits : int {kShowBodyShadow=1,kShowWheelShadows=2};              // E4 of a car, both at first

// One piece of the shadow: a closed strip of triangles with nothing but positions, an invisible volume for the chip.
struct ShadowPiece {
    Vec3 centre;float radius;
    std::vector<Vec3> corners;          // 10 to 38
};
// `to_ground` is the way the light goes, seen like `now`. In a race the course gives it (0C069EC0, turned by the camera); until then it is straight down.
Vec3 shadow_offset(const Pose& now,const Vec3& to_ground,float length);     // part of 0C1DB280
// `shape` is a ShapeHead as in the file, or a compiled Model.              0C1DB280, 0C1D9D20, 0C1D9940, 0C1DA140
std::vector<ShadowPiece> cast_shadow(const ShapeHead& shape,const Vec3& offset,float length);
// The same for a light at one point, a street lamp for example: every corner is moved straight away from `lamp`, which is given as the shape sees it. The program has
// it, but nothing calls it: no lamp in the game throws a shadow.         0C1DB380, 0C1DA5C0, 0C1DA9A0, 0C1DADE0
std::vector<ShadowPiece> cast_shadow_of_lamp(const ShapeHead& shape,const Vec3& lamp,float length);
}   // namespace idas3
