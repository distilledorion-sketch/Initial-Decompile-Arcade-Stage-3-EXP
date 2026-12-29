// What the rest of the game sees of a car: drawing, camera, sound, effects and network all read this and never the
// physics state behind it. The player's is at 0C9008A4 (pointer at 0C900954) and the rival's at 0C9017D4.
#pragma once
#include "car_state.h"

namespace idas3 {
// CarSnapshot::flags. The low six bits are the car model.
enum CarFlags : std::uint32_t {kControlsCut=0x2000,kStoppedAfterCut=0x4000,kRaceStarted=0x8000};
enum CarLights : std::uint32_t {kBrakeLights=1,kBackfire=2};

struct CarSnapshot {
    Vec3 position;                      //   0
    Vec3 movement;                      //  12  change in position since the last update
    float pitch,facing,roll;            //  24
    Vec3 previous_position;             //  36
    float previous_rotation[3];         //  48
    float front_wheels;                 //  60  how far the front wheels are drawn turned: 42 degrees at full lock. Rival: opposite to its slide
    float suspension[4];                //  64  offset of each wheel, metres
    std::uint32_t flags;                //  80  CarFlags. In a recording, bits 17 and up hold the course segment
    std::uint8_t brake_effect_a[2],slip_effect_a[2],brake_effect_b[2],slip_effect_b[2];   // 84  strengths 0..255
    std::uint32_t lights;               //  92
    float wheel_angle[4];               //  96  rolling rotation, radians
    std::int32_t unknown_112;           // 112
    std::uint8_t surface[4];            // 116  surface code under each wheel
    std::int32_t unknown_120;           // 120
    float wheel_height[4];              // 124  height of the road at each wheel, plus suspension
    std::int32_t unknown_140[4];        // 140
    std::uint8_t brake_glow[4];         // 156
    std::int32_t unknown_160[2];        // 160
};
static_assert(sizeof(CarSnapshot)==168);
IDAS3_AT(CarSnapshot,front_wheels,60);IDAS3_AT(CarSnapshot,flags,80);IDAS3_AT(CarSnapshot,lights,92);IDAS3_AT(CarSnapshot,surface,116);
IDAS3_AT(CarSnapshot,wheel_height,124);IDAS3_AT(CarSnapshot,brake_glow,156);

// The four contact points of a car are always in this order: front, front, rear, rear, with +x first in each pair.
// +x is the car's right. On the road the first pair is at the tail and the second at the nose: a mistake of the original, see contact/README.md. The drawn car is turned by half a turn, so in the model +x is the left.
struct CarShape {                       // 44 bytes per car model, metres
    float front_half_track,rear_half_track,front_axle,rear_axle;     // wheels, from the car's centre
    float front_half_width,rear_half_width,front_end,rear_end;       // corners of the body
    float front_wheel_radius,rear_wheel_radius,clearance;            // clearance: only used for the height of the four body corners, which are put wheel radius + this below the centre
};
static_assert(sizeof(CarShape)==44);
}   // namespace idas3
