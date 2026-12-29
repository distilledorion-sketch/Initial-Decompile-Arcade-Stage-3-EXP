// What the program can tell about itself and the machine: a hidden code that shows the serial numbers of the boards, a page of loads and free memory, a switch that
// freezes the game, and the check of the button board.
#pragma once
#include "../devtools/desk.h"

namespace idas3 {

// ---- The numbers of the boards ------------------------------------------------------------------------------------------------------------------------------------
// While nobody plays: hold the brake more than half way, leave the accelerator alone, touch no button, and push the gear lever twice down, twice up, twice down, twice
// up. "MAIN BD ID" and "DIMM BD ID" stand on the screen for ten seconds. (DDUUDDUU at 0C2F4E38; the attract mode calls this in every update, 0C02CA00.)
struct BoardNumbers {std::int32_t updates_left,right_so_far;};
struct CodeInput {std::uint16_t accelerator,brake;Desk desk;bool other_shot3;};             // other_shot3: SHOT3 or 4 of the second joystick, which also spoils the code
bool show_board_numbers(BoardNumbers& b,const CodeInput& in);               // 0C075F20  true: draw them
constexpr char kBoardCode[]="DDUUDDUU";

// ---- Freezing the game --------------------------------------------------------------------------------------------------------------------------------------------
// The outermost loop (0C021440) runs an update only if the word at 0C99A8C8 is not 0. This routine was meant to set it: left freezes the picture and lets it go again,
// right moves on by one update. It is still in the program's list of methods, but nothing calls it, so the word stays 1. Whoever sets it to 0 freezes the game.
struct FrameGate {std::int32_t run,left_was_held,right_was_held;};          // 0C99A8C8
void update_frame_gate(FrameGate& g,std::uint8_t& frozen,DeskPanel k);      // 0C021860

// ---- The page of loads --------------------------------------------------------------------------------------------------------------------------------------------
// Another method nothing calls any more, 0C021580: date and time, "CPU Pow", "TEX", "Render" in percent, the length of five display lists, free memory of both heaps,
// free texture memory, buttons and levers as numbers, and the state of the sound driver.
struct Loads {float processor,textures,drawing;};           // percent. 100 is one sixtieth of a second, or all of the texture memory
Loads measure_loads(int microseconds,std::uint32_t texture_bytes,std::uint32_t texture_bytes_free,int drawing_microseconds);

// ---- The board with the buttons ------------------------------------------------------------------------------------------------------------------------------------
struct ButtonBoard {                    // 172 bytes, from 0C9900C0. What the board says about itself after switching on
    std::uint8_t unknown_0[148];
    std::int8_t players;                // 148  at least 2: the gear lever is on the second player's joystick
    std::int8_t buttons;                // 149  for each, at least 13
    std::uint8_t unknown_150;
    std::int8_t levers;                 // 151  any number: wheel and pedals (?)
    std::uint8_t unknown_152[20];
};
static_assert(sizeof(ButtonBoard)==172);
enum class BoardCheck {Fine,NotConnected,NotGoodEnough};    // the others stay on the screen until the test button is pressed, which starts the machine again
BoardCheck check_button_board(int number,const ButtonBoard& b);             // 0C0573E0  number: which one answered, 0 = none
}   // namespace idas3
