#include "street_lights.h"
#include <limits>

namespace idas3 {

void light_nearest(CourseLamp* const* lamps,const Vec3* places,int count,const Vec3& car){
    constexpr int kLamps=4;
    int nearest[kLamps]={-1,-1,-1,-1};float distance[kLamps];
    for(float& d:distance)d=std::numeric_limits<float>::max();
    for(int i=0;i<count;++i){
        const Vec3 away{car.x-places[i].x,car.y-places[i].y,car.z-places[i].z};
        const float squared=dot(away,away);
        int rank=0;while(rank<kLamps&&!(distance[rank]>squared))++rank;
        if(rank==kLamps)continue;
        for(int k=kLamps-1;k>rank;--k){nearest[k]=nearest[k-1];distance[k]=distance[k-1];}
        nearest[rank]=i;distance[rank]=squared;
    }
    // A slip: the lamps with the numbers of the *places* are switched on, but it is lamps 0 to 3 that are moved there. (?) It works because
    // nothing here switches a lamp off, so after a while they are all on.
    for(int i=0;i<kLamps;++i){lamps[nearest[i]]->on=1;lamps[i]->position=places[nearest[i]];}
}

void light_tunnel(CourseLamp& lamp,Fader& f,const CarSnapshot& player,bool night){
    constexpr float kDay[3]={0.35f,0.25f,0.1f},kNight[3]={0.7f,0.5f,0.2f};
    const float wanted=(player.surface[0]&player.surface[1]&player.surface[2]&player.surface[3]&7)==7?1.0f:0.0f;
    // The smoothing of the cameras again, but it goes to the middle between this update's wish and the last one's.
    f.value=((f.wanted_before+wanted)-f.keep*f.value)*f.weight;f.wanted_before=wanted;
    lamp.unknown_28=0;
    for(int i=0;i<3;++i)lamp.colour[i]=(night?kNight:kDay)[i]*f.value;
}
}   // namespace idas3
