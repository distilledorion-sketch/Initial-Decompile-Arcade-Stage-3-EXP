#include "showroom.h"

namespace idas3 {
namespace {
void move(Pose& p,const Vec3& by){p.origin=p.to_world(by);}
void stretch(Pose& p,const Vec3& s){
    p.right={p.right.x*s.x,p.right.y*s.x,p.right.z*s.x};p.up={p.up.x*s.y,p.up.y*s.y,p.up.z*s.y};p.ahead={p.ahead.x*s.z,p.ahead.y*s.z,p.ahead.z*s.z};
}
void turn_like(Pose& p,const CarSnapshot& c){p.yaw(c.facing);p.pitch(c.pitch);p.roll(c.roll);}
}

void turn_shown_car(CarSnapshot& car){car.facing+=0.012f;}  // radians: 41 degrees a second, once round in 8.7 seconds

void draw_shown_car(const Pose& view,const CarSnapshot& car,float axle_height,ShowroomScreen& out){
    Pose at=view;
    move(at,{car.position.x,car.position.y+axle_height,car.position.z});
    turn_like(at,car);
    out.car(at);
}

void draw_shown_shadow(const Pose& view,const CarSnapshot& car,const CarShape& shape,ShowroomScreen& out){
    const Vec3 size{shape.front_half_track*1.6f*0.9f,1,shape.front_axle*1.9f*0.9f};
    Pose at=view;
    move(at,{car.position.x,0.01f,car.position.z});         // a centimetre above the floor, or the two would flicker into each other
    turn_like(at,car);
    stretch(at,size);
    out.shadow(at,size);
    move(at,{car.position.x,0.02f,car.position.z});         // once more, so that it is dark enough. (Moved aside a second time too, but the car stands at 0)
    out.shadow(at,size);
}

void draw_showroom_car(const ShowroomPage& p,CarSnapshot& car,const CarShape& shape,float axle_height,ShowroomPageOutput& out){
    out.look();
    if(p.turns)turn_shown_car(car);                         // the other pages turn it when they are updated
    Pose view({0,0,0});
    look_at(view,p.view.eye,p.view.target,0);
    car.position={0,0,0};
    draw_shown_car(view,car,axle_height,out);
    draw_shown_shadow(view,car,shape,out);
}
void draw_showroom_cover(const ShowroomPage& p,ShowroomPageOutput& out){
    if(p.covered)out.cover(static_cast<std::uint32_t>(static_cast<float>(p.darkness)/static_cast<float>(p.darkest)*255.0f)<<24);
}

void draw_old_card_sign(int updates,OldCardSign& out){
    enum {Sign=22,Light=23};
    const Vec3 by{5.4f,-0.9f,0};
    out.sign(Sign,by);
    if(updates%20<10)out.sign(Light,by);
}

// ---- The ranking ------------------------------------------------------------------------------------------------------------------------------
namespace {
Pose ranking_place(const Pose& view,RankingScreen& out){
    Pose p=view;
    move(p,{0,-0.8f,-6});
    pitch_turns(p,1024);                                    // seen a little from above: 5.6 degrees
    out.light();
    return p;
}
}

void draw_ranking_car(const Pose& view,int& turned,bool there,const CarShape& shape,float axle_height,RankingScreen& out){
    if(!there)return;
    const Pose place=ranking_place(view,out);
    const Vec3 size{shape.front_half_track*1.6f,1,shape.front_axle*1.8f};
    Pose shadow=place;
    move(shadow,{0,0.01f,0});
    yaw_turns(shadow,turned);
    stretch(shadow,size);
    out.shadow(shadow,size);

    Pose car=place;
    move(car,{0,axle_height,0});
    yaw_turns(car,turned);
    out.car(car);
    // The mirror is a second car, upside down below the floor.
    move(car,{0,axle_height*-2.0f,0});
    stretch(car,{1,-1,1});
    out.mirrored(true);
    out.without_reflections(true);
    out.car(car);
    out.without_reflections(false);
    out.mirrored(false);
    turned+=kRankingTurn;
}

void draw_ranking_floor(const Pose& view,RankingScreen& out){out.floor(ranking_place(view,out));}
}   // namespace idas3
