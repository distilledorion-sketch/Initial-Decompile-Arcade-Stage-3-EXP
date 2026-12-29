#include "smoke.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr std::uint32_t kStateBits=0xf0,kMoved=0x100;
constexpr int kPuffs=60;
SmokeState state_of(const SmokeTrail& t){return static_cast<SmokeState>(t.flags>>4&15);}
void enter(SmokeTrail& t,SmokeState s){t.flags=(t.flags&~kStateBits)|s<<4;}
float length(const Vec3& v){return std::sqrt(static_cast<float>(double(v.x)*v.x+double(v.y)*v.y+double(v.z)*v.z+0.0));}
Vec3 cross(const Vec3& a,const Vec3& b){                     // 0C1F6BC0
    return {std::fma(a.y,b.z,-(a.z*b.y)),std::fma(a.z,b.x,-(a.x*b.z)),std::fma(a.x,b.y,-(a.y*b.x))};
}
}

void move_smoke_trail(SmokeTrail& t,const Vec3& to,float strength){
    t.here=to;
    t.movement={t.here.x-t.before.x,t.here.y-t.before.y,t.here.z-t.before.z};
    t.moved=length(t.movement);
    if(t.moved>1.0f){
        const Vec3& m=t.movement;
        const float level=std::fma(m.x,m.x,m.z*m.z),steep=m.y*m.y,part=1.0f/std::sqrt(level+steep);
        Vec3 &right=t.direction[0].axis,&up=t.direction[1].axis,&ahead=t.direction[2].axis;
        ahead={m.x*part,m.y*part,m.z*part};
        if(level>steep){right={m.z,0,-m.x};normalize(right);up=cross(ahead,right);}
        else{up={0,m.z,-m.y};normalize(up);right=cross(up,ahead);}
    }
    t.place=t.here;t.before=t.here;
    t.strength=strength;
}

void update_puff(SmokePuff& p,const SmokeTrail& t,const SmokeSettings& s,bool snow,RandomUnit& random){
    if((p.flags&kStateBits)!=0x10)return;
    if(--p.updates_left<=0){p.flags&=~kStateBits;return;}
    const auto shake=[&]{return (random.next()-0.5f)*t.turbulence;};
    Vec3 push;push.x=shake();push.y=shake();push.z=shake();
    push.y=s.gravity*-s.weight+push.y;
    for(auto axis:{&Vec3::x,&Vec3::y,&Vec3::z}){
        const float now=p.movement.*axis;
        p.movement.*axis=now+(push.*axis*s.force-s.drag*now);
    }
    const float step=s.force*s.pace;
    for(auto axis:{&Vec3::x,&Vec3::y,&Vec3::z})p.place.*axis=std::fma(p.movement.*axis,step,p.place.*axis);
    const float largest=snow?1.0f:2.0f;
    p.size=p.size<largest?std::fma(s.growth,t.moved,snow?0.004f:0.008f)+p.size:largest;
    p.flags|=kMoved;
}

void update_smoke_trail(SmokeTrail& t,SmokePuff* const* puffs,int count,const SmokeSettings& s,bool snow,RandomUnit& random,PuffStore& store){
    for(int i=0;i<count;++i)update_puff(*puffs[i],t,s,snow,random);
    int left=0;
    for(int i=0;i<count;++i)if(puffs[i]->flags&kMoved)++left;else store.put_back(*puffs[i]);

    switch(state_of(t)){
    case kSmokeGone:return;
    case kSmokeEnding:if(left==0)enter(t,kSmokeGone);break;
    case kSmokeWaits:                                        // a puff in two of every five updates: 24 a second
        if(t.updates%5==0||t.updates%5==2)enter(t,kSmokePuffs);
        if(t.ended)enter(t,kSmokeEnding);
        break;
    case kSmokePuffs:
        if(t.ended){enter(t,kSmokeEnding);break;}
        t.turbulence=s.turbulence*(1.0f+random.next());
        if(SmokePuff* p=store.take()){
            const auto near=[&](float at){return snow?at:std::fma(random.next()-0.5f,0.2f,at);};           // smoke starts up to 10 cm to the side
            p->place.x=near(t.place.x);p->place.y=t.place.y;p->place.z=near(t.place.z);
            const Vec3& ahead=t.direction[2].axis;
            for(auto axis:{&Vec3::x,&Vec3::y,&Vec3::z})
                p->movement.*axis=std::fma(snow?0.1f:0.5f,ahead.*axis*(random.next()-0.5f),t.movement.*axis*s.push);
            p->size=snow?0.05f:0.1f;
            p->updates_left=static_cast<std::int32_t>(t.strength*(snow?20.0f:25.0f));
            p->flags=(p->flags&~0x1ffu)|0x10;
        }
        enter(t,kSmokeWaits);
        break;
    }
    ++t.updates;
}

