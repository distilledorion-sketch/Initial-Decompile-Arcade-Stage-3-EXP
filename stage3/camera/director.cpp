#include "director.h"

namespace idas3 {

// Each camera's flag says how it is joined to the one after it, so going back asks the camera that is arrived at.
void next_camera(CameraList& l){
    l.left=*l.cameras[l.current];
    l.current=l.current+1==l.count?0:l.current+1;
    l.change=l.left.flags&kSmoothJoint?Change::Glide:Change::Cut;
}
void previous_camera(CameraList& l){
    l.left=*l.cameras[l.current];
    l.current=l.current==0?l.count-1:l.current-1;
    l.change=l.cameras[l.current]->flags&kSmoothJoint?Change::Glide:Change::Cut;
}

void update_current(CameraList& l,CameraMethods& current,CameraLens& lens){
    Camera& c=*l.cameras[l.current];
    if(l.change!=Change::None){
        if(l.change==Change::Glide)current.glide_from(l.left);else current.cut_to_wanted();
        stop_shaking(c);
        l.change=Change::None;
    }
    begin_update(c,lens);
    current.update();
    end_update(c,current.place(),lens);
}

// ---- Before the start ---------------------------------------------------------------------------------------------------------------

void aim_start_shots(RailShot (&shots)[2],const StartGrid& grid,int updates){
    constexpr float kSide=2,kHeight=0.7f,kDistance=6,kLens=1.04719758f;       // metres from the point between the cars; 60 degrees
    Vec3 middle{(grid.own.x+grid.other.x)*0.5f,(grid.own.y+grid.other.y)*0.5f+0.5f,(grid.own.z+grid.other.z)*0.5f};
    const bool shomaru=grid.course==6&&grid.direction==0;                   // half the slide, a metre higher; its two places are the closest of all, 2.5 metres apart (loading/README.md). Why a metre higher (?)
    if(shomaru)middle.y+=1;
    Vec3 road{grid.road.x,0,grid.road.z};normalize(road);
    const float yaw=std::fma(static_cast<float>(heading_turns(road.x,road.z))*(2*kPi),1.0f/65536.0f,kPi);
    for(int i=0;i<2;++i){
        const float ahead=i==0?-1:1;                        // +z is behind the cars
        Vec3 from{ahead*kSide,kHeight,-ahead*kDistance};
        if(shomaru)from.x*=0.5f;
        const float speed=(-from.x+-from.x)/static_cast<float>(updates);    // to the other side of the cars, if it had that speed all the time
        Pose p(Pose({0,0,0}).to_world(middle));
        p.yaw(yaw);p.pitch(0);p.roll(0);
        shots[i]={0,0,middle,p.to_world(from),kLens,{p.right.x*speed,p.right.y*speed,p.right.z*speed},updates};
    }
}

// ---- Along the course ---------------------------------------------------------------------------------------------------------------

void choose_by_progress(LiveCameras& l){
    if(!l.follow)return;
    l.lost=0;
    for(int steps=0;;){
        const Stretch& s=l.stretches[l.stretch];
        if(l.progress>s.end){++l.stretch;next_camera(l.cameras);}
        else if(s.start>l.progress){--l.stretch;previous_camera(l.cameras);}
        else return;
        // As many steps as there are cameras: it stays with the last one and never looks again, even if that one was right.
        if(++steps>=l.cameras.count){l.follow=0;l.lost=1;return;}
    }
}
void close_gaps(Stretch* s,int count){
    s[0].start=0;
    for(int i=1;i<count;++i)s[i].start=s[i-1].end;
    s[count-1].end=1;
}
}   // namespace idas3
