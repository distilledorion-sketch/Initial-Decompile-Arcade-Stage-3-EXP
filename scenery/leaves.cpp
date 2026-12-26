#include "leaves.h"
#include <algorithm>

namespace idas3 {
namespace {
bool has_leaves(int surface){surface&=15;return surface==1||surface==2||surface==11;}
// 0C1F9BC0. For a car that stands still the length is 0 and so is every part of the vector: 0 times the largest number stays 0.
float inverse_length(float squared){return squared==0?3.4028235e38f:1.0f/std::sqrt(squared);}
}   // namespace

// Three leaves side by side.
void throw_up_leaves(Leaves& leaves,const Vec3& from,const Vec3& velocity,const std::uint32_t (&models)[3],RandomNumbers& random){
    constexpr float kTurn=6.2831855f,kSpinForward=kTurn/20,kSpinSideways=kTurn/100;
    const float side[3]={0,0.1f,-0.1f};
    for(int i=0;i<3;++i){
        if(leaves.count==Leaves::kMost)continue;
        Leaf& l=leaves.leaf[leaves.count++];
        l.position=l.start={from.x+side[i],from.y,from.z};
        l.velocity=velocity;
        l.angle.x=random.next()*kTurn;l.angle.y=random.next()*kTurn;l.angle.z=random.next()*kTurn;
        l.spin.x=kSpinForward*random.next();l.spin.y=0;l.spin.z=kSpinSideways*random.next();
        l.model=models[i];l.updates_left=90;                // one and a half seconds
    }
}

// The air is pushed aside around a line that starts under the car, 2.2 metres below its centre, and runs along its movement.
// Because the line lies below the road, "aside" is mostly up.
Slipstream slipstream_of(const Pose& drawn_car,const Vec3& movement){
    const Vec3 v{movement.x*1.2f,movement.y*3.2f,movement.z*1.2f};
    const float squared=std::fma(v.z,v.z,std::fma(v.x,v.x,v.y*v.y)),inverse=inverse_length(squared);
    return {drawn_car.to_world({0,-2.16f,-1.475f}),{v.x*inverse,v.y*inverse,v.z*inverse},squared*inverse};
}

void move_leaves(Leaves& leaves,const Slipstream& air,RandomNumbers& random){
    for(int i=leaves.count-1;i>=0;--i){                     // the newest first
        Leaf& l=leaves.leaf[i];
        if(--l.updates_left<0){std::copy(&l+1,leaves.leaf+leaves.count,&l);--leaves.count;continue;}

        // Where is the leaf, seen from the slipstream: how far along it, and how far away from its axis?
        const Vec3 d{l.position.x-air.origin.x,l.position.y-air.origin.y,l.position.z-air.origin.z};
        const float along=std::fma(d.z,air.direction.z,std::fma(d.x,air.direction.x,d.y*air.direction.y));
        Vec3 out{d.x-air.direction.x*along,d.y-air.direction.y*along,d.z-air.direction.z*along};
        const float squared=std::fma(out.z,out.z,std::fma(out.x,out.x,out.y*out.y)),inverse=inverse_length(squared),distance=squared*inverse;
        out={out.x*inverse,out.y*inverse,out.z*inverse};

        // The faster the car, the wider its slipstream: 9.25 times the way it covers in one update. At 100 km/h that is 5 metres. It pulls along
        // close to the car and pushes outwards further in front of it or behind it.
        const float reach=air.speed*9.25f,inside=reach>distance?reach-distance:0;
        const float strength=1.0f/9.25f*inside,half=0.5f*along,together=std::fma(inside,inside,half*half);
        float pull=0,push=1;
        if(together>1e-6f){const float n=inverse_length(together);pull=inside*n;push=half*n;}
        pull=pull*strength*0.1f;push=push*strength*0.1f;
        const auto pushed=[&](float axis,float outwards){return along>=0?std::fma(axis,pull,outwards*push):axis*pull-outwards*push;};
        l.velocity.x+=pushed(air.direction.x,out.x);l.velocity.y+=pushed(air.direction.y,out.y);l.velocity.z+=pushed(air.direction.z,out.z);

        l.angle.x+=l.spin.x;l.angle.y+=l.spin.y;l.angle.z+=l.spin.z;
        l.velocity.x*=0.95f;l.velocity.y*=0.95f;l.velocity.z*=0.95f;
        l.position.x+=l.velocity.x;l.position.y+=l.velocity.y;l.position.z+=l.velocity.z;
        if(l.start.y>l.position.y){                         // on the ground: it lies flat
            l.position.y=l.start.y;
            if(!(l.velocity.y>0))l.velocity.y=0;
            l.angle.x=l.angle.z=0;
        }
        // It glides towards the side it leans to, and falls under real gravity.
        Pose turned({0,0,0});turned.yaw(l.angle.y);turned.pitch(l.angle.x);turned.roll(l.angle.z);
        const float glide=random.next()*0.01f;
        l.velocity.x=std::fma(glide,turned.up.x,l.velocity.x);
        l.velocity.y-=9.8f/3600.0f;
        l.velocity.z=std::fma(glide,turned.up.z,l.velocity.z);
    }
}

void update_leaves(Leaves& leaves,const LeafScene& s,RandomNumbers& random){
    // Your own leaves start at rest: the slipstream of your car, worked out below, moves them from the first update on.
    // The half turn leads from a drawn wheel to the contact point with the same number, which lies diagonally opposite (contact/README.md).
    Pose wheels=s.own_car;wheels.yaw(kPi);
    for(int i=0;i<4;++i)if(has_leaves(s.own->surface[i]))throw_up_leaves(leaves,wheels.to_world((*s.own_wheels)[i]),{0,0,0},s.models,random);

    // Yours throw them up on every update, the opponent's on every sixth. He has no slipstream here, so his leaves start with ten times the speed of his car
    // instead. But nobody ever sees them. A slip: the place of the wheel in the world is worked out and then forgotten, and the leaves are put
    // where the wheel is in the car's own coordinates: a metre from the middle of the whole course's map. They still count towards the 80.
    if(s.opponent){
        if(leaves.opponent_waits)--leaves.opponent_waits;
        else{
            const CarSnapshot& c=*s.opponent;const Vec3 velocity{c.movement.x*10.0f,c.movement.y*10.0f,c.movement.z*10.0f};
            for(int i=0;i<4;++i)if(has_leaves(c.surface[i])){
                throw_up_leaves(leaves,(*s.opponent_wheels)[i],velocity,s.models,random);
                leaves.opponent_waits=5;
            }
        }
    }
    move_leaves(leaves,slipstream_of(s.own_car,s.own->movement),random);
}
}   // namespace idas3
