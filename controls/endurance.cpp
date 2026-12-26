#include "endurance.h"

namespace idas3 {

void exercise_wheel(std::int32_t& updates,TestedMotor& motor){
    constexpr int kOneEnd=80,kOtherEnd=176,kMiddle=128,kSwing=120,kFirstSwing=60,kShaking=1440,kRest=2040;       // which end is left cannot be told from the program, see README.md
    const int n=updates;
    if(n==0)motor.wake();
    if(n==1){motor.strength(8,16);motor.pull_towards(kOneEnd);}
    if(n>=kFirstSwing&&n<kShaking&&(n-kFirstSwing)%kSwing==0)motor.pull_towards((n-kFirstSwing)/kSwing%2?kOtherEnd:kOneEnd);
    if(n==kShaking){motor.pull_towards(kMiddle);motor.shake(63,40);}
    if(n==kRest)motor.shake(0,0);
    updates=(updates+1)&(kWheelRound-1);
}
}   // namespace idas3
