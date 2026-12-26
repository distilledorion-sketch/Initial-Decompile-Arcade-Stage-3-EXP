// Two cars as two boxes. The contact points are where the edges of one box pass through the faces of the other. Their
// average is taken as the point of contact, and from there the push is measured along the line between the car centres.
#include "collision.h"
#include <cfloat>
#include <cmath>
#include <initializer_list>

namespace idas3 {
namespace {

float part(const Vec3& v,int axis){return axis==0?v.x:axis==1?v.y:v.z;}
float& part(Vec3& v,int axis){return axis==0?v.x:axis==1?v.y:v.z;}

struct PlacedBox {
    const CarBox& box;Pose to_world,to_local;float radius;
    static Pose pose_of(const CarBox& b){Pose p(b.position);p.yaw(b.facing);p.pitch(b.pitch);p.roll(b.roll);return p;}
    explicit PlacedBox(const CarBox& b):box(b),to_world(pose_of(b)),to_local(to_world.inverse()),radius(std::sqrt(dot(b.half_size,b.half_size))){}
};

constexpr int kMostPoints=32;
struct ContactPoints {int count=0;Vec3 at[kMostPoints];};

// Where a value lies between two opposite faces: 2 beyond the far one, 1 on it, 0 between, -1 on the near one, -2 beyond.
int zone(float value,float half){
    return value>half?2:value==half?1:value>-half?0:value==-half?-1:-2;
}

// Where does the line first->second meet the plane axis=plane? False if that is outside the face.
bool meets_face(const Vec3& first,const Vec3& second,const Vec3& half,int axis,float plane,Vec3& at){
    const float length=part(second,axis)-part(first,axis);
    const float share=length==0?0:(plane-part(first,axis))/length;
    part(at,axis)=plane;
    for(int other=0;other<3;++other){
        if(other==axis)continue;
        const float value=std::fma(part(second,other)-part(first,other),share,part(first,other));
        part(at,other)=value;
        if(value<-part(half,other)||value>part(half,other))return false;
    }
    return true;
}

void collect_points(const PlacedBox& target,const PlacedBox& other,ContactPoints& points){
    // The other box's corners, as seen from the target. Bit 2 of the number is -x, bit 1 is -y, bit 0 is -z.
    const Pose view=target.to_local*other.to_world;
    const Vec3 &size=other.box.half_size,&half=target.box.half_size;
    Vec3 corner[8];int zones[8][3];
    for(int i=0;i<8;++i)for(int axis=0;axis<3;++axis){
        const float x=size.x*part(view.right,axis),y=size.y*part(view.up,axis),z=size.z*part(view.ahead,axis);
        float value=part(view.origin,axis);
        value=i&4?value-x:value+x;value=i&2?value-y:value+y;value=i&1?value-z:value+z;
        part(corner[i],axis)=value;
        zones[i][axis]=zone(value,part(half,axis));
    }
    for(const int along:{1,2,4})for(int from=0;from<8;++from){          // the twelve edges: four along each direction
        if(from&along)continue;
        const int to=from|along;const int *a=zones[from],*b=zones[to];
        if(a[0]*b[0]==4||a[1]*b[1]==4||a[2]*b[2]==4)continue;           // both ends beyond the same face
        for(int axis=0;axis<3;++axis)for(const int side:{-1,1}){
            if(a[axis]*side<=0&&b[axis]*side<=0)continue;               // the edge does not reach this face
            Vec3 at;
            if(meets_face(corner[from],corner[to],half,axis,part(half,axis)*static_cast<float>(side),at)&&points.count<kMostPoints)
                points.at[points.count++]=target.to_world.to_world(at);
        }
    }
}

// From a point inside the box, go against `direction` until the surface. Checks the sides, then the ends, then top and
// bottom, and takes the first face that fits.
Vec3 surface_point(const PlacedBox& p,const Vec3& half_size,const Vec3& point,const Vec3& direction){
    const Vec3 inside=p.to_local.to_world(point),along=p.to_local.turn_to_world(direction);
    const Vec3 end{inside.x-along.x,inside.y-along.y,inside.z-along.z};
    for(const int axis:{0,2,1}){
        const float way=part(along,axis);
        if(way==0)continue;
        Vec3 at;
        const float half=part(half_size,axis);
        if(meets_face(inside,end,half_size,axis,way>0?-half:half,at))return p.to_world.to_world(at);
    }
    return point;
}
}   // namespace

bool cars_touch(const CarBox& first,const CarBox& second,Vec3& push){
    const PlacedBox a(first),b(second);
    // Quick exits. The first two only work on one side of the car, but the third catches everything.
    const float reach=a.radius+b.radius;
    const Vec3 apart{second.position.x-first.position.x,second.position.y-first.position.y,second.position.z-first.position.z};
    if(apart.x>=reach||apart.z>=reach||dot(apart,apart)>=reach*reach)return false;

    ContactPoints points;
    collect_points(a,b,points);
    collect_points(b,a,points);
    if(points.count==0)return false;

    Vec3 centre{0,0,0};
    for(int i=0;i<points.count;++i){centre.x+=points.at[i].x;centre.y+=points.at[i].y;centre.z+=points.at[i].z;}
    const float share=1.0f/static_cast<float>(points.count);
    centre={centre.x*share,centre.y*share,centre.z*share};

    const float distance=std::sqrt(dot(apart,apart)),scale=distance<FLT_MIN?0:1.0f/distance;
    const Vec3 towards{apart.x*scale,apart.y*scale,apart.z*scale};
    // Each car is measured with the OTHER car's size. That is almost certainly a slip in the original. It changes nothing
    // when both cars are the same model, and a few centimetres otherwise.
    const Vec3 on_first=surface_point(a,second.half_size,centre,{-towards.x,-towards.y,-towards.z});
    const Vec3 on_second=surface_point(b,first.half_size,centre,towards);
    push={on_second.x-on_first.x,on_second.y-on_first.y,on_second.z-on_first.z};
    return true;
}
}   // namespace idas3
