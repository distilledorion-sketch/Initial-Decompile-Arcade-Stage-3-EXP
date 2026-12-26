#include "lights.h"

namespace idas3 {

// Holding START for one second switches the headlights off, or on again. Pressing it again starts the count over.
LightSwitch player_switch(RaceProgress& race,bool lights_on,std::uint8_t held,std::uint8_t pressed){
    if(race.night!=1)return LightSwitch::Leave;
    if(pressed&kStartButton){race.lights_held=0;return LightSwitch::Leave;}
    if(!(held&kStartButton)||++race.lights_held!=60)return LightSwitch::Leave;
    race.lights_beam=!lights_on;
    return lights_on?LightSwitch::Off:LightSwitch::On;
}

// Takumi's blind attack. In your second race against him he stays close, from 4.8 m in front to 20 m behind, and once he has
// done that for four seconds he drives a stretch in the middle of Tsuchisaka without lights.
LightSwitch rival_switch(RivalLights& r){
    constexpr int kTakumiSecondRace=29,kFirstSegment=1440,kLastSegment=2249;
    if(r.race.mode==kVersusCabinet)return r.rival_flags&0x10000?LightSwitch::Off:LightSwitch::On;
    if(r.game_mode!=0||r.rival!=kTakumiSecondRace)return LightSwitch::Leave;
    if(r.gap>=-4.8f&&r.gap<20.0f)++r.race.rival_close;else r.race.rival_close=0;
    const int segment=r.race.player.segments;
    return r.race.rival_close>240&&segment>=kFirstSegment&&segment<=kLastSegment?LightSwitch::Off:LightSwitch::On;
}

namespace {
// Course 6 in the wet is lit the other way round: 0.6 less the course's number, so what is bright by the course's own numbers makes the car dark.
Vec3 car_light(const Vec3& light,int course,bool wet){
    if(course==6&&wet)return {0.6f-light.x,0.6f-light.y,0.6f-light.z};
    return light;
}
}   // namespace

Vec3 player_car_light(const Vec3& course_light,int course,bool wet){return car_light(course_light,course,wet);}

// Without lights the rival's car is only as bright as your own headlights make it: fully lit from 5 m in front of you, and
// black as soon as it is behind you.
Vec3 rival_car_light(const Vec3& course_light,int course,bool wet,bool night,bool lights_on,float gap){
    Vec3 light=car_light(course_light,course,wet);
    if(!night)return light;
    float scale=1;
    if(!lights_on&&gap>-5.0f){
        scale=-0.2f*gap;
        if(scale>1)scale=1;
        if(scale<0)scale=0;
    }
    return {light.x*scale,light.y*scale,light.z*scale};
}

bool in_tunnel(const CarSnapshot& player){
    for(int i=0;i<4;++i){const int code=player.surface[i]&15;if(code==6||code==7)return true;}
    return false;
}
}   // namespace idas3
