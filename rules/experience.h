// Levels in two-cabinet play (0C16E020): 100 points make a level.
#pragma once
#include <cstdint>
namespace idas3 {
struct PlayerRecord {std::int32_t wins,losses,level,best_level,points,opponent_level,run,second_run;};    // 0C31CB6C
struct LevelChange {bool up,down;};
LevelChange record_result(PlayerRecord& p,bool won);
}   // namespace idas3
