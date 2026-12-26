// The player's car, one update at a time. Original routine: 0C15CEC0 (3,042 instructions), plus its helpers.
//
// The short version of how this game drives:
//
//   The car has two directions. `facing` is where the nose points; `travel` is where the car actually goes. Steering
//   turns the nose, travel then swings round to follow it, and the angle between them is the drift.
//
//   There is no tyre force model. Speed only decides how far to move along `travel`. Weight transfer is modelled as
//   "extra turn-in": braking, lifting off, flicking the car from side to side or changing down each earn some extra
//   steering, which is fed in gradually and fades away. Every car has its own numbers for all of this.
//
//   Speed comes from the engine: the accelerator sets a target rpm, rpm climbs towards it at a rate set by the gear,
//   and road speed is pulled half way towards whatever rpm and gear imply. Drag is subtracted afterwards.
//
// The order of the steps matters. Several values are deliberately one update old when they are used; the comments
// say where. Floating-point expressions keep the original's order of operations so results match to the last bit.
#include "driving.h"
#include "game_math.h"
#include <algorithm>

namespace idas3 {
namespace {

constexpr float kKmhToMs=0.278f;
constexpr float kMsToKmh=3.6f;
constexpr float kUpdatesPerSecond=60.0f;
constexpr float kSteeringLock=0.523598790f;      // 30 degrees
constexpr float kIdleRpm=800.0f;

int course_of(const Driving& d){return d.settings.course_direction/2;}
float handling(const Driving& d,const HandlingTable* table){return table[course_of(d)][d.settings.car];}
bool on_myogi(const Driving& d){return d.settings.course_direction==0||d.settings.course_direction==1;}
bool on_akina(const Driving& d){return d.settings.course_direction==6||d.settings.course_direction==7;}

// ---- Controls ------------------------------------------------------------------------------------------------------

// Pedals ignore the first 32 counts past their rest position and reach full travel 107 counts later.
float read_pedal(int raw,int rest){
    const int travel=std::max((raw>>8)-rest-32,0);
    return std::min(static_cast<float>(travel)/107.0f,1.0f);
}

void read_controls(Driving& d){
    const DrivingSettings& s=d.settings;PlayerCar& car=d.car;DrivingWork& work=d.work;

    // Against another player, the car that is behind gets up to 30 km/h more top speed: 0.3 km/h per unit of distance, for up to 100 units.
    float catch_up=0;
    if(s.versus&&!s.boost_off)catch_up=-clamp(s.gap,-100.0f,0.0f)*0.3f;
    car.catching_up=catch_up!=0;
    car.top_speed_kmh=d.tables.top_speed_kmh[s.course_direction][s.car]+d.tables.tune_top_speed_kmh[s.tuning_level]
        +catch_up+work.extra_top_speed_kmh;
    car.unknown_536=0;car.unknown_532=0;

    // Full lock is 80 counts either side of centre. The wheel loses 20% of its effect while the car is jumping.
    const float wheel=static_cast<float>((s.raw_steering>>8)-s.steering_center);
    float steering=(wheel<0?-1.0f:1.0f)*std::min(std::fabs(wheel/80.0f),1.0f);
    if(car.jump_phase)steering*=0.8f;
    steering=-steering;

    const float accelerator=read_pedal(s.hold_accelerator?0:s.raw_accelerator,s.accelerator_rest);
    car.steering_before_clamp=steering;
    work.steering=steering;
    work.accelerator=work.accelerator_input=accelerator;
    work.brake=read_pedal(s.raw_brake,s.brake_rest);
    work.previous_rpm=d.engine.rpm;
}

int effect_strength(float value){return value>0?static_cast<int>(value):0;}

void apply_controls(Driving& d){
    PlayerCar& car=d.car;DrivingWork& work=d.work;
    if(car.controls_cut)work.accelerator=0;

    car.steering=work.steering;
    float power=car.steering*car.steering;
    for(float& signed_power:car.steering_power){signed_power=car.steering<0?-power:power;power*=power;}

    car.accelerator=work.accelerator;
    car.brake=work.brake;
    car.brake_lights=car.brake>0.2f;

    // speed_ratio and slip still hold last update's values here, so these effects trail the car by one update.
    const int braking=effect_strength((car.brake-0.9f)*255.0f*car.speed_ratio);
    for(int i=0;i<2;++i){
        car.brake_effect_a[i]=braking;
        car.slip_effect_a[i]=effect_strength((car.slip-0.1f)*283.0f);
        car.brake_effect_b[i]=car.on_oil?255:braking;
        car.slip_effect_b[i]=car.on_oil?255:effect_strength((car.slip-0.2f)*318.0f);
    }
}

// ---- What the car is doing right now --------------------------------------------------------------------------------

void measure_motion(PlayerCar& car){
    car.steering_change=car.steering-car.previous_steering;
    car.previous_steering=car.steering;

    car.speed_ratio=car.speed/(kKmhToMs*car.top_speed_kmh);
    car.speed_change=car.speed-car.previous_speed;
    car.previous_speed=car.speed;
    const float feel=clamp(car.speed_change*10.0f,-0.5f,0.5f);
    car.acceleration_feel=feel+feel;
}

// Compare the way each contact point is moving with the way it is pointing. The front pair points where it is steered.
void measure_alignment(PlayerCar& car){
    const float steered=wrap_angle(std::fma(car.steering_power[0],kSteeringLock,car.facing));
    car.contact_facing[0]=car.contact_facing[1]=heading_vector(steered);
    car.contact_facing[2]=car.contact_facing[3]=heading_vector(car.facing);
    for(int i=0;i<4;++i){
        car.contact_movement[i].y=1e-10f;        // never zero, so a parked car can still be normalized
        normalize(car.contact_facing[i]);
        normalize(car.contact_movement[i]);
        car.contact_alignment[i]=dot(car.contact_facing[i],car.contact_movement[i]);
    }
    car.front_alignment=car.contact_alignment[0]<0?0:car.contact_alignment[0];
    car.rear_alignment=car.contact_alignment[2]<0?0:car.contact_alignment[2];
}

// Gain three and lose two while braking hard at speed, otherwise just lose two.
void update_brake_glow(PlayerCar& car){
    const bool braking=car.speed_ratio>0.1f&&car.brake>0.3f;
    for(std::int32_t& glow:car.brake_glow)glow=clamp(glow+(braking?3:0)-2,0,255);
}

void read_loads_and_surfaces(PlayerCar& car){
    // Suspension runs from -0.07 to +0.07; map it to 0..1. A falling angle is a right-hand bend, and points 0 and 2 are on the right: this is the inner side.
    const auto load=[](float suspension){return (suspension+0.07f)/0.14f;};
    const bool negative=car.travel_turn_rate<0,positive=car.travel_turn_rate>0;
    car.front_load=load(car.suspension[negative?0:1]);
    car.rear_load=load(car.suspension[negative?2:3]);

    // When the car is not turning at all, both sides read points 1 and 3.
    car.surface_outer_front=car.surface[positive?0:1];
    car.surface_outer_rear=car.surface[positive?2:3];
    car.surface_inner_front=car.surface[negative?0:1];
    car.surface_inner_rear=car.surface[negative?2:3];
}

void update_surface_effects(Driving& d){
    PlayerCar& car=d.car;

    // The gutter run only exists on Akina, and only for the wheels on the inner side of the bend.
    const auto gutter=[](int surface){return (surface&0xf0)==kSurfaceGutterGroup;};
    car.in_gutter=on_akina(d)&&(gutter(car.surface_inner_front)||gutter(car.surface_inner_rear));

    // Oil does nothing in the rain, or against opponents 24, 25 and 31. The course does not draw the stain then either (scenery/course_view.cpp).
    const int opponent=d.settings.opponent;
    car.on_oil=(car.surface_inner_front&0xff)==kSurfaceOil&&!car.raining&&opponent!=24&&opponent!=25&&opponent!=31;
    if(car.on_oil)car.updates_since_oil=1;
    else if(car.updates_since_oil)++car.updates_since_oil;

    // Hitting a wall within two seconds of touching oil is remembered for the end of the race.
    if(car.updates_since_oil>=2&&car.updates_since_oil<120&&std::fabs(car.wall_push_x)+std::fabs(car.wall_push_z)>0.01f)
        d.report.wall_after_oil=1;

    if(car.speed_ratio==0)car.turn_rate=0;       // a stopped car cannot keep rotating
    car.turn_rate=clamp(car.turn_rate,-kPi/4,kPi/4);
}

// Find the nearest point on the racing line, looking only at 128 points around the last one. Searching the whole
// course could jump to another part of the road where a hairpin doubles back. The first of two equal points wins.
void find_course_point(Driving& d){
    PlayerCar& car=d.car;
    const int last=d.tables.course_length[d.settings.course_direction].last_point;
    int point=car.course_point-64;
    if(point<0)point+=last;
    float nearest=100000000.0f;                  // squared distance
    for(int i=0;i<128;++i,++point){
        if(point>last)point=0;
        const float dx=d.settings.racing_line[point].x-car.position.x,dz=d.settings.racing_line[point].z-car.position.z;
        const float distance=std::fma(dx,dx,dz*dz);
        if(distance<nearest){nearest=distance;car.course_point=point;}
    }
    if(car.course_point==last)car.course_point=0;
}

// ---- Steering -------------------------------------------------------------------------------------------------------

// The classic bicycle model: turn rate = steering angle * speed / wheelbase. The rest makes the steering heavier with
// speed: at top speed almost nothing is left, which is why slowing down (or drifting) is the only way round a corner.
float turning_speed(Driving& d){
    const PlayerCar& car=d.car;const CarDimensions& size=d.tables.dimensions[d.settings.car];
    const float ratio=car.speed_ratio;
    const float heavy=1.0f-0.7f*ratio;
    float speed=std::sqrt(std::fma(car.drive_step_x,car.drive_step_x,car.drive_step_z*car.drive_step_z));
    speed*=heavy*heavy;
    speed*=1.0f-0.99f*ratio;
    speed*=std::fma(1.0f-car.accelerator_average,0.2f,1.0f);     // up to 20% sharper off the accelerator
    return speed/(size.front_axle+size.rear_axle);
}

// Weight transfer. Each cause below adds to pending_turn_in, always in the direction the car is already turning and in
// proportion to how fast it is turning, so these exaggerate a turn but never start one.
void earn_turn_in(Driving& d){
    PlayerCar& car=d.car;
    const float turning=car.turn_rate,ratio=car.speed_ratio;
    const float weight_transfer=handling(d,d.tables.weight_transfer);
    const auto earn=[&](float amount,float scale){car.pending_turn_in=std::fma(amount,scale,car.pending_turn_in);};

    // Changing down. This looks at the button, so it also works with an automatic gearbox.
    if(d.settings.pressed&kShiftDown)earn(ratio*45.0f*turning*weight_transfer,d.scales.weight_transfer);

    // A small random twitch: the counter advances by a random 0..3 each update and the mask is 14 to 16 bits wide.
    if((d.update_counter&d.work.turn_in_interval_mask)==0)earn(ratio*20.0f*turning*weight_transfer,d.scales.weight_transfer);

    // Rubbing another car, or a wall during the previous update.
    if(car.touching_car||car.touched_wall)earn(ratio*0.1f*turning*weight_transfer,d.scales.weight_transfer);

    // Flicking the car: the slide has just swung through zero to the other side.
    if(car.slip_angle*car.previous_slip_angle<0)earn(ratio*turning*handling(d,d.tables.flick)*55.0f,d.scales.flick);
}

// Move some of the pending turn-in into effect. How much per update is what makes a car feel sharp or lazy.
void use_turn_in(Driving& d){
    PlayerCar& car=d.car;
    if(car.pending_turn_in==0)return;
    const float most=handling(d,d.tables.turn_in_rate)*0.5f*d.scales.turn_in_rate;
    const float moved=car.pending_turn_in>0?std::min(car.pending_turn_in,most):std::max(car.pending_turn_in,-most);
    car.pending_turn_in-=moved;
    car.extra_turn_in+=moved;
}

void earn_turn_in_from_pedals(Driving& d){
    PlayerCar& car=d.car;
    const float turning=car.turn_rate,ratio=car.speed_ratio;
    car.pending_turn_in=std::fma(car.brake*ratio*turning*handling(d,d.tables.weight_transfer),d.scales.weight_transfer,car.pending_turn_in);
    if(!(ratio>0.1f))return;

    // Lifting off. Four-wheel drive gets half as much from it, plus a constant share that does not depend on the pedal.
    const float lifted=1.0f-car.accelerator,lift_off=handling(d,d.tables.lift_off);
    if(car.layout==DriveLayout::FourWheelDrive){
        car.pending_turn_in=std::fma(lifted*ratio*turning*lift_off*0.5f,d.scales.lift_off,car.pending_turn_in);
        car.pending_turn_in=std::fma(ratio*turning*lift_off*0.2f,d.scales.lift_off,car.pending_turn_in);
    }else car.pending_turn_in=std::fma(ratio*lifted*turning*lift_off,d.scales.lift_off,car.pending_turn_in);
}

void limit_turn_in(Driving& d){
    PlayerCar& car=d.car;
    if(car.slip<0.1f)car.extra_turn_in*=0.8f;    // it dies away quickly once the car is straight
    car.extra_turn_in=clamp(car.extra_turn_in,-70.0f,70.0f);

    const float most=handling(d,d.tables.turn_in_limit)*car.speed_ratio*d.scales.turn_in_limit;
    car.pending_turn_in=clamp(car.pending_turn_in,-most,most);

    const bool opposing=(car.extra_turn_in<0&&car.steering>0)||(car.extra_turn_in>0&&car.steering<0);
    car.counter_steer=opposing?std::fabs(car.steering):0;
}

// Turn the nose. `slip` is last update's.
void turn_nose(Driving& d,float turning_speed){
    PlayerCar& car=d.car;
    const float turn_in=car.extra_turn_in/55.0f;
    car.extra_turn_in-=clamp(turn_in,-kPi/3,kPi/3);

    // Extra turn-in is scaled by whichever is greatest: recent accelerator, brake, or speed. However much of it there
    // is, the total never goes past the 30 degree steering lock.
    const float strongest=std::max(car.accelerator_average,std::max(car.brake,car.speed_ratio));
    const float wheels=clamp(car.steering*kSteeringLock+turn_in*strongest,-kSteeringLock,kSteeringLock);

    const float sliding=car.slip*0.5f*0.5f;      // up to 25% sharper when fully sideways
    car.turn_step=wheels*turning_speed*(sliding+1.0f)*handling(d,d.tables.steering_gain)*d.scales.steering;
    car.turn_rate+=car.turn_step;
    car.facing_total+=car.turn_rate;
    car.facing=wrap_angle(car.facing_total);
}

void update_slip(Driving& d){
    PlayerCar& car=d.car;

    // Keep at most 84% of the turn rate; less at low speed, because the car settles as it slows.
    const float kept=handling(d,d.tables.turn_retention)*(car.speed_ratio*car.speed_ratio)*d.scales.turn_retention;
    car.turn_rate*=std::min(kept,0.84f);
    if(car.turn_step*car.turn_rate<0)car.turn_rate*=1.0f-car.slip;     // steering against the spin kills it, more so when sideways

    car.previous_slip_angle=car.slip_angle;
    car.slip_angle=std::fma(car.steering,kSteeringLock,car.facing_total)-car.travel_total;
    car.slip=std::min(std::fabs(car.slip_angle)/kHalfPi,1.0f);
}

// Swing the direction of travel round towards the nose. This is the car's grip: a weak pull means a long drift.
void turn_travel(Driving& d,float previous_slip){
    PlayerCar& car=d.car;
    const float ratio_squared=car.speed_ratio*car.speed_ratio;
    float step=0.75f*game_sin(car.slip*kPi)+1.0f;                      // strongest at 45 degrees
    step*=car.slip_angle;
    step*=2.75f-(ratio_squared+ratio_squared);                         // grip falls with speed
    step*=handling(d,d.tables.grip_recovery);
    step*=1.0f-previous_slip*0.5f*0.5f;
    step*=d.scales.grip_recovery;
    if(car.raining)step*=car.layout==DriveLayout::FourWheelDrive?0.85f:0.8f;
    if(car.in_gutter)step*=handling(d,d.tables.gutter);
    if(car.on_oil)step*=0.4f;

    car.travel_turn_step=step;
    car.travel_turn_rate+=step;
    car.travel_total+=car.travel_turn_rate;
    car.travel=wrap_angle(car.travel_total);
    // Applied after the turn, so it only affects the next update.
    car.travel_turn_rate*=handling(d,d.tables.travel_retention)*d.scales.travel_retention;
}

// 0C142520 and 0C142400. No squeal below 10 km/h.
void request_tyre_squeal(Driving& d){
    const PlayerCar& car=d.car;TyreSquealRequest& squeal=d.squeal;
    if(squeal.muted||car.speed*kMsToKmh<10.0f)return;
    squeal.value=0;squeal.requested=1;squeal.strength=car.slip;
    squeal.surface=car.snow_course?4:car.raining?2:0;
}

// ---- Drag -----------------------------------------------------------------------------------------------------------

// Scraping a wall costs speed twice: once at the next update, and again from a store that drains over many updates.
void add_wall_drag(Driving& d){
    PlayerCar& car=d.car;DrivingWork& work=d.work;
    if(!(car.speed_ratio>0.1f))return;
    const float push=std::fabs(car.wall_push_x)+std::fabs(car.wall_push_z);
    const float impact=(on_myogi(d)?0.15f:1.0f)*(push+push);           // Myogi, the first course, is far more forgiving
    const WallDragSpec& spec=d.tables.wall_drag[d.settings.car];
    work.drag=std::fma(impact,0.2f,work.drag);
    work.wall_drag=std::min(std::fma(impact,spec.gain,work.wall_drag),spec.limit);
    if(on_myogi(d))work.wall_drag=std::min(work.wall_drag,1.2f);
    car.wall_drag_tenth=work.wall_drag/10.0f;
}

void add_drag(Driving& d){
    PlayerCar& car=d.car;DrivingWork& work=d.work;
    work.drag=std::fma(work.brake*(1.0f-car.speed_ratio),0.23f,work.drag);     // brakes bite harder as the car slows
    work.drag=std::fma(car.speed_ratio,0.001f,work.drag);                      // air resistance, more or less
    if(car.controls_cut){
        work.drag+=0.36f;                                                      // roll to a stop after the finish
        if(car.speed_ratio==0)car.stopped_after_cut=1;
    }
    if(car.catching_up)work.wall_drag=0;                                       // the boosted car is forgiven its scrapes
    if(car.speed_ratio>0.5f)work.drag+=work.wall_drag/700.0f;
    work.wall_drag-=work.wall_drag/700.0f;
}

// ---- Gearbox and engine ---------------------------------------------------------------------------------------------

EngineSpec engine_spec(const Driving& d){
    if(d.settings.high_rev_engine)return d.tables.engines[kCars];
    EngineSpec spec=d.tables.engines[d.settings.car];
    spec.rev_limit-=500.0f;
    return spec;
}

void choose_gear(Driving& d,const EngineSpec& spec,const GearCurve& curve){
    PlayerCar& car=d.car;Drivetrain& engine=d.engine;
    engine.previous_gear=engine.gear;
    if(d.settings.automatic){
        const auto shift_at=[&](int gear){return curve.top_speed[gear]*curve.shift_point;};
        int gear=1;
        while(gear<spec.gears&&!(shift_at(gear)>car.speed_ratio))++gear;
        // Do not change down until 5% below the point where it would change up, or it would hunt between gears.
        if(engine.gear>gear&&car.speed_ratio>shift_at(gear)*0.95f)gear=engine.gear;
        engine.gear=gear;
        return;
    }
    const int buttons=d.settings.pressed&(kShiftDown|kShiftUp);        // both at once does nothing
    if(buttons==kShiftDown&&--engine.gear<0)engine.gear=1;
    if(buttons==kShiftUp){
        engine.gear=std::min(engine.gear+1,spec.gears);
        if(engine.gear==spec.gears)car.reached_top_gear=1;
        if(engine.rpm>=spec.power_band_high)d.report.automatic_or_over_revved=1;
    }
    if(engine.gear==0)engine.gear=1;
}

void apply_gear_overrides(Driving& d){
    Drivetrain& engine=d.engine;
    if(d.settings.automatic){
        d.report.automatic_or_over_revved=1;
        // Kickdown: pressing "shift down" in an automatic holds one gear lower for a second.
        if(d.settings.pressed&kShiftDown)d.work.kickdown_updates=60;
        if(d.work.kickdown_updates){engine.gear=clamp(engine.gear-1,1,6);--d.work.kickdown_updates;}
    }
    if(!d.settings.drive_enabled)engine.gear=0;                        // neutral until the race starts
    engine.engaged_gear=engine.gear;
    if(engine.rpm<0)engine.rpm=0;
}

// Road speed as a fraction of what this gear could do at the rev limit; the engine turns at that fraction of its limit.
float revs_for_speed(const Driving& d,const GearCurve& curve){
    return d.car.speed/(curve.top_speed[d.engine.gear]*(kKmhToMs*d.car.top_speed_kmh));
}

void note_gear_change(Driving& d,const EngineSpec& spec,const GearCurve& curve){
    const Drivetrain& engine=d.engine;
    if(engine.gear==0||engine.gear==d.work.last_gear)return;
    d.work.rev_ratio=revs_for_speed(d,curve);
    d.work.shift_rpm_drop=std::min(std::max(engine.rpm-spec.rev_limit*d.work.rev_ratio,0.0f),spec.rev_limit);
}

void run_engine(Driving& d,const EngineSpec& spec,const GearCurve& curve){
    PlayerCar& car=d.car;Drivetrain& engine=d.engine;DrivingWork& work=d.work;

    // With both front wheels in the air nothing can slow the car, so the drag gathered so far (brakes included) is dropped.
    if(car.wheel_in_air[0]==1&&car.wheel_in_air[1]==1){work.drag=0;car.unknown_544=0;}
    car.speed-=work.drag;

    // Revs first follow the road...
    work.rev_ratio=engine.gear?revs_for_speed(d,curve):engine.rpm/spec.rev_limit;
    engine.rpm=work.rev_ratio*spec.rev_limit;
    work.previous_rpm=engine.rpm;

    // ...then move towards what the accelerator asks for. In the power band they rise twice as fast; below 3,500 rpm
    // half as fast, except in first gear.
    engine.target_rpm=std::fma(work.accelerator,(spec.rev_limit-kIdleRpm)-500.0f,kIdleRpm);
    float rise=curve.rise_time[engine.gear];
    engine.in_power_band=engine.rpm>spec.power_band_low&&engine.rpm<spec.power_band_high;
    if(engine.in_power_band)rise/=spec.power_band_boost;
    if(engine.rpm<3500.0f&&engine.gear!=1)rise=curve.rise_time[engine.gear]+curve.rise_time[engine.gear];
    const float wanted=engine.target_rpm-engine.rpm;
    engine.rpm+=wanted/(wanted>0?rise:curve.fall_time[engine.gear]);

    const float revs=engine.rpm/spec.rev_limit;
    engine.rev_change=revs-work.rev_ratio;
    work.rev_ratio=revs;

    // Finally the engine pulls the car half way towards the speed those revs mean.
    if(engine.gear){
        const float implied=curve.top_speed[engine.gear]*revs*(car.top_speed_kmh*kKmhToMs);
        car.engine_speed_correction=(implied-car.speed)*0.5f;
        car.speed+=car.engine_speed_correction;
    }
}

// The needle is separate from the engine: it lags, flares when the rear is loaded, and bounces off the limiter.
void move_tachometer(Driving& d,const EngineSpec& spec){
    Drivetrain& engine=d.engine;
    const float flare=(d.car.rear_load-0.5f)*500.0f;
    // The original also adds (rear_wheelspin - rear_lockup) * 70 * 0: an effect that was switched off.
    const float target=std::max(std::max(engine.rpm,kIdleRpm)+flare,kIdleRpm);
    engine.tachometer_rpm=std::fma(target-engine.tachometer_rpm,0.05f,engine.tachometer_rpm);
    if(engine.tachometer_rpm>spec.rev_limit+50.0f){
        const float over=engine.tachometer_rpm-spec.rev_limit;
        d.work.limiter_phase=static_cast<int>(static_cast<float>(d.work.limiter_phase)+std::max(over,4000.0f));
        const float bounce=game_sin(static_cast<float>(d.work.limiter_phase))*std::min(over*0.5f,200.0f);
        engine.tachometer_rpm=(spec.rev_limit+100.0f)+bounce;
    }
    engine.tachometer_ratio=engine.tachometer_rpm/spec.rev_limit;
}

// ---- Bookkeeping ----------------------------------------------------------------------------------------------------

template<int Capacity> float add_to_history(float (&history)[Capacity],std::int32_t& cursor,int count,float value){
    history[++cursor&(count-1)]=value;           // counts are powers of two
    float sum=0;
    for(int i=0;i<count;++i)sum+=history[i];
    return sum/static_cast<float>(count);
}

void update_histories(Driving& d){
    PlayerCar& car=d.car;DrivingWork& work=d.work;
    // Backfire: off the accelerator above 5,000 rpm. Testing whether the whole-number speed divides by four is a cheap
    // way to make it pop irregularly.
    car.backfire=car.accelerator<0.1f&&d.engine.rpm>5000.0f&&(static_cast<int>(car.speed)&3)==0;
    work.drag=0;
    work.average_rev_change=add_to_history(work.rev_change_history,work.rev_change_cursor,64,d.engine.rev_change);
    car.accelerator_average=add_to_history(work.accelerator_history,work.accelerator_cursor,car.accelerator_history,car.accelerator);
    car.steering_average=add_to_history(work.steering_history,work.steering_cursor,64,car.steering);
}

void set_drive_step(Driving& d){
    PlayerCar& car=d.car;DrivingWork& work=d.work;
    if(car.speed<0)car.speed=0;                  // the car cannot reverse
    work.rpm_change=d.engine.rpm-work.previous_rpm;
    work.speed_change=car.speed-work.previous_speed;
    work.previous_speed=car.speed;
    if(car.speed==0){car.drive_step_x=car.drive_step_z=0;return;}
    car.drive_step_x=-(game_sin(car.travel)*car.speed/kUpdatesPerSecond);      // the car's forward is -Z
    car.drive_step_z=-(game_cos(car.travel)*car.speed/kUpdatesPerSecond);
}

void move_car(Driving& d){
    PlayerCar& car=d.car;
    car.previous_drive_step=car.drive_step;
    car.drive_step={car.drive_step_x,0,car.drive_step_z};
    if(!d.settings.drive_enabled)car.car_push_x=car.car_push_z=0;
    // Height is not touched here; the road contact step sets it afterwards.
    car.position.x+=car.drive_step_x+car.wall_push_x+car.car_push_x;
    car.position.z+=car.drive_step_z+car.wall_push_z+car.car_push_z;

    if(d.engine.gear)d.work.last_driven_gear=d.engine.gear;
    d.work.last_gear=d.engine.gear;
}

// 0C15ECE0. Pedal averages skip the first six seconds on the grid, so they begin two seconds before GO, and everything after the finish.
void update_report(Driving& d){
    PlayerCar& car=d.car;DriveReport& report=d.report;
    car.peak_speed_kmh=std::max(car.peak_speed_kmh,car.speed*kMsToKmh);
    if(!car.controls_cut&&d.engine.race_updates>360){
        ++car.pedal_samples;
        car.accelerator_sum+=car.accelerator;
        car.brake_sum+=car.brake;
        car.largest_steering_change=std::max(car.largest_steering_change,std::fabs(car.steering-car.previous_steering_sample));
    }
    car.previous_steering_sample=car.steering;

    report.peak_speed_kmh=car.peak_speed_kmh;
    report.average_accelerator=car.accelerator_sum/static_cast<float>(car.pedal_samples);
    report.average_brake=car.brake_sum/static_cast<float>(car.pedal_samples);
    report.wall_hits=car.wall_hits;
    report.gutter_runs=car.gutter_runs;
    report.wall_hits_in_gutter=std::min(car.wall_hits_in_gutter,car.gutter_runs);
    report.jumps=car.jumps;
    report.reached_top_gear=car.reached_top_gear;
    report.largest_steering_change=car.largest_steering_change;
}
}   // namespace

void update_driving(Driving& d){
    PlayerCar& car=d.car;
    read_controls(d);
    apply_controls(d);

    measure_motion(car);
    measure_alignment(car);
    update_brake_glow(car);
    read_loads_and_surfaces(car);
    update_surface_effects(d);
    find_course_point(d);

    const float turning=turning_speed(d);
    earn_turn_in(d);
    use_turn_in(d);
    earn_turn_in_from_pedals(d);                 // after use_turn_in, so pedals take effect one update later
    limit_turn_in(d);
    const float previous_slip=car.slip;
    turn_nose(d,turning);
    update_slip(d);
    turn_travel(d,previous_slip);
    request_tyre_squeal(d);
    const Vec3 push{car.car_push_x,0,car.car_push_z};
    car.car_push_along_travel=dot(heading_vector(car.travel),push);

    add_wall_drag(d);
    add_drag(d);

    const EngineSpec spec=engine_spec(d);
    const GearCurve& curve=d.tables.gear_curves[spec.gear_curve];
    choose_gear(d,spec,curve);
    apply_gear_overrides(d);
    note_gear_change(d,spec,curve);
    run_engine(d,spec,curve);
    move_tachometer(d,spec);

    update_histories(d);
    set_drive_step(d);
    move_car(d);
    update_report(d);
}
}   // namespace idas3
