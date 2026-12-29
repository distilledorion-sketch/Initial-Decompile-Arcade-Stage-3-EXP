// One update of everything that moves in a race (original routine 0C159920).
#pragma once
#include "../contact/contact.h"
#include "../driving/driving.h"
#include "../rival/rival.h"

namespace idas3 {

struct Race {
    Driving& driving;                   // the player's car; settings.gap and boost_off are refreshed by the caller
    Contact& contact;
    RivalDriving& rival;
    CarSnapshot* shared;                // 0C8FF388  copies of both cars from the end of the last update: [0] player,
                                        //           [1] the other car, which in a two-cabinet race comes over the link
    CarSnapshot& safe_snapshot;         // 0C8FF580  the last update with all four wheels on the road
    PlayerCar& safe_car;                // 0C9009F0
    const CarShape* shapes;             // 0C2700F4
    std::int32_t& crash_sound_ready;    // 0C31FD44
    std::uint32_t& random_seed;         // 0C37C778
    std::int32_t& update_counter;       // 0C900EBC
    bool note_state;                    // bit 7 of 0C92ED00
    float* noted_state;                 // 0CAA9718  position, rotation and pedals; nothing reads it (?: a debug aid)
};

void update_race(Race& r);
void update_player(Race& r);            // 0C157AE0

}   // namespace idas3
