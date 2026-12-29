#include "engine_sound.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

int follow(const SoundCurve& c,float x){
    float v=std::fma(c.slope,x,c.start);
    if(c.shape==1)v=std::fma(c.bend,x*x,v);
    else if(c.shape==2)v=std::fma(c.bend,x*x*x,v);
    else if(c.shape==3)v=std::fma(c.bend,std::sqrt(x),v);
    return static_cast<int>(static_cast<float>(c.scale)*v);
}

namespace {

struct Mix {int loudness[2],pitch[2];};                     // of the two engine loops
constexpr float kIdle=800,kIdleToRedline=1200;

// A gear change up drops the engine for a third of a second, a change down lifts it for a sixth.
void notice_gear_change(EngineSoundState& s,int gear){
    if(gear==s.previous_gear)return;
    const bool up=gear>s.previous_gear;
    s.gear_change_updates=up?20:10;
    s.gear_change_amount=(up?-1.0f:0.25f)*std::fma(static_cast<float>(gear),0.1f,0.5f);
}
void apply_gear_change(EngineSoundWork& w,Mix& m){
    EngineSoundState& s=w.state;
    if(s.gear_change_updates<=0){s.gear_change_amount=0;return;}
    const float left=static_cast<float>(--s.gear_change_updates);
    const float part=s.gear_change_amount<0?left/20.0f:1.0f-left/10.0f;
    const auto moved=[&](const SoundCurve& c){return static_cast<int>(static_cast<float>(c.gear_change)*s.gear_change_amount*part);};
    m.pitch[0]+=moved(w.curves.pitch);
    m.loudness[0]+=moved(w.curves.loudness);
    m.pitch[1]+=moved(w.curves.load_pitch);
    m.loudness[1]+=moved(w.curves.load_loudness);
}

// Sixteen updates of pops in one of three patterns: the misfiring system, five updates after lifting off above half revs.
void misfire(EngineSoundWork& w,float revs){
    if(revs>0.5f&&w.pop_countdown==0&&w.state.lift_updates==5){w.pop_countdown=16;w.sound.pops=w.pop_patterns[w.out.random()%3];}
    if(w.pop_countdown<=0)return;
    --w.pop_countdown;
    if(w.sound.pops&0x8000)w.out.pop();
    w.sound.pops=static_cast<std::uint16_t>(w.sound.pops<<1);
}

void follow_accelerator(EngineSoundWork& w,Mix& m,float revs,float accelerator){
    EngineSoundState& s=w.state;
    const float change=accelerator-s.previous_accelerator;
    if(change<0||!(accelerator>0.01f)){                     // lifting, or lifted
        if(s.lift_over){if(s.lift_updates==0)s.lift_over=0;return;}
        if(s.lift_loudness==0)s.lift_loudness=m.loudness[1];
        if(++s.lift_updates>30)s.lift_over=1;
        if(w.sound.misfires)misfire(w,revs);
        return;
    }
    if(s.lift_updates>0&&change>0.01f){                     // back on it: a short dip that depends on how long the pedal was up
        s.recover_updates=s.lift_over?7:s.lift_updates/2/2;
        s.lift_updates=0;s.lift_loudness=0;s.lift_over=0;
    }
    if(--s.recover_updates<0)s.recover_updates=0;
    if(s.recover_updates>0)m.loudness[0]-=3*s.recover_updates;
    s.lift_updates=0;w.pop_countdown=0;w.sound.pops=0;
}

// While the pedal is up the engine note falls and the load loop, now engine braking, takes over.
void engine_braking(EngineSoundWork& w,Mix& m,float rpm){
    EngineSoundState& s=w.state;
    if(s.lift_updates<=0)return;
    const float part=static_cast<float>(s.lift_updates)/30.0f;
    m.loudness[1]+=static_cast<int>(std::sqrt(part)*18.0f);
    m.loudness[0]-=static_cast<int>(part*15.0f);
    if(s.lift_updates>6){
        float lower=w.redline-(w.redline-rpm)*1.2f;
        if(lower<1000)lower=1000;
        const float revs=(lower-kIdle)/(w.redline-kIdleToRedline);
        m.pitch[0]=follow(w.curves.pitch,revs);
        m.pitch[1]=follow(w.curves.load_pitch,revs);
    }
    auto& third=w.sound.sent[2];
    if(third.loudness){w.out.loudness(third.channel,0);third.loudness=0;}
    if(third.pitch){w.out.pitch(third.channel,0);third.pitch=0;}
}

void send(EngineSoundWork& w,Mix& m,float rpm){
    for(int i=0;i<w.loop_count;++i){
        auto& sent=w.sound.sent[i];
        int loudness=static_cast<int>((i==0?w.sound.engine_loudness:w.sound.load_scale)*static_cast<float>(m.loudness[i]));
        int pitch=static_cast<int>((i==0?w.sound.engine_pitch:w.sound.load_scale)*static_cast<float>(m.pitch[i]));
        if(pitch>=w.loops[i].highest_pitch)pitch=255;
        if(pitch<2)pitch=2;
        loudness=rpm==0?0:std::clamp(loudness,0,120);
        if(sent.loudness!=loudness){w.out.loudness(sent.channel,loudness);sent.loudness=loudness;}
        if(sent.pitch!=pitch){w.out.pitch(sent.channel,pitch);sent.pitch=pitch;}
    }
}

// Boost follows the pedal by one percent per update and drops up to three times as fast. Lifting off at full throttle, or shifting up on it,
// opens the blow-off valve.
void turbo(EngineSoundWork& w,int gear,float accelerator){
    EngineSoundState& s=w.state;
    if(!w.sound.has_turbo)return;
    if(100.0f*accelerator>static_cast<float>(s.boost))++s.boost;
    else s.boost-=1+static_cast<int>(w.out.random()%3);
    s.boost=std::clamp(s.boost,0,100);
    if(!w.race_ending){
        if(gear!=s.previous_gear){
            if(gear>s.previous_gear&&gear!=1){
                s.boost/=2;
                if(accelerator>0.8f&&w.sound.has_blow_off)w.out.blow_off();
            }
        }else if(s.previous_accelerator-accelerator>0.2f&&s.previous_accelerator>0.9f&&w.sound.has_blow_off)w.out.blow_off();
    }
    const float part=static_cast<float>(s.boost)/100.0f;
    const int pitch=static_cast<int>(part*part*255.0f),unscaled=static_cast<int>(std::sqrt(part)*30.0f)+75;
    const int loudness=static_cast<int>(static_cast<float>(unscaled)*w.sound.engine_loudness*w.sound.engine_pitch);
    auto& sent=w.sound.sent[3];
    if(sent.loudness!=loudness){w.out.loudness(sent.channel,loudness);sent.loudness=loudness;}
    // The original remembers the loudness here instead of the pitch, so the pitch is sent on almost every update.
    if(sent.pitch!=pitch){w.out.pitch(sent.channel,pitch);sent.pitch=unscaled;}
}

// Surfaces with both of these bits (codes 6 and 7) are tunnels; the rain (scenery/rain_and_snow.cpp) and Tsuchisaka's tunnel light (code 7) take them the same way: after four updates every channel gets the effect, and it takes two updates to lose it.
void tunnel_echo(EngineSoundWork& w){
    constexpr int kTunnel=6,kEcho=30;
    std::int32_t& echo=w.state.echo;
    const auto all=[&](int value){for(auto& s:w.sound.sent)w.out.echo(s.channel,value);};
    int surface=0;for(std::uint8_t s:w.car.surface)surface|=s;
    if((surface&kTunnel)==kTunnel){if(echo<4)++echo;}
    else if(echo>0){echo-=2;if(echo<=0){all(0);echo=0;}}
    if(echo>0){
        if(echo==4&&w.previous_echo==4)all(kEcho);
        w.previous_echo=echo;
    }
}
}   // namespace

