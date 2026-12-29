#include "cup_and_glow.h"
#include "../driving/game_math.h"

namespace idas3 {

void draw_cup(const CupOfWater& cup,bool other_cup,float tangent,CupScreen& screen){
    enum {kCup=0,kDropsDown=3,kDropsUp=6,kWater=9,kField=69};
    constexpr Spot kAt{-1.19f,-0.7764999f,-1.5f},kFieldAt{-2.5725f,-1.7529f,-0.768f};
    const SheetView at{kAt.x,kAt.y,kAt.z,size_at_depth(kAt.z,tangent)};
    const auto show=[&](int number){screen.model({number,at,0.53333f,1.5f});};
    show(kCup+other_cup);
    show(kWater+cup.frame);
    if(cup.splash_up!=-1)show(kDropsUp+cup.splash_up);
    if(cup.splash_down!=-1)show(kDropsDown+cup.splash_down);
    screen.model({kField,{kFieldAt.x,kFieldAt.y,kFieldAt.z,size_at_depth(kFieldAt.z,tangent)},1,0});
}

void draw_glow(const GlowingCar (&cars)[2],const Vec3& camera,std::uint32_t picture,GlowScreen& screen){
    for(int i=0;i<2;++i){
        const GlowingCar& c=cars[i];
        if(!c.there||c.level<=kNoGlowUpTo)continue;
        // A flat picture behind the car, seen from the camera, so that it surrounds the car and does not cover it.
        Vec3 away{c.place.x-camera.x,c.place.y-camera.y,c.place.z-camera.z};
        normalize(away);
        const float behind=c.distance*0.9f;
        const Vec3 at{c.place.x+away.x*behind,c.place.y,c.place.z+away.z*behind};
        if((picture&1)==static_cast<std::uint32_t>(i))screen.colours(i);            // each car's flames move in every other picture
        screen.glow(i,at,{c.strength,c.strength+0.1f,c.strength});
    }
}
}   // namespace idas3
