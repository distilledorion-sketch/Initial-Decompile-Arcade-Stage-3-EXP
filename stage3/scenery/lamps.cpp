#include "lamps.h"

namespace idas3 {

static void give_colour(const SpotLight& l,ChipLamp& chip,LampKind kind,float brightness){
    chip.kind=kind;chip.opacity=l.opacity;
    chip.red=l.red*brightness;chip.green=l.green*brightness;chip.blue=l.blue*brightness;
}
static void give_colour(const LightInMemory& l,ChipLamp& chip,LampKind kind,float brightness){
    chip.kind=kind;chip.opacity=l.opacity;
    chip.red=l.red*brightness;chip.green=l.green*brightness;chip.blue=l.blue*brightness;
}
static void give_reach(const SpotLight& l,ChipLamp& chip){chip.full_to=l.full_to;chip.gone_at=l.gone_at;}

void give_parallel(const ParallelLightInMemory& l,LampPlace& place,ChipLamp& chip,float brightness){
    place.direction=l.direction;
    give_colour(l.light,chip,kParallelLamp,brightness);
}
void give_point(const PointLightInMemory& l,LampPlace& place,ChipLamp& chip,float brightness){
    place.position=l.position;
    chip.full_to=l.full_to;chip.gone_at=l.gone_at;give_colour(l.light,chip,kPointLamp,brightness);
}
void give_spot(const SpotLight& l,LampPlace& place,ChipLamp& chip,float brightness){
    place.position=l.place;place.direction=l.direction;
    give_reach(l,chip);chip.inner=l.inner;chip.outer=l.outer;
    give_colour(l,chip,kSpotLamp,brightness);
}
}   // namespace idas3

namespace idas3 {

void start_lights(LightRowInMemory& row){
    row.count=0;row.surroundings={0.2f,0.2f,0.2f};row.strength=1;
}
void add_light(LightRowInMemory& row,Address<LightInMemory> light){
    if(row.count>=kChipLights)return;
    row.lights[row.count++]=light;
}
void hand_lights(const Vec3& surroundings,float strength,const LightInMemory* const* lights,int count,ChipLights& chip,ChipPlaces& out){
    chip.unknown_0=160;
    chip.surroundings=chip.surroundings_again=surroundings;
    for(auto& word:chip.in_use)word=0;
    int place=0;
    for(int i=0;i<count&&place<kChipLights;++i){
        if(!lights[i]->on[0])continue;
        for(auto& word:chip.in_use)word=static_cast<std::uint16_t>(word|1u<<place);
        out.give(i,place++,strength);
    }
    out.lights_ready();
}
}   // namespace idas3
