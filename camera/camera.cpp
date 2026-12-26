#include "camera.h"
#include "turns.h"
#include <algorithm>

namespace idas3 {
namespace {

Vec3 plus(const Vec3& a,const Vec3& b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
float length(const Vec3& v){return std::sqrt(dot(v,v));}
float distance(const Vec3& a,const Vec3& b){return length({a.x-b.x,a.y-b.y,a.z-b.z});}
Vec3 with_length(const Vec3& direction,float wanted){       // 0C1F6C40
    const float scale=wanted*static_cast<float>(1.0/std::sqrt(double(dot(direction,direction))));
    return {direction.x*scale,direction.y*scale,direction.z*scale};
}
Vec3 cross(const Vec3& a,const Vec3& b){                    // 0C1F6BC0
    return {std::fma(a.y,b.z,-(a.z*b.y)),std::fma(a.z,b.x,-(a.x*b.z)),std::fma(a.x,b.y,-(a.y*b.x))};
}
Pose looking_at(const Vec3& position,const Vec3& target){   // 0C1565A0
    const Vec3 back{position.x-target.x,position.y-target.y,position.z-target.z};
    const float inverse=1.0f/std::sqrt(std::fma(back.y,back.y,std::fma(back.x,back.x,back.z*back.z)));
    Pose p(position);
    p.ahead={back.x*inverse,back.y*inverse,back.z*inverse};
    p.right={back.z,0,-back.x};normalize(p.right);
    p.up=cross(p.ahead,p.right);
    return p;
}
const Pose kWorld({0,0,0});

void set_flag(Camera& c,std::uint32_t flag,bool on){c.flags=(c.flags&~flag)|(on?flag:0);}
void start_from_wanted(Camera& c){c.now=c.wanted;c.before=c.wanted;}
}   // namespace

// ---- What all cameras do ------------------------------------------------------------------------------------------------------------

Vec3 blend(const Camera& c,const Vec3& wanted,const Vec3& before){
    const auto one=[&](float to,float from){return ((to+to)-from*c.keep)*c.weight;};
    return {one(wanted.x,before.x),one(wanted.y,before.y),one(wanted.z,before.z)};
}
void take_short_way_round(Camera& c){
    const auto one=[](float& before,float wanted){
        const float difference=before-wanted;
        if(std::fabs(difference)>kPi)before=(difference<0?2*kPi:-2*kPi)+before;
    };
    one(c.before.angles.x,c.wanted.angles.x);one(c.before.angles.y,c.wanted.angles.y);one(c.before.angles.z,c.wanted.angles.z);
}

void begin_update(Camera& c,CameraLens& lens){
    const bool gliding=c.flags&kGliding;
    // While gliding in from another camera the smoothing itself changes smoothly, so the picture never jerks.
    if(gliding)c.now.smoothing=((c.wanted.smoothing+c.wanted.smoothing)-c.before.smoothing*-9.0f)/11.0f;
    c.weight=1.0f/(c.now.smoothing+1.0f);
    c.keep=1.0f-c.now.smoothing;
    if(gliding)c.now.field_of_view=((c.wanted.field_of_view+c.wanted.field_of_view)-c.keep*c.before.field_of_view)*c.weight;
    c.now.unknown_48=((c.wanted.unknown_48+c.wanted.unknown_48)-c.keep*c.before.unknown_48)*c.weight;
    lens.field_of_view=static_cast<std::uint32_t>(static_cast<std::int32_t>(c.now.field_of_view*65536.0f/(2*kPi)+0.5f))&0xffff;
}
Pose place_of(const Camera& c){
    if(!(c.flags&kByAngles))return kWorld*looking_at(c.now.position,c.now.target);
    Pose p(kWorld.to_world(c.now.position));
    p.yaw(c.now.angles.y);p.pitch(c.now.angles.x);p.roll(c.now.angles.z);
    return p;
}
void end_update(Camera& c,const Pose& p,CameraLens& lens){
    int i=0;
    for(const Vec3* column:{&p.right,&p.up,&p.ahead,&p.origin}){            // the + 0 turns -0 into 0, as the hardware does
        for(float v:{column->x,column->y,column->z})lens.matrix[i++]=v+0.0f;
        lens.matrix[i++]=column==&p.origin?1.0f:0.0f;
    }
    c.before=c.now;
}

void stop_shaking(Camera& c){
    c.unknown_212[0]=c.unknown_212[1]=c.unknown_212[2]=0;
    c.unknown_176=c.target_velocity=c.angle_velocity={0,0,0};
    if(c.flags&kGliding)c.before.unknown_48=c.now.unknown_48=0;
}
void glide_from(Camera& c,const Camera& previous){c.flags|=kGliding;c.before=previous.now;}
void cut_to_wanted(Camera& c){c.flags&=~kGliding;start_from_wanted(c);}

Vec3 shake_step(const Vec3& wanted,const Vec3& before,Vec3& velocity,const Shake& s,Random& random){
    const auto pulled=[&](float to,float v){return std::fma(random.next()-0.5f,s.noise,to+v);};
    const float x=pulled(wanted.x,velocity.x),y=pulled(wanted.y,velocity.y),z=pulled(wanted.z,velocity.z);
    const auto one=[&](float to,float from,float v){return std::fma(to-from,s.spring,v)*s.damping;};
    velocity={one(x,before.x,velocity.x),one(y,before.y,velocity.y),one(z,before.z,velocity.z)};
    return plus(before,velocity);
}

// ---- Fixed cameras ------------------------------------------------------------------------------------------------------------------

void set_up(FixedCamera& f,const FixedShot& shot){
    constexpr float kGlideSmoothing=20;                     // about a tenth of the remaining way every update
    Camera& c=f.camera;f.shot=shot;
    c.wanted.position=shot.position;c.wanted.angles=shot.angles;c.wanted.field_of_view=shot.field_of_view;
    Pose p(kWorld.to_world(shot.position));
    p.yaw(shot.angles.y);p.pitch(shot.angles.x);p.roll(shot.angles.z);
    c.wanted.target=p.to_world({0,0,-1});
    set_flag(c,kSmoothJoint,shot.smooth_joint);set_flag(c,kShakes,shot.shakes);c.flags|=kByAngles;
    c.wanted.smoothing=shot.smooth_joint?kGlideSmoothing:1;c.wanted.zoom=1;
    start_from_wanted(c);
}
void update(FixedCamera& f){
    Camera& c=f.camera;
    c.now.position=blend(c,c.wanted.position,c.before.position);
    take_short_way_round(c);
    c.now.angles=blend(c,c.wanted.angles,c.before.angles);
}

void set_up(FixedShakeCamera& c,const FixedShakeShot& shot){
    c.shot=shot;c.shake=shot.shake;c.passing=shot.passing;c.offset=shot.offset;
    set_up(c.fixed,shot.fixed);
    c.car_is_near=0;
}
void update(FixedShakeCamera& f,const FollowedCar* const (&cars)[2],Random& random){
    Camera& c=f.fixed.camera;
    float push=0;bool near=false;
    for(const FollowedCar* car:cars){
        if(!car)continue;
        const float speed=length(car->movement),away=distance(car->place.to_world(f.offset),c.now.position);
        // The push grows with the distance: inside the radius, a car further away shakes the camera more. Probably a slip.
        if(f.passing.radius>away&&speed>f.passing.minimum_speed){push=std::fma(away*speed,f.passing.strength,push);near=true;}
    }
    const bool was_near=f.car_is_near;
    if(near&&!was_near){
        const float limit=f.passing.limit;
        push=push>0?push:0;
        c.angle_velocity.x+=push>limit?limit:push;          // the camera nods
        f.car_is_near=1;
    }
    if(!near)f.car_is_near=0;
    c.now.angles=shake_step(c.wanted.angles,c.before.angles,c.angle_velocity,f.shake,random);
}

// ---- Cameras fixed to the player's car ----------------------------------------------------------------------------------------------

// Bumper: 1 metre up and 1 metre forward, tied to the car. Chase: 1.7 metres up and 4.6 metres behind, a wider lens, and it turns only
// 2/31 of the way per update, so the car swings round in front of it. The VIEW button switches between them.
const RaceShot kBumperView{0,1,0,1.07046854f,1,{0,1,-1},{0,0,0}};
const RaceShot kChaseView{0,1,0,1.23336589f,30,{0,1.7f,4.6f},{0,0,0}};

namespace {
// The position is smoothed as seen from the car and the angles are smoothed on their own. The camera's centre is never smoothed: that is
// why the car stays at the same distance however fast it goes.
void hang_on(Camera& c){
    constexpr float kTeleport=10;                           // metres in one update: the car was put somewhere else
    c.now.position=blend(c,c.wanted.position,c.before.position);
    take_short_way_round(c);
    const Vec3 &from=c.before.target,&to=c.wanted.target;
    if(std::fabs(from.x-to.x)+std::fabs(from.y-to.y)+std::fabs(from.z-to.z)>kTeleport)c.before.angles=c.wanted.angles;
    c.now.target=c.wanted.target;
    c.now.angles=blend(c,c.wanted.angles,c.before.angles);
}
Pose hanging_place(const Camera& c,int yaw=0,const int* pitch=nullptr){
    Pose p(kWorld.to_world(c.now.target));
    p.yaw(c.now.angles.y);if(yaw)yaw_turns(p,yaw);
    p.pitch(c.now.angles.x);if(pitch)pitch_turns(p,*pitch);
    p.roll(c.now.angles.z);
    p.origin=p.to_world(c.now.position);
    return p;
}
}   // namespace

void set_up(RaceCamera& r,const RaceShot& shot,const FollowedCar& car){
    Camera& c=r.camera;r.shot=shot;
    c.wanted.position=shot.position;c.wanted.smoothing=shot.smoothing;c.wanted.field_of_view=shot.field_of_view;c.wanted.zoom=1;
    c.wanted.target=shot.target;c.wanted.angles=car.angles;
    set_flag(c,kSmoothJoint,shot.smooth_joint);set_flag(c,kShakes,shot.shakes);
    start_from_wanted(c);c.unknown_236=2;
}
void update(RaceCamera& r,const FollowedCar& car){
    r.camera.wanted.angles=car.angles;
    r.camera.wanted.target=car.place.to_world({0,0,0});
    hang_on(r.camera);
}
Pose place_of(const RaceCamera& r){return hanging_place(r.camera);}
void cut_to_wanted(RaceCamera& r,const FollowedCar& car){r.camera.wanted.angles=car.angles;cut_to_wanted(r.camera);}

void set_up(CarAroundCamera& c,const CarAroundShot& shot,const FollowedCar& car,bool attract_mode){
    c.shot=shot;set_up(c.race,shot.race,car);
    c.turn=shot.turn;c.first_yaw=c.yaw=shot.first_yaw;
    if(attract_mode){c.climb=shot.climb;c.first_pitch=c.pitch=shot.first_pitch;}
    else{c.climb=0;c.first_pitch=0xffff;c.pitch=0;}
}
void update(CarAroundCamera& c,const FollowedCar& car,bool attract_mode){
    c.yaw+=c.turn;if(attract_mode)c.pitch+=c.climb;
    update(c.race,car);
}
Pose place_of(const CarAroundCamera& c,bool attract_mode){return hanging_place(c.race.camera,c.yaw,attract_mode?&c.pitch:nullptr);}
void cut_to_wanted(CarAroundCamera& c,const FollowedCar& car,bool attract_mode){
    cut_to_wanted(c.race,car);
    c.yaw=c.first_yaw;if(attract_mode)c.pitch=c.first_pitch;
}

// ---- Sliding cameras ----------------------------------------------------------------------------------------------------------------

namespace {
constexpr float kCrawl=0.03f;                               // metres per update: slower than this it simply stops
float acceleration(bool attract_mode){return attract_mode?0.001f:0.010000001f;}
bool slow_down(Vec3& step,const Vec3& direction,float rate,float crawl){
    const float speed=length(step);
    if(!(speed>crawl))return false;
    step=with_length(direction,speed-rate);return true;
}
void speed_up(Vec3& step,const Vec3& direction,float rate,float limit){
    const float speed=length(step);
    if(limit>speed)step=with_length(direction,speed+rate);
}
}   // namespace

void slide(Vec3& position,Vec3& step,const Vec3& direction,float limit,std::int32_t& updates_left,bool attract_mode){
    if(updates_left>0){--updates_left;speed_up(step,direction,acceleration(attract_mode),limit);}
    else if(!slow_down(step,direction,acceleration(attract_mode),kCrawl))return;
    position=plus(position,step);
}
void set_up(RailCamera2& r,const RailShot& shot){
    Camera& c=r.camera;r.shot=shot;
    c.wanted.position=shot.position;c.wanted.target=shot.target;c.wanted.field_of_view=shot.field_of_view;
    c.flags&=~(kSmoothJoint|kByAngles);set_flag(c,kSmoothJoint,shot.smooth_joint);
    start_from_wanted(c);
    r.updates_left=shot.updates;r.step={0,0,0};r.limit=length(shot.direction);
}
void update(RailCamera2& r,bool attract_mode){slide(r.camera.now.position,r.step,r.shot.direction,r.limit,r.updates_left,attract_mode);}

void set_up(CountChangeCamera& c,const CountChangeShot& shot){
    c.shot=shot;c.updates_left=shot.updates;set_up(c.fixed,shot.fixed);
    c.step=c.turn_step={0,0,0};c.limit=length(shot.direction);c.turn_limit=length(shot.turn_direction);
}
void update(CountChangeCamera& c,bool attract_mode){
    constexpr float kTurnRate=0.0002f,kTurnCrawl=0.001f;
    const float rate=acceleration(attract_mode);
    if(c.updates_left>0){
        --c.updates_left;
        speed_up(c.step,c.shot.direction,rate,c.limit);speed_up(c.turn_step,c.shot.turn_direction,kTurnRate,c.turn_limit);
    }else{
        const bool sliding=slow_down(c.step,c.shot.direction,rate,kCrawl),turning=slow_down(c.turn_step,c.shot.turn_direction,kTurnRate,kTurnCrawl);
        if(!sliding&&!turning)return;
    }
    CameraPose& now=c.fixed.camera.now;now.position=plus(now.position,c.step);now.angles=plus(now.angles,c.turn_step);
}
void restart(CountChangeCamera& c){c.updates_left=c.shot.updates;c.fixed.camera.now=c.fixed.camera.wanted;c.step=c.turn_step={0,0,0};}

// ---- Menu cameras -------------------------------------------------------------------------------------------------------------------

void set_up(GarageCamera& g,const GarageShot& shot){
    Camera& c=g.camera;g.shot=shot;
    c.wanted.position=shot.position;c.wanted.target=shot.target;c.wanted.angles=shot.angles;
    c.wanted.smoothing=shot.smoothing;c.wanted.field_of_view=shot.field_of_view;c.wanted.zoom=1;
    set_flag(c,kSmoothJoint,shot.smooth_joint);set_flag(c,kShakes,shot.shakes);
    start_from_wanted(c);c.unknown_236=0;
}
void update(GarageCamera& g){hang_on(g.camera);}
Pose place_of(const GarageCamera& g){return hanging_place(g.camera);}

namespace {
void set_up_turntable(TurntableCamera& t,const TurntableShot& shot){
    Camera& c=t.camera;t.shot=shot;
    c.wanted.position=shot.position;c.wanted.target=shot.target;c.wanted.field_of_view=shot.field_of_view;c.wanted.zoom=1;
    c.flags&=~kByAngles;start_from_wanted(c);c.unknown_236=0;t.phase=0;
}
}   // namespace
void set_up_rotating(TurntableCamera& t,const TurntableShot& shot){set_up_turntable(t,shot);t.turn=shot.pace;}
void set_up_nodding(TurntableCamera& t,const TurntableShot& shot){set_up_turntable(t,shot);}
void update_rotating(TurntableCamera& t){t.phase+=t.turn;}
void update_nodding(TurntableCamera& t){t.phase+=65536/t.shot.pace;}
// The turn comes before the camera's own place, so it is the world that turns about its centre, not the camera on the spot.
Pose place_of_rotating(const TurntableCamera& t){Pose p=kWorld;yaw_turns(p,t.phase);return p*looking_at(t.camera.now.position,t.camera.now.target);}
Pose place_of_nodding(const TurntableCamera& t){
    Pose p=kWorld;pitch_turns(p,static_cast<int>(static_cast<float>(t.shot.swing)*sine_of_turns(t.phase)));
    return p*looking_at(t.camera.now.position,t.camera.now.target);
}
}   // namespace idas3
