// The endurance test of the whole cabinet, wheel part: it runs beside the game when bit 16 of the test menu's settings is set (hardware/README.md).
#pragma once
#include "force_feedback.h"

namespace idas3 {

struct TestedMotor : WheelMotor {
    virtual void wake()=0;                                  // 0C159C00
    using WheelMotor::strength;                             // the one command with the value alone stays usable
    virtual void strength(int first,int value)=0;           // 0C159DC0
protected:
    ~TestedMotor()=default;
};
constexpr int kWheelRound=2048;                             // updates, 34 seconds
// For 24 seconds the wheel swings from one side to the other every two seconds, then it is shaken in the middle for 10 seconds. 0C15A1C0; starting again: 0C15A1A0
void exercise_wheel(std::int32_t& updates,TestedMotor& motor);
}   // namespace idas3
