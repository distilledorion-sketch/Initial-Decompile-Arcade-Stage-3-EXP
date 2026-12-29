// The start of a game on a linked cabinet: is there somebody to race, does the player want to, and does he accept challenges later on?
#pragma once
#include "versus.h"

namespace idas3 {

// CabinetState::mode, 0 to 16. Each cabinet shows how far its player has got.
enum CabinetMode : int {
    kNobody=0,kStarting=1,kGoesFirst=2,kWaitsForOther=3,kAlone=4,               // 1 when a game starts (0C050B60); 2, 3 and 4 are set only by the two waiting screens below (0C175BA0, 0C1767A0)
    kDecided=5,                         // has said whether he accepts challenges
    kInGame=12,kRacing=13,              // 12: in a game, on its screens before and between races. 13: from the moment a race starts (0C05BEE0); a challenge puts it back to 12 (0C05C040)
    kRaceOver=14,kGameOver=15           // 14: the race has ended and was not broken off by a challenge (0C05C280). 15: the game's last step, in all three kinds of game (0C07AB60, 0C089140, 0C08E400)
};

// Two players may insert coins at the same moment. Whoever is alone goes on at once.
enum class Lobby {Undecided,Ask,WaitForOther,Alone};
struct LobbyWait {std::int32_t updates;};
Lobby update_lobby(LobbyWait& w,Cabinets& c,ModeFlags& f,bool time_up);          // 0C175BA0

// The next screen asks "do you accept challenges?" (0C172880). The answer becomes kOpen. The test menu can make it yes for everybody.

// Somebody is already playing and accepts challenges. The screen shows who it is and asks whether to challenge him. 0C16F640
enum class ChallengeStep : std::int32_t {FadeIn=0,Choosing=1,Waiting=2,Gone=3,Chosen=4,FadeOut=5,FadeOutAfterGone=6};
struct ChallengeScreen {
    ChallengeStep step;
    bool curtain;
    std::int32_t curtain_time;
    bool accepted;
    std::int32_t challenge;             // 0 play alone, 1 challenge
    std::int32_t updates;               // in this step
};
enum class ChallengeResult {None,JoinSession,PlayAlone,Race,OpponentGone};
ChallengeResult update_challenge(ChallengeScreen& s,int choice,bool confirmed,bool time_up,const CabinetState& other,ModeFlags& f,bool& done_choosing);
}   // namespace idas3
