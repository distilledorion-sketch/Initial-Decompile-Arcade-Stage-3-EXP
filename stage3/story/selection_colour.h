// The menu for the car's colour (D2S_SelColor). It is shown to a player whose card has none, because it comes from an older version of the game in
// which this car had fewer paints (?). What the program itself says: the screen comes after the card is read when bit 22 of the player's flags is set, which Sega calls SELFLAG_INTGRCOLOR (cards/session.cpp). The lever goes through the colours, the accelerator asks "this one?", the wheel answers.
#pragma once
#include "selection.h"

namespace idas3 {

struct ColourMenu {                     // from +456
    std::uint32_t lever;                // the moving picture of the gear lever. Init (0C1703C0) always makes it, so the checks for 0 in Exec are never true
    std::int32_t updates,held,fade;     // 460
    std::int32_t closing;               // 472
    std::uint32_t unknown_476,overlay;
    std::int32_t phase;                 // 484
    std::uint32_t unknown_488[8];
    std::int32_t answer;                // 520  0 yes, 1 no
    std::int32_t chosen,original;       // 524
    std::uint8_t unknown_532,time_up;   // 533
};
struct ColourScreenInMemory {           // D2S_SelColor, 540 bytes
    MenuScreenInMemory screen;
    std::uint32_t unknown_440[2];
    std::uint32_t cars;                 // 448  the list of cars handed in when the screen is made; the first one is shown and gets the colour (fit_colour, refresh_car in 0C170C40)
    std::uint32_t unknown_452;
    ColourMenu menu;                    // 456  its word at 492 is the dial
    std::uint32_t unknown_536;
};
static_assert(sizeof(ColourScreenInMemory)==540&&offsetof(ColourScreenInMemory,menu)==456);
struct ColourMenuWork {
    ColourMenu& menu;std::uint32_t& route;std::int32_t& clock;std::int32_t& colour;
    int colours;                        // how many this car has (0C133B00)
    WheelDial& dial;                    // two positions
    bool changing_course;std::uint32_t next_menu,next_menu_if_changing;      // +76, +80
    std::uint32_t& done;                // 0C31CE60
    MenuOutput& out;
};
// Returns the colour to put on the car in the picture, -1 = leave it.                                               0C170C40
int update_colour_menu(ColourMenuWork& w,const MenuInput& in);
}   // namespace idas3
