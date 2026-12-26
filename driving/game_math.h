// The game's own math helpers. They are close to the standard ones but not identical in the last bit, so the driving
// code uses these to match the original exactly.
#pragma once
#include <cmath>
#include "car_state.h"

namespace idas3 {

constexpr float kPi=3.14159274f;
constexpr float kHalfPi=kPi/2;

// 0C1FA0E0. sin(a) from t = tan(a/2): 2t / (1 + t*t). The tangent is a five-step continued fraction, taken after
// removing whole quarter turns in two steps (1.5708 is split into a coarse and a fine part to keep precision).
inline float game_sin(float angle){
    const float half=angle*0.5f;
    const int quadrant=static_cast<int>(half/kHalfPi+(half<0?-0.5f:0.5f));
    const float turns=static_cast<float>(quadrant);
    const float rest=std::fma(turns,4.45445494e-6f,half-1.57080078f*turns);
    const float square=rest*rest;
    float tail=0;
    for(int n=11;n>2;n-=2)tail=square/(static_cast<float>(n)-tail);
    const float t=rest/(1.0f-tail);
    const float sine=(t+t)/std::fma(t,t,1.0f);
    return (quadrant&1)?-sine:sine;
}
// 0C1F9960
inline float game_cos(float angle){return game_sin(kHalfPi-std::fabs(angle));}

// 0C1F6B80. The processor multiplies four pairs at once; the fourth is always 0 and only matters for the sign of zero.
inline float dot(const Vec3& a,const Vec3& b){
    return static_cast<float>(double(a.x)*b.x+double(a.y)*b.y+double(a.z)*b.z+0.0);
}
// 0C1F6CF0
inline void normalize(Vec3& v){
    const float scale=static_cast<float>(1.0/std::sqrt(double(dot(v,v))));
    v.x*=scale;v.y*=scale;v.z*=scale;
}

inline Vec3 heading_vector(float angle){return {game_sin(angle),0,game_cos(angle)};}

// Bring an angle back into +/-pi. One correction only: callers never move more than a turn at a time.
inline float wrap_angle(float angle){
    if(std::fabs(angle)>kPi)return angle>0?angle-2*kPi:angle+2*kPi;
    return angle;
}
inline float clamp(float value,float low,float high){return value<low?low:value>high?high:value;}
inline int clamp(int value,int low,int high){return value<low?low:value>high?high:value;}

// ---- Angles as whole numbers ----------------------------------------------------------------------------------------
// Some routines count angles in 65,536ths of a turn, which wrap by themselves in 16 bits.
constexpr int kQuarterTurn=0x4000,kHalfTurn=0x8000;

inline float turns_to_radians(int turns){return static_cast<float>(turns)*kPi*(1.0f/32768.0f);}
inline int radians_to_turns(float radians){return static_cast<int>(10430.3779f*radians)&0xffff;}

// 0C1F9700. Arctangent as a 13-step continued fraction, 0..65535.
inline int arctangent_turns(float ratio){
    const float r=std::fabs(ratio)>1.0f?1.0f/ratio:ratio;
    float tail=0;
    for(int n=13;n>0;--n){const float k=static_cast<float>(n);tail=k*r*k*r/(tail+1.0f+static_cast<float>(2*n));}
    const float angle=r/(tail+1.0f);
    const int turns=static_cast<int>((angle+2*kPi)*65536.0f/(2*kPi)+0.5f)&0xffff;
    if(ratio>1.0f)return (kQuarterTurn-turns)&0xffff;
    if(ratio<-1.0f)return (3*kQuarterTurn-turns)&0xffff;
    return turns;
}
// 0C1F97C0. The heading of the direction (x, z): 0 along +z, a quarter turn along +x.
inline int heading_turns(float x,float z){
    const bool right=x>z,left=-x>z;
    if(!right&&!left)return z==0?0:arctangent_turns(x/z);
    if(right&&left)return (arctangent_turns(x/z)+kHalfTurn)&0xffff;
    return ((right?kQuarterTurn:3*kQuarterTurn)-arctangent_turns(z/x))&0xffff;
}
inline float heading_of(float x,float z){return turns_to_radians(heading_turns(x,z));}
// 0C1F9640
inline int arcsine_turns(float value){
    if(std::fabs(value)>1.0f)return value>0?kQuarterTurn:-kQuarterTurn;
    const float other_side=std::sqrt(1.0f-value*value);
    if(other_side==0)return value>0?kQuarterTurn:3*kQuarterTurn;
    return arctangent_turns(value/other_side);
}

// Where a car is and which way it is turned. Replaces the game's matrix stack for the few steps the physics needs.
class Pose{
public:
    explicit Pose(const Vec3& position):origin(position){}
    void yaw(float radians){turn(right,ahead,radians,1);}
    void pitch(float radians){turn(up,ahead,radians,-1);}
    void roll(float radians){turn(right,up,radians,-1);}
    Vec3 to_world(const Vec3& p)const{             // 0C1F6260
        const auto sum=[&](float a,float b,float c,float d){return static_cast<float>(double(a)*p.x+double(b)*p.y+double(c)*p.z+double(d));};
        return {sum(right.x,up.x,ahead.x,origin.x),sum(right.y,up.y,ahead.y,origin.y),sum(right.z,up.z,ahead.z,origin.z)};
    }
    Vec3 turn_to_world(const Vec3& v)const{        // 0C1F6280: a direction, so the position does not matter
        const auto sum=[&](float a,float b,float c){return static_cast<float>(double(a)*v.x+double(b)*v.y+double(c)*v.z);};
        return {sum(right.x,up.x,ahead.x),sum(right.y,up.y,ahead.y),sum(right.z,up.z,ahead.z)};
    }
    Pose inverse()const{                           // 0C1F66A0: from world to local
        Pose p({0-dot(right,origin),0-dot(up,origin),0-dot(ahead,origin)});
        p.right={right.x,up.x,ahead.x};p.up={right.y,up.y,ahead.y};p.ahead={right.z,up.z,ahead.z};
        return p;
    }
    Pose operator*(const Pose& b)const{            // 0C1F64A0: first b, then this one
        Pose p(to_world(b.origin));
        p.right=turn_to_world(b.right);p.up=turn_to_world(b.up);p.ahead=turn_to_world(b.ahead);
        return p;
    }
    Vec3 right{1,0,0},up{0,1,0},ahead{0,0,1},origin;
private:
    static void turn(Vec3& a,Vec3& b,float radians,int sense){
        const double angle=radians_to_turns(radians)*(6.283185307179586/65536.0);
        const double s=static_cast<float>(std::sin(angle))*sense,c=static_cast<float>(std::cos(angle));
        const Vec3 a0=a,b0=b;
        a={static_cast<float>(c*a0.x-s*b0.x),static_cast<float>(c*a0.y-s*b0.y),static_cast<float>(c*a0.z-s*b0.z)};
        b={static_cast<float>(s*a0.x+c*b0.x),static_cast<float>(s*a0.y+c*b0.y),static_cast<float>(s*a0.z+c*b0.z)};
    }
};
}   // namespace idas3
