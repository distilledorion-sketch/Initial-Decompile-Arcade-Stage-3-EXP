// What the arcade wheel does under your hands. The wheel motor takes three commands: a place to pull towards, how hard to pull, and a shake.
#pragma once
#include "../driving/car_state.h"

namespace idas3 {

struct WheelMotor {
    virtual void pull_towards(int place)=0;                 // 0C159D40  128 is the middle, 0 and 255 the ends. A place or a force: see README.md
    virtual void strength(int value)=0;                     // 0C159DC0  1 to 120
    virtual void shake(int first,int value)=0;              // 0C159D80  63 and 1 to 47, or 0 and 0
protected:
    ~WheelMotor()=default;
};
struct WheelMemory {                    // 0CAA974C
    std::int32_t updates;               // since the wheel was switched on, up to 256
    std::int32_t unknown_9750;
    std::int32_t place,strength,shaking;                    // last sent
};
struct WheelSettings {
    std::int32_t weight;                // 0C9015EC  the player's own "steering" option, saved on the card. 4 is normal
    std::int32_t power;                 // 0C9015D8  the operator's setting in the test menu, 0 to 10. 5 is normal
};
struct WheelTables {                    // each by car or by setting
    const std::int32_t *range_by_car,*range_by_weight,*range_by_power;          // 0C31FE04, FDD8, FD54
    const float *strength_by_power,*strength_by_weight;                         // 0C31FD80, FDAC
};
// Outside a race: the number is where the wheel is, held to 48 steps to either side.                               0C15A440
void hold_wheel(WheelMemory& m,int raw_steering,int steering_center,WheelMotor& motor);
// In a race.                                                                                                    0C15A5E0
struct WheelInput {const PlayerCar& car;const Drivetrain& engine;int car_number;float rev_limit;int course_direction;};
void update_wheel(WheelMemory& m,const WheelInput& in,const WheelSettings& settings,const WheelTables& tables,WheelMotor& motor);
}   // namespace idas3
