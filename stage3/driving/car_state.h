// State used by the player's car, laid out exactly as the game keeps it in memory.
//
// Names describe what each field does; the original developers' names are unknown. "(?)" marks a name that is a best
// guess from limited evidence. unknown_NNN fields are left unnamed on purpose. The comment offsets are byte offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

struct Vec3 {float x,y,z;};

// Which wheels are driven. The table that fills this in (0C284EF4) gives 1 to the Civics and the Integra, 2 to the
// MR2 and MR-S, 3 to every GT-R, Evo, Impreza and the Celica ST205, and 0 to all other cars.
enum class DriveLayout : std::int32_t {FrontEngineRearDrive=0,FrontDrive=1,MidEngineRearDrive=2,FourWheelDrive=3};

// Low byte of a road surface code. Only the values this module tests are named.
enum SurfaceCode : std::int32_t {kSurfaceOil=24,kSurfaceGutterGroup=0x20};   // the gutter group is 0x20..0x2F

constexpr std::size_t kSpeedHistory=64;

// The player's car: 1,088 bytes at 0C900F00. This whole block is what the game saves and restores when a car
// falls off the road, so everything here is "physical" state.
struct PlayerCar {
    Vec3  position;                     //   0
    float pitch;                        //  12
    float facing;                       //  16  where the nose points, radians, wrapped to +/-pi
    float roll;                         //  20
    std::int32_t unknown_24[3];         //  24
    Vec3  previous_drive_step;          //  36
    Vec3  drive_step;                   //  48  movement this update from the engine alone, no pushes
    Vec3  drive_change;                 //  60  drive_step minus the previous one: acceleration
    Vec3  wheel_arm[4];                 //  72  from the car's centre to the road under each wheel
    std::int32_t unknown_120;           // 120
    float front_load;                   // 124  suspension at point 0 or 1 on the inner side of the bend, 0..1
    float rear_load;                    // 128  the same at point 2 or 3; only the needle of the rev counter reads it
    std::int32_t surface_outer_front;   // 132  surface codes under the outer side of the bend...
    std::int32_t surface_outer_rear;    // 136
    std::int32_t surface_inner_front;   // 140  ...and under the inner side. "Front" is the point at the tail (contact/README.md)
    std::int32_t surface_inner_rear;    // 144
    float weight_shift[4];              // 148  how far each corner has been pushed by accelerating and braking, metres
    float weight_shift_rate[4];         // 164
    float weight_shift_step[4];         // 180
    float road_height[4];               // 196  under each wheel
    std::int32_t unknown_212;           // 212
    float turn_step;                    // 216  steering's contribution to turn_rate this update
    float turn_rate;                    // 220  how fast the nose is turning, radians per update
    float travel_turn_rate;             // 224  how fast the direction of travel is turning
    float travel_turn_step;             // 228
    std::int32_t unknown_232[8];        // 232
    float travel;                       // 264  direction the car actually moves, wrapped to +/-pi
    float travel_total;                 // 268  same, not wrapped
    float facing_total;                 // 272  facing, not wrapped
    DriveLayout layout;                 // 276
    std::int32_t course_point;          // 280  index of the nearest point on the racing line
    std::int32_t unknown_284[4];        // 284
    std::int32_t wheel_in_air[4];       // 300  no road within reach of this wheel; [0] and [1] are the steered pair, which looks for the road at the tail (contact/README.md)
    std::int32_t jump_phase;            // 316  updates since take-off, nonzero while the car may fly
    std::int32_t on_oil;                // 320
    std::int32_t updates_since_oil;     // 324  0 = has not touched oil
    std::int32_t in_gutter;             // 328
    std::int32_t gutter_countdown;      // 332  a short delay before a wheel in the gutter counts
    std::int32_t touched_wall;          // 336  set after driving, so this module sees the previous update's value
    std::int32_t wall_corner;           // 340  which corner of the body last touched a wall
    float wall_depth;                   // 344  and how far past the wall it was, metres
    std::int32_t touching_car;          // 348  set before driving, so this one is current
    float car_push_along_travel;        // 352
    std::int32_t surface[4];            // 356  road surface code at the four contact points
    std::int32_t brake_glow[4];         // 372  0..255, builds under hard braking: how strongly the brake disc at each wheel glows (drawn by 0C029EE0 as value/255); kept in recordings too
    std::int32_t unknown_388[9];        // 388
    std::int32_t controls_cut;          // 424  the game has taken the pedals away (race over)
    std::int32_t stopped_after_cut;     // 428  ...and the car has come to rest
    std::int32_t brake_lights;          // 432
    std::int32_t backfire;              // 436  lifted off at high revs
    float accelerator;                  // 440  0..1
    float accelerator_average;          // 444  rolling mean; its length is set per car
    std::int32_t accelerator_history;   // 448  number of samples in that mean
    float brake;                        // 452  0..1
    float steering_before_clamp;        // 456
    float steering;                     // 460  -1..1
    float steering_power[5];            // 464  steering^2, ^4, ^8, ^16, ^32, each keeping steering's sign
    float steering_average;             // 484  mean of the last 64 updates
    float steering_change;              // 488
    float previous_steering;            // 492
    std::int32_t unknown_496;           // 496
    float wall_drag_tenth;              // 500  one tenth of the stored wall drag
    std::int32_t unknown_504[7];        // 504
    float unknown_532;                  // 532  always cleared before use
    float unknown_536;                  // 536
    std::int32_t unknown_540;           // 540
    std::int32_t unknown_544;           // 544
    float rear_wheelspin;               // 548  extra rear wheel rotation under power
    float rear_lockup;                  // 552  rear wheel rotation lost under braking
    float drive_step_x;                 // 556
    float drive_step_z;                 // 560
    float speed_change;                 // 564
    float speed;                        // 568  metres per second (the speedometer multiplies by 3.6)
    float previous_speed;               // 572
    float engine_speed_correction;      // 576
    std::int32_t unknown_580;           // 580
    float speed_ratio;                  // 584  speed as a fraction of top_speed_kmh
    float acceleration_feel;            // 588  ten times the change in speed, held to -1..1. Only the steering wheel's motor reads it (0C15A5E0): the harder the car accelerates, the weaker the force
    float top_speed_kmh;                // 592  for this car, on this course, in this direction, right now
    std::int32_t unknown_596;           // 596
    float wall_push_x,wall_push_z;      // 600  push away from the road boundary
    float car_push_x,car_push_z;        // 608  push from the other car
    std::int32_t unknown_616[3];        // 616
    float slip_angle;                   // 628  angle between where the car is steered and where it is going
    float previous_slip_angle;          // 632
    float slip;                         // 636  slip_angle as a fraction of 90 degrees, 0..1
    std::int32_t unknown_640;           // 640
    float extra_turn_in;                // 644  extra steering from weight transfer, roughly degrees, +/-70
    float pending_turn_in;              // 648  earned but not yet fed into extra_turn_in
    float counter_steer;                // 652  steering amount while it opposes extra_turn_in, otherwise 0
    std::int32_t unknown_656[6];        // 656
    Vec3  wheel_point[4];               // 680  where each wheel was looking for the road
    Vec3  contact_movement[4];          // 728  movement direction of each contact point
    Vec3  contact_facing[4];            // 776  direction each one is pointing: front pair steered, rear pair not
    std::int32_t unknown_824[4];        // 824
    float contact_alignment[4];         // 840  1 = rolling straight, 0 = fully sideways
    std::int32_t unknown_856[20];       // 856
    float landing_bounce;               // 936  size of the bounce after a jump, fades to nothing
    float bounce_offset;                // 940  what it adds to the front suspension now
    float bounce_phase;                 // 944
    float suspension[4];                // 948  suspension response: front, front, rear, rear
    float suspension_ratio[4];          // 964  suspension / 0.07
    std::int32_t unknown_980[2];        // 980
    float front_alignment;              // 988  contact_alignment[0], never negative
    float rear_alignment;               // 992  contact_alignment[2], never negative
    // Statistics for the post-race advice screen.
    float peak_speed_kmh;               // 996
    float accelerator_sum;              // 1000
    float brake_sum;                    // 1004
    std::int32_t pedal_samples;         // 1008
    std::int32_t wall_hits;             // 1012
    std::int32_t gutter_runs;           // 1016 times a wheel went into the gutter
    std::int32_t wall_hits_in_gutter;   // 1020
    std::int32_t reached_top_gear;      // 1024 set by a manual upshift
    std::int32_t jumps;                 // 1028
    float largest_steering_change;      // 1032
    float previous_steering_sample;     // 1036
    std::int32_t unknown_1040;          // 1040
    // Eight 0..255 effect strengths, published with the car as bytes (?: tyre smoke and skid marks).
    std::int32_t brake_effect_a[2];     // 1044
    std::int32_t slip_effect_a[2];      // 1052
    std::int32_t brake_effect_b[2];     // 1060
    std::int32_t slip_effect_b[2];      // 1068
    std::int32_t raining;               // 1076
    std::int32_t snow_course;           // 1080
    std::int32_t catching_up;           // 1084 the trailing-car boost is active
};
static_assert(sizeof(PlayerCar)==1088);

