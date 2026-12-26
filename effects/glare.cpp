#include "glare.h"
#include <algorithm>

namespace idas3 {
namespace {
// Squared distance from a point to the line through `direction`, from the vector between them: |d x (o x d)|^2 / |d|^2.
float distance_to_line_squared(const Vec3& d,const Vec3& o){
    const float px=std::fma(d.y,o.y*d.x-d.y*o.x,d.z*(d.x*o.z-o.x*d.z));
    const float py=std::fma(d.x,o.x*d.y-d.x*o.y,d.z*(d.y*o.z-o.y*d.z));
    const float pz=std::fma(d.x,o.x*d.z-d.x*o.z,(o.y*d.z-o.z*d.y)*d.y);
    return std::fma(pz,pz,std::fma(px,px,py*py))/std::fma(d.z,d.z,std::fma(d.x,d.x,d.y*d.y));
}
}   // namespace

void update_glare(Lamp* lamps,int count,const GlareScene& s,std::int32_t& whiteout,GlareWorld& world){
    for(int i=0;i<count;++i){
        Lamp& lamp=lamps[i];
        const LampPlace place=world.place(lamp);Vec3 at=place.at;
        float depth=world.depth(at);
        bool seen=false;
        if(!(depth<0)){
            const float dx=place.behind.x-s.camera.x,dz=place.behind.z-s.camera.z;
            seen=std::fma(dx,dx,dz*dz)<=100.0f*100.0f&&world.in_view(place.behind,s.camera);
        }
        Vec3 to_camera{s.camera.x-at.x,s.camera.y-at.y,s.camera.z-at.z};
        if(seen&&s.car_between){                            // hidden behind the other car if the line of sight passes within 1.5 metres of it
            const Vec3 o{s.car_between->x-s.camera.x,s.car_between->y-s.camera.y,s.car_between->z-s.camera.z};
            if(distance_to_line_squared(to_camera,o)<2.25f)seen=false;
        }
        std::int32_t strength=0;
        if(!seen){depth=1;at={0,0,0};}
        else{
            const float distance=std::sqrt(dot(to_camera,to_camera));
            normalize(to_camera);
            at.x=std::fma(to_camera.x,0.3f,at.x);at.y=std::fma(to_camera.y,0.3f,at.y);at.z=std::fma(to_camera.z,0.3f,at.z);
            const float facing=dot(s.car_direction,to_camera);
            if(!(facing<0)){
                const float square=facing*facing,brightness=square*square*square*255.0f;       // a narrow beam: 10 degrees off centre leaves 91 percent, 30 degrees 42
                strength=static_cast<std::int32_t>(brightness);
                if(brightness>230.0f&&distance<60.0f){      // almost straight into the eyes, and close
                    whiteout+=static_cast<std::int32_t>((brightness-230.0f)*5.0f*std::fma(distance,-0.025f,1.5f));
                    whiteout=std::min(whiteout,143);        // never more than 56 percent white
                }
            }
        }
        lamp.flare=at;lamp.depth=depth;lamp.strength=strength;
    }
}
}   // namespace idas3
