// The player's car against the road and the walls, once per update after it has moved. Original routine: 0C158200
// (1,985 instructions) with 0C158000 (walls), 0C157EE0 (road) and 0C1594A0 (wall push).
//
//   The car has no springs or weight in the usual sense. It is glued to the road: each wheel looks straight down for the
//   road, and the car's height, pitch and roll are simply whatever fits those four heights. How far a wheel may look is
//   what decides whether the car can fly. Normally that is one metre per update, so the car can never leave the ground.
//   A special surface (code 28) cuts it to 14 cm for just under a second. That is all a jump is.
//
//   Walls are found by drawing a line from the car's centre to each corner of its body. If a line crosses a wall, the
//   corner is through it, and the car is pushed back by exactly that depth at the next update.
#include "contact.h"
#include "../driving/game_math.h"
#include <initializer_list>

namespace idas3 {
namespace {

constexpr int kSurfaceJump=28;
constexpr int kJumpUpdates=55;
constexpr int kMostLoggedHits=99;
constexpr float kSuspensionTravel=0.07f;                // metres
using Corners=Vec3[4];                  // front, front, rear, rear; +x first in each pair

// ---- Jumps ----------------------------------------------------------------------------------------------------------

// Returns how far below the car a wheel can reach, which is also the furthest the car can fall in one update.
float update_jump(Contact& c){
    PlayerCar& car=c.car;
    for(const int surface:car.surface)if(surface==kSurfaceJump){++car.jump_phase;break;}
    float reach=1.0f;
    if(car.jump_phase!=0){reach=0.14f;++car.jump_phase;}
    if(car.jump_phase>kJumpUpdates){                        // counted as landed, wherever the car really is
        car.jump_phase=0;
        car.landing_bounce=0.2f;
        c.sounds.effect(kLanding);
        ++car.jumps;
    }

    // The bounce is a sine wave on the front suspension that dies out over 20 updates.
    if(car.landing_bounce>0)car.landing_bounce-=0.01f;
    if(car.landing_bounce<0)car.landing_bounce=0;
    car.bounce_offset=(car.landing_bounce<0.2f?car.landing_bounce:0.2f)*game_sin(car.bounce_phase);
    car.bounce_phase=wrap_angle(car.bounce_phase+0.7f);
    return reach;
}

// ---- Where are the wheels and corners? ------------------------------------------------------------------------------

// "Front" is what the car's size table and the steering call points 0 and 1. But they are placed at +z, and the car drives towards -z: they touch the road at the tail (README.md).
void place_points(const Contact& c,float reach,Corners& wheel,Corners& corner){
    const CarShape& s=c.shape;
    Pose pose(c.shown.position);
    pose.yaw(c.shown.facing);
    pose.pitch(c.shown.pitch);
    pose.roll(c.shown.roll);
    const Corners local_wheel={{s.front_half_track,-reach,s.front_axle},{-s.front_half_track,-reach,s.front_axle},
        {s.rear_half_track,-reach,-s.rear_axle},{-s.rear_half_track,-reach,-s.rear_axle}};
    const float front_y=-s.front_wheel_radius-s.clearance,rear_y=-s.rear_wheel_radius-s.clearance;
    const Corners local_corner={{s.front_half_width,front_y,s.front_end},{-s.front_half_width,front_y,s.front_end},
        {s.rear_half_width,rear_y,-s.rear_end},{-s.rear_half_width,rear_y,-s.rear_end}};
    for(int i=0;i<4;++i){wheel[i]=pose.to_world(local_wheel[i]);corner[i]=pose.to_world(local_corner[i]);}
}

// The driving code compares these directions with where each wheel points. They run backwards, from new to old, because
// the cars' own forward axis points backwards too.
void note_wheel_movement(PlayerCar& car,const Corners& wheel){
    for(int i=0;i<4;++i){
        const Vec3 &was=car.wheel_point[i],&now=wheel[i];
        car.contact_movement[i]={was.x-now.x,was.y-now.y,was.z-now.z};
        const Vec3& moved=car.contact_movement[i];
        if(moved.x==0&&moved.y==0&&moved.z==0)car.contact_movement[i]=car.contact_facing[i];   // parked: rolling straight
        car.wheel_point[i]=now;
    }
}

// ---- Walls ----------------------------------------------------------------------------------------------------------

void note_wall_hit(Contact& c,int corner,float depth){
    PlayerCar& car=c.car;
    c.sounds.effect(kWallHit);
    if(++car.wall_hits<=kMostLoggedHits){
        c.log.wall_place.add(c.report.next_wall_place,car.position);
        c.log.wall_segment.add(c.report.next_wall_segment,c.path_segment);
        c.log.wall_depth.add(c.report.next_wall_depth,depth);
    }
    (corner&1?c.events.wall_hit_minus:c.events.wall_hit_plus)=depth;
    if(car.in_gutter)++car.wall_hits_in_gutter;
}

void find_walls(Contact& c,const Corners& corner){
    PlayerCar& car=c.car;ContactWork& work=c.work;
    car.touched_wall=0;
    c.events.wall_hit_minus=c.events.wall_hit_plus=0;
    for(int i=0;i<4;++i){
        RoadProbe& probe=work.wall_probe[i];
        probe.previous_position=c.shown.position;           // always from the centre, so a corner cannot stay outside
        probe.position=corner[i];
        probe_path(c.road,probe);
        if(!(probe.surface&kHitWall)||!(probe.distance>0)){work.wall_depth[i]=0;continue;}

        // Scraping along a wall is one hit, not one per update; and two corners arriving together are one hit too.
        if(work.wall_depth[i]==0&&!car.touched_wall)note_wall_hit(c,i,probe.distance);
        car.touched_wall=1;
        car.wall_corner=i;
        car.wall_depth=probe.distance;
        work.wall_normal[i]=probe.normal;
        work.wall_surface[i]=probe.surface;
        work.wall_depth[i]=probe.distance;
    }
}

// The push is taken up by the driving code at the next update.
void push_from_walls(Contact& c){
    PlayerCar& car=c.car;const ContactWork& w=c.work;
    const auto sum=[&w](float Vec3::*axis){
        float total=w.wall_normal[1].*axis*w.wall_depth[1];
        for(const int i:{0,2,3})total=std::fma(w.wall_normal[i].*axis,w.wall_depth[i],total);
        return total;
    };
    const float x=sum(&Vec3::x),z=sum(&Vec3::z);
    if(x==0&&z==0){car.wall_push_x*=0.44f;car.wall_push_z*=0.44f;return;}      // clear of walls: let it fade
    car.wall_push_x=clamp(x,-10.0f,10.0f);
    car.wall_push_z=clamp(z,-10.0f,10.0f);
}

// ---- Road -----------------------------------------------------------------------------------------------------------

// Move each wheel point onto the road, if the road is within reach.
void find_road(Contact& c,Corners& wheel){
    PlayerCar& car=c.car;
    for(int i=0;i<4;++i){
        RoadProbe& probe=c.work.road_probe[i];
        probe.previous_position=probe.position;
        probe.position=wheel[i];
        probe_road(c.road,probe);
        car.surface[i]=static_cast<int>(probe.surface&0xff);

        float up=-probe.distance;                           // from the wheel's lowest point up to the road
        car.wheel_in_air[i]=up<0;
        if(up<-4.0f)up=-1.0f;                               // far above the road: fall an extra metre per update
        else if(up<0)up=0;
        wheel[i].y+=up;
    }
}

// Accelerating and braking push the front and rear suspension in opposite directions. Bumps barely matter: the change in
// road height is multiplied by 1/100,000.
void move_suspension(Contact& c,const Corners& wheel){
    PlayerCar& car=c.car;const Vec3& centre=c.shown.position;
    car.drive_change={car.drive_step.x-car.previous_drive_step.x,car.drive_step.y-car.previous_drive_step.y,
        car.drive_step.z-car.previous_drive_step.z};
    for(int i=0;i<4;++i){
        const float bump=wheel[i].y-car.road_height[i];
        car.road_height[i]=wheel[i].y;
        car.wheel_arm[i]={wheel[i].x-centre.x,wheel[i].y-centre.y,wheel[i].z-centre.z};

        const float target=clamp(dot(car.drive_change,car.wheel_arm[i])*20.0f,i<2?-0.02f:-0.06f,0.06f);
        car.weight_shift_step[i]=(target-car.weight_shift[i])*0.01f;
        float rate=clamp(car.weight_shift_rate[i]+car.weight_shift_step[i],-0.008f,0.008f);
        car.weight_shift[i]+=rate;
        car.weight_shift_rate[i]=rate*0.75f;

        float suspension=clamp(-bump*1e-5f,-kSuspensionTravel,kSuspensionTravel)+car.weight_shift[i];
        if(i<2)suspension+=car.bounce_offset;
        car.suspension[i]=car.wheel_in_air[i]?kSuspensionTravel:clamp(suspension,-1.5f*kSuspensionTravel,1.5f*kSuspensionTravel);      // hangs down in the air
        c.shown.suspension[i]=car.suspension[i];
        car.suspension_ratio[i]=car.suspension[i]/kSuspensionTravel;
    }
}

// Angles from arcsine_turns run from 0 to a full turn, so "less than zero" shows up as "almost 2 pi".
float slope_angle(float rise,float length,float most,float least){
    float angle=turns_to_radians(arcsine_turns(rise/length));
    if(angle>most&&angle<3.14f)angle=most;
    if(angle>3.14f&&angle<least)angle=least;
    return angle;
}

void settle_body(Contact& c,const Corners& wheel){
    PlayerCar& car=c.car;const CarShape& s=c.shape;const float* const lift=car.suspension;
    const float front=wheel[0].y+lift[0]+wheel[1].y+lift[1],rear=wheel[2].y+lift[2]+wheel[3].y+lift[3];
    const float plus=wheel[0].y+lift[0]+wheel[2].y+lift[2],minus=wheel[1].y+lift[1]+wheel[3].y+lift[3];
    car.pitch=slope_angle((rear-front)*0.5f,s.front_axle+s.rear_axle,0.28f,6.0f);                     // about 16 degrees
    car.roll=slope_angle((plus-minus)*0.5f,s.front_half_track+s.rear_half_track,0.07f,6.21f);         // about 4 degrees

    float height=wheel[0].y;                                // average of the four, added up in this order
    for(const float part:{lift[0],wheel[1].y,lift[1],wheel[2].y,lift[2],wheel[3].y,lift[3]})height+=part;
    car.position.y=height*0.25f;

    c.shown.position=car.position;
    c.shown.pitch=car.pitch;c.shown.facing=car.facing;c.shown.roll=car.roll;
}
}   // namespace

void update_contact(Contact& c){
    Corners wheel,corner;
    place_points(c,update_jump(c),wheel,corner);
    note_wheel_movement(c.car,wheel);
    find_walls(c,corner);
    find_road(c,wheel);
    move_suspension(c,wheel);
    settle_body(c,wheel);
    push_from_walls(c);
}
}   // namespace idas3
