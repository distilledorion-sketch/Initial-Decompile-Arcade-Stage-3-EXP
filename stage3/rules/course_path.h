// How far along the course is a car? The game's own class for this is called CACourse (from its type information).
#pragma once
#include <cstdint>
#include "../driving/car_state.h"

namespace idas3 {

// A course is a strip between two rows of points, cut into segments by the lines that join them. This is separate from
// both the driving line and the road mesh.
struct CoursePath {
    const Vec3 *centre,*left,*right;    // `points` entries each
    const float* distance;              // metres from the start to each centre point
    std::int32_t points;
    bool reversed;                      // the course is being driven the other way
    bool search_everywhere;             // look at every segment if the car is not near where it was
    int segments()const{return points-1;}
};

struct Place {std::int32_t segment;float along;};           // along: 0..1 through the segment

// Update `place` to where the point is now (0C096200). Leaves it alone if the point is not on the course.
void find_place(const CoursePath& path,const Vec3& point,Place& place);
float distance_along(const CoursePath& path,Place place);   // 0C099360, metres, counting whole laps
Vec3 centre_point(const CoursePath& path,int index);        // 0C099460
Vec3 direction_at(const CoursePath& path,int index);        // 0C099540, unit length, level

}   // namespace idas3
