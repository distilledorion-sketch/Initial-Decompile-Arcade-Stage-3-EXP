#include "scenes.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr int kTsuchisakaByDay=7*2,kAkinaSnowAtNight=8*2+1; // course models
constexpr float kMoving=0.1f;                               // metres per update: 21.6 km/h
constexpr float kPuff=0.05f;                                // the first size of the smoke. In a race 1 or 0.2
bool moves(const CarSnapshot& c){return std::sqrt(std::fma(c.movement.x,c.movement.x,std::fma(c.movement.y,c.movement.y,c.movement.z*c.movement.z)))>kMoving;}
}

void update_scene_smoke(TyreEffects& e,std::int32_t (&kind)[8],const RecordedScene& s,EffectOutput& out){
    for(int i=0;i<std::min(s.cars,2);++i){
        const CarSnapshot& car=*s.car[i];
        const bool moving=moves(car);
        for(int wheel=2;wheel<4;++wheel){
            const int slot=i*4+wheel;
            std::uint32_t& smoke=e.smoke[slot];std::int32_t& now=kind[slot];
            const auto start=[&](SmokeKind k,std::uint32_t color){smoke=out.new_smoke();if(smoke){out.start_smoke(smoke,slot,kPuff,color);now=k;}};
            const auto end=[&]{out.end_smoke(smoke);smoke=0;now=kNoSmoke;};
            const int strength=s.wet?moving:car.slip_effect_a[wheel-2];

            // Brown dust from the roadside of Tsuchisaka, on a dry day
            bool dust=false;
            if(s.course_model==kTsuchisakaByDay&&!s.wet){
                dust=(car.surface[3-wheel]&32)!=0;
                if(dust){if(!smoke)start(kRoadsideDust,0xff8b5439);}
                else if(smoke&&now==kRoadsideDust)end();
            }
            if(strength>0){
                if(!smoke&&!dust)start(kTyreSmoke,0xffffffff);
                if(dust&&smoke&&now==kTyreSmoke)end();      // dust takes over at the next update
            }else if(!dust&&smoke)end();
            if(!smoke)continue;

            float opacity;
            if(s.course_model==kAkinaSnowAtNight)opacity=moving?0.6f:0;
            else if(s.wet)opacity=moving?0.4f:0;
            else if(dust)opacity=moving?0.5f:0;
            else opacity=static_cast<float>(strength)/255.0f;
            out.move_smoke(smoke,slot,opacity);
        }
    }
}

void update_scene_marks(TyreEffects& e,const RecordedScene& s,EffectOutput& out){
    for(int i=0;i<std::min(s.cars,2);++i)for(int wheel=2;wheel<4;++wheel){
        const int slot=i*4+wheel,strength=s.car[i]->slip_effect_b[wheel-2];
        if(!e.drawing[slot]&&strength){e.mark[slot]=out.new_mark();e.drawing[slot]=1;}
        if(!strength)e.drawing[slot]=0;                     // lifted off: the next mark is a new one
        if(e.drawing[slot])out.extend_mark(e.mark[slot],slot,strength);
    }
}

void update_scene_leaves(Leaves& leaves,std::int32_t& waits,const LeafScene& first_car,RandomNumbers& random){
    if(waits){--waits;move_leaves(leaves,slipstream_of(first_car.own_car,first_car.own->movement),random);return;}
    LeafScene s=first_car;s.opponent=nullptr;
    update_leaves(leaves,s,random);
}

void follow_lamps(std::int32_t& on,std::uint32_t car_flags,LampSwitch& out){
    const bool wanted=(car_flags&kLampsOff)==0;
    if((on!=0)==wanted)return;
    out.switch_lamps(wanted);
    on=wanted;
}

void start_scene_reflections(ReflectionPicture* const (&pictures)[2],const ReflectedCar (&cars)[2],bool backwards,int points,const std::int8_t (*walls)[kWalls]){
    for(int i=0;i<2;++i){
        if(!pictures[i]||!cars[i].there)continue;
        const int point=backwards?points-cars[i].point-1:cars[i].point;
        for(int wall=0;wall<kWalls;++wall)pictures[i]->strip[wall].shown=pictures[i]->strip[wall].next=walls[point][wall];
    }
}

// ---- Light at night --------------------------------------------------------------------------------------------------------------------------
namespace {
void set_up_spot(SpotLight& spot,bool wet){
    spot.opacity=0;
    spot.red=spot.green=spot.blue=wet?0.2f:0.5f;            // a wet road shines, and would be too bright (?)
    spot.inner=spot.outer=0x1555;                           // 30 degrees
    spot.full_to=60;spot.gone_at=100;
}
}

void light_scene(SpotLight& spot,bool wet,bool second_car,SceneLights& out){
    out.switch_lamps_on(0);
    out.lamps_on_road(0);
    if(second_car){
        out.lamps_on_car(0,1);
        out.switch_lamps_on(1);
        out.lamps_on_road(1);
        out.lamps_on_car(1,0);
    }
    set_up_spot(spot,wet);
    out.spot_on_road();
    out.spot_on_car(0);
    if(second_car)out.spot_on_car(1);
}

void light_film(SpotLight& spot,bool wet,int cars,SceneLights& out){
    set_up_spot(spot,wet);
    out.spot_on_road();
    for(int i=0;i<cars;++i){                                // the film switches the lamps itself, see film.h
        out.lamps_on_road(i);
        out.lamps_on_car(i,i);
        out.spot_on_car(i);
    }
}
}   // namespace idas3
