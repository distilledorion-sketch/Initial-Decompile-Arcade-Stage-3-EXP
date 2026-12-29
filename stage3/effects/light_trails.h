// Lit tail lamps at night, and the red streaks they leave. The class is called KY_LightEffect21 in the original.
#pragma once
#include "../driving/game_math.h"
#include <cstddef>

namespace idas3 {

constexpr int kTrailPoints=9;
struct Trail {Vec3 point[kTrailPoints];};                   // 0CAAEB30, one for each of 16 lamps: where the lamp was on the picture, the newest first

// ---- Which lamps ----------------------------------------------------------------------------------------------------------------------------
struct LampTable {std::uint32_t places;float width;std::int32_t tail,front;};        // 0C33C5F4, one per car model; the front lamps follow the tail lamps
struct TrailCar {const LampTable* table;const Vec3* places;bool lights_off;};
struct TrailEffect {std::int32_t updates_since_cut;std::uint32_t cut_flag;std::int32_t cutting;};                   // object + 114
struct TrailScene {
    bool cut;                           // the camera has just jumped
    bool night;
    bool film;                          // a replay or the demo on the title screens. In a race it is false
    const TrailCar* own;
    const TrailCar* other;              // or null
};
struct TrailLamps {
    virtual void lamp(int trail,const Vec3& on_car,float half_width,bool front,bool lit)=0;                                // update_lamp()
protected:
    ~TrailLamps()=default;
};
// The whole object as it lies in memory. An older copy of the same class, KY_LightEffect (0C181160), is laid out the same way.
struct TrailsInMemory {                 // KY_LightEffect21, 288 bytes
    std::uint32_t previous,next,mark,methods;               //   0  a member of the list of effects
    std::uint32_t pictures;             //  16  AModel: /driveA/model/effect/taillight
    std::int32_t unknown_20;            //  20  set to 0
    std::uint32_t view;                 //  24  the address of the address of the view; its near plane is at +144
    std::int32_t wet;                   //  28  given when it is made: the effect manager's word for a wet road (0C17D560 passes night and then this). Nothing in this class reads it; the older copy does
    std::int32_t night;                 //  32
    std::uint32_t own_car,other_car;    //  36  each the address of the address of a car (ACar); the second may hold 0
    Vec3 own_lamps[8],other_lamps[8];   //  44  on the car, tail lamps first; 30 cm higher than in the table
    float own_half_width,other_half_width;                  // 236  of a lamp: 0.4 times LampTable::width
    std::int32_t own_front,own_tail,other_front,other_tail; // 244  how many lamps
    std::uint32_t unknown_260;
    std::uint32_t tail_strip,front_strip;                   // 264  memory for the two streaks' models
    std::int32_t film;                  // 272
    std::int32_t updates_since_cut;     // 276  TrailEffect
    std::uint32_t cut_flag;             // 280
    std::int32_t cutting;               // 284
};
static_assert(sizeof(TrailsInMemory)==288&&offsetof(TrailsInMemory,own_half_width)==236&&offsetof(TrailsInMemory,film)==272);
void update_light_trails(TrailEffect& e,const TrailScene& s,TrailLamps& lamps);       // 0C1A9CE0, 0C1A9A40

// ---- One lamp -------------------------------------------------------------------------------------------------------------------------------
struct SeenLamp {
    Vec3 centre,below,right,left;       // seen from the camera, which looks along -z. `below` is 10 cm lower, the others are the lamp's sides
    bool on_picture;
};
struct LampView {
    Vec3 at,camera;                     // in the world
    Vec3 points_to;                     // the direction the lamp shines
    float near_plane;
    bool cutting,film;
    virtual bool in_front(const Vec3& at)=0;                // 0C156BA0
    virtual bool in_view(const Vec3& at,const Vec3& camera)=0;                       // no road or wall between: 0C022D20
protected:
    ~LampView()=default;
};
struct LampLight {
    bool shown,streak;
    int brightness;                     // 0 to 255
    float size;
    Vec3 edge[2*kTrailPoints];          // of the streak, both sides of each point in turn
};
LampLight update_lamp(Trail& trail,const SeenLamp& lamp,bool lit,LampView& view);     // 0C1A9320
int streak_opacity(int corner,int brightness);              // 0C1A91A0
}   // namespace idas3
