// How the cup of water (cup_of_water.h) and the glow around strong drivers (aura.h) get into the picture.
#pragma once
#include "../driving/car_state.h"
#include "../panels/sprites.h"
#include "aura.h"
#include "cup_of_water.h"

namespace idas3 {

// ---- The cup ---------------------------------------------------------------------------------------------------------------------------------
// Models of one set: 0 and 1 two cups, one brighter (2 is a third that nothing shows), 3 to 5 the drops that jump over the left edge, 6 to 8 over the right one, 9 to 68 the water in
// 60 positions, 69 the dark square with a frame that the cup stands in.
// Water is not computed: an artist drew it 60 times, from one extreme to the other.
struct CupModel {
    int number;
    SheetView at;                       // in front of a camera, like a picture on a sheet
    float size,forward;                 // then as large as this, and so much nearer to the camera, in its own measure
};
struct CupScreen {virtual void model(const CupModel& m)=0;protected:~CupScreen()=default;};
void draw_cup(const CupOfWater& cup,bool other_cup,float tangent,CupScreen& screen);           // 0C17D020  tangent: of half the view's angle

// ---- The glow --------------------------------------------------------------------------------------------------------------------------------
struct GlowingCar {
    bool there;Vec3 place;
    std::int32_t level;                 // the driver's
    float distance;                     // from the centre to the end of the car: 0.9 times front_end of CarShape (0C28D898 is that column of the table, 44 bytes per car)
    float strength;                     // Aura::strength
};
struct GlowScreen {
    virtual void colours(int car)=0;    // 0C17B7E0  the flames move on
    virtual void glow(int car,const Vec3& place,const Vec3& size)=0;                // always turned to the camera
protected:
    ~GlowScreen()=default;
};
constexpr int kNoGlowUpTo=10;
void draw_glow(const GlowingCar (&cars)[2],const Vec3& camera,std::uint32_t picture,GlowScreen& screen);            // 0C17B900  picture: counted by the program
}   // namespace idas3
