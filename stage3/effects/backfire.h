// Flames from the exhaust. Only the Lancer Evolution III has them, once it has a different muffler and the misfiring system (sound/README.md).
#pragma once
#include "../driving/car_state.h"
#include "../driving/car_snapshot.h"
#include "../sequence/address.h"

namespace idas3 {

// Two of the bit fields that hold a car's parts: car + 724.
bool spits_flames(int car,std::uint32_t parts);              // 0C17D600, 0C17D660
struct Flame {                          // one per car
    std::uint32_t models;
    std::uint8_t burning,unknown_5[3];
    std::int32_t frame,muffler;         // two pictures, 0 and 1; muffler: 0 to 2
    float length;                       // 16   minus 0.8 to plus 0.15: added to 1
    Vec3 place;                         // 20
};
static_assert(sizeof(Flame)==32);
struct FlameInMemory {                  // 44 bytes, made by 0C17C840
    Flame flame;
    std::uint32_t unknown_32,unknown_36;                    // 32  the first is set to 0 in every update
    std::uint32_t light;                // 40  the light that shines on the car (ASpotLight)
};
struct BackfireInMemory {               // KY_FireEffect, 52 bytes
    std::uint32_t previous,next,mark,methods;               //  0  a member of the list of effects
    std::uint32_t unknown_16[2];
    Address<FlameInMemory> flame[2];    // 24  your car's and the other one's; 0 if that car has none
    std::uint8_t has_flames[2],unknown_34[2];               // 32  spits_flames() for each car
    std::int32_t updates;               // 36
    std::uint32_t car[2];               // 40  each the address of the address of a car (ACar)
    std::uint32_t lights;               // 48  ALightManager
};
static_assert(sizeof(FlameInMemory)==44&&sizeof(BackfireInMemory)==52);
struct FlameLight {float red,green,blue;Vec3 place;};        // shines on the car itself
struct FlameRandom {
    virtual std::uint32_t number()=0;                        // 0C1F9E60  0 to 32767
    virtual float unit()=0;                                  // 0C1F9EA0  0 to 1
protected:
    ~FlameRandom()=default;
};
// While the car backfires (kBackfire), a new flame starts with one chance in five per update. Returns true if it did.
bool light_flame(Flame& f,const CarSnapshot& car,FlameRandom& random);                                             // part of 0C17C5E0
// Once per update and flame. `place`: 0C323BB4, by muffler. False = nothing to draw; the light is off.                 0C17CB00
bool burn(Flame& f,FlameLight& light,const Vec3 (&place)[3],FlameRandom& random,int& frame);
}   // namespace idas3
