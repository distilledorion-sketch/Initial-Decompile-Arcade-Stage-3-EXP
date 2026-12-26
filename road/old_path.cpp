#include "old_path.h"
#include <cmath>
#include "../driving/game_math.h"

namespace idas3 {
namespace {
Vec3 difference(const Vec3& a,const Vec3& b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
Vec3 between(const Vec3& a,const Vec3& b,float part){return {std::fma(b.x-a.x,part,a.x),std::fma(b.y-a.y,part,a.y),std::fma(b.z-a.z,part,a.z)};}
float square(const Vec3& v){return std::fma(v.z,v.z,std::fma(v.x,v.x,v.y*v.y));}
}   // namespace

bool is_inside(const PathRegion& r,float x,float z){
    for(int i=0;i<4;++i){
        const auto& a=r.corner[i];const auto& b=r.corner[i+1];
        const float one=(b.x-a.x)*(z-a.z),other=(b.z-a.z)*(x-a.x);
        if(one-other<0)return false;
    }
    return true;
}

float distance_squared(const Vec3& point,const Vec3& from,const Vec3& to,float& part){
    Vec3 rest=difference(point,from),way=difference(to,from);
    const float length=std::sqrt(dot(way,way));
    normalize(way);
    part=std::fma(rest.z,way.z,std::fma(rest.x,way.x,rest.y*way.y))/length;
    if(!(part<1)){part=1;rest=difference(point,to);}
    else if(part<0)part=0;
    else{const float along=part*length;rest=difference(rest,{way.x*along,way.y*along,way.z*along});}
    return square(rest);
}

void find_place(const RoadPath& path,const PathData& d,const Vec3& point,PathPlace& place){
    int region=0;
    while(region<d.region_count&&!is_inside(d.regions[region],point.x,point.z))++region;
    if(region>=d.region_count)return;

    // The piece of the middle line that is nearest. One point before the region's first is tried as well.
    float nearest=3.40282347e+38f,part=1;int from=-1,to=-1;
    int i=d.ranges[region].first-1;
    if(i<0)i+=path.count;
    while(i!=d.ranges[region].last){
        const int next=(i+1)%path.count;float here=0;
        if(next!=0||path.closed){
            const float away=distance_squared(point,d.centre[i],d.centre[next],here);
            if(away<nearest){nearest=away;from=i;to=next;part=here;}
        }
        i=next;
    }
    place.region=region;place.point=from;place.part=part;
    const float begins=d.measures[from].progress,ends=to?d.measures[to].progress:1;
    place.progress=std::fma(ends-begins,part,begins);
    if(path.reversed){
        place.point=path.closed?path.count-(place.point+1):path.count-place.point;
        place.part=1-place.part;place.progress=1-place.progress;
    }
    if(!d.left||!d.right)return;

    const Vec3 way=difference(d.centre[to],d.centre[from]),off=difference(point,d.centre[from]);
    const float side=off.z*way.x-off.x*way.z;               // which side of the line, seen from above
    const Vec3 middle={way.x*part+d.centre[from].x,way.y*part+d.centre[from].y,way.z*part+d.centre[from].z};
    const auto metres=[&](const Vec3& p){const Vec3 away=difference(p,middle);return std::sqrt(dot(away,away));};
    place.to_right=metres(between(d.right[from],d.right[to],part));
    place.to_left=metres(between(d.left[from],d.left[to],part));
    place.width=place.to_right+place.to_left;
    const bool left=side<0;
    const float metres_off=(left?-1.0f:1.0f)*metres(point);
    place.across=(metres_off+place.to_left)/place.width;
    place.sideways=metres_off/(left?place.to_left:place.to_right);          // more than 1 is beside the road
    if(!path.reversed)return;
    place.sideways=-place.sideways;std::swap(place.to_left,place.to_right);place.across=1-place.across;
}
}   // namespace idas3
