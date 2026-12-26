// Rain and snow. Only as much falls as the camera can see: 25 streaks of rain at a time, or 320 flakes.
#pragma once
#include "leaves.h"

namespace idas3 {

// ---- Rain: 0C17F7E0 ---------------------------------------------------------------------------------------------------------------------
struct RainStreak {
    Vec3 position,corner[4];            // the corners are seen from the position
    std::int32_t updates_left;
    bool falling;
};
struct Splash {Vec3 position;std::int32_t updates_left;bool shown;};        // where a drop hits the road
struct Spray {                          // thrown up by a rear wheel
    Vec3 position;
    float sideways,ahead,slowing;       // metres per update, and the share of it lost in each update
    std::int32_t updates_left;
    bool shown;
};
struct Rain {
    RainStreak streak[25];Splash splash[9];Spray spray[72];
    std::int32_t next_streak=0,next_splash=0,next_spray=0;
    Vec3 place_before[2]{},place_drawn_before{};
};
struct RainyCar {
    Pose place;                         // where it is drawn
    Vec3 position;
    const CarSnapshot* state;
    Vec3 left_rear,right_rear;          // wheels 3 and 2, in the car's own coordinates
    const Vec3* tail_lamps;int tail_lamp_count;             // table 0C32437C, by car model
    bool braking;
};
struct RainOutput {
    virtual void streaks()=0;           // 0C17EBE0  all of them at once
    virtual void splash(const Vec3& position)=0;
    virtual void spray(const Vec3& position,float size)=0;
    virtual void lamp_on_wet_road(int car,const Vec3& below_lamp,int brightness)=0;     // 0C17E700  brightness 0, 1 or 2: one for lamps that are lit at night, one more for braking
protected:
    ~RainOutput()=default;
};
void update_rain(Rain& r,const Pose& camera,const RainyCar& own,const RainyCar* opponent,bool night,RandomNumbers& random,RainOutput& out);

// ---- Snow, on Akina in winter: 0C1ADFE0 ---------------------------------------------------------------------------------------------------
struct SnowFlake {
    Vec3 position,movement;
    std::int32_t updates_left;
    bool falling;
};
struct SnowDrift {const float *sideways,*upwards,*ahead;};  // 0C33FC74 five values, 0C33FC88 four, 0C33FC98 three: metres per update
struct Snow {
    SnowFlake flake[320];std::int32_t next=0;
    Vec3 corner[4];                     // the same for all flakes: they face the camera
};
void update_snow(Snow& s,const Pose& camera,bool also_behind,const SnowDrift& drift,RandomNumbers& random);

// The two objects as they lie in memory.
struct RainInMemory {                   // KY_Effect, 280 bytes
    std::uint32_t unknown_0[4];
    std::uint32_t models,unknown_20;    //  16  the rain's set of models (AModel, rain_pol and rain_tex), made in 0C17E3A0. The test only needs it not to be 0
    std::uint32_t streaks,streak_corners,streak_model;      //  24  25 streaks of 92 bytes, four corners for each
    std::int32_t next_streak;           //  36
    std::uint32_t splashes;std::int32_t next_splash;        //  40  9 of 24 bytes
    std::uint32_t sprays;std::int32_t next_spray;           //  48  72 of 36 bytes
    std::int32_t night;                 //  56
    std::uint32_t own_matrix,car[2];    //  60  car: each the address of the address of a car (ACar)
    Vec3 place_before[2];               //  72  Rain::place_before
    std::uint32_t unknown_96[6];
    float drawn_before[2][16];          // 120  the two cars' matrices (4 by 4) as copied when the rain is made (0C17E0E0) and again in each update
    Vec3 place_drawn_before;            // 248
    std::uint32_t unknown_260[3],view,unknown_276;          // 260  view: handed in by the race when it makes its effects: race + 128, inside its first view (0C068C80). Used to tell what is in front of the camera
};
struct SnowInMemory {                   // d21_snowMgr, at least 76 bytes
    std::uint32_t unknown_0[5];
    std::uint32_t flakes,flake_corners; //  20
    std::uint32_t unknown_28;
    std::int32_t next;                  //  32  Snow::next
    std::uint32_t unknown_36[9];
    std::int32_t also_behind;           //  72
};
static_assert(sizeof(RainInMemory)==280&&offsetof(RainInMemory,place_before)==72&&offsetof(RainInMemory,place_drawn_before)==248&&sizeof(SnowInMemory)==76);
}   // namespace idas3
