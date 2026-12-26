#include "smoke_drawn.h"

namespace idas3 {

bool wheel_faces_camera(const SmokingCar& car,const Pose& camera,int wheel){
    const float x=car.half_width,z=car.half_length;
    const Vec3 around[4]={{x,0,z},{-x,0,z},{-x,0,-z},{x,0,-z}};
    Vec3 corner[4];
    for(int i=0;i<4;++i)corner[i]=camera.to_world(car.place.to_world(around[i]));                   // as the camera sees it, which stands at 0
    const Vec3 middle=camera.to_world(car.place.origin);
    const auto side_faces=[&](int i){
        const Vec3 &a=corner[i],&b=corner[(i+1)%4];
        const float along_x=b.x-a.x,along_z=b.z-a.z;
        return along_z*middle.x-along_x*middle.z<0;
    };
    constexpr int kCornerOf[4]={0,1,3,2};                   // round the car, or front to rear
    const int c=kCornerOf[wheel];
    return side_faces(c)||side_faces((c+3)%4);
}

SheetPlace hang_sheet(const SmokeSheet& s,float zoom,float scale){
    // The sheet was measured on the screen. The deeper it hangs, the larger it has to be to look like that.
    const float per_metre=scale*zoom;
    return {{s.x,s.bottom,s.depth},s.width/per_metre*-s.depth,s.height/per_metre*-s.depth};
}
}   // namespace idas3
