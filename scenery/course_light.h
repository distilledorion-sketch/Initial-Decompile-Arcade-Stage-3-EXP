// The light and the fog of a course. There is one set of numbers for every course, for day and night, and for dry and wet: 36 in all.
#pragma once
#include "../driving/car_state.h"

namespace idas3 {

struct CourseLook {                     // 0C33C864  by course*4 + night*2 + wet; 368 bytes
    Vec3 light_everywhere;              //   0
    std::int32_t light_count;           //  12  0 to 3. None at night
    struct Light {Vec3 direction,colour;} light[3];
    std::int32_t camera_light_count;    //  88  0 to 2. In rain only: these turn with the camera, so that everything looks equally dull from everywhere
    Light camera_light[2];
    std::int32_t spotlight_count;       // 140  0 to 4. At night
    struct Spotlight {Vec3 position,direction;float inner_degrees,outer_degrees;Vec3 colour;float near_end,far_end;} spotlight[4];
    float fog_distance;                 // 352  the smaller, the thicker: 310 in the rain by day, up to 60,000 on a fine day
    std::uint32_t fog_colour;           // 356
    float thickest_fog;                 // 360  0 to 1: how much of a far mountain the fog may hide
    std::int32_t unknown_364;           //      32 or 128
};
static_assert(sizeof(CourseLook)==368);

struct LookOutput {
    virtual void light(int place,const CourseLook::Light& l)=0;                                  // 0C053FC0  places 0 to 2 and, for the camera's, 3 and 4
    virtual void spotlight(int place,const CourseLook::Spotlight& s,int inner,int outer)=0;       // 0C054C60  angles in 65,536ths of a turn
    virtual void fog(float distance,const float (&strength)[128],std::uint32_t colour)=0;
    virtual void unknown_0c1dbe80(std::int32_t value)=0;
protected:
    ~LookOutput()=default;
};
void set_course_look(const CourseLook& look,LookOutput& out);            // 0C1ACC40
}   // namespace idas3
