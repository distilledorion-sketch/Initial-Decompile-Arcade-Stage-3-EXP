// Leaves on the road: wheels throw them up, and the slipstream of your car carries them along.
#pragma once
#include "../driving/car_snapshot.h"
#include "../driving/game_math.h"
#include "../sequence/address.h"
#include <cstddef>

namespace idas3 {

struct RandomNumbers {virtual float next()=0;protected:~RandomNumbers()=default;};     // 0C1F9EA0  0 to 1

struct Leaf {                           // from 20 bytes into the original's record
    Vec3 position,velocity;             // metres, metres per update
    Vec3 angle,spin;                    // radians, radians per update
    Vec3 start;                         // where it was thrown up; it never falls below this height
    std::uint32_t model;                // one of three: 4 to 6 of the eight shapes in model/leaf, plain squares with a picture of a leaf
    std::int32_t updates_left;
};
struct Leaves {
    static constexpr int kMost=80;      // when all are in the air, no more are thrown up
    Leaf leaf[kMost];int count=0;       // the newest last
    std::int32_t opponent_waits=0;      // updates until his wheels may throw up leaves again
};
struct Slipstream {Vec3 origin,direction;float speed;};     // direction has length 1

void throw_up_leaves(Leaves& leaves,const Vec3& from,const Vec3& velocity,const std::uint32_t (&models)[3],RandomNumbers& random);      // 0C0D4B60
Slipstream slipstream_of(const Pose& drawn_car,const Vec3& movement);
void move_leaves(Leaves& leaves,const Slipstream& air,RandomNumbers& random);       // 0C020C00, 0C020D40, 0C021080

struct LeafScene {
    Pose own_car;                       // as drawn. The half turn is already in it (0C034840), so its nose points along +z
    const CarSnapshot *own,*opponent;   // no opponent: null
    const Vec3 (*own_wheels)[4],(*opponent_wheels)[4];      // 0C028940  in the car's own coordinates, front to rear
    std::uint32_t models[3];
};
void update_leaves(Leaves& leaves,const LeafScene& s,RandomNumbers& random);         // 0C06A540

// The two objects as they lie in memory.
struct LeavesInMemory {                 // CEffLeaves, 56 bytes
    std::uint32_t methods;
    std::uint32_t pool;                 //  4  the store of the 80 leaves, with its two lists
    std::int32_t thrown;                //  8  one more with every leaf that is thrown up and put into the pool (0C020940)
    Slipstream air;                     // 12  as handed in last; when the leaves have been moved, the speed is 2 % less
    float unknown_40;                   // 40  0: read and passed on, never changed
    std::uint32_t unknown_44[3];
};
struct LeafManagerInMemory {            // iLeafMgr, 16 bytes
    std::uint32_t methods;
    Address<LeavesInMemory> leaves;     //  4
    std::uint32_t models;               //  8  AModel
    std::int32_t most;                  // 12  80
};
static_assert(sizeof(LeavesInMemory)==56&&offsetof(LeavesInMemory,air)==12&&sizeof(LeafManagerInMemory)==16);
}   // namespace idas3
