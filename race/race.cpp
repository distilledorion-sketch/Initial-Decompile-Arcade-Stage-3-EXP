// One update of a race: 0C159920 and the player's half of it, 0C157AE0.
//
// Start with update_race() at the bottom. The order matters: cars collide where they were at the end of the last update,
// then the player drives, then the rival does.
#include "race.h"
#include "collision.h"
#include "../driving/game_math.h"
#include <algorithm>

namespace idas3 {
namespace {

// 0C1F9E60, the C library's rand(): 0 to 32767.
int random_number(std::uint32_t& seed){
    seed=seed*1103515245u+12345u;
    return static_cast<int>((seed>>16)&0x7fff);
}

// ---- Car against car (0C157880) --------------------------------------------------------------------------------------

CarBox box_of(const CarSnapshot& s,const CarShape* shapes){
    const CarShape& shape=shapes[s.flags&63];               // the low six bits are the car model
    return {{shape.front_half_width,1.2f,shape.front_end},s.position,s.pitch,s.facing,s.roll};
}

// Only the player is pushed. A computer rival cannot be moved off its line; another player's cabinet does its own push.
void collide_cars(Race& r){
    PlayerCar& car=r.driving.car;Vec3 push;
    if(cars_touch(box_of(r.shared[0],r.shapes),box_of(r.shared[1],r.shapes),push)){
        // Meant to sound only when a contact begins. It adds x and z without dropping their signs, so while the push is
        // towards -x or -z it sounds again every update. The very first contact is silent.
        if(car.car_push_x+car.car_push_z<0.0001f){
            if(r.crash_sound_ready!=1)r.crash_sound_ready=1;
            else r.contact.sounds.effect(random_number(r.random_seed)%2+kCarHitA);
        }
        car.car_push_x=push.x*0.55f;
        car.car_push_z=push.z*0.55f;
        car.touching_car=1;
    }else{
        car.car_push_x*=0.5f;
        car.car_push_z*=0.5f;
        car.touching_car=0;
    }
    car.car_push_x=clamp(car.car_push_x,-2.0f,2.0f);
    car.car_push_z=clamp(car.car_push_z,-2.0f,2.0f);
}

// ---- The player ------------------------------------------------------------------------------------------------------

// Copy what the driving code decided to where the rest of the game looks for it.
void show_player(Race& r){
    PlayerCar& car=r.driving.car;CarSnapshot& shown=r.contact.shown;
    shown.movement={car.position.x-shown.position.x,car.position.y-shown.position.y,car.position.z-shown.position.z};
    shown.previous_position=shown.position;
    shown.previous_rotation[0]=shown.pitch;shown.previous_rotation[1]=shown.facing;shown.previous_rotation[2]=shown.roll;
    shown.position=car.position;
    shown.pitch=car.pitch;shown.facing=car.facing;shown.roll=car.roll;
    shown.front_wheels=car.steering*kPi*0.235f;

    const auto byte=[](std::int32_t v){return static_cast<std::uint8_t>(v);};
    for(int i=0;i<2;++i){
        shown.brake_effect_a[i]=byte(car.brake_effect_a[i]);shown.slip_effect_a[i]=byte(car.slip_effect_a[i]);
        shown.brake_effect_b[i]=byte(car.brake_effect_b[i]);shown.slip_effect_b[i]=byte(car.slip_effect_b[i]);
    }
    for(int i=0;i<4;++i){shown.surface[i]=byte(car.surface[i]);shown.brake_glow[i]=byte(car.brake_glow[i]);}

    shown.flags&=~kStoppedAfterCut;if(car.stopped_after_cut&1)shown.flags|=kStoppedAfterCut;
    shown.lights&=~(kBrakeLights|kBackfire);
    if(car.brake_lights&1)shown.lights|=kBrakeLights;
    if(car.backfire&1)shown.lights|=kBackfire;
    car.controls_cut=(shown.flags&kControlsCut)!=0;         // the one thing that comes the other way
}

// Wheels turn with the road, minus some lock-up under braking, plus some wheelspin at the rear under power. Both grow
// with how far sideways the wheels are going. Like the rival's, they roll 3.6 times too slowly.
void roll_wheels(Race& r){
    PlayerCar& car=r.driving.car;constexpr float kTurnsPerMetre=160.962616f;       // in 65,536ths, per m/s and update
    const float front_sideways=1.0f-car.front_alignment,rear_sideways=1.0f-car.rear_alignment;
    const float front_lockup=front_sideways*car.brake*car.speed;
    car.rear_lockup=rear_sideways*car.brake*car.speed;
    car.rear_wheelspin=car.accelerator*rear_sideways*std::min(50.0f*car.speed,120.0f);
    const int front=static_cast<int>((car.speed-front_lockup)*kTurnsPerMetre);
    const int rear=static_cast<int>((car.speed-car.rear_lockup+car.rear_wheelspin)*kTurnsPerMetre);
    for(int i=0;i<4;++i){
        std::int32_t& turns=r.contact.work.wheel_turns[i];
        turns=(turns+(i<2?front:rear))&0xffff;
        r.contact.shown.wheel_angle[i]=turns_to_radians(turns);
    }
}

// 0C157A80. In a two-cabinet race the other car's copy is left alone, because the link fills it in.
void share_snapshots(Race& r){
    r.shared[0]=r.contact.shown;
    if(!r.driving.settings.versus)r.shared[1]=r.rival.shown;
}

// The clunk of dropping a wheel into the gutter comes one update after the wheel does.
void notice_gutter(Race& r){
    PlayerCar& car=r.driving.car;Contact& c=r.contact;
    if(!c.work.was_in_gutter&&car.in_gutter==1)car.gutter_countdown=10;
    car.gutter_countdown=std::max(car.gutter_countdown-1,0);
    c.events.gutter_steering_plus=c.events.gutter_not_plus=0;
    if(car.gutter_countdown==9){
        c.sounds.effect(kGutter);
        if(++car.gutter_runs<=98){
            c.log.gutter_place.add(c.report.next_gutter_place,car.position);
            c.log.gutter_segment.add(c.report.next_gutter_segment,c.path_segment);
        }
        (car.steering>0?c.events.gutter_steering_plus:c.events.gutter_not_plus)=1;
    }
    c.work.was_in_gutter=car.in_gutter;
}

// ---- Falling off the road --------------------------------------------------------------------------------------------

int wheels_off_road(const PlayerCar& car){
    int count=0;
    for(const int surface:car.surface)count+=(surface&0xf0)==0;     // real road surfaces are 16 and up
    return count;
}

// There is no crash. The game remembers the last update with all four wheels on the road, and as soon as three of them
// have left it, the car is simply put back there with everything as it was, speed included. Even its count of wall hits
// goes back, although the hits already noted in the report's list stay there.
void return_to_road(Race& r){
    PlayerCar& car=r.driving.car;
    const int off=wheels_off_road(car);
    if(off==0){
        r.safe_snapshot=r.shared[0];
        r.safe_car=car;
    }else if(off>2&&wheels_off_road(r.safe_car)==0){
        r.shared[0]=r.contact.shown=r.safe_snapshot;
        car=r.safe_car;
    }
}
}   // namespace

void update_player(Race& r){
    Driving& d=r.driving;Contact& c=r.contact;
    update_driving(d);
    show_player(r);
    roll_wheels(r);
    update_contact(c);
    share_snapshots(r);
    c.sounds.engine(d.engine.gear,std::max(d.engine.tachometer_rpm,0.0f),d.car.accelerator);
    notice_gutter(r);
    c.events.on_rumble_strip=(d.car.surface[0]&15)==4||(d.car.surface[1]&15)==4;

    ++d.engine.race_updates;
    r.update_counter+=random_number(r.random_seed)&3;       // decides which updates may add turn-in; see the driving code
    if(r.note_state){
        const float state[8]={d.car.position.x,d.car.position.y,d.car.position.z,d.car.pitch,d.car.facing,d.car.roll,d.car.accelerator,d.car.brake};
        std::copy(state,state+8,r.noted_state);
    }
}

void update_race(Race& r){
    collide_cars(r);
    update_player(r);
    update_rival(r.rival);
    share_snapshots(r);
    return_to_road(r);
}
}   // namespace idas3
