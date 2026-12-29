#include "sprites.h"
#include <cmath>

namespace idas3 {

// ---- Sheets of models -------------------------------------------------------------------------------------------------------------------------
float size_at_depth(float z,float tangent){return static_cast<float>(static_cast<double>(-z)/2.4*static_cast<double>(tangent));}

SheetView stand_at(int picture,float tangent,ModelScreen& s){
    const Spot p=s.place_of(picture);
    return {p.x,p.y,p.z,size_at_depth(p.z,tangent)};
}
void show_picture(int picture,int pictures,float tangent,ModelScreen& s){
    if(picture<0||picture>=pictures)return;
    const SheetView at=stand_at(picture,tangent,s);
    s.model(s.model_of(picture),at,1,1);
}
void show_picture_moved(int picture,Spot by,std::uint32_t other_model,ShownSize size,float tangent,ModelScreen& s){
    const Spot p=s.place_of(picture);
    const SheetView at{p.x+by.x,p.y+by.y,p.z+by.z,size_at_depth(p.z+by.z,tangent)};
    s.model(other_model?other_model:s.model_of(picture),at,size.width,size.height);
}
void show_model_in_place_of(int picture,std::uint32_t model,float tangent,ModelScreen& s){
    const Spot p=picture<0?Spot{-3.1999998f,2.3999999f,-0.15f}:s.place_of(picture);                // -1: the top left corner
    s.model(model,{p.x,p.y,p.z,size_at_depth(p.z,tangent)},1,1);
}
void show_whole_sheet(int pictures,float tangent,ModelScreen& s){
    const SheetView at=stand_at(0,tangent,s);
    for(int i=0;i<pictures;++i)s.model(s.model_of(i),at,1,1);
}

// ---- Sheets of sprites ------------------------------------------------------------------------------------------------------------------------
namespace {float whole_pixel(float v){return static_cast<float>(static_cast<std::int32_t>(v+0.4f));}}        // 0.6 and more is rounded up

void tidy_corner(SpriteCorner& c){c.x=whole_pixel(c.x);c.y=whole_pixel(c.y);c.z=std::fma(c.z,0.01f,0.15f);}

SpritePicture picture_from_corners(const SpriteFileEntry& e,const SpriteCorner* corners,std::uint32_t first_texture){
    // The top left corner. The search looks at y only if x is not further right than the best so far, and moves its limit in x even if y then turns out worse.
    // For an upright rectangle it finds the right corner all the same.
    int best=0;
    float left=100000,top=100000;
    for(int i=0;i<e.corners;++i){
        if(corners[i].x>left)continue;
        left=corners[i].x;
        if(corners[i].y>top)continue;
        top=corners[i].y;best=i;
    }
    SpritePicture p;
    p.texture=e.texture+first_texture;
    p.x=corners[best].x;p.y=corners[best].y;p.z=corners[best].z;
    return p;
}

void put_sprite(SpritePicture& p,float x,float y,float z){p.x=x;p.y=y;if(z!=0)p.z=z;}
SpritePicture with_texture_of(const SpritePicture& p,const SpritePicture& other){SpritePicture shown=p;shown.texture=other.texture;return shown;}

// ---- Numbers in sprites -----------------------------------------------------------------------------------------------------------------------
void draw_part(const SpriteNumber& n,const SpritePicture& part,SpriteScreen& s){SpritePicture p=part;p.y+=n.down;s.sprite(p);}

void draw_sprite_number(const SpriteNumber& n,std::uint32_t packed,SpriteScreen& s){
    for(int i=0;i<n.digits;++i,packed>>=4){
        SpritePicture p=n.places[i];
        p.texture=n.zero->texture+(packed&15);
        draw_part(n,p,s);
    }
}
void draw_sprite_dashes(const SpriteNumber& n,SpriteScreen& s){
    if(n.dash)for(int i=0;i<n.digits;++i)draw_part(n,with_texture_of(n.places[i],*n.dash),s);
}

void draw_sprite_real_number(SpriteNumber& n,const SpriteRealNumber& r,std::uint32_t packed,SpriteScreen& s){
    if(r.point)draw_part(n,*r.point,s);
    if(r.digits>r.decimals){                                // zeros in front are left out
        n.digits=r.digits;
        while(n.digits>r.decimals+1&&(packed>>4*(n.digits-1)&15)==0)--n.digits;
    }
    draw_sprite_number(n,packed,s);
}
void draw_sprite_real_dashes(const SpriteNumber& n,const SpriteRealNumber& r,SpriteScreen& s){
    if(r.point)draw_part(n,*r.point,s);
    draw_sprite_dashes(n,s);
}
void draw_sprite_signed(SpriteNumber& n,const SpriteRealNumber& r,const SpritePicture& plus,const SpritePicture& minus,std::uint32_t packed,SpriteScreen& s){
    draw_sprite_real_number(n,r,packed,s);
    draw_part(n,with_texture_of(n.places[n.digits],packed>>31?minus:plus),s);       // the top bit of a packed number is its sign
}
void draw_sprite_time(const SpriteNumber& n,const SpritePicture* const (&marks)[3],std::uint32_t packed,SpriteScreen& s){
    for(const SpritePicture* m:marks)draw_part(n,*m,s);
    draw_sprite_number(n,packed,s);
}
void draw_sprite_no_time(const SpriteNumber& n,const SpritePicture* const (&marks)[3],SpriteScreen& s){
    for(const SpritePicture* m:marks)draw_part(n,*m,s);
    draw_sprite_dashes(n,s);
}
}   // namespace idas3
