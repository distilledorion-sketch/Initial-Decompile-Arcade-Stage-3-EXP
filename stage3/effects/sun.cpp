#include "sun.h"

namespace idas3 {
bool sun_is_visible(const SunPlaces& s,int point,bool backwards){return s.visible[backwards?s.last-point:point]!=0;}

void draw_sun_flare(Vec3 towards,const SunPlaces& s,int point,bool backwards,const FlarePart (&parts)[11],FlareOutput& out){
    normalize(towards);
    if(towards.z>-0.2f||!sun_is_visible(s,point,backwards))return;       // more than 78 degrees off to the side, or behind
    float strength=(0.2f-towards.z)/1.2f;                                 // 1 straight ahead, a third at the edge
    if(strength>1.0f)strength=1.0f;
    strength*=0.8f;
    for(int i=0;i<11;++i){
        const FlarePart& p=parts[i];
        if(p.picture==7)continue;
        float x,y;out.point(p.along,x,y);
        out.picture(p.picture,strength,x*0.01f,-y*0.01f,static_cast<float>(i+1)*0.001f,p.size*strength);
    }
}
}   // namespace idas3
