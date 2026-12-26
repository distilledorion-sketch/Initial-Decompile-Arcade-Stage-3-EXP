// Do the two cars overlap, and which way does that push the first one? Original routines 0C0BF9E0 to 0C0C0720.
#pragma once
#include "../driving/game_math.h"

namespace idas3 {
struct CarBox {
    Vec3 half_size,position;
    float pitch,facing,roll;
};
// Returns true if the boxes touch. `push` is how to move the first car so that it no longer overlaps the second.
bool cars_touch(const CarBox& first,const CarBox& second,Vec3& push);
}   // namespace idas3
