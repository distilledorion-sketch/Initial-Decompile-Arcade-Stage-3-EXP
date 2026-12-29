// The tyre squeal: one looping sample whose loudness follows the slip that driving/ asks for.
#pragma once
#include "../driving/driving.h"

namespace idas3 {

struct TyreSound {
    float loudness;                     // 0C8FF1C4  0 to 127
    std::int32_t phase;                 // 0C8FF1E4  0 silent, 1 squealing, 2 dying away
    std::int32_t updates;               // 0C8FF1E8  in this phase
};
struct TyreOutput {
    virtual void start(int sample)=0;                       // 0C142040  0/1 dry, 2/3 wet, 4/5 snow
    virtual void loudness(int value)=0;                     // 0C143400
    virtual void stop()=0;                                  // 0C1433C0
    virtual int random()=0;
protected:
    ~TyreOutput()=default;
};
void update_tyre_sound(TyreSound& s,TyreSquealRequest& request,TyreOutput& out);              // 0C142120
}   // namespace idas3