// Engine and gearbox: 0C900E84. Not part of the save/restore above, which is why gears survive a course-out.
struct Drivetrain {
    std::int32_t race_updates;          //  0  0C900E84
    std::int32_t gear;                  //  4  0 = neutral
    std::int32_t previous_gear;         //  8
    std::int32_t engaged_gear;          // 12
    std::int32_t in_power_band;         // 16
    std::int32_t unknown_20;            // 20
    float target_rpm;                   // 24  where the accelerator wants the engine to be
    float rpm;                          // 28
    float tachometer_rpm;               // 32  smoothed, with wheelspin flare and rev-limiter bounce
    float tachometer_ratio;             // 36
    float rev_change;                   // 40
};
static_assert(sizeof(Drivetrain)==44);

// Working values private to the driving code: 0CAA9870.
struct DrivingWork {
    std::int32_t limiter_phase;         // 9870 position in the rev limiter's oscillation
    float previous_speed;               // 9874
    float speed_change;                 // 9878
    float extra_top_speed_kmh;          // 987C
    float drag;                         // 9880 speed to take off at the next update
    float wall_drag;                    // 9884 drag stored by scraping a wall, released slowly
    std::int32_t last_driven_gear;      // 9888 last gear that was not neutral
    std::int32_t last_gear;             // 988C
    std::int32_t unknown_9890;          // 9890
    float steering;                     // 9894
    float accelerator;                  // 9898
    float accelerator_input;            // 989C
    float brake;                        // 98A0
    std::int32_t unknown_98a4;          // 98A4
    float shift_rpm_drop;               // 98A8
    float previous_rpm;                 // 98AC
    float rpm_change;                   // 98B0
    std::int32_t unknown_98b4[7];       // 98B4
    float rev_ratio;                    // 98D0 rpm as a fraction of the rev limit
    std::int32_t unknown_98d4[3];       // 98D4
    float rev_change_history[64];       // 98E0
    float accelerator_history[128];     // 99E0
    float steering_history[64];         // 9BE0
    float average_rev_change;           // 9CE0
    std::int32_t rev_change_cursor;     // 9CE4
    std::int32_t accelerator_cursor;    // 9CE8
    std::int32_t steering_cursor;       // 9CEC
    std::int32_t turn_in_interval_mask; // 9CF0 turn-in is added whenever (update_counter & mask) is zero
    std::int32_t unknown_9cf4[2];       // 9CF4
    std::int32_t kickdown_updates;      // 9CFC automatic: updates left holding a lower gear
};
static_assert(sizeof(DrivingWork)==0x490);

