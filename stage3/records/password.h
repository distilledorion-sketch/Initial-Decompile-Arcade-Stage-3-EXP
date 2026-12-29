// The passwords the game shows for a record. The developer menu calls the screen "Internet ranking": they were typed in on Sega's ranking page
// together with the driver's name. (?) The page is long gone.
#pragma once
#include <cstdint>

namespace idas3 {

// What the 14-letter password for a course time says.
struct TimePassword {
    std::uint32_t course,direction,wet;
    std::int32_t time;
    std::uint32_t car;
    std::uint32_t manual,at_night;      // manual: the card's gearbox now (card +68), not the one the time was driven with. at_night: the card's mark for that time (0C10BC80)
    std::uint8_t name[5];               // letter codes; not in the password, but it only opens with the right name
    std::uint32_t driver;               // the driver's number on the card; ten bits go into the password
};
// What the 16-letter one says. Nothing calls its two routines (0C0DE6E0, 0C0DE860) and their addresses stand nowhere in the program: unused.
struct ScorePassword {std::uint32_t first,second,value;std::uint8_t name[5];std::uint32_t driver;};

struct PasswordTables {
    const std::int32_t (*slowest)[10];  // 0C261648  by weather and course: times are stored as the distance to these
    const std::uint32_t* spread_a;      // 0C261698  32: where each bit goes
    const std::uint32_t* spread_b;      // 0C261718  32
    const std::uint32_t* bytes;         // 0C2618E8  256: a byte for a byte
    const std::uint32_t* bytes_back;    // 0C261CE8
    const std::uint32_t *order_14,*order_14_back,*order_16,*order_16_back;      // 0C261818, 0C261850, 0C261798, 0C2617D8
    const std::uint32_t *letters,*letters_back;     // 0C261888, 0C2618B8  the twelve letters used
};
enum class PasswordCheck : std::int32_t {Good=0,Misspelt=-1,WrongDriver=-2};

void make_password(std::uint32_t (&out)[14],const TimePassword& p,const PasswordTables& t);                    // 0C0DE100
PasswordCheck read_password(TimePassword& p,const std::uint32_t (&in)[14],const PasswordTables& t);            // 0C0DE2C0; name and driver must be set
void make_password(std::uint32_t (&out)[16],const ScorePassword& p,const PasswordTables& t);                   // 0C0DE6E0
PasswordCheck read_password(ScorePassword& p,const std::uint32_t (&in)[16],const PasswordTables& t);           // 0C0DE860
}   // namespace idas3
