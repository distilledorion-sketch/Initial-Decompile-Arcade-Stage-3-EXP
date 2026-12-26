// Looking into headlights at night: a flare on every lamp that points at the camera, and a white screen if it is close.
#pragma once
#include "../driving/game_math.h"

namespace idas3 {

struct Lamp {                           // 28 bytes into the original's object
    Vec3 flare;                         // where the flare is drawn: 30 cm in front of the lamp
    Vec3 on_car;                        // where the lamp is on its car
    float depth;                        // in front of the camera
    std::int32_t strength;              // 0 to 255
};
struct GlareScene {
    Vec3 camera;
    Vec3 car_direction;                 // where the car with the lamps points
    const Vec3* car_between;            // the middle of the other car, or null
};
struct LampPlace {Vec3 at,behind;};     // in the world; `behind` is 10 cm further into the car
struct GlareWorld {
    virtual LampPlace place(const Lamp& lamp)=0;
    virtual float depth(const Vec3& point)=0;               // 0C156BA0; negative = behind the camera
    virtual bool in_view(const Vec3& behind_lamp,const Vec3& camera)=0;                       // no road or wall between: 0C022D20
protected:
    ~GlareWorld()=default;
};
// `whiteout` is added to by every lamp and used up when the picture is finished (0C0D3B80): the opacity of a white sheet over the screen.
void update_glare(Lamp* lamps,int count,const GlareScene& scene,std::int32_t& whiteout,GlareWorld& world);                         // 0C0D36A0
}   // namespace idas3
