// The flare of the sun in the lens: eleven pictures in a line through the middle of the screen. Only by day, in dry weather, and only on those
// stretches of road from which the course's makers marked the sun as visible.
#pragma once
#include "../driving/game_math.h"

namespace idas3 {

struct SunPlaces {                      // one course
    Vec3 sun;                           // 0C28E650
    const std::int32_t* visible;        // 0C337358  for every point of the road, counted from the start; 0 = something is in the way
    std::int32_t last;                  // 0C337378  number of the last point
};
struct FlarePart {float along,size;std::int32_t picture;};   // 0C28E5CC, eleven of them. `along`: place on the line, 0 = middle, negative = towards the sun. picture 7 = none
struct FlareOutput {
    virtual void point(float along,float& x,float& y)=0;     // where this point of the line is on the screen (0C1FE480)
    virtual void picture(int number,float strength,float x,float y,float layer,float size)=0;
protected:
    ~FlareOutput()=default;
};
bool sun_is_visible(const SunPlaces& s,int point,bool backwards);                                                  // 0C180B00
// `towards`: the direction of the sun as the camera sees it; the camera looks along -z.                                  0C180C60
void draw_sun_flare(Vec3 towards,const SunPlaces& s,int point,bool backwards,const FlarePart (&parts)[11],FlareOutput& out);
}   // namespace idas3
