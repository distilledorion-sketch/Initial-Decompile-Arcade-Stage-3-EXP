// The other cabinet's race, live. While one of two linked cabinets races and nobody plays at the other, the idle one shows that race. Class ARelay.
//
// The cars are not simulated a second time: they are put where the messages of the other cabinet say (versus/link.h), 60 times a second, and trackside cameras
// follow them as in a replay. This file is what is laid over the picture, and it is made to bring the next player to the seat: the name and the level of the
// one who drives, and, in turn, how many races he (or she) has won in a row and how many points it is worth to stop that.
//
// Pictures come from two sheets, /driveA/model/adv_replay/adv_replay and adv_replay2. What is on them
// was looked at. The first has only the words LIVE and REPLAY. The second: "driver", "battle level", "accepting battle race challengers", the words that follow
// the name (he "is currently accepting" them), an empty board, a board for the races won in a row, a board with the points for whoever beats him, ten digits.
#pragma once
#include "../panels/pictures.h"
#include "../versus/link.h"
#include <string>

namespace idas3 {

// Which of the cabinets is "the other one"? The first in the list that is not this one and is not absent. -1: there is none; the original
// then goes on with address 0. It has this loop in many places. part of 0C06E1A0, 0C06EC00, 0C06EF20
int other_cabinet(const CabinetState* const* cabinets,int count,int own);

// A name in a message is up to five letters, one byte each, and ends with DD if it is shorter. 0C057380
struct NameCodes {std::int32_t code[5];};                   // 0 behind the end. The number plate of the car is made from them too (0C057280, cars/assembly.h)
NameCodes name_codes(const CabinetState& other);

struct RelayLabels {                    // 1,340 bytes into the screen
    std::uint32_t unknown_0[10];
    std::int32_t updates;               // 40  the clock of everything that moves here
    std::uint32_t font;                 // 44
    std::uint32_t name,strip_name,level;// 48  three texts: the name, the name once more below it, the level
    std::int32_t letters;               // 60  of the name
};
static_assert(sizeof(RelayLabels)==64);

struct RelayText {                      // the texts, in the game's Japanese lettering (panels/text.h)
    std::string name,level;
    std::string letters_needed;         // a font only loads the letters it is told about
    float letter_width;                 // the player's own name 16, the name for somebody without one 13
};
struct RelayGlyphs {                    // letters as texts of their own
    virtual std::string of_name(int code)=0;                // 0C33B2E0, 0 to 220. Anything else counts as 0
    virtual std::string of_digit(int digit)=0;              // 0C33B65C
    virtual std::string no_name()=0;    // 0C191800
    virtual int no_name_letters()=0;    // 0C1917A0
protected:
    ~RelayGlyphs()=default;
};
constexpr int kLastNameCode=220;
std::string level_text(int level,RelayGlyphs& glyphs);      // 0C1916E0  a negative number shows nothing or nonsense, but there is none
RelayText relay_text(RelayLabels& l,int letters,const NameCodes& name,int level,RelayGlyphs& glyphs);                // middle of 0C06E1A0, 0C191680. Starts the clock
struct RelayTextOutput {virtual void write(float x,float y,const std::string& text)=0;protected:~RelayTextOutput()=default;};
void write_relay_text(const RelayLabels& l,const RelayText& t,RelayTextOutput& out);                               // end of 0C06E1A0. In pixels from the top left

struct RelayPanel {                     // the second sheet
    virtual void fade(int picture,float opacity)=0;         // 0C16E860
    virtual void full_size()=0;         // 0C145900
    virtual void show(int picture)=0;
    virtual void show_moved(int picture,Spot by)=0;
protected:
    ~RelayPanel()=default;
};
constexpr int kStreakPictureTurn=400;   // updates: the two boards take turns, three seconds each
constexpr int kPointsPerWin=2000,kMostStreakPoints=20000;         // 0C1924A0, 0C1924C0: what the winner gets for ending a streak, see versus
// `streak`: races the other player has won in a row. 0C06F5C0
void draw_relay_panel(RelayLabels& l,int streak,RelayPanel& panel);
}   // namespace idas3
