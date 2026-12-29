#include "backfire.h"

namespace idas3 {
bool spits_flames(int car,std::uint32_t parts){
    constexpr int kEvoIII=19;
    const std::uint32_t muffler=parts>>19&7,misfiring=parts>>30&1;
    return car==kEvoIII&&muffler!=0&&misfiring!=0;
}

bool light_flame(Flame& f,const CarSnapshot& car,FlameRandom& random){
    if(!(car.lights&kBackfire)||random.number()%5!=1)return false;
    if(!f.burning){f.burning=1;f.frame=0;f.length=1.0f;}
    return true;                                             // your own car also bangs: sound 7 of group 1 (0C141FC0)
}

bool burn(Flame& f,FlameLight& light,const Vec3 (&place)[3],FlameRandom& random,int& frame){
    const Vec3& at=place[f.muffler];
    f.place={at.x,at.y+0.3f,at.z+0.05f};
    f.length=random.unit()*0.95f-0.8f;
    const float length=1.0f+f.length;
    if(length<1.0f)f.place.z-=(1.0f-length)*0.05f;           // keep the root of a short flame in the pipe
    light.place={0.788f,0.227f,-3.156f};
    if(!f.burning){light.red=light.green=light.blue=0;return false;}
    light.red=1.0f;light.green=0.8f;light.blue=0.4f;
    frame=f.frame;
    if(++f.frame>1)f.burning=0;                              // a thirtieth of a second
    return true;
}
}   // namespace idas3
