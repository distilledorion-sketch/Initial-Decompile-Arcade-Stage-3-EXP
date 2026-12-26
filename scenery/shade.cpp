#include "shade.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

float light_at(const CourseShade& c,Place place){
    if(c.backwards)place={c.points-place.segment-1,1.0f-place.along};
    if(!c.light)return 1;
    const float here=c.light[place.segment],next=c.light[place.segment+1];
    return std::clamp(std::fma(here,1.0f-place.along,next*place.along),0.0f,1.0f);
}

void shade_cars(const CourseShade& c,int mode,const Place& own,const Place& other,ShadedCar& own_car,ShadedCar& other_car){
    own_car.daylight(light_at(c,own));
    if(mode!=2&&mode!=3)other_car.daylight(light_at(c,other));
}
}   // namespace idas3
