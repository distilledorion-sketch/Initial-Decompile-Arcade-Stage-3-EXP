#include "reflection.h"

namespace idas3 {
namespace {
int arccosine_turns(float value){       // 0C1F9500
    if(std::fabs(value)>1.0f)return value>0?0:kHalfTurn;
    return (kQuarterTurn-arcsine_turns(value))&0xffff;
}
int or_one(int value,int sign=1){return value!=0?value:sign;}        // so that nothing is divided by zero
}

// Think of standing in a box and looking along the road. The two diagonals of the view cut it into four triangles: above, below, left, right.
// The further from the centre, the closer the wall. Behind you the same picture follows, with left and right exchanged.
void make_reflection_table(const ReflectionPicture& p,ReflectionStore& store){
    const int w=p.width,h=p.height,half_w=w/2,half_h=h/2;
    for(int y=0;y<2*h;++y)for(int x=0;x<2*w;++x){
        const int dx=(x&(w-1))-half_w,dy=(y&(h-1))-half_h;
        const float side=static_cast<float>(h)/static_cast<float>(w)*static_cast<float>(dx),up=static_cast<float>(dy);
        const bool low=up-side<0,left=side+up<0;
        const int triangle=low?(left?3:2):(left?1:0);        // 0 top, 1 left, 2 right, 3 bottom of the view
        const bool behind=x>=w,under=y>=h;
        ReflectionPoint s;
        if(triangle==0||triangle==3){                        // distance from the centre runs along the wall, the other one across it
            const bool upper=triangle==0;
            if(upper)s.x=behind?-dx*half_h/or_one(dy)+half_w:dx*half_h/or_one(dy)+half_w;
            else s.x=behind?dx*half_h/or_one(dy,-1)+half_w:dx*half_h/-or_one(dy,-1)+half_w;
            s.y=upper?(behind?h-dy:dy):(behind?-dy:h+dy);
        }else{
            const bool leftward=triangle==1;
            const int across=under==leftward?dy:-dy;
            s.y=across*half_w/or_one(dx,leftward?-1:1)+half_h;
            s.x=leftward?(under?-dx:w+dx):(under?w-dx:dx);
        }
        if(s.x==w)--s.x;
        if(s.y==h)--s.y;
        store.source[y*2*w+x]=s;
        store.region[y*2*w+x]=static_cast<std::uint8_t>(((behind?2:0)+(under?1:0))*4+triangle);
    }
}

void change_strip(ReflectionPicture& p,Wall wall,std::int32_t strip,float step){
    auto& s=p.strip[wall];
    if(s.shown==strip||s.direction!=0)return;                // one change at a time; the next one has to wait
    s.next=strip;
    s.direction=step<0?-1:1;
    p.wipe[wall]=0;
}

void move_strip(ReflectionPicture& p,int wall,float step){
    auto& s=p.strip[wall];
    if(s.direction==0)return;
    p.wipe[wall]+=s.direction==1?step:-step;
    if(p.wipe[wall]>=1.0f){s.direction=0;s.shown=s.next;}
    else if(p.wipe[wall]<0){s.direction=0;s.next=s.shown;}   // the car has turned back: the change never happened
}

void paint_reflection(ReflectionPicture& p,ReflectionStore& store,const Pose& road,Vec3& to_camera,float step){
    const int w=p.width,h=p.height,count=w*h;
    for(int wall=0;wall<kWalls;++wall)move_strip(p,wall,step);
    const float slide=p.slide+step;
    p.slide=slide-static_cast<float>(static_cast<int>(slide<0?slide-1.0f:slide));

    // Where is the camera, seen from the car and measured from the road? The window of the big table that is copied starts there.
    normalize(to_camera);
    to_camera=road.inverse().turn_to_world(to_camera);
    Vec3 flat{to_camera.x,0,to_camera.z};normalize(flat);
    float turn=static_cast<float>(arccosine_turns(-flat.z));
    if(flat.x>0)turn*=-1.0f;
    const int turned=(static_cast<int>(turn*(1.0f/32768.0f)*static_cast<float>(w))+2*w)&(2*w-1);
    normalize(to_camera);
    const int raised=static_cast<int>(static_cast<float>(h/2)*static_cast<float>(arccosine_turns(-to_camera.y)-kQuarterTurn)*(1.0f/16384.0f));

    const int slide_x=static_cast<int>(static_cast<float>(w)*p.slide),slide_y=static_cast<int>(p.slide*static_cast<float>(h));
    int edge[kWalls],picture[kWalls][2];                     // where a change has got to, and the strips on both sides of it
    bool from_the_end[kWalls];
    for(int wall=0;wall<kWalls;++wall){
        const auto& s=p.strip[wall];const bool rows=wall==kAbove||wall==kBelow;const int length=rows?h:w;
        const int reached=static_cast<int>(p.wipe[wall]*static_cast<float>(length))&(length-1);
        from_the_end[wall]=(wall==kAbove||wall==kRight)==(s.direction==1);
        edge[wall]=from_the_end[wall]?length-reached:reached;
        picture[wall][0]=(s.direction!=0&&!from_the_end[wall]?s.next:s.shown)*count;             // before the edge
        picture[wall][1]=(s.direction!=0&&from_the_end[wall]?s.next:s.shown)*count;              // behind it
    }
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        const int at=((y+raised)&(2*h-1))*2*w+((x+turned)&(2*w-1));
        const ReflectionPoint s=store.source[at];
        static constexpr std::uint8_t kWallOf[16]={kAbove,kLeft,kRight,kBelow, kBelow,kLeft,kRight,kAbove, kAbove,kRight,kLeft,kBelow, kBelow,kRight,kLeft,kAbove};
        const int wall=kWallOf[store.region[at]];
        const bool rows=wall==kAbove||wall==kBelow;
        const int from=picture[wall][(rows?s.y:s.x)>=edge[wall]?1:0];
        int row=s.y,column=s.x;
        if(wall==kAbove)row=(row+slide_y)&(h-1);
        if(wall==kBelow)row=(row-slide_y)&(h-1);
        if(wall==kLeft)column=(column-slide_x)&(w-1);
        if(wall==kRight)column=(column+slide_x)&(w-1);
        store.picture[y*w+x]=store.strips[wall][from+row*w+column];
    }
}

