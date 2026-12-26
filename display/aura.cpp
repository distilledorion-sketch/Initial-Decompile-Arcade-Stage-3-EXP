#include "aura.h"
#include <cmath>

namespace idas3 {

Aura aura_for(int driver_level,int streak,bool your_own){
    if(driver_level<=10)return {false,Blue,0};
    if(driver_level<=20){                                   // blue, growing with every level; your opponent's grows faster than yours
        const float strength=std::fma(static_cast<float>(driver_level-11),your_own?0.035f:0.05f,0.65f);
        return {true,Blue,strength<1?strength:1.0f};
    }
    constexpr AuraColor kByLevel[10]={Green,Green,Crimson,Crimson,Orange,Orange,Red,Yellow,Purple,Cyan};     // 21 to 30
    if(driver_level<=30)return {true,kByLevel[driver_level-21],1};
    return {true,streak>9?Spa:White,1};
}
}   // namespace idas3
