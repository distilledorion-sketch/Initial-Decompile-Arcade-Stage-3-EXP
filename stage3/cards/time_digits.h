// Times written as eight decimal digits, four bits each: h mm ss ttt as in 0x01234567 = 0 hours, 12 minutes, 34.567 seconds. Two routines of the developers use them: made-up times
// for a test card (0C167A80) and the binding of a card's bits (0C1AC280).
#pragma once
#include <cstdint>

namespace idas3 {

// In the game's unit, 1/6000 second. 0C156800
constexpr std::int32_t time_from_digits(std::uint32_t digits){
    const auto digit=[digits](int place){return static_cast<std::int32_t>(digits>>4*place&15);};
    const std::int32_t minutes=(digit(7)*6+digit(6))*10+digit(5);
    const std::int32_t seconds=(minutes*6+digit(4))*10+digit(3);
    return ((seconds*10+digit(2))*100+digit(1)*10+digit(0))*6;
}
}   // namespace idas3
