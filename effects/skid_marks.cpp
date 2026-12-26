#include "skid_marks.h"
#include <cmath>

namespace idas3 {
namespace {
constexpr float kHalfWidth=0.1f,kFarthest=80.0f;
constexpr std::size_t kCuts=10,kPieces=20;
constexpr int kUpdatesPerCut=5,kMostDrawn=20;
constexpr std::uint32_t kDirt=0x3c291b;                      // brown

// Half the width to both sides of the way the wheel has come.
SkidCut cut_across(const Vec3& from,const Vec3& at){
    const Vec3 a{at.x-from.x,at.y-from.y,at.z-from.z},b{at.x-at.x,(at.y+1.0f)-at.y,at.z-at.z};
    Vec3 side{std::fma(a.y,b.z,-(a.z*b.y)),std::fma(a.z,b.x,-(a.x*b.z)),std::fma(a.x,b.y,-(a.y*b.x))};
    const float part=1.0f/std::sqrt(dot(side,side));         // the original keeps an old value here if the wheel has not moved at all
    side={side.x*part*kHalfWidth,side.y*part*kHalfWidth,side.z*part*kHalfWidth};
    SkidCut c{};
    c.left.place={at.x+side.x,at.y+side.y,at.z+side.z};
    c.right.place={at.x-side.x,at.y-side.y,at.z-side.z};
    return c;
}
void finish(SkidPiece& p,SkidCut c,const Vec3& up,std::uint32_t colour,bool new_cut){
    c.left.up=c.right.up=up;c.left.colour=c.right.colour=colour;
    if(new_cut)p.cuts.push_back(c);else p.cuts.back()=c;
    const Vec3& at=c.left.place;
    if(!(p.most_x>at.x))p.most_x=at.x;
    if(!(p.most_z>at.z))p.most_z=at.z;
    if(!(at.x>p.least_x))p.least_x=at.x;
    if(!(at.z>p.least_z))p.least_z=at.z;
    p.middle={(p.most_x+p.least_x)*0.5f,at.y,(p.most_z+p.least_z)*0.5f};
    const float x=p.most_x-p.middle.x,z=p.most_z-p.middle.z;
    p.reach_squared=std::fma(x,x,z*z);
}
}

void extend_skid_mark(SkidMark& m,const Vec3& wheel,const Vec3& up,int darkness,bool on_dirt){
    if(!m.wheel_down){m.wheel_down=true;m.last=wheel;return;}
    const SkidCut now=cut_across(m.last,wheel);
    const std::uint32_t black=static_cast<std::uint32_t>(darkness&255)<<24,colour=black|(on_dirt?kDirt:0);
    if(!m.drawing){                                          // begin a piece where the last one ended
        if(m.pieces.size()==kPieces)m.pieces.pop_back();     // the oldest goes
        m.pieces.emplace_front();m.drawing=true;
        if(!m.has_edge){m.edge=now;m.has_edge=true;}
        finish(m.pieces.front(),m.edge,up,black,true);
        finish(m.pieces.front(),now,up,black,true);
    }else{
        SkidPiece& p=m.pieces.front();
        if(++p.updates_since_cut<kUpdatesPerCut)finish(p,now,up,colour,false);           // the end of the band follows the wheel
        else{
            p.updates_since_cut=0;
            finish(p,now,up,black,true);
            if(p.cuts.size()==kCuts)m.drawing=false;
        }
        m.edge=now;
    }
    m.last=wheel;
}

void draw_skid_mark(const SkidMark& m,SkidView& view){
    int drawn=0;
    for(const SkidPiece& p:m.pieces){
        const float depth=view.depth(p.middle,std::sqrt(p.reach_squared));
        const float x=view.camera.x-p.middle.x,z=view.camera.z-p.middle.z;
        const bool above=p.reach_squared>std::fma(x,x,z*z);
        if(!(depth>0&&depth<kFarthest)&&!above)continue;
        view.draw(p);
        if(++drawn>=kMostDrawn)return;
    }
}
}   // namespace idas3
