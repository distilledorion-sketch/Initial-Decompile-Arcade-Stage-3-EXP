// The three kinds of light (AParallelLight, APointLight, ASpotLight) and what the graphics chip gets of each. The sun and the moon are parallel, street lights are points, car
// lamps and the light in front of a camera are spots.
#pragma once
#include "../attract/scenes.h"
#include "../sequence/lists.h"
#include <cstddef>

namespace idas3 {

enum LampKind : std::uint8_t {kParallelLamp=2,kPointLamp=3,kSpotLamp=4};
struct ChipLamp {                       // the part of the chip's record that is written here
    std::uint8_t place,kind,unknown_2[2];                   // place: 0 to 15, only the lowest four bits are used (0C1D3A60)
    float opacity;                      //  4  thrown away when the colour is packed, see SpotLight
    float red,green,blue;               //  8  times the brightness
    Vec3 position,direction;            // 20  LampPlace as the camera sees it, put here right before the lamps go out (0C1CF0A0)
    std::uint8_t unknown_44[8];         // 44  settings for the chip, three to four bits of each byte are used
    float full_to,gone_at;              // 52  metres
    std::int32_t inner,outer;           // 60  half the opening, 65,536 to a turn
};
static_assert(sizeof(ChipLamp)==68);
struct LampPlace {Vec3 position,direction;};                // turned into the camera's view afterwards

// The lights as they lie in memory. A spot is SpotLight in ../attract/scenes.h: a point light with a direction and an opening behind it.
struct LightInMemory {                  // ALight, 44 bytes: what all three begin with. 0C053A20
    std::uint32_t links[2],mark,methods,own_methods;        //  0  a member of a list (sequence/lists.h)
    std::int32_t kind;                  // 20  0 parallel, 1 point, 2 spot
    std::uint8_t on[3],unknown_27;      // 24  all three start as 1 (0C053A20). Only the first was found read: a light with 0 there is not handed to the chip (0C0538A0). Cars' headlamps are switched with it (0C035120)
    float opacity;                      // 28  thrown away when the colour is packed, see SpotLight
    float red,green,blue;               // 32
};
struct ParallelLightInMemory {          // AParallelLight, 64 bytes
    LightInMemory light;
    Vec3 direction;std::uint32_t direction_methods;         // 44  where the others have their place
    std::uint32_t unknown_60;
};
struct PointLightInMemory {             // APointLight
    LightInMemory light;
    Vec3 position;std::uint32_t position_methods;           // 44
    float full_to,gone_at;              // 60  metres: 10 and 50 to begin with
};
static_assert(sizeof(LightInMemory)==44&&sizeof(ParallelLightInMemory)==64&&sizeof(PointLightInMemory)==68&&offsetof(PointLightInMemory,full_to)==60);
void give_parallel(const ParallelLightInMemory& l,LampPlace& place,ChipLamp& chip,float brightness);        // 0C054380
void give_point(const PointLightInMemory& l,LampPlace& place,ChipLamp& chip,float brightness);              // 0C054980
void give_spot(const SpotLight& l,LampPlace& place,ChipLamp& chip,float brightness);        // 0C054F80

// ---- The lights that fall on one object ---------------------------------------------------------------------------------------------------
// Every object that is lit keeps its own lights: a car in a row of at most 16 (ALightManagerArray), a course in a list (ALightManager). Right before the
// object is drawn they are handed to the graphics chip. Only lights that are switched on take one of the chip's 16 places; a light that is off is skipped
// and leaves no gap.
constexpr int kChipLights=16;
struct LightRowInMemory {               // ALightManagerArray, 92 bytes. 0C0535C0
    std::uint32_t methods;
    Address<LightInMemory> lights[kChipLights];             //  4
    std::int32_t count;                 // 68
    Vec3 surroundings;std::uint32_t surroundings_methods;   // 72  the light from everywhere: 0.2 of each colour to begin with
    float strength;                     // 88  every light is this much brighter or darker for this object; 1 to begin with
};
struct LightListInMemory {              // ALightManager, 60 bytes. 0C0530A0
    std::uint32_t methods;
    ListInMemory lights;                //  4
    Vec3 surroundings;std::uint32_t surroundings_methods;   // 40
    float strength;                     // 56
};
static_assert(sizeof(LightRowInMemory)==92&&offsetof(LightRowInMemory,count)==68&&sizeof(LightListInMemory)==60&&offsetof(LightListInMemory,strength)==56);
struct ChipLights {                     // 0C92F704: what the chip is told about the lights of the object that is drawn next
    std::int32_t unknown_0;             //  0  160 in all 13 places where the game stores it
    std::uint32_t unknown_4;
    std::uint16_t in_use[4];            //  8  a bit for each place that holds a light; all four are the same
    std::uint32_t unknown_16;
    Vec3 surroundings;                  // 20
    std::uint8_t unknown_32[20];
    Vec3 surroundings_again;            // 52
};
static_assert(offsetof(ChipLights,surroundings)==20&&offsetof(ChipLights,surroundings_again)==52);
struct ChipPlaces {
    virtual void give(int light,int place,float strength)=0;                // the light writes itself into that place: give_parallel() and the others
    virtual void lights_ready()=0;      // 0C1CF0A0
protected:
    ~ChipPlaces()=default;
};
void start_lights(LightRowInMemory& row);                   // 0C0535C0
void add_light(LightRowInMemory& row,Address<LightInMemory> light);         // 0C0539E0  a seventeenth light is not taken
// `lights`: the lights of the row or the list in their order, `count` of them.
void hand_lights(const Vec3& surroundings,float strength,const LightInMemory* const* lights,int count,ChipLights& chip,ChipPlaces& out);     // 0C0538A0, 0C053480
}   // namespace idas3
