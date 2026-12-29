// Cards of the first two versions of the game. They cannot be played on: the machine takes over a few things and sells a new card.
//
// Kept: name, car, colour, gearbox, points, which tuning course the car follows, player number, camera. The old uses are added to the new card's 51.
// Lost: fitted parts, best times, the story and the record against other players. The second version's card does hold all of these.
#pragma once
#include "card.h"

namespace idas3 {

#pragma pack(push,1)
struct FirstCard {                      // "BFF7"
    std::uint32_t points,name;          //   0  five letters as digits of a number in base 78
    std::uint8_t unknown_8[8];          //   8  rivals
    std::uint32_t parts:24,retired:1,unknown_16:7;           //  16
    std::uint8_t unknown_20[44];        //  20  times
    std::uint32_t course_printed:4,manual:1,colour:3,unknown_64:3,tuning_course:2,tuning_step:6,car:5,unknown_64b:8;            //  64
    std::uint32_t ero:1,player_number:10,outside_view:1,unknown_68:20;           //  68
    std::uint8_t uses_left,unknown_73[123];                  //  72
};
struct SecondCard {                     // "BFS0"
    std::uint32_t points;               //   0
    std::uint8_t name[5],rivals[7];     //   4
    std::uint32_t course_printed:6,manual:1,outside_view:1,unused_16:1,colour:3,tuning_course:3,tuning_step:6,player_number:10,unused_16b:1;    //  16
    std::uint32_t night:24,car:5,ero:1,retired:1,tuning_done:1;                  //  20
    std::uint32_t maintenance_done:1,shop_visits:2,unknown_24:3,uses_left:6,wins:10,losses:10;                 //  24
    std::uint8_t unknown_28[164];       //  28
    std::uint32_t best_level:5,table:3,extra:2,uses_left_64:1,unknown_192:21;    // 192  the seventh bit of the uses, squeezed in later
};
#pragma pack(pop)
static_assert(sizeof(FirstCard)==196&&sizeof(SecondCard)==196&&offsetof(FirstCard,uses_left)==72);

constexpr int kUses=51;                 // of a new card
// Both expect the player data of a new player.
void take_over(PlayerData& p,const FirstCard& c);           // 0C165120
void take_over(PlayerData& p,const SecondCard& c);          // 0C166460
}   // namespace idas3
