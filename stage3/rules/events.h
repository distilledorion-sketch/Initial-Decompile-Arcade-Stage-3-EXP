// Two events that go on beside the race for two seconds: the time extension sign, and the blinking difference to the record at the end of a section.
// The race starts them when the player's car crosses a line (0C068680, 0C0688A0) and forgets them.
#pragma once
#include "display.h"

namespace idas3 {

constexpr std::int32_t kEventUpdates=120;                   // both
// ATimeExtension. The sign has to be asked for in every update; goal, won, lost and the others are stronger. Returns true when the event is over. 0C05B0E0
bool update_time_extension(std::int32_t& updates_left,std::int32_t& sign);
// ADifferent. Out of 14 updates the difference is shown in 8. It stays on at the end; the section display takes it away. 0C05B340
bool update_difference(std::int32_t& updates_left,std::uint32_t& show);
}   // namespace idas3