bool paint_smoke(SmokeSheet& sheet,float* grid,int columns,int rows,SmokePuff* const* puffs,int count,const SmokeView& view,const SmokeSettings& s,float amount,
    const SmokeMask& mask,bool behind_car){
    // Where each puff is on the screen, and the rectangle around all of them.
    struct Spot {float x,y,radius,amount;} spots[kPuffs];int shown=0;
    float left=3.4028235e38f,bottom=left,far=left,right=-left,top=-left,near=-left;
    const float screen=view.scale*view.zoom,full=s.density*amount;
    for(int i=0;i<count;++i){
        SmokePuff& p=*puffs[i];
        if(!(p.flags&kStateBits)){p.flags&=~kMoved;continue;}                 // its time is up: now the next update gives it back
        if(!(p.flags&kMoved))continue;
        const Vec3 at=view.place.to_world(p.place);
        const float closeness=1.0f/-at.z,radius=p.size*screen*closeness;
        if(radius>300||!(radius>0)||!(at.z<0))continue;      // so close that it would cover the picture, or behind the camera
        const auto outside=[&](const Vec3& e){return std::fma(at.z,e.z,std::fma(e.x,at.x,e.y*at.y))+p.size<0;};
        if(std::any_of(view.edges,view.edges+4,outside))continue;
        const Spot spot{at.x*(screen*closeness),screen*closeness*at.y,radius,full/radius*static_cast<float>(p.updates_left)};
        spots[shown++]=spot;                                 // the same smoke spread wider is thinner, and it thins out towards its end
        right=std::max(right,spot.x+radius);left=std::min(left,spot.x-radius);
        top=std::max(top,spot.y+radius);bottom=std::min(bottom,spot.y-radius);
        near=std::max(near,at.z);far=std::min(far,at.z);
    }
    if(shown==0)return false;
    right=std::min(right,320.0f);left=std::max(left,-320.0f);top=std::min(top,240.0f);bottom=std::max(bottom,-240.0f);

    // The sheet hangs at the distance of the nearest puff, or, if the wheel is on the far side of the car, at that of the farthest: then the car covers it.
    const float depth=behind_car?far:near;
    sheet.width=right-left;sheet.height=top-bottom;sheet.depth=depth;
    sheet.x=std::fma(sheet.width,0.5f,left)/screen*-depth;
    sheet.bottom=bottom/screen*-depth;

    std::fill(grid,grid+columns*rows,0.008f);
    const float cell_width=sheet.width*(1.0f/static_cast<float>(columns-1)),cell_height=1.0f/static_cast<float>(rows-1)*sheet.height;
    for(int i=0;i<shown;++i){
        const Spot& p=spots[i];
        const auto range=[&](float at,float low,float cell,int last,int& from,int& to){
            from=std::max(static_cast<int>((at-low-p.radius)/cell)+1,1);             // the points on the edge of the sheet stay clear
            to=std::min(static_cast<int>((at-low+p.radius)/cell)+1,last);
        };
        int x0,x1,y0,y1;range(p.x,left,cell_width,columns-1,x0,x1);range(p.y,bottom,cell_height,rows-1,y0,y1);
        const float mask_x=static_cast<float>(mask.width)/static_cast<float>(x1-x0),mask_y=static_cast<float>(mask.height)/static_cast<float>(y1-y0);
        for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x){
            const int pixel=static_cast<int>(static_cast<float>(y-y0)*mask_y)*mask.width+static_cast<int>(static_cast<float>(x-x0)*mask_x);
            float& point=grid[y*columns+x];
            point=std::fma(static_cast<float>(mask.pixels[pixel]>>4&15),p.amount,point);
        }
    }
    for(int i=0;i<columns*rows;++i)grid[i]=std::min(grid[i],0.99f);
    return true;
}
}   // namespace idas3
