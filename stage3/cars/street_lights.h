// The lamps beside the road at night, and the lamps of the tunnel on Tsuchisaka. The graphics chip can light a car with only a few lamps at a
// time, so the game moves four of them along.
#pragma once
#include "../driving/car_snapshot.h"
#include "../driving/game_math.h"

namespace idas3 {

struct CourseLamp {                     // the drawing library's light, as far as it is known
    std::uint8_t unknown_0[24];
    std::uint8_t on,unknown_25[3];      // 24
    float unknown_28,colour[3];         // 28
    Vec3 position;                      // 44
};
static_assert(offsetof(CourseLamp,position)==44);

// The four nearest of a course's 31 (course model uh2) or 10 (vh3) places for lamps. Only at night. 0C1A5580, 0C1A8100
// Nothing creates the vh3 course. The Happogahara that is used lights the two nearest lamps: light_two_nearest in ../scenery/course_view.h.
void light_nearest(CourseLamp* const* lamps,const Vec3* places,int count,const Vec3& car);

// Tsuchisaka: an orange light fades in while all four wheels are on the road of the tunnel, code 7. Part of 0C1A7480
struct Fader {float keep,weight,wanted_before,value;std::int32_t is_angle;}; // 20 bytes. 0C1AE560
void light_tunnel(CourseLamp& lamp,Fader& fader,const CarSnapshot& player,bool night);      // night (?): the field that uh2 uses for it
}   // namespace idas3
