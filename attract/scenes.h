// What surrounds the cars in the film, in replays, in the live picture of the other cabinet and in the ending: smoke, skid marks, leaves, reflections, light.
//
// All these scenes are one class, iADemo, with a few differences. Cars come from a recording (camera/replay.h) or from messages (relay.h), so there is no
// physics to ask. But a recording holds everything the drawing code of a race reads (CarSnapshot), so the effects are made again from the same numbers.
//
// They are not made by the same routines as in a race: these are older or simpler copies. What differs:
//                      in a race (effects/tyre_effects.h)                       here
//   which cars         the one you see best                                     both of the picture
//   which wheels       all four on a dry road                                   the rear wheels only: nobody smokes when braking
//   strength           each course has its own factor and threshold             as recorded
//   spray in a tunnel  none                                                     like everywhere else
//   leaves             thrown up by both cars                                   by the first car
#pragma once
#include "../effects/reflection.h"
#include "../effects/tyre_effects.h"
#include "../loading/race.h"
#include "../scenery/leaves.h"
#include "../sequence/address.h"
#include <cstddef>

namespace idas3 {

struct RecordedScene {
    std::int32_t course_model;          // course * 2 + night
    bool night,wet;
    std::int32_t cars;                  // may be more, but only the first two are in the picture
    const CarSnapshot* car[2];
};
// Everything the wheels do has eight slots, as in TyreEffects: car * 4 + wheel. EffectOutput gets these slots as `wheel`.
void update_scene_smoke(TyreEffects& e,std::int32_t (&kind)[8],const RecordedScene& s,EffectOutput& out);           // 0C0E3900
void update_scene_marks(TyreEffects& e,const RecordedScene& s,EffectOutput& out);                                   // 0C0E4000  only if the road is dry
// `waits` is counted down before there are new leaves, but nothing was found that ever sets it.
void update_scene_leaves(Leaves& leaves,std::int32_t& waits,const LeafScene& first_car,RandomNumbers& random);      // 0C0E4320

// The headlights: the recording says when they are off, and they are switched when that changes. `on` is what the scene remembers of the car. 0C0E31A0
constexpr std::uint32_t kLampsOff=0x10000;                  // in CarSnapshot::flags
struct LampSwitch {virtual void switch_lamps(bool on)=0;protected:~LampSwitch()=default;};                          // 0C035120, 0C035200
void follow_lamps(std::int32_t& on,std::uint32_t car_flags,LampSwitch& out);

// The picture of the surroundings on the paint starts with the right trees and walls: no change slides over them. 0C04A100
struct ReflectedCar {bool there;std::int32_t point;};       // point: where on the course it is
void start_scene_reflections(ReflectionPicture* const (&pictures)[2],const ReflectedCar (&cars)[2],bool backwards,int points,const std::int8_t (*walls)[kWalls]);

// ---- Light at night --------------------------------------------------------------------------------------------------------------------------
struct SpotLight {                      // ASpotLight, 92 bytes
    std::uint32_t unknown_0[7];
    float opacity;                      // 28  the fourth number of a colour. A lamp has no use for it: it is shifted out when the colour is packed for the chip (0C1D3860, 0C205DA0)
    float red,green,blue;               // 32
    Vec3 place;std::uint32_t methods_56;                    // 44
    float full_to,gone_at;              // 60   metres
    Vec3 direction;std::uint32_t methods_80;                // 68
    std::int32_t inner,outer;           // 84   half the opening, in 65536ths of a turn: 2731 and 4551 for a car's lamps, 15 and 25 degrees to every side. The library takes the cosine of just this angle (0C1D3860, 0C205DA0)
};
static_assert(sizeof(SpotLight)==92);
struct SceneLights {                    // a light only falls on what it has been given to
    virtual void switch_lamps_on(int car)=0;                // 0C035120
    virtual void lamps_on_road(int car)=0;
    virtual void lamps_on_car(int lamps_of,int car)=0;
    virtual void spot_on_road()=0;
    virtual void spot_on_car(int car)=0;
protected:
    ~SceneLights()=default;
};
// Car lamps alone would leave the cars black for a camera beside the road. So every night scene has a spotlight of its own that goes wherever the camera
// goes: 5 metres above it and 15 metres along its z axis after half a turn about the vertical, tilted by 45 degrees (part of 0C0E3260: the camera's place, yaw 32768, move by 0, 5, 15, pitch 57345; the 5 and 15 stand at 0C0E35D8). That is ahead of the camera: cameras look along their own -z, and the half turn makes the 15 metres point there. In a race it goes with your car instead (display/race_picture.h).
void light_scene(SpotLight& spot,bool wet,bool second_car,SceneLights& out);        // 0C0E4FC0
// The film has six cars. All get the spotlight; their lamps light the road and themselves, but not the car in front as in the other scenes. 0C0E8040
void light_film(SpotLight& spot,bool wet,int cars,SceneLights& out);

// The whole object as it lies in memory.
struct SceneInMemory {                  // iADemo, 1,048 bytes
    std::uint8_t unknown_0[28];
    std::int32_t updates;               //  28  counted by 0C0E3260
    Vec3 unknown_32;std::uint32_t unknown_44;
    std::int32_t loading_step;          //  48  SceneLoading::step
    std::uint8_t unknown_52[28];
    std::uint32_t glares_maker,glares[6];                   //  80  iHiLightFactory, and what it made: the glare of the headlights, one for each car
    std::uint32_t leaves;               // 108  iLeafMgr
    std::int32_t leaves_wait;           // 112  see update_scene_leaves()
    std::uint32_t unknown_116,smoke_store;                  // 116  SmokeMgr
    TyreEffects wheels;                 // 124
    std::uint32_t course;               // 228  ACourse
    RecordingTitle title;               // 232  what kind of race it is and who drives what
    float view[16];                     // 384  the camera
    std::uint8_t unknown_448[176];
    std::uint32_t camera_file,loader;   // 624  AFileLoader
    std::int32_t file_step;             // 632
    std::uint8_t ready,unknown_637[3];
    std::int32_t car_being_loaded;      // 640
    std::uint32_t cameras,cars[6];      // 644
    std::uint32_t shown_cars[2];        // 672  the two in the picture
    CarSnapshot now[2];                 // 680  what the recording says about them in this update
    std::uint32_t spotlight;            // 1016 ASpotLight
    std::int32_t lamps_on[2];           // 1020
    std::uint32_t reflections;          // 1028 AEnvMgr
    std::uint32_t effects,usual_effects,dark_effects;       // 1032 KY_EffectManager: the one in use is one of the other two
    std::int32_t no_reflections;        // 1044
};
static_assert(sizeof(SceneInMemory)==1048&&offsetof(SceneInMemory,wheels)==124&&offsetof(SceneInMemory,course)==228&&offsetof(SceneInMemory,cameras)==644&&offsetof(SceneInMemory,spotlight)==1016);

// What keeps the pictures of the surroundings for the paint of two cars, as it lies in memory.
struct ReflectionsInMemory {            // AEnvMgr, the first 32 bytes
    std::uint32_t methods;
    Address<ReflectionPicture> pictures[2];                 //  4
    std::uint32_t cars[2];              // 12  ACar, 0 = not there
    std::uint32_t unknown_20;
    std::uint32_t course;               // 24  ACourse: its line (24 bytes in) and its table of walls (40)
    std::int32_t backwards;             // 28
};
static_assert(sizeof(ReflectionsInMemory)==32);
}   // namespace idas3