void update_engine_sound(EngineSoundWork& w,int gear,float rpm,float accelerator){
    EngineSoundState& s=w.state;const EngineCurves& c=w.curves;
    const float revs=std::clamp((rpm-kIdle)/(w.redline-kIdleToRedline),0.0f,1.0f);
    if(rpm-s.previous_rpm<-5.0f)s.falling_revs=std::min(s.falling_revs+1,10);
    else s.falling_revs=std::max(s.falling_revs-1,0);

    Mix m;
    notice_gear_change(s,gear);
    m.pitch[0]=follow(c.pitch,revs<0.1f?0.1f:revs);
    m.loudness[0]=follow(c.loudness,revs);
    m.pitch[1]=follow(c.load_pitch,revs);
    m.loudness[1]=follow(c.load_loudness,accelerator);
    apply_gear_change(w,m);
    follow_accelerator(w,m,revs,accelerator);
    engine_braking(w,m,rpm);

    const int car=w.sound.car;                              // Hondas change to the other cam: both loops jump up
    if((car==CivicEK9||car==CivicEG6||car==IntegraDC2||car==S2000)&&revs>0.6f){m.pitch[0]+=4;m.pitch[1]+=4;}
    if(revs<0.05f){                                         // idling: a little rougher, at random
        const float part=static_cast<float>(m.pitch[0])/static_cast<float>(follow(c.pitch,0.1f));
        m.loudness[1]+=static_cast<int>(std::sqrt(1.0f-part)*15.0f);
        w.sound.sent[1].pitch=255;
        m.pitch[1]=w.out.random()%2+2;
    }
    send(w,m,rpm);
    turbo(w,gear,accelerator);
    tunnel_echo(w);
    s.previous_accelerator=accelerator;s.previous_gear=gear;s.previous_rpm=rpm;
}

