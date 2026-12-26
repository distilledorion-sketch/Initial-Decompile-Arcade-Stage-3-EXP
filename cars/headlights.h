// The pool of light on the road in front of a car, and the light on the walls. Both are meshes that are laid on the road's shape anew
// every update: the graphics chip only has lights that fall on one object, not lights that reach the ground.
// Only the light on the road is seen in the game. The one on the walls is complete, but nothing ever makes the object for it.
#pragma once
#include "../camera/turns.h"
#include "../road/road.h"
#include "../models/edit.h"
#include <cstddef>

namespace idas3 {

struct BeamVertex {                     // 32 bytes, as the graphics chip wants it
    std::uint32_t unknown_0;
    Vec3 position;                      //  4
    float u,v;
    std::uint32_t colour,second_colour; // 24
};
struct Beam {                           // iLightObj and iLightObjWall; BeamInMemory below is how both lie in memory
    Vec3 lamp;                          // 24  seen from the car's model, metres
    std::int32_t pitch;                 // 30  wall only: how far the beam points up or down, 65,536 to a turn
    float reach;                        // 74  wall only: how far away it is spread out
    Vec3 size;                          // 78  the mesh is scaled by this
    const BeamVertex* shape;            // 18  the mesh as designed, flat
    BeamVertex* shown;                  // 14  the mesh as drawn, in the world
    RoadProbe* probes;                  // 84  one per vertex
    int vertices;
};
struct BeamInMemory {                   // iLightObj and iLightObjWall as they lie in memory, 136 bytes. Built on a model whose corners can be moved (iMdlEditVtx)
    ModelEdit model;                    //   0
    ModelPlaces corners;                //  12  moved: Beam::shown, original: Beam::shape, different: Beam::vertices
    Vec3 lamp;                          //  36
    std::int32_t pitch;                 //  48
    std::uint32_t unknown_52[16];
    float reach;                        // 116
    Vec3 size;                          // 120
    std::uint32_t probes;               // 132  RoadProbes, 64 bytes each
};
static_assert(sizeof(BeamInMemory)==136&&offsetof(BeamInMemory,lamp)==36&&offsetof(BeamInMemory,reach)==116);
// The sizes the original starts with.
constexpr Vec3 kRoadLamp{0,5,1.5f},kRoadSize{7,1,15};                        // 0C0D4EA0
constexpr Vec3 kWallLamp{0,0.7f,-3},kWallSize{8,5.6f,1};                     // 0C0D5380
constexpr int kWallPitch=0x200;constexpr float kWallReach=16.7f;            // 2.8 degrees

void light_the_road(const Beam& b,const Pose& car,const RoadMesh& road);    // 0C0D50A0
void light_the_walls(const Beam& b,const Pose& car,const RoadMesh& road);   // 0C0D5620
}   // namespace idas3
