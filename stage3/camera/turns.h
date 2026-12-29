// Turning by whole-number angles, 65,536 to a turn. The rest of the game's math is in ../driving/game_math.h.
#pragma once
#include "../driving/game_math.h"

namespace idas3 {

// 0C1F9FE0
inline float sine_of_turns(int turns){
    const float half=static_cast<float>(turns&0xffff)*(2*kPi)*(1.0f/65536.0f)*0.5f;
    const int quadrant=static_cast<int>(half/kHalfPi+0.5f);
    const float rest=half-static_cast<float>(quadrant)*kHalfPi,square=rest*rest;
    float tail=0;
    for(int n=11;n>2;n-=2)tail=square/(static_cast<float>(n)-tail);
    const float t=rest/(1.0f-tail),sine=(t+t)/std::fma(t,t,1.0f);
    return (quadrant&1)?-sine:sine;
}
// 0C1F98C0
inline float cosine_of_turns(int turns){turns&=0xffff;return sine_of_turns(kQuarterTurn-(turns>kHalfTurn?0x10000-turns:turns));}

inline void turn_axes(Vec3& a,Vec3& b,int turns,int sense){
    const double angle=(turns&0xffff)*(6.283185307179586/65536.0),s=static_cast<float>(std::sin(angle))*sense,c=static_cast<float>(std::cos(angle));
    const auto mix=[](double k,float u,double l,float v){return static_cast<float>(k*u+l*v);};
    const Vec3 a0=a,b0=b;
    a={mix(c,a0.x,-s,b0.x),mix(c,a0.y,-s,b0.y),mix(c,a0.z,-s,b0.z)};
    b={mix(s,a0.x,c,b0.x),mix(s,a0.y,c,b0.y),mix(s,a0.z,c,b0.z)};
}
inline void yaw_turns(Pose& p,int turns){turn_axes(p.right,p.ahead,turns,1);}                // 0C1F68A0
inline void pitch_turns(Pose& p,int turns){turn_axes(p.up,p.ahead,turns,-1);}                // 0C1F67E0
inline void roll_turns(Pose& p,int turns){turn_axes(p.right,p.up,turns,-1);}                 // 0C1F6950
}   // namespace idas3
