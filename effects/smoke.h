// Smoke: how it leaves a wheel, how it drifts, and how it becomes a picture. tyre_effects.h decides when a wheel smokes and how much.
//
// Every wheel that smokes gives off puffs, at most 60 at a time in the whole game. A puff is only a place, a movement, a size and a time to live.
// They are not drawn one by one. For each wheel the program puts a coarse grid between the camera and the smoke, adds up how much smoke is in
// front of every point of the grid, and draws that grid once, as a single sheet that is more or less transparent. See README.md.
#pragma once
#include "../driving/car_state.h"
#include "../driving/game_math.h"

namespace idas3 {

struct SmokeSettings {                  // 0CA9BADC, copied from one of three sets: tyre smoke 0C31DD30, spray 0C31DD54, snow 0C31DD78
    float push;                         // a new puff's movement, as a multiple of the wheel's
    float growth;                       // how much a fast wheel makes a puff grow
    float density;
    float weight,pace,gravity;          // weight * gravity: smoke and spray rise, snow falls
    float turbulence,force,drag;
};
enum SmokeState : std::uint32_t {kSmokeGone,kSmokePuffs,kSmokeEnding,kSmokeWaits};
struct SmokePuff {                      // 60 bytes
    std::uint32_t unknown_0[5],trail;
    Vec3 place,movement;                // 24
    float size;                         // 48   radius in metres
    std::int32_t updates_left;
    std::uint32_t flags;                // 56   bit 8 = has moved in this update; bits 4 to 7 = alive
};
struct SmokeTrail {                     // what one wheel leaves behind, from +28 of the original's object
    float moved;                        // 28   how far the wheel moved since the last update
    float turbulence;
    std::uint32_t unknown_36[9];
    float strength;                     // 72   0 to 1; stronger smoke lives longer
    struct {Vec3 axis;float unused;} direction[3];           // 76   right, up, ahead: the way the wheel moves
    Vec3 place;float unused_136;        // 124
    Vec3 movement,here,before;          // 140
    std::int32_t ended,updates;         // 176
    std::uint32_t unknown_184[9],flags; // 220  bits 4 to 7 = SmokeState
};
static_assert(sizeof(SmokePuff)==60&&sizeof(SmokeTrail)==196);

struct RandomUnit {virtual float next()=0;protected:~RandomUnit()=default;};                                        // 0C1F9EA0, 0 to 1
struct PuffStore {                      // the 60 puffs, 0C8FF1AC
    virtual SmokePuff* take()=0;        // already marked as this trail's; nullptr if none is left
    virtual void put_back(SmokePuff& puff)=0;
protected:
    ~PuffStore()=default;
};
void move_smoke_trail(SmokeTrail& t,const Vec3& to,float strength);                                                 // 0C13E160
void update_puff(SmokePuff& p,const SmokeTrail& t,const SmokeSettings& s,bool snow,RandomUnit& random);             // 0C13D800
// One update of a trail and its puffs, in the order in which they were made.                                          0C13E240
void update_smoke_trail(SmokeTrail& t,SmokePuff* const* puffs,int count,const SmokeSettings& s,bool snow,RandomUnit& random,PuffStore& store);

struct SmokeView {                      // the camera
    Pose place;                         // from the world to the camera, which looks along -z
    float zoom,scale;                   // 168, 180
    Vec3 edges[4];                      // 192  the planes through the edges of the picture
};
struct SmokeMask {std::int16_t width,height;const std::uint16_t* pixels;};           // the shape of a puff: 4 bits per point
struct SmokeSheet {                     // from +24
    float x,bottom,depth,width,height;  // where the sheet hangs, in front of the camera; width and height on the screen
};
// The grid has `columns` by `rows` points, each from 0.008 (nearly clear) to 0.99. False = there is nothing to draw.     0C13FC00
bool paint_smoke(SmokeSheet& sheet,float* grid,int columns,int rows,SmokePuff* const* puffs,int count,const SmokeView& view,const SmokeSettings& s,float amount,
    const SmokeMask& mask,bool behind_car=false);           // behind_car: see smoke_drawn.h
}   // namespace idas3