// ---- What the car is fitted with ----------------------------------------------------------------------------------------------------------

namespace {
bool factory_turbo(int car){
    switch(car){
    case CelicaGTFour:case GTR_R32:case GTR_R34:case SilviaKsS13:case SilviaKsS14:case SilviaS15:case Nissan180SX:case Sileighty:
    case EvoIII:case EvoIV:case EvoVII:case RX7TypeR:case RX7TypeA:case RX7FC3S:case ImprezaVI:case ImprezaGDB:case ImprezaV:
    case Cappuccino:case Skyline25GT:case EvoV:case EvoVI:return true;
    default:return false;
    }
}
}   // namespace

void choose_engine_equipment(EngineSound& s,const Parts& parts){
    constexpr int kTakumisEngine=35;                        // the AE86 with the racing engine has its own sound
    if(s.car==kTakumisEngine)s.car=TruenoAE86;
    s.engine_pitch=0.9f;s.load_scale=0.97f;s.engine_loudness=0.96f;
    if(s.tuning>3){s.engine_pitch=1;s.load_scale=1.06f;s.engine_loudness=1.02f;}
    else if(s.tuning>2){s.engine_pitch=0.97f;s.load_scale=1.02f;s.engine_loudness=0.99f;}
    else if(s.tuning>0){s.engine_pitch=0.94f;s.load_scale=1;s.engine_loudness=0.97f;}

    s.has_turbo=factory_turbo(s.car);
    s.has_blow_off=s.has_turbo&&s.tuning>0;
    s.misfires=0;
    // The first tuning course of the Evo III ends in Sudo's misfiring system. It pops instead of hissing.
    if(s.car==EvoIII&&parts.fitted[Muffler]&&parts.fitted[Extra]){s.misfires=1;s.has_blow_off=0;}
    // Four cars without a turbo get one on certain tuning courses.
    const bool last_step=s.tuning>3;
    if(s.car==TruenoAE86&&last_step&&parts.course==3)s.has_turbo=s.has_blow_off=1;
    if(s.car==LevinAE86){
        if(parts.course==0){                                // Wataru's supercharger: turbo sound throughout, no valve at the end
            if(last_step)s.has_turbo=1;
            else if(s.tuning>1)s.has_turbo=s.has_blow_off=1;
        }else if(parts.course==3&&last_step)s.has_turbo=s.has_blow_off=1;
    }
    if((s.car==LevinAE85||s.car==IntegraDC2)&&parts.course==0&&last_step)s.has_turbo=s.has_blow_off=1;
}

EngineChoice choose_engine_sound(int car,const Parts& parts){
    const int level=parts.fitted[Engine];
    if(level>4)return {car==TruenoAE86&&parts.course<=2?35:car,4};
    return {car,level>2?3:level>1?2:parts.fitted[Muffler]?1:0};
}
}   // namespace idas3
