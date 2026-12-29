#include "course_map.h"

namespace idas3 {
namespace {
// Looks forwards and backwards at once, starting where the car was last time. If the two searches meet, the old answer stays.
void find_segment(std::int32_t& segment,const Route& route,float place){
    const auto inside=[&](int i){return !(route.part[i]>place)&&!(place>route.part[i+1]);};    // for the last point this looks behind the list
    int ahead=segment,behind=segment;
    for(;;){
        if(inside(ahead)){segment=ahead;return;}
        ahead=(ahead+1)%route.count;
        behind=behind>0?behind-1:route.count-1;
        if(inside(behind)){segment=behind;return;}
        if(ahead==behind)return;
    }
}
struct OnRoute {MapPoint at,direction;};
OnRoute point_on(const Route& route,int segment,float place){
    const MapPoint from=route.point[segment].at,to=route.point[segment+1].at;
    const float dx=to.x-from.x,dy=to.y-from.y,length=std::sqrt(std::fma(dx,dx,dy*dy));
    const MapPoint along{dx/length,dy/length};
    const float ratio=(place-route.part[segment])/(route.part[segment+1]-route.part[segment]);
    return {{std::fma(along.x*ratio,length,from.x),std::fma(along.y*ratio,length,from.y)+2.0f},along};         // two whole pictures further, where the picture repeats
}
}   // namespace

void measure_route(RoutePoint* point,float* part,int count){
    part[0]=0;
    if(point[0].at.y<0)for(int i=0;i<count;++i)point[i].at.y-=1.0f;
    for(int i=1;i<count;++i){
        const float dx=point[i].at.x-point[i-1].at.x,dy=point[i].at.y-point[i-1].at.y;
        part[i]=part[i-1]+std::sqrt(std::fma(dx,dx,dy*dy));
    }
    for(int i=1;i<count;++i)part[i]/=part[count-1];         // the last one only becomes 1 at the very end
}

// You are always in the middle, and the road ahead of you points up.
MapWindow place_on_map(CourseMap& map,const Route& route,float player,float rival){
    map.rival_known=!(rival<0);
    if(rival<0)rival=0;
    if(map.backwards){player=player>0?1.0f-player:0;rival=rival>0?1.0f-rival:0;}       // a slip: exactly 0, the start, is put at the goal

    find_segment(map.segment[0],route,player);const OnRoute me=point_on(route,map.segment[0],player);
    find_segment(map.segment[1],route,rival);const OnRoute other=point_on(route,map.segment[1],rival);

    const MapPoint d=map.backwards?MapPoint{-me.direction.x,-me.direction.y}:me.direction;
    Vec3 side{-me.direction.y,me.direction.x,0};normalize(side);
    if(map.backwards){side.x=-side.x;side.y=-side.y;}
    const double dx=other.at.x-me.at.x,dy=other.at.y-me.at.y;                      // the processor turns a vector in one step, without rounding in between
    map.to_rival={static_cast<float>(dx*side.x+dy*side.y+0.0),static_cast<float>(dx*side.y-dy*side.x+0.0),0};

    const auto corner=[&](float x,float y){return MapPoint{std::fma(map.window,x,me.at.x),std::fma(map.window,y,me.at.y)};};
    return {{corner(d.x-d.y,d.y+d.x),corner(d.x+d.y,d.y-d.x),corner(-d.x-d.y,-d.y+d.x),corner(-d.x+d.y,-d.y-d.x)}};
}

RivalDot rival_dot(const CourseMap& map){
    constexpr float kSize=46.0416f,kEdge=0.41856f;          // the map is drawn 0.46 units to each side. Within a tenth of the edge the dot disappears
    const MapPoint at{(-kSize/map.window*map.to_rival.x-1.5f)/100.0f,kSize/map.window*map.to_rival.y/100.0f};
    return {map.rival_known==1&&at.x>-kEdge&&at.x<kEdge&&at.y>-kEdge&&at.y<kEdge,at};
}
}   // namespace idas3
