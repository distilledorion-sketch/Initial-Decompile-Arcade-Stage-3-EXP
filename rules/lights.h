// Headlights in night races: who can switch them off, and what that does to the picture.
#pragma once
#include "rules.h"

namespace idas3 {

enum Buttons : std::uint8_t {kViewButton=0x10,kStartButton=0x80};          // on 0C92ECE0 (held) and 0C92ED00 (just pressed)
enum class LightSwitch {Leave,On,Off};

LightSwitch player_switch(RaceProgress& race,bool lights_on,std::uint8_t held,std::uint8_t pressed);      // part of 0C05C040

struct RivalLights {                    // part of 0C0638C0
    RaceProgress& race;
    int game_mode,rival;                // 0C31C99C, 0C31C9B4
    float gap;                          // metres, positive = player in front
    std::uint32_t rival_flags;          // of the published car; bit 16 = the other player's lights are off
};
LightSwitch rival_switch(RivalLights& r);

// The light that falls on a car, from the course's own light where the car is.
Vec3 player_car_light(const Vec3& course_light,int course,bool wet);                                       // part of 0C063280
Vec3 rival_car_light(const Vec3& course_light,int course,bool wet,bool night,bool lights_on,float gap);    // part of 0C0638C0

// On course 7 (Tsuchisaka) in the rain an extra layer of the player's car (+E0) is drawn while a wheel is on tunnel road, codes 6 and 7. Bit 0 of that word is the layer of reflections (cars/assembly.h): in the rain the car has none except in the tunnel
bool in_tunnel(const CarSnapshot& player);             // part of 0C063280

}   // namespace idas3
