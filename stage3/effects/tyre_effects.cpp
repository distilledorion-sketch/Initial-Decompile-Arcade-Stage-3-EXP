#include "tyre_effects.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr int kTsuchisaka=7,kAkinaSnow=8;
constexpr float kMoving=0.1f;                               // metres per update: 21.6 km/h
bool shows_own_car(const EffectScene& s){return s.outside_view||s.mode==2||s.mode==3;}
bool in_tunnel(int surface){return (surface&15)==6||(surface&15)==7;}
}   // namespace

void update_tyre_smoke(TyreEffects& e,std::int32_t (&kind)[8],const EffectScene& s,EffectOutput& out){
    const bool own=shows_own_car(s);
    const CarSnapshot& car=own?*s.own:*s.opponent;
    const int first=own?0:4;
    const float size=own?1.0f:0.2f;
    for(int i=0;i<4;++i){                                   // the view has just changed: let go of the other car's smoke
        std::uint32_t& other=e.smoke[4-first+i];
        if(other){out.end_smoke(other);other=0;}
    }
    const bool in_the_open=std::none_of(car.surface,car.surface+4,in_tunnel);
    const bool moving=std::sqrt(std::fma(car.movement.x,car.movement.x,std::fma(car.movement.y,car.movement.y,car.movement.z*car.movement.z)))>kMoving;

    // Dry road: the front wheels smoke when braking hard, the rear wheels when sliding. Wet road: spray behind the rear wheels, but not in a
    // tunnel, where the road is dry.
    const std::uint8_t strengths[4]={car.brake_effect_a[0],car.brake_effect_a[1],car.slip_effect_a[0],car.slip_effect_a[1]};
    for(int wheel=s.wet?2:0;wheel<4;++wheel){
        std::uint32_t& smoke=e.smoke[first+wheel];std::int32_t& now=kind[first+wheel];
        const int strength=s.wet?(moving&&in_the_open):strengths[wheel];
        const auto start=[&](SmokeKind k,std::uint32_t color){smoke=out.new_smoke();if(smoke){out.start_smoke(smoke,wheel,size,color);now=k;}};
        const auto end=[&]{out.end_smoke(smoke);smoke=0;now=kNoSmoke;};

        // Tsuchisaka on a dry day: brown dust from the roadside.
        bool dust=false;
        if(s.course==kTsuchisaka&&!s.wet&&!s.night){
            dust=(car.surface[3-wheel]&32)!=0;              // 3-wheel: the contact points lie diagonally opposite to the drawn wheels (contact/README.md)
            if(dust){if(!smoke)start(kRoadsideDust,0xff8b5439);}
            else if(smoke&&now==kRoadsideDust)end();
        }
        if(strength>0){
            if(!smoke&&!dust)start(kTyreSmoke,0xffffffff);
            if(dust&&smoke&&now==kTyreSmoke)end();          // dust takes over at the next update
        }else if(!dust&&smoke)end();
        if(!smoke)continue;

        float opacity=0;
        if(s.course==kAkinaSnow)opacity=moving?(s.outside_view?0.4f:0.6f):0;
        else if(s.wet)opacity=moving?0.4f:0;
        else if(dust)opacity=moving?(wheel>1?0.5f:0.3f):0;
        else opacity=std::min(static_cast<float>(strength)*s.smoke_strength[s.course],255.0f)/255.0f;
        out.move_smoke(smoke,wheel,opacity);
    }
}

void update_skid_marks(TyreEffects& e,const EffectScene& s,EffectOutput& out){
    const bool own=shows_own_car(s);
    const CarSnapshot& car=own?*s.own:*s.opponent;
    const int first=own?0:4;
    for(int i=0;i<4;++i)e.drawing[4-first+i]=0;
    const std::uint8_t strengths[4]={car.brake_effect_b[0],car.brake_effect_b[1],car.slip_effect_b[0],car.slip_effect_b[1]};
    for(int wheel=0;wheel<4;++wheel){
        std::int32_t& drawing=e.drawing[first+wheel];
        if(!drawing&&strengths[wheel]){e.mark[first+wheel]=out.new_mark();drawing=1;}
        if(drawing&&!strengths[wheel])drawing=0;            // lifted off: the next mark is a new one
        if(!drawing)continue;

        // Every course has a threshold below which a mark stays invisible. Akina in the snow has no visible marks at all.
        const float threshold=s.mark_threshold[s.course];
        float darkness=0;
        if(threshold!=255.0f){
            darkness=(static_cast<float>(strengths[wheel])-threshold)*255.0f/(255.0f-threshold)*s.mark_strength[s.course];
            if(!s.outside_view)darkness*=s.mark_strength_inside[s.course];
            darkness=std::clamp(darkness,0.0f,255.0f);
        }
        out.extend_mark(e.mark[first+wheel],wheel,static_cast<int>(darkness));
    }
}

void update_tyre_effects(TyreEffects& e,std::int32_t (&kind)[8],const EffectScene& s,EffectOutput& out){
    update_tyre_smoke(e,kind,s,out);
    if(!s.wet)update_skid_marks(e,s,out);
}
}   // namespace idas3
