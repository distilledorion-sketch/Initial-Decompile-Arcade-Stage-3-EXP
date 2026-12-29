#include "course_path.h"
#include "../driving/game_math.h"

namespace idas3 {
namespace {

constexpr int kSearchReach=20;          // segments to look ahead and behind

// Direction across the line a->b, level, unit length. Seen from above it points to one fixed side of the line.
Vec3 across(const Vec3& a,const Vec3& b){
    Vec3 v{b.x-a.x,0,b.z-a.z};
    normalize(v);
    return {v.z,0,-v.x};
}

// Is the point inside segment i? Also gives how far it is past the line that starts the segment and short of the one that
// ends it.
bool inside_segment(const CoursePath& path,int i,const Vec3& p,float& from_start,float& to_end){
    const Vec3* const corner[4]={&path.left[i],&path.right[i],&path.right[i+1],&path.left[i+1]};
    float distance[4];
    for(int edge=0;edge<4;++edge){
        const Vec3 &a=*corner[edge],n=across(a,*corner[(edge+1)&3]);
        distance[edge]=std::fma(n.z,p.z-a.z,n.x*(p.x-a.x));
    }
    from_start=distance[0];to_end=distance[2];
    // "Not outside" is not the same as "inside": where two points of an edge are the same, the edge has no direction and the distance is not a number. The game lets that pass, so this side
    // is simply not checked. Happogahara has 50 such places, no other course has any.
    for(float d:distance)if(d<0)return false;
    return true;
}

int wrap_index(const CoursePath& path,int index){
    const int n=path.segments();
    if(index>=n)index%=n;
    while(index<0)index+=n;
    return path.reversed?n-index:index;
}
}   // namespace

void find_place(const CoursePath& path,const Vec3& point,Place& place){
    const int n=path.segments();
    const int last=path.reversed?n-place.segment-1:place.segment;
    float from_start=0,to_end=0;int found=-1;
    if(last>=0){
        // Look where the car was, then one further ahead and one further behind each time.
        for(int step=0;step<kSearchReach&&found<0;++step){
            const int ahead=last+step>=n?last+step-n:last+step,behind=last-step<0?last-step+n:last-step;
            if(inside_segment(path,ahead,point,from_start,to_end))found=ahead;
            else if(inside_segment(path,behind,point,from_start,to_end))found=behind;
        }
    }
    if(found<0&&path.search_everywhere)
        for(int i=0;i<n&&found<0;++i)if(inside_segment(path,i,point,from_start,to_end))found=i;
    if(found<0)return;

    const float along=from_start/(to_end+from_start);
    place.segment=path.reversed?n-found-1:found;
    place.along=path.reversed?1.0f-along:along;
}

float distance_along(const CoursePath& path,Place place){
    const int n=path.segments();int laps=0;
    while(place.segment>=n){place.segment-=n;++laps;}
    while(place.segment<0){place.segment+=n;--laps;}
    if(path.reversed){place.segment=n-place.segment-1;place.along=1.0f-place.along;}
    const float total=path.distance[path.points-1];
    float distance=std::fma(path.distance[place.segment],1.0f-place.along,path.distance[place.segment+1]*place.along);
    if(path.reversed)distance=total-distance;
    return std::fma(total,static_cast<float>(laps),distance);
}

Vec3 centre_point(const CoursePath& path,int index){return path.centre[wrap_index(path,index)];}

Vec3 direction_at(const CoursePath& path,int index){
    const int i=wrap_index(path,index);
    return path.reversed?across(path.right[i],path.left[i]):across(path.left[i],path.right[i]);
}
}   // namespace idas3
