// The sound of the player's engine: two looping samples, a turbo, and the pops and hisses in between.
#pragma once
#include "../garage/garage.h"
#include "../driving/car_snapshot.h"

namespace idas3 {

// How a loudness or pitch follows an input from 0 to 1.
struct SoundCurve {                     // 28 bytes
    std::int32_t scale;
    std::int32_t shape;                 // 1 x squared, 2 cubed, 3 square root; anything else is a straight line
    std::int32_t gear_change;           // how much a gear change moves it for a moment
    std::int32_t unknown_12;
    float start,slope,bend;
};
static_assert(sizeof(SoundCurve)==28);
int follow(const SoundCurve& c,float x);                    // 0C0C3B60
struct EngineCurves {SoundCurve pitch,loudness,load_pitch,load_loudness;};      // by rpm, rpm, rpm and accelerator

struct SoundChannel {std::int32_t unknown_0,channel,loudness,pitch;};           // with the last values sent
struct EngineSound {                    // 0CA9B4E8
    std::uint16_t pops,unknown_2;                           // sixteen updates of misfiring, one bit each
    SoundChannel sent[4];               // engine, engine under load, a third loop (?), turbo
    std::int32_t car,model,tuning;      // B52C  tuning: 0 standard, 1 with a sports muffler, 2 to 4 by engine level
    std::uint8_t has_turbo,has_blow_off,misfires,unknown_53b;
    float engine_loudness,engine_pitch,load_scale;          // B53C
};
static_assert(sizeof(EngineSound)==0x60);
struct EngineSoundState {               // 0C2FB3A4
    float previous_accelerator;
    std::int32_t falling_revs,gear_change_updates,previous_gear;
    float gear_change_amount,previous_rpm;
    std::int32_t boost;                 // 0 to 100
    std::int32_t lift_updates,lift_loudness,recover_updates;
    std::uint8_t lift_over,unknown_29[3];
    std::int32_t echo;
};
static_assert(sizeof(EngineSoundState)==48);
struct SoundLoop {std::uint8_t unknown_0[24];std::int32_t highest_pitch;};      // 28 bytes
struct EngineOutput {
    virtual void loudness(int channel,int value)=0;
    virtual void pitch(int channel,int value)=0;
    virtual void echo(int channel,int value)=0;             // controller 40, all four channels at once. 30 in tunnels, else 0
    virtual void pop()=0;                                   // effect 7
    virtual void blow_off()=0;
    virtual int random()=0;
protected:
    ~EngineOutput()=default;
};
struct EngineSoundWork {
    EngineSound& sound;
    EngineSoundState& state;
    std::int32_t &pop_countdown,&previous_echo;             // 0C2FBB1C
    const std::uint16_t* pop_patterns;                      // 0C2FBB14  three
    const EngineCurves& curves;         // by model: 0C2FBA84
    float redline;                      // by model: 0C25CD08
    const SoundLoop* loops;int loop_count;
    const CarSnapshot& car;
    bool race_ending;                   // 0C2F4DE0  no blow-off once the controls are gone
    EngineOutput& out;
};
void update_engine_sound(EngineSoundWork& w,int gear,float rpm,float accelerator);          // 0C0C4360

void choose_engine_equipment(EngineSound& s,const Parts& parts);                              // 0C0C3C60
struct EngineChoice {int car,tuning;};
EngineChoice choose_engine_sound(int car,const Parts& parts);                                // 0C067A00
}   // namespace idas3
