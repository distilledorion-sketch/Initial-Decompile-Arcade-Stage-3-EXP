// What is physically on the magnetic stripe: three tracks of 69 bytes, scrambled.
#pragma once
#include "card.h"

namespace idas3 {

// Stripe layout, 207 bytes:   0  key (4)    4  scrambled data (134)    138  "SEGABHR3" (8)    146  scrambled data (61)
// The name of the game starts the third track, so the card can be recognised without unscrambling anything.
constexpr int kStripe=207,kOnStripe=195;                    // 195 bytes of data fit
struct GameTag {char letters[8];};
constexpr GameTag kFirstVersion{{'S','E','G','A','B','F','F','7'}},kSecondVersion{{'S','E','G','A','B','F','S','0'}},kThirdVersion{{'S','E','G','A','B','H','R','3'}};

extern std::uint32_t stripe_key[3];       // the fixed part of the key. Not given here: it stands at 0C157378 in your own copy of the program
void scramble(std::uint32_t key,const std::uint8_t* from,std::uint8_t* to,int bytes);                 // 0C1572C0; doing it twice gives the original back
void make_stripe(std::uint8_t (&stripe)[kStripe],const std::uint8_t (&data)[kOnStripe],std::uint32_t key);         // 0C0AFC60
bool read_stripe(std::uint8_t (&data)[kOnStripe],const std::uint8_t (&stripe)[kStripe],const GameTag& tag);        // 0C0AFD00, 0C0AFDC0, 0C0AFE80; false = made by another game
}   // namespace idas3
