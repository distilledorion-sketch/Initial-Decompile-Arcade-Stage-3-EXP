// The player's driving update (original routine 0C15CEC0) and everything it reads.
#pragma once
#include "car_state.h"

namespace idas3 {

constexpr int kCars=35;

// Handling is tuned per course and per car; both directions of a course share a row.
using HandlingTable=float[kCars];          // index as table[course][car]

struct GearCurve {                         // 88 bytes; one for five-speeds, one for six-speeds
    float shift_point;                     // automatic shifts at this fraction of a gear's top speed
    float top_speed[7];                    // each gear's top speed as a fraction of the car's, index = gear
    float rise_time[7];                    // bigger = the engine gains revs more slowly
    float fall_time[7];
};
struct EngineSpec {                        // 24 bytes, one per car
    std::int32_t gear_curve,gears;
    float rev_limit,power_band_low,power_band_high,power_band_boost;
};
struct WallDragSpec {float limit,gain;};
struct CarDimensions {                     // 44 bytes; metres
    std::int32_t unknown_0[2];
    float front_axle,rear_axle;            // distance from the centre to each axle; together, the wheelbase
    std::int32_t unknown_16[7];
};
struct CourseLength {std::int32_t last_point,unknown_4;};

// Read-only tables in the program image. They are Sega's data, so this project documents them but does not include them.
struct DrivingTables {
    const HandlingTable* top_speed_kmh;    // 0C28451C  by course AND direction, unlike the rest
    const HandlingTable* steering_gain;    // 0C285124  how strongly steering turns the nose
    const HandlingTable* grip_recovery;    // 0C285610  how quickly travel swings round to follow the nose
    const HandlingTable* turn_retention;   // 0C285AFC  how much turn rate survives each update at speed
    const HandlingTable* travel_retention; // 0C285FE8  the same for the direction of travel
    const HandlingTable* weight_transfer;  // 0C2864D4  turn-in from braking, wheel contact and downshifts
    const HandlingTable* lift_off;         // 0C2869C0  turn-in from releasing the accelerator
    const HandlingTable* flick;            // 0C286EAC  turn-in when the slide changes direction
    const HandlingTable* gutter;           // 0C287398  the gutter run: extra grip from a wheel in the gutter
    const HandlingTable* turn_in_rate;     // 0C287884  most pending turn-in that can be used per update
    const HandlingTable* turn_in_limit;    // 0C287D70  most turn-in that can be waiting
    const CourseLength* course_length;     // 0C283E88  by course and direction
    const CarDimensions* dimensions;       // 0C283F18
    const WallDragSpec* wall_drag;         // 0C284F80
    const GearCurve* gear_curves;          // 0C28825C
    const EngineSpec* engines;             // 0C28830C  35 cars, then the 12,000 rpm engine at index 35
    const float* tune_top_speed_kmh;       // 0C28866C  by tuning level
};

// Settings fixed for the race, plus the raw cabinet inputs.
struct DrivingSettings {
    std::int32_t car;                      // 0C901654
    std::int32_t course_direction;         // 0C9015CC  course * 2 + direction; Myogi is 0 and 1, Akina 6 and 7
    std::int32_t tuning_level;             // 0C9015F0
    std::int32_t automatic;                // 0C9015C4
    std::int32_t high_rev_engine;          // 0C9015F4  use the 12,000 rpm engine whatever the car
    std::int32_t opponent;                 // 0C9015E0
    std::int32_t versus;                   // 0C9015E4  racing another cabinet: help the car that is behind...
    std::int32_t boost_off;                // 0C9015D4  ...unless the players turned it off
    float gap;                             // 0C901650  negative = behind
    std::int32_t steering_center;          // 0C9015E8  cabinet calibration
    std::int32_t accelerator_rest;         // 0C9015C8
    std::int32_t brake_rest;               // 0C90164C
    std::int32_t hold_accelerator;         // 0C2F4BC8  start sequence: ignore the accelerator
    std::uint16_t raw_steering,raw_accelerator,raw_brake;   // 0C92F0E0, E2, E4; the high byte is the reading
    std::uint8_t pressed;                  // 0C92ED40  buttons newly pressed this update
    const Vec3* racing_line;               // 0C901728
    bool drive_enabled;                    // bit 15 of the published car's flags; clear until the race starts
};
enum : std::uint8_t {kShiftDown=0x10,kShiftUp=0x20};

// Nine multipliers the game sets to 1.0 at race setup. They look like debug tuning knobs.
struct HandlingScales {
    float steering;                        // 0C900E40
    float grip_recovery;                   // 0C8FF380
    float turn_retention;                  // 0C900EC0
    float travel_retention;                // 0C900E54
    float weight_transfer;                 // 0C90094C
    float lift_off;                        // 0C900E4C
    float flick;                           // 0C900E30
    float turn_in_rate;                    // 0C900EF8
    float turn_in_limit;                   // 0C900EB0
};

struct TyreSquealRequest {
    bool muted;                            // 0C31DE55
    std::int32_t value,surface;            // 0C31DE5C, 0C31DE60: surface is 0 dry, 2 wet, 4 snow
    float strength;                        // 0C8FF1C0
    std::uint8_t requested;                // 0C8FF1C8
};

// What the post-race advice screen reads: 0C91FB0C.
struct DriveReport {
    float peak_speed_kmh,average_accelerator,average_brake;
    std::int32_t unknown_12;
    std::int32_t wall_hits;
    std::uint32_t next_wall_place,next_wall_depth,next_wall_segment;   // game addresses: where the next hit will be noted
    std::int32_t gutter_runs;
    std::uint32_t next_gutter_place,next_gutter_segment;
    std::int32_t wall_hits_in_gutter,jumps;
    std::int32_t wall_after_oil;           // 0C91FB40
    std::int32_t reached_top_gear;
    float largest_steering_change;
    std::int32_t automatic_or_over_revved; // 0C91FB4C
};
static_assert(sizeof(DriveReport)==68);

struct Driving {
    PlayerCar& car;
    Drivetrain& engine;
    DrivingWork& work;
    DriveReport& report;
    TyreSquealRequest& squeal;
    const DrivingSettings& settings;
    const HandlingScales& scales;
    const DrivingTables& tables;
    std::int32_t update_counter;           // 0C900EBC
};

// Advance the player's car by one update (the game treats this as 1/60 second).
void update_driving(Driving& d);

}   // namespace idas3
