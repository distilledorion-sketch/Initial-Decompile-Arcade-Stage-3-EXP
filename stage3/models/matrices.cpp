#include "matrices.h"

namespace idas3 {
namespace {
constexpr float kInfinite=3.40282347e+38f;
float one_over_length(float square){return square==0?kInfinite:1.0f/std::sqrt(square);}
void mix(Vec3& a,Vec3& b,float sine,float cosine){           // a turn by an angle whose sine and cosine are known
    const auto sum=[](float k,float u,float l,float v){return static_cast<float>(double(k)*u+double(l)*v);};
    const Vec3 a0=a,b0=b;
    a={sum(cosine,a0.x,sine,b0.x),sum(cosine,a0.y,sine,b0.y),sum(cosine,a0.z,sine,b0.z)};
    b={sum(-sine,a0.x,cosine,b0.x),sum(-sine,a0.y,cosine,b0.y),sum(-sine,a0.z,cosine,b0.z)};
}
}

float tangent_of_turns(int turns){
    turns&=0xffff;
    if((turns&0x7fff)==kQuarterTurn)return kInfinite;
    const float angle=static_cast<float>(turns)*(2*kPi)*(1.0f/65536.0f);
    const int quadrant=static_cast<int>(angle/kHalfPi+0.5f);
    const float rest=angle-static_cast<float>(quadrant)*kHalfPi,square=rest*rest;
    float tail=0;
    for(int n=13;n>2;n-=2)tail=square/(static_cast<float>(n)-tail);
    const float t=rest/(1.0f-tail);
    return quadrant&1?t==0?kInfinite:-1.0f/t:t;
}

void look_at(Pose& now,const Vec3& eye,const Vec3& target,int roll){
    if(roll&0xffff)roll_turns(now,roll);
    const float x=target.x-eye.x,y=target.y-eye.y,z=target.z-eye.z;
    const float flat=std::fma(x,x,z*z),by_flat=one_over_length(flat),by_length=one_over_length(std::fma(y,y,flat));
    mix(now.up,now.ahead,-y*by_length,by_length/by_flat);    // up and down first. Straight down, by_flat is so large that the cosine is 0
    mix(now.right,now.ahead,-(by_flat*x),-z*by_flat);        // then left and right; there both are 0, and the picture shrinks to a line
    now.origin=now.to_world({-eye.x,-eye.y,-eye.z});
}

Perspective make_perspective(int angle,float aspect,float nearest,float farthest){
    constexpr float kScreenWidth=640,kScreenHeight=480;
    const int half=angle>>1;const float zoom=1.0f/tangent_of_turns(half);
    Perspective p{};
    const int half_width=arctangent_turns(aspect/zoom);
    // Near the edge a ball looks larger than in the middle, by one over the cosine; the largest value is taken for everywhere.
    p.width=zoom/aspect*0.5f*(1.0f/cosine_of_turns(half_width))*kScreenWidth;
    p.height=zoom*0.5f*(1.0f/cosine_of_turns(half))*kScreenHeight;
    p.largest=p.width>p.height?p.width:p.height;
    const int side=arctangent_turns(tangent_of_turns(half)*aspect);
    p.edge[0]={cosine_of_turns(side),0,sine_of_turns(side)};p.edge[1]={-p.edge[0].x,0,p.edge[0].z};
    p.edge[2]={0,cosine_of_turns(half),sine_of_turns(half)};p.edge[3]={0,-p.edge[2].y,p.edge[2].z};
    p.matrix[0][0]=zoom/aspect;p.matrix[1][1]=zoom;
    p.matrix[2][2]=(farthest+nearest)/(nearest-farthest);p.matrix[2][3]=-1.0f;
    p.matrix[3][2]=(farthest+farthest)*nearest/(nearest-farthest);
    return p;
}
}   // namespace idas3
