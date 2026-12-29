// What is printed on the front of the card: name, number, car, a name for every course that is cleared, and up to thirty stars.
#pragma once
#include "card.h"
#include "session.h"
#include <string>

namespace idas3 {

// The texts are the game's own and are not included here. They hold commands for the printer as well as letters.
struct CardTexts {
    const char* const *letters;         // 0C25EC6C  by letter code
    const char* const *digits;          // 0C25FDEC
    const char* number_sign;            // 0C25FDCC
    const char* const *makers;          // 0C25FD18
    const char* const *cars;            // 0C25FA38
    const char* const *courses;         // 0C25FD80  as pictures, in the order they are printed
    const char* const *star_slots;      // 0C25FDDC  the two letters that the pictures of stars are loaded into
};
// Pictures of stars, 24 by 24 dots each. The card has room for nine of them side by side: 4, 4 and 2 stars, three times.
enum class StarPicture {None=-1,LastOfTen=0,OneOfFour=1,Four=2,LastTwo=3};
struct StarChoice {StarPicture picture;int which;};         // LastOfTen, LastTwo: which ten.  OneOfFour: which place
struct CardPrinter {
    virtual bool busy()=0;
    virtual bool ready()=0;                                 // 0C0B0A20  a card is in place and nothing is wrong
    virtual void print(const std::string& text)=0;          // 0C149AC0
    virtual void draw(int slot,StarChoice c)=0;             // 0C13D380  turns the picture into dots for the printer
    virtual void load(int slot)=0;                          // 0C149BC0  and sends it to the reader
protected:
    ~CardPrinter()=default;
};
// These return false if the card was not ready.
bool print_front(PlayerData& p,const Card& c,const CardTexts& t,CardPrinter& printer);                  // 0C0B02A0
bool print_courses(PlayerData& p,const CardTexts& t,CardPrinter& printer);       // 0C0B0620  only the new ones
bool print_stars(const CardDesk& d,PlayerData& p,const CardTexts& t,CardPrinter& printer);              // 0C0B0780
// One picture. True when it is loaded, or if there is nothing to print. stars = career_progress().
bool prepare_star(CardDesk& d,PlayerData& p,int stars,CardPrinter& printer);     // 0C0AEAA0
}   // namespace idas3
