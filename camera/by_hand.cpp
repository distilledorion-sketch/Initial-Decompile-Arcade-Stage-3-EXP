#include "by_hand.h"
#include "turns.h"

namespace idas3 {

constexpr float kTurn=0.05f,kStep=1.0f;

static Vec3 along_the_view(const Vec3& angles,float backwards){
    Pose p({0,0,0});p.yaw(angles.y);p.pitch(angles.x);p.roll(angles.z);
    return p.to_world({0,0,backwards});
}
static Vec3 plus(const Vec3& a,const Vec3& b){return {a.x+b.x,a.y+b.y,a.z+b.z};}

// The first shot button moves *backwards*, the second forwards. In CSampleCamera it is the other way round.
static void steer(CameraPose& wanted,Vec3& place,DeskPanel k){
    if(k.holds(kShot1))place=plus(place,along_the_view(wanted.angles,kStep));
    if(k.holds(kShot2))place=plus(place,along_the_view(wanted.angles,-kStep));
    if(k.holds(kUp))wanted.angles.x+=kTurn;
    if(k.holds(kDown))wanted.angles.x-=kTurn;
    if(k.holds(kLeft))wanted.angles.y+=kTurn;
    if(k.holds(kRight))wanted.angles.y-=kTurn;
}

void update_by_hand(FixedCamera& f,DeskPanel k){
    Camera& c=f.camera;
    steer(c.wanted,c.wanted.position,k);
    c.now.position=c.wanted.position;c.now.angles=c.wanted.angles;
}

void hang_at(HandCamera& c,const Vec3& point){c.point=point;}
void update_by_hand(HandCamera& h,DeskPanel k){
    Camera& c=h.fixed.camera;
    steer(c.wanted,h.away,k);
    if(k.holds(kShot1)&&k.holds(kShot2))h.away={0,0,0};
    c.wanted.position=plus(h.point,h.away);
    c.now.position=c.wanted.position;c.now.angles=c.wanted.angles;
}
void write_place_into_shot(HandCamera& h){
    h.fixed.shot.position=h.fixed.camera.wanted.position;
    h.fixed.shot.angles=h.fixed.camera.wanted.angles;
}

void set_up(SampleCamera& c,int desk){
    c.place=Pose({0,0,0});
    c.turn=128;c.speed={0,0,0};c.desk=desk;c.rolls=0;       // updates_home is not set. It starts with whatever was in the memory
}

// A speed grows by 0.1 per update, or by 0.01 if `slow`, up to 1.
// The camera was to glide to a stop: without a push the speed drops to nine tenths. But everything below 1 counts as standing, so it stops at once.
static void push(float& speed,int direction,bool slow){
    constexpr float kFast=10,kSlowly=0.01f,kTop=1;
    if(direction){
        const float force=slow?static_cast<float>(direction):static_cast<float>(direction)*kSlowly;
        speed=std::fma(force,slow?kSlowly:kFast,speed);
        if(std::fabs(speed)>kTop)speed=speed<0?-kTop:kTop;
    }else{
        speed*=0.9f;
        if(std::fabs(speed)<kTop)speed=0;
    }
}

static Vec3 cross(const Vec3& a,const Vec3& b){
    return {std::fma(a.y,b.z,-(a.z*b.y)),std::fma(a.z,b.x,-(a.x*b.z)),std::fma(a.x,b.y,-(a.y*b.x))};
}
Pose upright(const Vec3& back,const Vec3& position){
    constexpr float kStraightUp=1.1920929e-7f;
    Pose p(position);
    if(std::fma(back.x,back.x,back.z*back.z)<kStraightUp){                  // looking straight up or down: any side will do
        const float side=back.y<0?-1.0f:1.0f;
        p.right={1,0,0};p.up={0,0,-side};p.ahead={0,side,0};
        return p;
    }
    p.ahead=back;
    p.right=cross({0,1,0},p.ahead);
    p.up=cross(p.ahead,p.right);
    normalize(p.up);normalize(p.ahead);normalize(p.right);
    return p;
}

void update(SampleCamera& c,DeskPanel k,bool slow){
    const bool slides=k.holds(kShot3);
    Pose step({0,0,0});                                     // this update's movement, seen from the camera
    int x=0,y=0,z=0;
    if(slides){
        if(k.holds(kLeft))x=-1;
        if(k.holds(kRight))x=1;
        if(k.holds(kUp))y=1;
        if(k.holds(kDown))y=-1;
    }else{
        if(c.rolls){
            if(k.holds(kLeft))yaw_turns(step,c.turn);
            if(k.holds(kRight))yaw_turns(step,-c.turn);
        }
        if(k.holds(kUp))pitch_turns(step,-c.turn);          // up looks down, as with the stick of an aeroplane
        if(k.holds(kDown))pitch_turns(step,c.turn);
    }
    if(k.holds(kShot1))z=-1;
    if(k.holds(kShot2))z=1;
    push(c.speed.x,x,slow);push(c.speed.y,y,slow);push(c.speed.z,z,slow);
    step.origin=step.to_world(c.speed);

    normalize(c.place.right);normalize(c.place.up);normalize(c.place.ahead);                // many small turns would bend the axes
    if(k.holds(kShot6)&&slides)c.place=upright(c.place.ahead,c.place.origin);
    Pose now=c.place*step;
    if(!c.rolls&&!slides){
        Pose turned({0,0,0});
        turned.origin=c.place.origin;
        if(k.holds(kLeft))yaw_turns(turned,c.turn);
        if(k.holds(kRight))yaw_turns(turned,-c.turn);
        turned.origin=turned.to_world({-c.place.origin.x,-c.place.origin.y,-c.place.origin.z});
        now=turned*now;
    }
    if(k.pressed&kShot6)c.updates_home=0;
    if(k.holds(kShot6)){
        if(c.updates_home==0){now=Pose({0,0,0});c.speed={0,0,0};}           // home is the middle of the world
        ++c.updates_home;
    }
    c.place=now;
}
}   // namespace idas3
