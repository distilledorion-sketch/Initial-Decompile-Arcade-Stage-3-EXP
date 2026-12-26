// The rival, one update at a time. Original routine: 0C15B0A0 (2,977 instructions).
//
// The short version of how the rival drives:
//
//   It does not play by the player's rules. There is no engine, gearbox, steering wheel, grip or drift. The rival is
//   carried along a recorded line at a recorded speed: every course has a list of points about ten metres apart, and a
//   speed in km/h for each one.
//
//   What makes opponents different is a handful of multipliers on that speed, plus a few hand-placed corner rules for
//   Takumi and Kai. Get too far ahead of the player and it slows to 70% of the recorded speed; fall too far behind and
//   it goes at 120%, with all the other multipliers ignored.
//
//   Two directions are steered separately. `travel` aims at the next point of the line and decides where the car goes.
//   `facing` aims one point further and only decides how the body is turned. The gap between them is the drift you see.
//
// After that the wheels are put on the road, and the body leans and pitches to suit. None of it feeds back into speed.
#include "rival.h"
#include "../driving/driving.h"
#include "../driving/game_math.h"

namespace idas3 {
namespace {

constexpr float kUpdatesPerSecond=60.0f;
constexpr float kMsToKmh=3.6f;
constexpr float kWheelCircumference=0.6f*kPi;        // metres, for a radius of 0.3
constexpr float kDegrees120=2.09439516f;
constexpr float kDegrees157_5=2.74889374f;

// ---- Where on the line? ---------------------------------------------------------------------------------------------

// Search 128 points, starting 64 behind the last known one, so a hairpin that doubles back cannot confuse it.
void find_line_point(RivalDriving& d){
    RivalCar& car=d.car;
    const int last=d.tables.course_length[d.settings.course_direction].last_point;
    int point=car.line_point-64;
    if(point<0)point+=last;
    int nearest_point=0;float nearest=100000000.0f;         // squared distance
    for(int i=0;i<128;++i,++point){
        if(point>last)point=0;
        const float dx=d.settings.line[point].x-car.position.x,dz=d.settings.line[point].z-car.position.z;
        const float distance=std::fma(dx,dx,dz*dz);
        if(distance<nearest){nearest=distance;nearest_point=point;}
    }
    if(nearest_point==last){nearest_point=0;car.reached_end=1;}
    car.line_point=nearest_point;
}

// The rubber band. Distances are counted in line points between the rival and the player.
void choose_pace(RivalDriving& d){
    const PaceWindow& window=d.tables.windows[d.settings.opponent];
    const int lead=d.car.line_point-d.player.course_point;
    if(lead<window.ahead&&lead>window.behind)d.car.pace=Pace::Normal;
    else d.car.pace=lead<0?Pace::CatchUp:Pace::Wait;
}

// Compare the direction to the next point with the direction to the one ten further on.
void measure_bend(RivalDriving& d){
    RivalCar& car=d.car;
    const Vec3& next=d.settings.line[car.line_point+1];
    const Vec3& later=d.settings.line[car.line_point+11];
    const float near=heading_of(next.x-car.position.x,next.z-car.position.z);
    const float far=heading_of(later.x-car.position.x,later.z-car.position.z);
    car.bend=std::fabs(wrap_angle(near-far))/kDegrees120;
}

// ---- How fast? ------------------------------------------------------------------------------------------------------

float opponent_strength(const RivalDriving& d){
    const RivalSettings& s=d.settings;
    float strength=d.tables.tuning[s.opponent].pace*d.tables.difficulty_pace[s.difficulty&15];
    if(s.opponent==kBuntaChallenge){
        // Bunta gets harder in 15 steps, counted separately for every course.
        const int level=s.bunta_levels[d.tables.bunta_level_slot[s.course_direction]]&15;
        const float easiest=d.tables.bunta_easiest[s.course_direction],hardest=d.tables.bunta_hardest[s.course_direction];
        strength=static_cast<float>(level)*(hardest-easiest)/15.0f+easiest;
    }
    if(d.player.raining)strength*=0.97f;
    if(d.player.snow_course)strength*=0.93f;
    return strength;
}

float target_speed(const RivalDriving& d){
    const RivalSettings& s=d.settings;const int point=d.car.line_point;
    float speed=static_cast<float>(d.tables.line_speed_kmh[s.course_direction][point]);
    if(d.car.pace==Pace::Wait)return speed*0.7f;
    if(d.car.pace==Pace::CatchUp)return speed*1.2f;

    // 13 seconds, but they run from the moment the cars are on the grid. At GO 481 updates are gone, 5 seconds are left.
    if(d.race_updates<=779)speed*=d.tables.tuning[s.opponent].early_pace;
    for(const PaceSection& section:d.tables.sections[s.opponent])
        if(point>section.after&&point<section.before)speed*=section.pace;
    speed*=opponent_strength(d);
    return speed*d.tables.past_results_pace[s.past_results&15];
}

void change_speed(RivalDriving& d,float target){
    RivalCar& car=d.car;
    // A third of the way there each update, but never more than 1 km/h: 0 to 100 takes at least 1.7 seconds.
    const float step=clamp((target-car.speed)/3.0f,-1.0f,1.0f);
    car.speed+=step;

    // Brake lights are only a comparison with a threshold. While they are on, the exhaust backfires one update in
    // four or so: whenever the whole km/h is a multiple of four.
    d.shown.lights&=~(kBrakeLights|kBackfire);
    if(step<d.tables.tuning[d.settings.opponent].brake_light_step){
        d.shown.lights|=kBrakeLights;
        if((static_cast<int>(car.speed)&3)==0)d.shown.lights|=kBackfire;
    }

    // Once the player's controls are taken away the race is over, and the rival simply matches the player's speed.
    if(d.player.controls_cut)car.speed=d.player.speed_ratio*d.player.top_speed_kmh;

    if(!(car.speed>0))car.speed=0;
    if(!(d.player_shown.flags&kRaceStarted))car.speed=0;
    // Myogi and Usui (0 to 3) are circuits. Everywhere else the rival stops dead at the end of its line.
    if(d.settings.course_direction>3&&car.reached_end==1)car.speed=0;
    car.speed_ratio=car.speed/200.0f;
}

// ---- Which way? -----------------------------------------------------------------------------------------------------

struct Aim {int travel_ahead,body_ahead;float softness;};   // points to look ahead; bigger softness = lazier turn

// Everyone drives the same way except in corners somebody chose by hand.
Aim choose_aim(const RivalDriving& d){
    const int point=d.car.line_point;
    const auto between=[point](int first,int last){return point>=first&&point<=last;};
    Aim aim{1,2,80.0f};
    switch(d.settings.opponent){
    case kKaiIrohazaka:                                     // cuts two corners with both car and body: across the closed ground, 3.4 seconds faster
        if(between(315,320)||between(342,360))aim={2,3,80.0f};
        break;
    case kTakumiAkina:                                      // six corners on Akina, each with its own turning strength: they put his inner wheels in the gutter
        if(between(30,40))aim={2,2,68.0f};
        if(between(110,120))aim={2,2,60.0f};
        if(between(260,285))aim={2,2,70.0f};
        if(between(330,340))aim={2,2,80.0f};
        if(between(495,535))aim={2,2,140.0f};
        if(between(720,735))aim={2,2,75.0f};
        break;
    default:
        if(d.settings.opponent>=kNobuhiko&&d.settings.opponent<=kWataru)aim.softness=95.0f;   // the three on Shomaru
    }
    return aim;
}

// Both directions are steered like a damped spring: push the turn rate towards the target, turn, keep part of the rate.
void turn_travel(RivalDriving& d,const Aim& aim){
    RivalCar& car=d.car;
    const Vec3& target=d.settings.line[car.line_point+aim.travel_ahead];
    const float wanted=heading_of(target.x-car.position.x,target.z-car.position.z);
    car.travel_turn_rate+=wrap_angle(wanted-car.travel)/aim.softness;
    car.travel+=car.travel_turn_rate;
    car.travel_turn_rate*=0.85f;
}

void turn_body(RivalDriving& d,const Aim& aim){
    RivalCar& car=d.car;
    const Vec3& target=d.settings.line[car.line_point+aim.body_ahead];
    // Measured backwards, from the target to the car, because the car models face the other way.
    const float wanted=heading_of(car.position.x-target.x,car.position.z-target.z);
    car.turn_step=wrap_angle(wanted-car.facing)/110.0f;
    if(car.speed==0)car.turn_step=car.turn_rate=0;
    car.turn_rate+=car.turn_step;
    car.facing+=car.turn_rate;
    car.turn_rate*=car.speed>60.0f?0.95f:0.9f;
    car.travel=wrap_angle(car.travel);
    car.facing=wrap_angle(car.facing);
}

int effect_strength(float excess,float scale){return excess>0?clamp(static_cast<int>(excess*scale),0,255):0;}

// Tyre smoke and marks do not come from sliding. They appear wherever the line bends sharply enough.
void show_tyre_effects(RivalDriving& d){
    const int smoke=effect_strength(d.car.bend-0.8f,1275.0f),marks=effect_strength(d.car.bend-0.85f,1700.0f);
    for(int i=0;i<2;++i){
        d.shown.brake_effect_a[i]=d.shown.brake_effect_b[i]=0;
        d.shown.slip_effect_a[i]=static_cast<std::uint8_t>(smoke);
        d.shown.slip_effect_b[i]=static_cast<std::uint8_t>(marks);
    }
}

// The drift angle that is shown, smoothed, with a small sway that grows with speed.
void update_slide(RivalDriving& d){
    RivalCar& car=d.car;
    float angle=car.travel-car.facing;
    // The two directions are normally half a turn apart. Close to that, the sign is flipped. More than 22.5 degrees
    // away from it, it is not, so a very large drift is shown leaning the opposite way (?: possibly a mistake).
    if(std::fabs(angle)>kDegrees157_5)angle=-angle;

    car.wobble_phase=std::fma(car.slide,0.08f,car.wobble_phase);
    const float behind=angle-car.slide;
    const float wobble=game_sin(car.wobble_phase)*car.slide*0.04f*car.speed/200.0f;
    car.slide=wrap_angle(std::fma(wrap_angle(behind+wobble),0.07f,car.slide));
}

// ---- Move -----------------------------------------------------------------------------------------------------------

void move(RivalDriving& d){
    RivalCar& car=d.car;
    const float distance=car.speed/kUpdatesPerSecond/kMsToKmh;      // metres this update
    const float step_x=game_sin(car.travel)*distance,step_z=game_cos(car.travel)*distance;
    car.movement.x=car.wall_push_x+step_x+car.car_push_x;
    car.movement.z=car.wall_push_z+step_z+car.car_push_z;
    car.position.x+=car.movement.x;
    car.position.z+=car.movement.z;
    car.previous_drive_step=car.drive_step;
    car.drive_step={step_x,0,step_z};
}

// Wheels roll one turn per 1.885 m, right for the 0.3 m radius, but the distance is divided by 3.6 twice. They turn
// 3.6 times too slowly, exactly like the player's. The rear pair is 0.1% faster.
void roll_wheels(RivalDriving& d){
    for(int i=0;i<4;++i){
        const float divisor=i<2?777.6f:776.6f;
        const int step=static_cast<int>(d.car.speed/divisor*65536.0f/kWheelCircumference);
        d.car.wheel_turns[i]=(d.car.wheel_turns[i]+step)&0xffff;
        d.shown.wheel_angle[i]=turns_to_radians(d.car.wheel_turns[i]);
    }
}

// If the car has lost the road, or is more than 2 m off, put it back at the height recorded in the line.
void recover_height(RivalDriving& d){
    const float line_height=d.settings.line[d.car.line_point].y;
    if(std::fabs(d.car.position.y-line_height)>2.0f||d.last_probe_found!=1)
        d.car.position.y=d.shown.position.y=line_height;
}

// ---- Sit on the road ------------------------------------------------------------------------------------------------

using Wheels=Vec3[4];

void find_road_under_wheels(RivalDriving& d,Wheels& wheel){
    RivalCar& car=d.car;const CarShape& shape=d.tables.shapes[d.settings.car_model];
    // Only the direction matters here. Pitch and roll are deliberately left out, so they cannot feed on themselves.
    Pose pose(car.position);
    pose.yaw(car.facing);
    const float y=-shape.front_wheel_radius-shape.clearance;
    const Wheels local={{shape.front_half_track,y,shape.front_axle},{-shape.front_half_track,y,shape.front_axle},
        {shape.rear_half_track,y,-shape.rear_axle},{-shape.rear_half_track,y,-shape.rear_axle}};
    for(int i=0;i<4;++i){
        wheel[i]=pose.to_world(local[i]);
        RoadProbe& probe=d.probes[i];
        probe.previous_position=probe.position;
        probe.position=wheel[i];
        d.last_probe_found=probe_road(d.road,probe);
        d.shown.surface[i]=static_cast<std::uint8_t>(probe.surface);
        wheel[i].y-=probe.distance;                         // from here on, the point on the road itself
        car.road[i]=car.previous_road[i]={probe.normal.x,wheel[i].y,probe.normal.z};
        car.unknown_540[i].y=clamp(car.unknown_540[i].y,-0.5f,0.5f);
        d.shown.wheel_height[i]=wheel[i].y+d.shown.suspension[i];       // last update's suspension
    }
    ++car.updates;
}

// Weight transfer, for looks: accelerating pushes the wheels behind the centre one way and those in front the other.
void move_suspension(RivalDriving& d,const Wheels& wheel){
    RivalCar& car=d.car;const Vec3 centre=d.shown.position;         // still the position published last update
    car.drive_change={car.drive_step.x-car.previous_drive_step.x,car.drive_step.y-car.previous_drive_step.y,
        car.drive_step.z-car.previous_drive_step.z};
    for(int i=0;i<4;++i){
        car.wheel_arm[i]={wheel[i].x-centre.x,wheel[i].y-centre.y,wheel[i].z-centre.z};
        const float target=clamp(dot(car.drive_change,car.wheel_arm[i])*30.0f,i<2?-0.02f:-0.1f,0.1f);
        const float step=clamp((target-car.weight_shift[i])*0.01f,-0.008f,0.008f);
        car.weight_shift[i]+=step;
        car.weight_shift_step[i]=step*0.75f;                  // stored, but replaced before anything uses it
        car.suspension[i]=d.shown.suspension[i]=clamp(car.weight_shift[i],-0.07f,0.07f);
        car.suspension_ratio[i]=car.suspension[i]/0.07f;
    }
}

float slope_angle(float rise,float length){return turns_to_radians(arcsine_turns(rise/length));}

void lean_body(RivalDriving& d,const Wheels& wheel){
    RivalCar& car=d.car;const CarShape& shape=d.tables.shapes[d.settings.car_model];
    const float* const lift=d.shown.suspension;
    car.wall_push_x=car.wall_push_z=car.car_push_x=car.car_push_z=0;    // used up

    const float height=(wheel[0].y+wheel[1].y+wheel[2].y+wheel[3].y)*0.25f;
    car.movement.y=height-car.position.y;
    car.position.y=height;

    const float front=wheel[0].y+lift[0]+wheel[1].y+lift[1],rear=wheel[2].y+lift[2]+wheel[3].y+lift[3];
    const float one_side=wheel[0].y+lift[0]+wheel[2].y+lift[2],other_side=wheel[1].y+lift[1]+wheel[3].y+lift[3];
    const float pitch=slope_angle((rear-front)*0.5f,shape.front_axle+shape.rear_axle);
    const float roll=slope_angle((one_side-other_side)*0.5f,shape.front_half_track+shape.rear_half_track);

    // Two springs again, but they are not the same. Pitch adds its rate to the angle, as it should. Roll is set TO its
    // rate, so the body can never hold a lean properly. It looks like a missing "+" in the original.
    car.pitch_rate=std::fma(wrap_angle(pitch-car.pitch)*0.5f,0.5f,car.pitch_rate);
    car.pitch=wrap_angle(car.pitch+car.pitch_rate);
    car.pitch_rate*=0.91f;
    car.roll_rate=std::fma(wrap_angle(roll-car.roll)*0.5f,0.5f,car.roll_rate);
    car.roll=wrap_angle(car.roll_rate);
    car.roll_rate*=0.91f;
}

void show_car(RivalDriving& d){
    const RivalCar& car=d.car;CarSnapshot& shown=d.shown;
    shown.position=car.position;
    shown.pitch=car.pitch;shown.facing=car.facing;shown.roll=car.roll;
    shown.movement=car.movement;
    shown.front_wheels=car.slide+kPi;                               // takes out the half turn between travel and facing
}
}   // namespace

void update_rival(RivalDriving& d){
    ++d.race_updates;                                       // counts even when there is no rival
    if(!d.car.active)return;
    d.car.line=0;

    find_line_point(d);
    choose_pace(d);
    measure_bend(d);
    change_speed(d,target_speed(d));

    const Aim aim=choose_aim(d);
    turn_travel(d,aim);
    turn_body(d,aim);
    show_tyre_effects(d);
    update_slide(d);

    move(d);
    roll_wheels(d);
    recover_height(d);

    Wheels wheel;
    find_road_under_wheels(d,wheel);
    move_suspension(d,wheel);
    lean_body(d,wheel);
    show_car(d);
    // The original ends by checking 21 results for NaN or infinity, but what it does about them has been compiled out.
}
}   // namespace idas3
