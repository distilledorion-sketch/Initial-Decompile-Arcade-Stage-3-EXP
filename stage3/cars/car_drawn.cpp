#include "car_drawn.h"
#include "../garage/garage.h"
#include <algorithm>

namespace idas3 {

// ---- Where it stands ----------------------------------------------------------------------------------------------------------------

DrawnCar place_car(const CarSnapshot& s,GlowOverride& glow){
    constexpr float kSink=0.02f;                            // metres
    const Pose world({0,0,0});
    DrawnCar d{Pose(world.to_world({s.position.x,s.position.y-kSink,s.position.z})),s.position,{s.pitch,s.facing,s.roll},{},(s.lights&kBrakeLights)!=0,{},{}};
    d.place.yaw(s.facing);d.place.pitch(s.pitch);d.place.roll(s.roll);yaw_turns(d.place,kHalfTurn);
    for(int i=0;i<4;++i){
        d.wheels.height[i]=s.suspension[i];d.wheels.rolling[i]=s.wheel_angle[i];
        d.wheels.brake_glow[i]=glow.once==1?glow.strength:static_cast<float>(s.brake_glow[i])/255.0f;
    }
    if(glow.once==1)glow.once=0;
    d.wheels.steering=s.front_wheels;
    d.lamps=d.place.to_world({0,-0.5f,-3});d.lamps_direction=d.place.ahead;
    return d;
}

Pose stand_on_road(const Pose& view,const Pose& place,const Vec3& n,float axle_height){
    Pose p=view;
    p.origin=view.to_world({n.x*axle_height,n.y*axle_height,n.z*axle_height});
    return p*place;
}

// ---- Pop-up headlights --------------------------------------------------------------------------------------------------------------

void move_lights(PopUpLights& l,bool lights_on,int shut_angle){
    if(!l.fitted){l.angle=0;l.open=l.up=lights_on;l.share=lights_on?1:0;return;}
    if(l.open<0)l.open=lights_on?l.updates:0;
    l.open=std::max(0,std::min(l.open+(lights_on?1:-1),l.updates));
    l.angle=shut_angle*(l.updates-l.open)/l.updates;
    l.up=l.open!=0;
    l.share=static_cast<float>(l.open)/static_cast<float>(l.updates);
}

// ---- The parts ----------------------------------------------------------------------------------------------------------------------

Fitted unpack(std::uint32_t w){
    const auto at=[&](int bit){return static_cast<int>(w>>bit&7);};
    return {at(0),at(3),at(7),at(10),at(13),at(16),at(19),at(22),at(25),at(28)&3};
}

namespace {

void translate(Pose& p,const Vec3& v){p.origin=p.to_world(v);}
void scale(Pose& p,const Vec3& s){
    const auto one=[](Vec3& a,float k){a={a.x*k,a.y*k,a.z*k};};
    one(p.right,s.x);one(p.up,s.y);one(p.ahead,s.z);
}
int turns(float degrees){return static_cast<int>(degrees*65536.0f/360.0f+0.5f)&0xffff;}
void turn(Pose& p,const Vec3& degrees){roll_turns(p,turns(degrees.z));yaw_turns(p,turns(degrees.y));pitch_turns(p,turns(degrees.x));}
Pose at_mount(Pose p,const Mount& m){translate(p,m.position);turn(p,m.angles);scale(p,m.scale);return p;}

constexpr float kLift=0.02f;                                // metres: the car is drawn that much too low, the wheels are not

// The car's outside three times over: the normal parts, and two more sets for the extra layers.
struct PartSet {int nose,mirrors,bonnet,skirts,bumper,wing,muffler;};
constexpr PartSet kNormal{5,11,20,28,34,40,46},kFirstLayer{82,100,109,115,121,127,133},kSecondLayer{142,148,157,163,169,175,181};

// Parts that do not fit everywhere are moved a little.
void make_room_for_muffler(Pose& p,const CarLook& c){
    if((c.model==Cappuccino||c.model==RoadsterNA)&&c.fitted.rear_bumper==2)translate(p,{0,0,-0.04f});
    if(c.model==CelicaGTFour&&c.fitted.rear_bumper==0){
        if(c.fitted.muffler==1)translate(p,{0.0362f,0.0285f,0});
        if(c.fitted.muffler==2)translate(p,{0.061f,0.0163f,0});
    }
}

void draw_body(const CarLook& c,const Pose& p,Canvas& canvas){
    const Fitted& f=c.fitted;const auto part=[&](int number){canvas.part(number,p);};
    part(0);part(78);part(17);
    part(kNormal.nose+f.front_spoiler);part(kNormal.mirrors+f.mirrors);part(kNormal.bonnet+f.bonnet);
    part(kNormal.skirts+f.side_skirts);part(kNormal.bumper+f.rear_bumper);
    part(c.model==EvoVI&&f.colour==1&&f.rear_wing==0?45:kNormal.wing+f.rear_wing);         // one colour of the Evo VI has its own wing
    for(int i=0;i<212;++i)if(c.replaced[i]==kDrawAnyway)part(i);
    // Lights are parts too: the whole lamp is there twice, dark and lit.
    const int wing_lamp=193+f.rear_wing;
    if(c.lights_on){
        part(3);part(187+f.front_spoiler);
        if(c.braking){part(4);part(wing_lamp);}
        part(79);
    }else{
        part(1);
        if(c.braking){part(2);part(wing_lamp);}
    }
    if(f.stickers&1)part(26);
    if(f.stickers&2)part(27);
    Pose q=p;make_room_for_muffler(q,c);
    canvas.loose_part(kNormal.muffler+f.muffler,q);
}

void draw_wheel(const CarLook& c,const DrawnWheels& w,const Pose& p,Canvas& canvas,int i){
    const bool front=i<2,other_side=i&1;
    const Mount& m=c.mounts[front?kFrontWheel:kRearWheel];
    const float wider=front?c.wider_front:c.wider_rear;
    Pose q=p;
    translate(q,{other_side?-m.position.x-wider:m.position.x+wider,m.position.y+kLift,m.position.z});
    if(front)q.yaw(w.steering);
    turn(q,{m.angles.x,other_side?m.angles.y+180.0f:m.angles.y,m.angles.z});                // the same wheel, turned round
    translate(q,{0,w.height[i],0});
    q.pitch(other_side?-w.rolling[i]:w.rolling[i]);
    canvas.disc_glow(w.brake_glow[i],q);
    canvas.loose_part(52+c.fitted.wheels,q);
}

void draw_moving_parts(const CarLook& c,const DrawnWheels& w,const Pose& p,Canvas& canvas){
    if(!c.mounts)return;
    canvas.number_plate(at_mount(p,c.mounts[kFrontPlate+c.fitted.front_spoiler]));
    canvas.number_plate(at_mount(p,c.mounts[kRearPlate+c.fitted.rear_bumper]));
    if(c.lights.up){
        Pose q=at_mount(p,c.mounts[kLampsUp]);pitch_turns(q,c.lights.angle);
        canvas.loose_part(19,q);
    }else canvas.loose_part(18,at_mount(p,c.mounts[kLampsDown]));
    for(int i=0;i<4;++i)draw_wheel(c,w,p,canvas,i);
    // The calipers move and steer with the wheels but do not roll.
    constexpr int kWheelOf[4]={1,0,3,2};
    for(int i=0;i<4;++i){
        const Mount& m=c.mounts[kCalipers+i];Pose q=p;
        translate(q,{m.position.x,m.position.y+kLift,m.position.z});
        if(i<2)q.yaw(w.steering);
        turn(q,m.angles);
        translate(q,{0,w.height[kWheelOf[i]],0});
        canvas.loose_part(60+i,q);
    }
    for(int i=0;i<3;++i){
        const Mount& m=c.mounts[kLoose+i];Pose q=p;
        translate(q,m.position);turn(q,m.angles);
        canvas.loose_part(199+i,q);
    }
}

void draw_layer(const CarLook& c,const Pose& p,Canvas& canvas,bool second){
    const PartSet& set=second?kSecondLayer:kFirstLayer;const Fitted& f=c.fitted;const auto part=[&](int number){canvas.part(number,p);};
    // A slip: the second layer looks at the light switch, not at the lamps, so for a moment it has them up while they are still moving.
    Pose lamps=at_mount(p,c.mounts[(second?c.lights_on:c.lights.up!=0)?kLampsUp:kLampsDown]);pitch_turns(lamps,c.lights.angle);
    canvas.part(second?155:107,lamps);
    part(second?140:80);part(second?141:81);part(second?154:106);
    part(set.nose+f.front_spoiler);part(set.mirrors+f.mirrors);part(set.bonnet+f.bonnet);
    if(c.model==RoadsterNA)part((second?159:111)+(f.bonnet==1));
    part(set.skirts+f.side_skirts);part(set.bumper+f.rear_bumper);part(set.wing+f.rear_wing);
    Pose q=p;make_room_for_muffler(q,c);
    canvas.loose_part(set.muffler+f.muffler,q);
    Pose lower=p;translate(lower,{0,0,-0.003f});
    canvas.loose_part(88+f.mirrors,lower);canvas.loose_part(94+f.mirrors,lower);
}
}   // namespace

void draw_car(const CarLook& c,const DrawnWheels& w,const Pose& place,Canvas& canvas){
    draw_body(c,place,canvas);
    draw_moving_parts(c,w,place,canvas);
    if(c.layers&1)draw_layer(c,place,canvas,false);
    if(c.layers&2)draw_layer(c,place,canvas,true);
}
}   // namespace idas3
