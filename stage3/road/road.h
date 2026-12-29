// The road as the driving code sees it: a triangle mesh, separate from the one that is drawn.
//
// Each course has one mesh. A coarse layer of large triangles ("sections") finds roughly where a point is; a fine layer
// holds the real road, and every fine triangle knows its three neighbours, so a moving car can be followed from triangle
// to triangle without searching. Names are ours; "(?)" marks a guess.
#pragma once
#include <cstdint>
#include "../driving/car_state.h"

namespace idas3 {

struct RoadVertex {Vec3 position,normal;float u,v;};            // 32 bytes
struct RoadTriangle {                                           // 16 bytes
    std::int16_t corner[3];
    std::int16_t neighbour[3];          // across the edge that ENDS at the same-numbered corner; -1 = edge of the world
    std::int16_t unknown_12;
    std::int16_t surface;               // surface code (16 road, 24 oil, 32..47 gutter); negative = cars may not enter
};
struct RoadSection {                                            // 56 bytes
    float plane[4];                     // a floor: points under it do not belong to this section
    Vec3 corner[3];
    std::int16_t first_triangle;        // where to start looking in the fine mesh
    std::int16_t unknown_54;
};
struct RoadMesh {
    const RoadVertex* vertices;
    const RoadTriangle* triangles;
    const RoadSection* sections;
    std::int32_t triangle_count,section_count;
};

// One point being tracked over the road. It remembers its triangle, which makes the next query cheap.
struct RoadProbe {                                              // 64 bytes
    Vec3 normal;                        //  0  of the road, or of the wall that was hit
    Vec3 contact;                       // 12
    float distance;                     // 24  height above the road, or how far past the wall
    std::uint32_t surface;              // 28  surface code; bit 15 = hit a wall; 0x8000000N = lost, for reason N
    Vec3 position;                      // 32
    Vec3 previous_position;             // 44
    std::int32_t section,triangle;      // 56  -1 = unknown
};
static_assert(sizeof(RoadVertex)==32&&sizeof(RoadTriangle)==16&&sizeof(RoadSection)==56&&sizeof(RoadProbe)==64);
constexpr std::uint32_t kHitWall=0x8000;

// Find the road under probe.position (0C022CE0). False if there is none.
bool probe_road(const RoadMesh& road,RoadProbe& probe);

// Follow the straight line from previous_position to position and stop at a wall if there is one (0C022D20).
// Without a wall this gives the same answer as probe_road. False if the point is lost or did not move.
bool probe_path(const RoadMesh& road,RoadProbe& probe);

}   // namespace idas3
