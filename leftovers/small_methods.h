// The last game routines that had no source anywhere in this project: small steps of screens, and a few one-liners. See README.md.
#pragma once
#include <cstdint>

namespace idas3 {

// The lose screen of the Bunta Challenge, one update.                                                             0C182B20
struct BuntaLossScreen {std::int32_t state;};               // 0 the talk, 2 closing
struct BuntaLossHost {
    virtual void read_input()=0;                            // 0C0F0560
    virtual bool start_pressed()=0;
    virtual void hurry_talk()=0;                            // 0C0FAD20
    virtual bool talk_over()=0;                             // 0C0FAA80
    virtual void close_panel()=0;                           // 0C0FAAA0
    virtual void stop_voice()=0;
    virtual bool panel_closed()=0;
    virtual void music_by_rival()=0;                        // 0C0F0760  the next race gets the rival's music (into 0C31CE0C), unless the card has flag 8192 or a music choice of its own
    virtual void leave()=0;
protected:
    ~BuntaLossHost()=default;
};
void update_bunta_loss(BuntaLossScreen& s,BuntaLossHost& host);

// Game over after a Bunta race: START skips to the end of the picture, which stays for five seconds.              0C189C20
struct GameOverPicture {std::int32_t updates,phase;};
void update_bunta_game_over(GameOverPicture& p,bool start_pressed,bool& leave);

// Three screens that only pass their update on to the screen inside, and leave when that has finished:            0C052300, 0C089B60, 0C187580
struct InnerScreen {virtual void update()=0;virtual bool take_finished()=0;protected:~InnerScreen()=default;};
bool update_outer_screen(InnerScreen& inner);               // true = leave

// Which two late pieces of Happogahara are drawn: the third course has other models for one of its versions.       0C041AE0
struct PiecePair {int first,second;};
constexpr PiecePair late_pieces(bool other_version){return other_version?PiecePair{62,59}:PiecePair{63,60};}

// The music a player chose in the options, as a menu starts.                                                      0C113F60
struct MusicChoice {std::int32_t unknown_0,unknown_4,track,kind;std::uint8_t changed;};
void open_music_choice(MusicChoice& m,std::int32_t suggested,std::uint32_t& player_flags,const std::uint8_t (&option)[2]);
}   // namespace idas3
