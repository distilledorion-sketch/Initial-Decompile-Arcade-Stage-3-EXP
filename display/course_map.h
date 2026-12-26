// The course map beside the race, for players who chose it instead of the cup of water ("navi" on the card is 0).
#pragma once
#include "../driving/game_math.h"

namespace idas3 {

struct MapPoint {float x,y;};
struct RoutePoint {MapPoint at;std::int32_t unknown_8[3];}; // the road on the picture of the map, from start to goal. The picture goes from 0 to 1
struct CourseMap {                                          // 80 bytes; pointers are the original's addresses
    std::uint32_t unknown_0[2];
    std::uint32_t picture;              //  8  the grid the map is drawn on; its corners are set anew in every update (at +24 and +28 of it)
    std::uint32_t unknown_12[2];
    std::uint32_t map_model;            // 14  the map's own shape, taken out of its file of models; the grid's values are written into it and it is drawn at 0.92 of its size (0C0C24C0, 0C0C3240, 0C0C2EC0)
    std::uint32_t route,share_of_way;   // 18  Route::point and Route::part
    std::int32_t backwards;             // 20  the course is driven from the end of the route to its beginning
    std::int32_t segment[2];            // 24  where the player and the rival were found last time
    float window;                       // 2C  half the width of the part that is shown. 0.22 on the two circuits, down to 0.055 on long roads (table 0C2FB118)
    std::uint32_t view,unknown_34,rival_dot,unknown_3c;     // 30  view: handed in when the map is made; its angle of view (at +152) sets the size. unknown_34, rival_dot, unknown_3c: three models out of the map's set, numbers from the table at 0C2FB130 (0C0C1FC0). The first is drawn if there is one, rival_dot at the rival's place
    Vec3 to_rival;                      // 40  from you, already turned the way the map is
    std::uint8_t rival_known,unknown_4d[3];                 // 4C
};
static_assert(sizeof(CourseMap)==80&&offsetof(CourseMap,backwards)==32&&offsetof(CourseMap,to_rival)==64);
struct Route {const RoutePoint* point;const float* part;int count;};    // part: how much of the way lies behind each point, 0 to 1
struct MapWindow {MapPoint corner[4];};                     // which part of the picture is shown. 0 and 1 are ahead of you, 2 and 3 behind

void measure_route(RoutePoint* point,float* part,int count);            // 0C0C24C0
MapWindow place_on_map(CourseMap& map,const Route& route,float player,float rival);                    // 0C0C3240; both 0 to 1 along the course, rival -1 = not shown
struct RivalDot {bool shown;MapPoint at;};
RivalDot rival_dot(const CourseMap& map);                   // 0C0C2EC0, from the middle of the map
}   // namespace idas3
