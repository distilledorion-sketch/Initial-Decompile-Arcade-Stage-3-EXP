// The glow around the cars of strong drivers when two cabinets race.
#pragma once
#include "../sequence/address.h"
#include <cstddef>
#include <cstdint>

namespace idas3 {

enum AuraColor : std::int32_t {Blue,Green,Crimson,Orange,Red,Yellow,Purple,Cyan,White,Spa};      // the original's file names. "spa" may be the sparkling one (?)
struct Aura {bool shown;AuraColor color;float strength;};   // strength 0 to 1: its size and brightness
Aura aura_for(int driver_level,int streak,bool your_own);  // part of 0C17B0A0; `streak`: wins in a row on these two cabinets, versus/link.h

// The object as it lies in memory. Only what the test of this header touches is sure; the rest is from reading (our notes).
struct AuraInMemory {                   // KY_AuraEffect, at least 224 bytes
    std::uint32_t unknown_0[5];
    std::int32_t updates;               //  20  0 when made, one more with each update (0C17B900). The rest of dividing by 60, halved, picks one of the 30 tables below (0C17B7E0)
    std::uint32_t car[2];               //  24  yours and the other's: each the address of the address of a car (ACar)
    float place[2][16];                 //  32  the two cars' matrices (4 by 4), copied in each update (0C17B900)
    std::uint32_t corners,glow_model,frames[2];             // 160  corners: how many the glow's model has. frames: for each car a list of 30 tables with four bytes for every corner, filled when the aura is loaded (0C17B0A0); one table is used for two updates
    AuraColor color[2];                 // 176
    float strength[2];                  // 184
    std::uint32_t unknown_192[4];
    std::int32_t level[2],streak[2];    // 208  what aura_for() is asked with
};
static_assert(sizeof(AuraInMemory)==224&&offsetof(AuraInMemory,color)==176&&offsetof(AuraInMemory,level)==208);
}   // namespace idas3
