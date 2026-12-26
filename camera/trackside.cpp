#include "trackside.h"
#include "turns.h"

namespace idas3 {
namespace {
Vec3 minus(const Vec3& a,const Vec3& b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
float length(const Vec3& v){return std::sqrt(dot(v,v));}
float distance(const Vec3& a,const Vec3& b){return length(minus(a,b));}

// 0C1F9500, 65,536 to a turn
int arccosine(float c){return std::fabs(c)>1?(c>0?0:kHalfTurn):(kQuarterTurn-arcsine_turns(c))&0xffff;}

void set_flag(Camera& c,std::uint32_t flag,bool on){c.flags=(c.flags&~flag)|(on?flag:0);}
void start_from_wanted(Camera& c){c.now=c.wanted;c.before=c.wanted;}
Vec3 smoothed_target(TrackCamera& t,Random& random){
    Camera& c=t.camera;
    return c.flags&kShakes?shake_step(c.wanted.target,c.before.target,c.target_velocity,t.shake,random):blend(c,c.wanted.target,c.before.target);
}
}   // namespace

// ---- Follows a point on the car ------------------------------------------------------------------------------------------------------

Vec3 looked_at(const TrackCamera& c,const FollowedCar& car){return car.place.to_world(c.offset);}

namespace {
void want(TrackCamera& t){
    Camera& c=t.camera;const TrackShot& shot=t.shot;
    c.wanted.position=shot.position;c.wanted.angles=shot.angles;c.wanted.smoothing=shot.smoothing;c.wanted.zoom=1;c.wanted.field_of_view=shot.field_of_view;
    t.offset=shot.offset;
}
}   // namespace
void set_up(TrackCamera& t,const TrackShot& shot,const Vec3& target){
    t.shot=shot;t.shake=shot.shake;want(t);
    set_flag(t.camera,kSmoothJoint,shot.smooth_joint);set_flag(t.camera,kShakes,shot.shakes);
    t.car_in_view=0;
    t.camera.wanted.target=target;start_from_wanted(t.camera);
}
void cut_to_wanted(TrackCamera& t,const Vec3& target){want(t);t.camera.wanted.target=target;cut_to_wanted(t.camera);}

void update(TrackCamera& t,const Vec3& target,Random& random){
    Camera& c=t.camera;c.wanted.target=target;
    const Vec3 aim=smoothed_target(t,random),position=c.now.position;
    const Vec3 old_look=minus(c.before.target,c.before.position),look=minus(aim,position);
    const float old_length=length(old_look),new_length=length(look);
    const float together=old_length>0&&new_length>0?dot(old_look,look)/old_length/new_length:1;     // cosine of the turn
    if(cosine_of_turns(t.fastest_turn)>std::fabs(together)){
        // Too fast: aim at the point between the old target and the new one that is exactly the fastest turn away.
        const int turn=arccosine(std::fabs(together));
        const float share=1.0f/(new_length*sine_of_turns(turn-t.fastest_turn)/(old_length*sine_of_turns(t.fastest_turn))+1.0f),rest=1.0f-share;
        const Vec3& old=c.before.target;
        c.now.target={std::fma(share,aim.x,old.x*rest),std::fma(share,aim.y,old.y*rest),std::fma(share,aim.z,rest*old.z)};
    }else c.now.target=aim;
    t.car_in_view=together>cosine_of_turns(static_cast<std::int32_t>(c.now.field_of_view*65536.0f/(2*kPi)+0.5f));
    c.now.position=position;
}

// ---- Keeps the car's size ------------------------------------------------------------------------------------------------------------

namespace {
float angle_of(float size,const Vec3& target,const Vec3& position){
    return static_cast<float>(heading_turns(size,distance(target,position)))*(2*kPi)*(1.0f/65536.0f);
}
}   // namespace
void set_up(SizeFixCamera& c,const SizeFixShot& shot,const Vec3& target){c.shot=shot;set_up(c.track,shot.track,target);c.size=shot.size;}
void update(SizeFixCamera& f,const Vec3& target,Random& random){
    Camera& c=f.track.camera;
    const float angle=angle_of(f.size,c.now.target,c.now.position);
    c.wanted.field_of_view=angle;
    if(!(c.flags&kGliding))c.now.field_of_view=((angle+angle)-c.keep*c.before.field_of_view)*c.weight;
    update(f.track,target,random);
}
void cut_to_wanted(SizeFixCamera& f,const Vec3& target){
    Camera& c=f.track.camera;
    cut_to_wanted(f.track,target);
    c.wanted.field_of_view=angle_of(f.size,c.wanted.target,c.wanted.position);
    start_from_wanted(c);
}

// ---- Two cars ------------------------------------------------------------------------------------------------------------------------

bool other_car_is_nearer(const HomingCamera& h,const FollowedCar& other){
    const CameraPose& c=h.fix.track.camera.wanted;
    return distance(c.position,c.target)>distance(c.position,other.place.to_world(h.shot.track.offset));
}

Framing frame_two_cars(const OneFrameCamera& f,const FollowedCar& followed,const FollowedCar& other,const Pose& world_to_camera){
    const Vec3 &offset=f.shot.fix.track.offset,&position=f.fix.track.camera.wanted.position;
    const Vec3 a=followed.place.to_world(offset),b=other.place.to_world(offset);
    const float smallest=f.shot.fix.size;
    if(f.shot.closest_together>distance(a,b)){
        // Both: aim halfway, and show as many metres as they are apart in the picture, sideways or up and down.
        const Vec3 p=world_to_camera.to_world(a),q=world_to_camera.to_world(b);
        const float wide=std::fabs(p.x-q.x),high=std::fabs(p.y-q.y),apart=high>wide?high:wide;
        return {{(a.x+b.x)*0.5f,(a.y+b.y)*0.5f,(a.z+b.z)*0.5f},apart>smallest?apart:smallest,false};
    }
    const bool change=distance(position,a)>distance(position,b);
    return {(change?other:followed).place.to_world(f.fix.track.offset),smallest,change};
}

// ---- Slides along a line -------------------------------------------------------------------------------------------------------------

void set_up(RailCamera& r,const RailTrackShot& shot,const Vec3& target){
    r.shot=shot;r.updates_left=shot.updates;
    set_up(r.track,shot.track,target);
    r.step={0,0,0};r.limit=length(shot.direction);
}
void update(RailCamera& r,const Vec3& target,Random& random,bool attract_mode){
    slide(r.track.camera.now.position,r.step,r.shot.direction,r.limit,r.updates_left,attract_mode);
    update(r.track,target,random);
}
void cut_to_wanted(RailCamera& r,const Vec3& target){cut_to_wanted(r.track,target);r.updates_left=r.shot.updates;r.step={0,0,0};}
void glide_from(RailCamera& r){r.updates_left=r.shot.updates;r.track.camera.now=r.track.camera.wanted;r.step={0,0,0};}

// ---- On a car ------------------------------------------------------------------------------------------------------------------------

void set_up(LoadCarCamera& c,const LoadCarShot& shot,const Vec3& target){c.shot=shot;set_up(c.track,shot.track,target);}
void update(LoadCarCamera& l,const FollowedCar& car,Random& random){
    Camera& c=l.track.camera;
    c.wanted.target=looked_at(l.track,car);
    c.now.target=smoothed_target(l.track,random);
    c.now.position=car.place.to_world(l.shot.position_offset);
    l.track.car_in_view=1;
}

void set_up(CarToCarCamera& t,const CarToCarShot& shot,const FollowedCar& first,const FollowedCar& second){
    Camera& c=t.camera;t.shot=shot;
    c.wanted.position=first.place.to_world(shot.first_offset);
    c.wanted.target=second.place.to_world(shot.first_offset);                // a slip: the update below uses the second offset
    c.wanted.field_of_view=shot.field_of_view;c.wanted.smoothing=0;c.wanted.zoom=1;
    set_flag(c,kSmoothJoint,shot.smooth_joint);set_flag(c,kShakes,shot.shakes);
    start_from_wanted(c);
}
void update(CarToCarCamera& t,const FollowedCar& first,const FollowedCar& second){
    t.camera.now.position=first.place.to_world(t.shot.first_offset);
    t.camera.now.target=second.place.to_world(t.shot.second_offset);
}

// ---- Stands at a part of the distance ------------------------------------------------------------------------------------------------

namespace {
Vec3 part_of_the_way(const CameraPose& p){
    const auto one=[&](float from,float to){return from+(to-from)/p.zoom;};
    return {one(p.target.x,p.position.x),one(p.target.y,p.position.y),one(p.target.z,p.position.z)};
}
Vec3 zoomed_position(const ZoomCamera& z){                  // 0C09F340: two updates averaged, then the usual smoothing
    const Camera& c=z.camera;
    const Vec3 to=part_of_the_way(c.wanted),from=part_of_the_way(c.before);
    const float weight=1.0f/(z.smoothing+1.0f),keep=1.0f-z.smoothing;
    const auto one=[&](float a,float b,float position){return ((a+b)-position*keep)*weight;};
    return {one(from.x,to.x,c.before.position.x),one(from.y,to.y,c.before.position.y),one(from.z,to.z,c.before.position.z)};
}
void look_at_car(ZoomCamera& z,const FollowedCar& car){z.camera.wanted.target=car.place.to_world(z.shot.offset);}
void update_target(ZoomCamera& z,const FollowedCar& car){
    look_at_car(z,car);z.camera.now.target=blend(z.camera,z.camera.wanted.target,z.camera.before.target);
}
}   // namespace

void set_up(ZoomCamera& z,const ZoomShot& shot,const FollowedCar& car){z.shot=shot;
    Camera& c=z.camera;
    z.first_smoothing=shot.smoothing;z.first_zoom=shot.zoom;
    c.wanted.position=shot.position;c.wanted.zoom=shot.zoom;c.wanted.field_of_view=shot.field_of_view;
    look_at_car(z,car);start_from_wanted(c);glide_from(z);
}
void update(ZoomCamera& z,const FollowedCar& car){update_target(z,car);z.camera.now.position=zoomed_position(z);}
void cut_to_wanted(ZoomCamera& z,const FollowedCar& car){const ZoomShot shot=z.shot;set_up(z,shot,car);}
void glide_from(ZoomCamera& z){z.smoothing=z.first_smoothing;for(auto& u:z.unknown_260)u=0;}

void set_up(ZoomSizeCamera& z,const ZoomSizeShot& shot,const FollowedCar& car){z.shot=shot;z.size=shot.size;set_up(z.zoom,shot.zoom,car);}
void update(ZoomSizeCamera& z,const FollowedCar& car){
    Camera& c=z.zoom.camera;
    update_target(z.zoom,car);
    c.wanted.zoom=distance(c.wanted.target,c.wanted.position)/z.size;       // so it ends up `size` metres from the car
    c.now.position=zoomed_position(z.zoom);
}
}   // namespace idas3
