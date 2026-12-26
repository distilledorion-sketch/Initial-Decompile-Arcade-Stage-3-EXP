// Entering the driver's name: up to five letters, turned with the steering wheel. Some names are not accepted.
#pragma once
#include "player_data.h"

namespace idas3 {

struct NameLetter {std::int32_t code,key;};                 // code: what is stored and shown.  key: which entry of the three keyboards it came from
struct NameKey {std::int32_t code,add_dots,add_circle,has_dots,has_circle,unknown_20;};         // 0C2690C8  dots and circle: the Japanese marks that change ka to ga, ha to pa
struct ForbiddenName {const char *name,*instead;};          // 0C31BCC8  293 of them, in katakana or Latin letters, EUC

struct LetterPlace {float x,y;std::int32_t cell;};
struct NameEntry {
    std::uint8_t unknown_0[452];
    LetterPlace place;                  // 452  cell: 0 to 52 in three rows, and more for the marks and the other keyboards
    std::uint32_t wheel;                //      the LetterWheel
    std::uint8_t unknown_468[4];
    std::int32_t confirmed;             // 472
    std::uint8_t unknown_476[4];
    NameLetter letters[5];              // 480
    std::uint8_t unknown_520[8];
    std::int32_t count;                 // 528
    std::uint8_t unknown_532[56];
    std::int32_t phase;                 // 588
    std::uint8_t unknown_592[8];
    std::int32_t keyboard;              // 600  0 katakana, 1 hiragana, 2 Latin letters and digits
    std::uint8_t time_up;               // 604
};
static_assert(offsetof(NameEntry,letters)==480&&offsetof(NameEntry,count)==528&&offsetof(NameEntry,phase)==588&&offsetof(NameEntry,time_up)==604);

struct LetterWheel {
    virtual LetterPlace turn()=0;       // 0C09C140  follow the steering wheel
    virtual void limit(int first,int last)=0;               // 0C09BBE0
    virtual void endless(bool on)=0;    // 0C09BC20  go round from the last to the first
    virtual void jump(int cell)=0;      // 0C09C0E0
protected:
    ~LetterWheel()=default;
};
struct NameHelp {
    virtual int time_left()=0;          // 0C134680
    virtual void sound(int number)=0;   // 0C141F80
protected:
    ~NameHelp()=default;
};
struct NameButtons {bool accept,erase,up,down;};
struct NameTables {
    const NameKey* keys;                // 61 for each keyboard
    const char* const *letters;         // 0C268D54  two bytes each, by code
    const ForbiddenName* forbidden;     // ends with an empty name
};
void enter_name(NameEntry& e,PlayerData& p,NameButtons b,LetterWheel& wheel,NameHelp& help,const NameTables& t);           // 0C1279C0
}   // namespace idas3
