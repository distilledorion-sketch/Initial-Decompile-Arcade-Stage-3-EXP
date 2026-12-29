#include "force_feedback.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr int kMiddle=128;

void pull(WheelMemory& m,int place,WheelMotor& motor){
    if(m.place!=place)motor.pull_towards(place);
    m.place=place;
}
int whole(float x){return static_cast<int>(x);}

// Leaning into a corner pulls the wheel towards one side, by up to 40 steps: the difference between the two front suspensions.
int lean(const PlayerCar& car){
    const bool first=car.suspension[0]>car.suspension[1];
    const float difference=first?car.suspension_ratio[0]-car.suspension_ratio[1]:car.suspension_ratio[1]-car.suspension_ratio[0];
    if(difference<0)return 0;
    const int steps=difference>1?40:whole(difference*40.0f);
    return first?steps:-steps;
}
// Touching a wall jerks the wheel: the deeper, the harder. The even corners are on the car's right. Away from the wall, if a bigger number turns the wheel to the left, see README.md.
int wall_jerk(const PlayerCar& car,int range){
    int steps=whole(car.wall_depth*4.0f*static_cast<float>(range));
    if(car.wall_corner&1)steps=-steps;
    const int limit=car.snow_course?16:24;
    return std::clamp(steps,-limit,limit);
}

int shake_strength(const WheelInput& in){
    constexpr int kRumbleSurface=4;                         // the painted strips across the road, code 20 (road/README.md). Points 0 and 1 are at the tail (contact/README.md)
    constexpr int kLimit=47;
    const PlayerCar& car=in.car;const Drivetrain& engine=in.engine;
    const float wall=std::fabs(car.wall_push_x)+std::fabs(car.wall_push_z);
    const float other_car=std::fabs(car.car_push_x)+std::fabs(car.car_push_z);
    float shake=std::fma(wall,80.0f,other_car);
    shake+=car.speed_ratio+engine.rpm/in.rev_limit;         // at most 2: hardly anything
    // The original has two more surfaces here, code 1 and the gutters, and then multiplies them by zero.
    if(!car.snow_course&&((car.surface[0]&15)==kRumbleSurface||(car.surface[1]&15)==kRumbleSurface))shake+=car.speed_ratio*35.0f;
    const bool akina=in.course_direction==6||in.course_direction==7;
    if(akina&&car.gutter_countdown)shake+=80.0f*car.speed_ratio;
    if(engine.gear!=engine.previous_gear&&car.speed_ratio>0.01f)shake+=engine.tachometer_ratio*60.0f;       // the kick of a gear change
    return shake<kLimit?whole(shake):kLimit;
}
}   // namespace

void hold_wheel(WheelMemory& m,int raw_steering,int steering_center,WheelMotor& motor){
    const int soft_start=m.updates/2;
    int place=raw_steering+kMiddle-steering_center;
    place=std::clamp(place,kMiddle-soft_start,kMiddle+soft_start);
    pull(m,std::clamp(place,kMiddle-48,kMiddle+48),motor);
    if(m.updates<=255)++m.updates;
}

void update_wheel(WheelMemory& m,const WheelInput& in,const WheelSettings& settings,const WheelTables& t,WheelMotor& motor){
    const PlayerCar& car=in.car;
    if(m.updates<=255)++m.updates;
    const int car_range=t.range_by_car[in.car_number]+t.range_by_weight[settings.weight];

    // The number grows with the steering, on the same side as in hold_wheel (steering is the wheel's angle with the sign turned round). The more the tyres slide, the less the wheel wants back to the middle.
    int place=car.touched_wall&&car.wall_corner>=0&&car.wall_corner<=3?wall_jerk(car,car_range):lean(car);
    const float against=car.steering*100.0f;
    place+=kMiddle-whole((against+against)*(1.0f-car.slip));

    // How far from the middle that place may be. Rain, snow and oil make the wheel light. So does accelerating, because the front lifts;
    // braking makes it heavy.
    int range=std::clamp(car_range+t.range_by_power[settings.power],1,127);
    if(car.raining)range=whole(static_cast<float>(range)/1.5f);
    if(car.snow_course)range=whole(static_cast<float>(range)*0.5f);
    if(car.on_oil)range=range/2/2;
    const float lighter=static_cast<float>(whole(static_cast<float>(range)*0.9f))*(car.acceleration_feel+1.0f)*0.5f;
    range=std::clamp(range-whole(lighter),1,127);
    place=std::clamp(place,kMiddle-range,kMiddle+range);
    const int soft_start=m.updates/2;                       // two seconds to full range
    pull(m,std::clamp(place,kMiddle-soft_start,kMiddle+soft_start),motor);

    // How hard: falls with the square of the slide.
    const float grip=1.0f-car.slip;
    int strength=whole(t.strength_by_power[settings.power]*grip*grip*t.strength_by_weight[settings.weight]);
    if(car.snow_course)strength/=2;
    if(car.on_oil)strength=strength/2/2;
    if(car.controls_cut)strength=90;
    strength=std::clamp(strength,1,120);
    if(m.strength!=strength)motor.strength(strength);
    m.strength=strength;

    const int shake=shake_strength(in);
    if(shake!=0){motor.shake(63,shake);m.shaking=1;}
    else if(m.shaking==1){motor.shake(0,0);m.shaking=0;}
}
}   // namespace idas3
