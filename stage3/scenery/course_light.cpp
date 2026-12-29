#include "course_light.h"
#include <algorithm>

namespace idas3 {

void set_course_look(const CourseLook& c,LookOutput& out){
    const auto turns=[](float degrees){return static_cast<int>(degrees*65536.0f/360.0f+0.5f)&0xffff;};
    for(int i=0;i<std::min(c.light_count,3);++i)out.light(i,c.light[i]);
    for(int i=0;i<std::min(c.camera_light_count,2);++i)out.light(3+i,c.camera_light[i]);
    for(int i=0;i<std::min(c.spotlight_count,4);++i)out.spotlight(i,c.spotlight[i],turns(c.spotlight[i].inner_degrees),turns(c.spotlight[i].outer_degrees));
    // From the horizon (entry 0) to the camera (entry 127)
    float strength[128];
    for(int i=0;i<128;++i)strength[i]=std::min(1.0f-static_cast<float>(i)/127.0f,c.thickest_fog);
    out.fog(c.fog_distance,strength,c.fog_colour);
    out.unknown_0c1dbe80(c.unknown_364);
}
}   // namespace idas3
