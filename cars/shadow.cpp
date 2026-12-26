#include "shadow.h"
#include <cmath>
#include <cstring>

namespace idas3 {
namespace {
constexpr int kLongest=10;                                  // corners of the shape in one piece

struct Corner {Vec3 position,normal;};
struct Light {                                              // which way a corner is moved
    bool lamp;Vec3 at;float length;                         // lamp: `at` is where it stands, otherwise the way to the ground, already as long as the shadow
    Vec3 offset(const Vec3& corner)const{
        if(!lamp)return at;
        Vec3 away{corner.x-at.x,corner.y-at.y,corner.z-at.z};
        const float scale=length*static_cast<float>(1.0/std::sqrt(double(dot(away,away))));
        return {away.x*scale,away.y*scale,away.z*scale};
    }
};

// Follows one strip of the shape. Two corners are kept; every further one makes a triangle with them, and that triangle is stretched into a prism. Neighbours share
// their walls, so a row of triangles becomes one piece.
class StripShadow {
public:
    StripShadow(const Light& l,Vec3 c,float r,std::vector<ShadowPiece>& to):light(l),centre(c),radius(r),pieces(to){}
    void corner(const Corner& c,bool last){
        if(count<2){++count;kept[0]=kept[1];kept[1]=c.position;if(last)count=0;return;}
        const bool lit=dot(c.normal,light.offset(c.position))<0;              // turned towards the light: only the side away from it throws the shadow, so nothing is counted twice
        if(!lit){
            if(count==2){
                piece={centre,radius,{}};
                for(const Vec3& p:{kept[1],kept[0],moved(kept[1]),moved(kept[0])})piece.corners.push_back(p);
            }
            add(c.position);
        }
        kept[0]=kept[1];kept[1]=c.position;
        if(lit||last||count>=kLongest){finish();count=last?0:2;}
    }
private:
    Vec3 moved(const Vec3& p)const{const Vec3 o=light.offset(p);return {p.x+o.x,p.y+o.y,p.z+o.z};}
    void again(int back){const Vec3 p=piece.corners[piece.corners.size()-static_cast<std::size_t>(back)];piece.corners.push_back(p);}
    void add(const Vec3& p){                                 // upper and lower edge take turns, so that one strip goes all the way round
        ++count;const bool lower_first=count&1;
        piece.corners.push_back(lower_first?moved(p):p);again(count==3?4:7);
        piece.corners.push_back(lower_first?p:moved(p));again(7);
    }
    void finish(){if(count>2){again(4);again(7);pieces.push_back(piece);}}
    const Light light;const Vec3 centre;const float radius;std::vector<ShadowPiece>& pieces;
    ShadowPiece piece;Vec3 kept[2]{};int count=0;
};

template<class T>T read(const std::uint8_t* at){T v;std::memcpy(&v,at,sizeof v);return v;}
}   // namespace

Vec3 shadow_offset(const Pose& now,const Vec3& to_ground,float length){
    const Vec3 d{dot(now.right,to_ground),dot(now.up,to_ground),dot(now.ahead,to_ground)};               // seen from the car
    const float scale=length*static_cast<float>(1.0/std::sqrt(double(dot(d,d))));
    return {d.x*scale,d.y*scale,d.z*scale};
}

namespace {
std::vector<ShadowPiece> cast(const ShapeHead& shape,const Light& light){
    std::vector<ShadowPiece> pieces;
    // The ball around a piece, for the chip: half way along the shadow, and larger by half its length. With a lamp it is only made larger.
    const auto strip_of=[&](const Vec3& c,float radius){
        const Vec3& o=light.at;
        return light.lamp?StripShadow(light,c,radius+light.length,pieces)
            :StripShadow(light,{std::fma(o.x,0.5f,c.x),std::fma(o.y,0.5f,c.y),std::fma(o.z,0.5f,c.z)},std::fma(light.length,0.5f,radius),pieces);
    };
    if(shape.format==kCompiled){
        StripShadow strip=strip_of(shape.centre,shape.radius);
        ModelWalk walk(const_cast<Model&>(reinterpret_cast<const Model&>(shape)));
        for(Packet p=walk.next();p.kind!=Packet::kEnd;p=walk.next())if(p.kind==Packet::kCorner){
            const auto* at=static_cast<const std::uint8_t*>(p.at);const auto control=read<std::uint32_t>(at);
            const auto part=[&](int bit){return static_cast<float>(static_cast<std::int8_t>(control>>bit))/127.0f;};      // only the sign matters
            strip.corner({read<Vec3>(at+4),{part(0),part(8),part(16)}},control>>31);
        }
        return pieces;
    }
    const bool references=shape.format==1;
    for(auto* m=reinterpret_cast<const ShapeMaterial*>(&shape+1);m->polygon!=0;){
        const auto *at=reinterpret_cast<const std::uint8_t*>(m+1),*const end=at+m->bytes;
        while(at<end){
            const auto count=read<std::int32_t>(at+4);at+=8;
            StripShadow strip=strip_of(m->centre,m->radius);
            for(int i=0;i<count;++i){
                const std::uint8_t* corner=at;
                if(references&&!(read<std::uint32_t>(at)&1)){corner=at+8+read<std::int32_t>(at+4);at+=8;}
                else at+=sizeof(ShapeCorner);
                strip.corner(read<Corner>(corner),i==count-1);
            }
        }
        m=reinterpret_cast<const ShapeMaterial*>(end);
    }
    return pieces;
}
}   // namespace

std::vector<ShadowPiece> cast_shadow(const ShapeHead& shape,const Vec3& offset,float length){return cast(shape,{false,offset,length});}
std::vector<ShadowPiece> cast_shadow_of_lamp(const ShapeHead& shape,const Vec3& lamp,float length){return cast(shape,{true,lamp,length});}
}   // namespace idas3
