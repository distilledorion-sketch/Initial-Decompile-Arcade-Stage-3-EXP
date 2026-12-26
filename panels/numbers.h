// How numbers and times get onto the screen. Every panel uses these few parts, and the rest of this folder only says "this number, there".
//
// A number is a row of places for digits, from right to left, a sheet of pictures, and the picture of the zero; the nine others follow it. The value
// comes as eight decimal digits packed into one word, four bits each. The names beginning with i are the original's (they are in the program).
//
// Worth knowing:
// - No number is ever lined up on the left. The rightmost digit has a fixed place, and zeros in front are left out.
// - Three pictures' worth of digits exist for some numbers: one set for normal, one for "faster" or "behind" in another colour. They are other
//   pictures, not a tint.
// - A number that goes down (you are behind) blinks: 50 updates on, 10 off.
// - A time has no tens of minutes on the screen unless it needs them. The two marks (' and ") are one picture for the whole time.
#pragma once
#include "pictures.h"

namespace idas3 {

// ---- Taking a value apart ------------------------------------------------------------------------------------------------------------------
std::uint32_t packed_decimal(std::int32_t value);           // 0C156720  the last eight digits. The top bit marks a negative number
std::uint32_t packed_time(std::uint32_t time);              // 0C1568A0  h mm ss ttt, from clocks of 6,000 a second
void time_text(char text[12],std::uint32_t packed);         // 0C156A40  the same as text: 0'00'00"000. A digit above 9 becomes a dash
std::uint32_t packed_seconds(std::uint32_t time);           // 0C1569A0  whole seconds, three digits. After 999 it starts again at 0
struct SplitDecimal {std::int32_t digits;std::uint32_t low,high;};
SplitDecimal split_decimal(std::uint32_t value);            // 0C0DD620  how many digits, the last eight, and those before them. 0 has no digits at all

// Zeros in front are left out, but one digit always stays before the decimal point.
int digits_to_show(std::uint32_t packed,int places,int decimals,int before);        // `before` stays when there is nothing to leave out in the first place

// ---- Drawing ---------------------------------------------------------------------------------------------------------------------------------
struct DigitScreen {virtual void picture(int number,Spot at,float width,float height)=0;protected:~DigitScreen()=default;};

struct NumberRow {                                          // iPolNum, 36 bytes
    std::uint32_t methods;
    std::int32_t shown;                                     //  4  how many digits
    std::int32_t zero;                                      //  8  the picture of 0
    std::uint32_t places,sheet;                             // 12  game address of the Places, rightmost digit first
    float width,height;                                     // 20
    float right,up;                                         // 28  moves the whole row
};
void draw_number(const NumberRow& n,const Spot* places,std::uint32_t packed,DigitScreen& screen);                   // 0C0DBB20
void draw_no_number(const NumberRow& n,const Spot* places,int digits,DigitScreen& screen);         // 0C0DBC40  dashes: the picture after the 9

struct RealNumber {std::uint32_t row;std::int32_t places,decimals;};                // iPolRealNum. The point itself is a picture of the panel
void draw_real_number(const RealNumber& r,NumberRow& n,const Spot* places,std::uint32_t packed,DigitScreen& screen);                  // 0C0DBF80

struct TimeRow : NumberRow {                                // iPolTime, 68 bytes
    std::int32_t most;                                      // 36  how many digits the row was made with (0C0DC780): 6 or 7 in this game. With 7 the tens of minutes show only when there are any
    std::int32_t marks;                                     // 40  the picture with ' and ", -1 = none
    Spot marks_at;                                         // 44
    float marks_width,marks_height,unknown_64;              // 56
};
void draw_time(TimeRow& t,const Spot* places,std::uint32_t packed,DigitScreen& screen);                             // 0C0DCB80

struct NoTimeRow : TimeRow {std::int32_t dash;float dash_width,dash_height;};       // iPolTimeBar, 80 bytes
void draw_no_time(const NoTimeRow& t,const Spot* places,DigitScreen& screen);      // 0C0DD540  -'--"---

// The distance to the rival in metres with one decimal: how far ahead, or how far behind. iPolPlusMinus, 96 bytes.
struct Lead : NumberRow {
    std::int32_t places_used;                               // 36
    std::int32_t zero_ahead,zero_behind;                    // 40  two sets of digits
    std::int32_t plus,minus,level,ahead_label,behind_label; // 48
    Spot sign;                                             // 68
    std::int32_t decimals,updates;                          // 80
    std::int32_t ahead_unit,behind_unit;                    // 88  the last picture drawn, behind the label: one when ahead or level, one when behind. Nothing in this game makes such a row (0C0DCBE0 is never called), so there is no picture to look at
};
static_assert(sizeof(NumberRow)==36&&sizeof(TimeRow)==68&&sizeof(NoTimeRow)==80&&sizeof(Lead)==96);
void draw_lead(Lead& l,const Spot* places,float metres,DigitScreen& digits,Sheet& sheet);                            // 0C0DCF40
void draw_no_lead(const Lead& l,Sheet& sheet);              // 0C0DCE80  nobody to compare with: a row of minus signs
}   // namespace idas3
