#include "headlights.h"

namespace idas3 {
namespace {
constexpr std::uint32_t kInvisible=0,kDim=0x007f7f7f;
void colour(BeamVertex& v,std::uint32_t a,std::uint32_t b){v.colour=a;v.second_colour=b;}
Vec3 scaled(const Vec3& v,const Vec3& size){return {v.x*size.x,v.y*size.y,v.z*size.z};}
}   // namespace

void light_the_road(const Beam& b,const Pose& car,const RoadMesh& road){
    constexpr float kAbove=0.1f;                            // metres above the road, so that it is not hidden by it
    Pose p=car;
    p.origin=car.to_world({b.lamp.x,0,b.lamp.z});
    p.origin.y+=b.lamp.y+1.0f;
    for(int i=0;i<b.vertices;++i){
        BeamVertex& v=b.shown[i];RoadProbe& probe=b.probes[i];
        probe.position=p.to_world(scaled(b.shape[i].position,b.size));
        const bool found=probe_road(road,probe);
        v.position=probe.position;
        if(!found){                                         // off the edge of the world: this triangle is not drawn
            v.position.y=car.origin.y;
            colour(v,kInvisible,kInvisible);
            i=3*(i/3+1)-1;                                  // its other corners keep their old places and colours
            continue;
        }
        v.position.y+=-probe.distance+kAbove;
        if(probe.surface&kHitWall)colour(v,kDim,kDim);
        else colour(v,b.shape[i].colour,b.shape[i].second_colour);
    }
}

void light_the_walls(const Beam& b,const Pose& car,const RoadMesh& road){
    constexpr float kInFront=0.15f;                         // metres
    Pose p=car;
    p.origin=car.to_world(b.lamp);
    const Vec3 lamp=p.origin;
    pitch_turns(p,b.pitch);
    p.origin=p.to_world({0,0,b.reach});
    for(int i=0;i<b.vertices;++i){
        BeamVertex& v=b.shown[i];RoadProbe& probe=b.probes[i];
        // Follow the ray from the lamp to this corner of the light. Only where it meets a wall is there anything to see.
        probe.previous_position=lamp;
        probe.position=p.to_world(scaled(b.shape[i].position,b.size));
        const Vec3 end=probe.position;
        if(probe_path(road,probe)&&(probe.surface&kHitWall)){
            const Vec3 &n=probe.normal,&c=probe.contact;
            v.position={std::fma(n.x,kInFront,c.x),std::fma(n.y,kInFront,c.y),std::fma(n.z,kInFront,c.z)};
            colour(v,b.shape[i].colour,b.shape[i].second_colour);
        }else{v.position=end;colour(v,kInvisible,kInvisible);}
    }
}
}   // namespace idas3
