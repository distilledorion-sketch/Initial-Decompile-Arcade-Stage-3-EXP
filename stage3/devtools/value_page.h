// The page of the camera tool: rows with a name and one to three numbers. In the original a row is an iMenuNode, its numbers an iMValue: iMValueF for real numbers,
// iMValueI for whole ones, iMValueU for angles, which are shown in hexadecimal.
//
//   > POSITION        [   1.750]     0.000     6.100
//
// Up and down choose the row, left and right the number in it (the one in brackets). SHOT2 raises it, SHOT1 lowers it, the same buttons of the second joystick do
// ten steps at once. SHOT3 carries out what the row stands for.
#pragma once
#include "desk.h"

namespace idas3 {

template<class T>struct Numbers {       // 24 bytes
    std::int32_t count;                 // 1 to 3
    std::uint32_t methods,at;
    T upper,lower,step;
};
template<class T>void set_limits(Numbers<T>& n,T* numbers,T step,T upper,T lower);          // 0C0D9200, 0C0D9560, 0C0D98C0; also moves the numbers inside
template<class T>void raise_number(const Numbers<T>& n,T* numbers,int which);               // 0C0D92A0, 0C0D9600, 0C0D9960
template<class T>void lower_number(const Numbers<T>& n,T* numbers,int which);               // 0C0D92E0, 0C0D9640, 0C0D99A0

struct ValueRow {                       // iMenuNode, 48 bytes
    std::uint32_t links[3],methods;
    std::int32_t name_length;
    std::uint32_t name;
    std::int32_t shows_numbers,number;  //  24  number: what other code asks for, not the place on the page
    std::int32_t parts,part;            //  32  how many numbers, and the chosen one
    std::uint32_t numbers;              //  40
    std::int32_t command;               //  44  what SHOT3 means here; 0 = nothing
};
static_assert(sizeof(ValueRow)==48);
struct ValuePage {                      // 52 bytes
    std::uint32_t list[9];
    std::int32_t row,rows,held;         //  36
    std::int32_t command;               //  48  for one update: the row SHOT3 was pressed on
};
static_assert(sizeof(ValuePage)==52);
struct ValueSteps {virtual void step(const ValueRow& row,int by)=0;protected:~ValueSteps()=default;};       // 0C14E1A0, 0C14E1E0
void update_value_page(ValuePage& p,ValueRow* const* rows,const Desk& d,ValueSteps& s);     // 0C14E920
// Drawing (0C14EC80, 0C14E0E0): all names from column 2 on, all numbers behind the longest name, a ">" in front of the row.
}   // namespace idas3
