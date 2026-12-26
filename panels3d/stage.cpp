#include "stage.h"
#include "../camera/turns.h"

namespace idas3 {
namespace {
constexpr int kBreathingStep=512;                           // a breath takes 128 pictures, a little over two seconds
constexpr float kMarkHeight=0.5f,kInFront=0.001f;

float breath(int& phase){phase=static_cast<int>(static_cast<unsigned>(phase)+kBreathingStep);return std::fma(sine_of_turns(phase),0.2f,1.0f);}

// 0C1FA280
float tangent_of_turns(int turns){
    turns&=0xffff;
    if((turns&0x7fff)==kQuarterTurn)return 3.40282347e+38f;
    const float angle=static_cast<float>(turns)*(2*kPi)*(1.0f/65536.0f);
    const int quadrant=static_cast<int>(angle/kHalfPi+0.5f);
    const float rest=angle-static_cast<float>(quadrant)*kHalfPi,square=rest*rest;
    float tail=0;
    for(int n=13;n>2;n-=2)tail=square/(static_cast<float>(n)-tail);
    const float t=rest/(1.0f-tail);
    if(quadrant&1)return t==0?3.40282347e+38f:-1.0f/t;
    return t;
}
}

MenuCamera menu_camera(const ScreenWindow& w,int angle){
    const float half_width=(w.right-w.left)*0.5f*0.01f,half_height=(w.bottom-w.top)*0.5f*0.01f;
    return {{half_width,-half_height,half_height/tangent_of_turns(angle>>1)},{half_width,-half_height,0}};
}

Placement gliding_mark(GlidingMark& m,int& phase){
    m.shown=(m.shown+m.target)*0.5f;                        // half of the way in every picture
    // The square root makes it linger at the two ends and hurry through the middle.
    const float side=m.shown+m.shown-1.0f;
    const float along=(1.0f+(side<0?-std::sqrt(-side):std::sqrt(side)))*0.5f;
    const float size=breath(phase);
    return Placement{}.moved(m.x+std::fma(along,4.8f,0.79999995f),m.y,m.z+kInFront).sized(size*m.width,kMarkHeight);
}
Placement entry_mark(EntryMark& m,const float* places,int& phase){
    const float row=places[m.entries-1]-places[0];
    const float wanted=std::fma(row*(m.lean-0.5f),0.1f,places[m.chosen]);
    m.shown=std::fma(wanted,0.2f,m.shown*0.8f);
    const float size=breath(phase);
    return Placement{}.moved(m.x+m.shown,m.y,m.z+kInFront).sized(size*m.width,kMarkHeight);
}

void draw_menu_clock(const MenuClock& c,MenuStage& out){
    const int seconds=clamp(static_cast<int>(c.seconds),0,99);
    const Placement at=Placement{}.moved(c.x,c.y,c.z+kInFront);
    const auto digit=[&](int d,Placement p){out.show({kSharedParts,d},p);};
    if(seconds<10)digit(seconds,at.moved(0.24f,0));
    else{digit(seconds/10,at);digit(seconds%10,at.moved(0.48f,0));}
}
}   // namespace idas3
