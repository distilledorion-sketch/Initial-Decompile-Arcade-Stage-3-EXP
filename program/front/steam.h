#pragma once
// The few things needed from Steam: lobbies to find each other, and packets that find their way through routers. Uses Valve's own steam_api64.dll beside the program and their free test game "Spacewar" (480).
#include <string>
#include <memory>
#include <cstdint>
struct Wire;
namespace steam{
std::string start();                          // empty: ready, else what is wrong. Only called when the player chooses something with Steam
void stop();
void pump();                                  // keeps Steam going; often, by whoever uses it
std::unique_ptr<Wire>wire(uint64_t peer);
// Lobbies. All of them wait for Steam's answer; `stopped` ends the waiting
using Stop=bool(*)();
uint64_t createLobby(const char*code,int stage,bool open,Stop);   // 0: did not work
struct Lobby{uint64_t id;int stage;};
int findLobbies(const char*code,Lobby*out,int most,Stop);         // code: null = everybody who looks for an opponent. -1: Steam did not answer
uint64_t join(uint64_t lobby,Stop);           // the other player, 0: too late
uint64_t whoCame(uint64_t lobby);             // into the own lobby, 0: nobody yet
void joinable(uint64_t lobby,bool);void leave(uint64_t lobby);
std::string name(uint64_t player);
}