#define IDAS3_AT(type,field,offset) static_assert(offsetof(type,field)==(offset),#type "::" #field)
IDAS3_AT(PlayerCar,front_load,124);IDAS3_AT(PlayerCar,turn_step,216);IDAS3_AT(PlayerCar,travel,264);IDAS3_AT(PlayerCar,wheel_in_air,300);
IDAS3_AT(PlayerCar,touched_wall,336);IDAS3_AT(PlayerCar,surface,356);IDAS3_AT(PlayerCar,controls_cut,424);IDAS3_AT(PlayerCar,steering,460);
IDAS3_AT(PlayerCar,weight_shift,148);IDAS3_AT(PlayerCar,road_height,196);IDAS3_AT(PlayerCar,wheel_point,680);IDAS3_AT(PlayerCar,bounce_phase,944);
IDAS3_AT(PlayerCar,wall_drag_tenth,500);IDAS3_AT(PlayerCar,unknown_532,532);IDAS3_AT(PlayerCar,drive_step_x,556);IDAS3_AT(PlayerCar,speed,568);
IDAS3_AT(PlayerCar,speed_ratio,584);IDAS3_AT(PlayerCar,wall_push_x,600);IDAS3_AT(PlayerCar,slip_angle,628);IDAS3_AT(PlayerCar,extra_turn_in,644);
IDAS3_AT(PlayerCar,contact_movement,728);IDAS3_AT(PlayerCar,contact_facing,776);IDAS3_AT(PlayerCar,contact_alignment,840);IDAS3_AT(PlayerCar,suspension,948);
IDAS3_AT(PlayerCar,front_alignment,988);IDAS3_AT(PlayerCar,largest_steering_change,1032);IDAS3_AT(PlayerCar,brake_effect_a,1044);IDAS3_AT(PlayerCar,catching_up,1084);
IDAS3_AT(DrivingWork,previous_rpm,0x3c);IDAS3_AT(DrivingWork,rev_ratio,0x60);IDAS3_AT(DrivingWork,rev_change_history,0x70);
IDAS3_AT(DrivingWork,steering_history,0x370);IDAS3_AT(DrivingWork,average_rev_change,0x470);IDAS3_AT(DrivingWork,kickdown_updates,0x48c);
}   // namespace idas3
