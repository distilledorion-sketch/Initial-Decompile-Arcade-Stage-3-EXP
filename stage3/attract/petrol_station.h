// The petrol station: between games three people talk about the player's card, about racing a second cabinet, or about the ranking on the Internet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

enum StationTopic : std::int32_t {TheCard,LinkedRace,InternetRanking};
struct StationLine {std::int32_t speaker;const char* text[3];};           // speaker 0 the one in the middle, 1 the tall one on the right, 2 the one on the left
struct StationTalk {const StationLine* line;std::int32_t count;};         // 0C2FBF58, one per topic: 17, 18 and 14 lines

struct PetrolStation {
    enum Phase : std::int32_t {FadingIn,NextLine,Talking,FadingOut} phase;
    std::int32_t shown_for;             // updates
    bool fading;std::int32_t darkness;  // 0 to 15
    std::int32_t topic,line,speaker;    // a new cabinet starts with topic 2, so that the first talk is about the card
    bool speech_bubble;
    bool makers_scroll_past;            // the makers of the parts
    bool web_address;                   // picture 56: a sign with the address
    bool no_link,no_card;               // "SetNoLinkGame", "SetNoCardGame"
};
struct StationInMemory {                // iGasStand, 412 bytes, as it lies in memory
    std::uint8_t unknown_0[88];
    std::int32_t shown_for,phase;       //  88
    std::uint32_t unknown_96;
    std::int32_t fading,darkness,topic,line,speaker;        // 100
    std::uint8_t unknown_120[152];
    std::int32_t view_angle;            // 272  of both sheets
    std::uint8_t unknown_276[84];
    std::uint32_t latin_font,sheet,second_sheet;            // 360  enSprite, two iSprPol
    std::uint32_t talk_lines;           // 372  the StationLines of the topic
    std::uint32_t picture_grid;         // 376
    std::int32_t makers_scroll_past;    // 380
    float scroll;                       // 384  where the makers' names are
    std::int32_t speech_bubble;         // 388
    float bubble[3];                    // 392  its place
    std::int32_t web_address;           // 404
    std::uint8_t no_link,no_card,unknown_410[2];            // 408
};
static_assert(sizeof(StationInMemory)==412&&offsetof(StationInMemory,view_angle)==272&&offsetof(StationInMemory,talk_lines)==372);
void open_station(PetrolStation& s);                                       // part of 0C0D0440
bool update_station(PetrolStation& s,const StationTalk (&talks)[3]);       // 0C0D0D20  true: the next screen
}   // namespace idas3
