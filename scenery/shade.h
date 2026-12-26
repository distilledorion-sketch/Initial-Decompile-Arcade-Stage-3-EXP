// How much of the daylight reaches a car on the road. For every point of a course there is a number from 0 to 1 in a file of its own, /driveA/path/NAME_sdw.bin
// ("sdw" stands for shadow), and between two points it changes evenly. Only the cars get darker: the shadows on the road are painted into its pictures.
// Happogahara is the one course without such a file.
#pragma once
#include "../rules/course_path.h"

namespace idas3 {

struct CourseShade {                    // from +24 of the course (ACourse)
    std::int32_t points;                // of the course's path
    const float* light;                 // +44  one per point; nullptr = always 1
    bool backwards;                     // +48  driven from the end to the start: the points are counted from the other side
};
float light_at(const CourseShade& c,Place place);           // 0C03D100  the place of a car on the course: 2,524 bytes into the car

struct ShadedCar {virtual void daylight(float share)=0;protected:~ShadedCar()=default;};                               // 0C035500
void shade_cars(const CourseShade& c,int mode,const Place& own,const Place& other,ShadedCar& own_car,ShadedCar& other_car);        // 0C063480, 0C063C20
}   // namespace idas3
