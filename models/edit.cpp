#include "edit.h"
#include <cstring>

namespace idas3 {

Material* first_material(Model& m){
    ModelWalk walk(m);
    for(Packet p=walk.next();p.kind!=Packet::kEnd;p=walk.next())if(p.kind==Packet::kMaterial)return &p.material();
    return nullptr;
}
std::uint32_t colour_of(Model& m){return first_material(m)->colour;}
void set_colour_of(Model& m,std::uint32_t argb){Material& first=*first_material(m);first.colour=argb;first.colour_2=argb;}

void look_at_corners(Model& m,ModelPlaces& p){
    p.corners=0;p.format=~0u;
    ModelWalk walk(m);
    for(Packet k=walk.next();k.kind!=Packet::kEnd;k=walk.next()){
        if(k.kind==Packet::kStrip)p.format=k.strip().corner_format;
        if(k.kind==Packet::kCorner)++p.corners;
    }
}

bool write_corners(Model& m,const ModelPlaces& p,const MovableCorner* corners,const std::uint32_t* places){
    if(p.format!=10&&p.format!=74)return false;
    const std::size_t bytes=(p.format==10?5:7)*sizeof(float);
    int which=0;
    for(int i=0;i<p.corners;++i){                           // the places are sorted by corner
        while(which<p.different-1&&i>=corners[which+1].first_place)++which;
        auto* corner=reinterpret_cast<std::uint8_t*>(&m)+(places[i]&~3u);
        std::memcpy(corner+4,corners[which].value,bytes);   // after the word that says whether the strip ends here
    }
    return true;
}

void move_texture_up(Model& m){
    constexpr int kAfterPosition=20;                        // the corner's v
    ModelWalk walk(m);
    for(Packet p=walk.next();p.kind!=Packet::kEnd;p=walk.next()){
        if(p.kind==Packet::kStrip)p.strip().texturing[0].control|=0x18000;                         // set_edge_mode(m, 3)
        if(p.kind!=Packet::kCorner)continue;
        float v;auto* at=static_cast<std::uint8_t*>(p.at)+kAfterPosition;
        std::memcpy(&v,at,4);v+=1.0f;std::memcpy(at,&v,4);
    }
}
}   // namespace idas3