void update_reflection(ReflectionPicture& p,std::uint32_t& updates,const ReflectionScene& s,ReflectionOutput& out){
    constexpr int kTunnelCourse=7;                           // Tsuchisaka
    if(s.wet&&s.course!=kTunnelCourse)return;                // in the rain the reflections stand still
    const int point=s.backwards?s.points-s.point-1:s.point;
    const Vec3 road=s.backwards?Vec3{-s.road.x,-s.road.y,-s.road.z}:s.road;
    Vec3 to_camera{s.camera.x-s.car.x,(s.camera.y-s.car.y)*0.1f,s.camera.z-s.car.z};             // the height counts a tenth
    if(to_camera.x==0&&to_camera.y==0&&to_camera.z==0)to_camera={0,1,-1};
    const float along=std::fma(s.velocity.z,road.z,std::fma(s.velocity.x,road.x,s.velocity.y*road.y));
    const float step=along*21.6f/700.0f;
    for(int wall=0;wall<kWalls;++wall)change_strip(p,static_cast<Wall>(wall),s.walls[point][wall],step);
    out.paint(road,to_camera,step);
    const bool odd=(++updates&1u)!=0;                        // the two cars take turns, so each gets a new picture 30 times a second
    if(!s.wet){
        if(s.outside_view&&odd)out.give_to_own_car();
        if(s.mode!=2&&s.mode!=3&&!odd)out.give_to_other_car();
    }else{                                                   // Tsuchisaka in the rain: only your own car, and only on the road of the tunnel
        const int road_kind=s.own_surface&15;
        if((road_kind==6&&odd)||(road_kind==7&&!odd))out.give_to_own_car();
    }
}
}   // namespace idas3
