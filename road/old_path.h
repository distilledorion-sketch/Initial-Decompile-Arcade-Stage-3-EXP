// ARoadPath: an older description of a course, as a line with a left and a right edge. Its code is complete, but nothing in the finished program calls it (the driving
// code uses the mesh in road.h, everything else the lines of loading/course.h). It shows how the makers thought of a road before: as a place along it and across it.
#pragma once
#include "../driving/car_state.h"

namespace idas3 {

struct RoadPath {                       // 48 bytes
    std::uint32_t methods;
    std::uint32_t centre,left,right;    //   4  three lists of points with the same numbers
    std::int32_t count;                 //  16
    std::int32_t reversed;              //  20  driven the other way: every answer is turned round at the end
    std::int32_t closed;                //  24  a circuit: the last point is joined to the first
    std::uint32_t unknown_28;
    std::uint32_t ranges;               //  32  for every region: which points lie in it
    std::uint32_t unknown_36;           //  36  a float: the length of the whole line, with the closing piece of a circuit (the loader, 0C071FC0, adds it up)
    std::uint32_t measures;             //  40  for every point: the length of the line from the first point up to it, and that divided by the whole length (progress, 0 to 1)
    std::uint32_t regions;              //  44
};
struct PathRange {std::int32_t first,last;};
struct PathMeasure {float length,progress;};
struct PathRegion {struct {float x,z;} corner[5];};         // a four-sided field seen from above. The fifth corner is the first
struct PathPlace {                      // 36 bytes
    std::int32_t region,point;          // the piece from this point to the next
    float part;                         // how far along the piece, 0 to 1
    float progress;                     // how far along the course
    float sideways;                     // -1 left edge, 0 middle, 1 right edge
    float width,to_left,to_right;       // of the road there, metres
    float across;                       // 0 left edge, 1 right edge
};
struct PathData {const Vec3 *centre,*left,*right;const PathRange* ranges;const PathMeasure* measures;const PathRegion* regions;int region_count;};

bool is_inside(const PathRegion& r,float x,float z);        // 0C071D00
// Square of the distance from a point to a straight piece, and the nearest place on it. 0C071D60
float distance_squared(const Vec3& point,const Vec3& from,const Vec3& to,float& part);
// Leaves `place` alone if the point is in no region, and all but the first four numbers if the road has no edges. 0C0726E0
void find_place(const RoadPath& path,const PathData& d,const Vec3& point,PathPlace& place);
// The way back, from progress and sideways to a point, is 0C072E40. 0C071FC0 loads a path, 0C0733A0 prints its regions.
}   // namespace idas3
