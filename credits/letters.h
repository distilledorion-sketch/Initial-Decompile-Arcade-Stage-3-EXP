// GAME OVER: how the letters fly in. How long the screen stays is in credits.h.
#pragma once
#include <cstdint>

namespace idas3 {

struct FlyingLetter {std::int32_t shape,starts,ends;float from,to;};        // from and to: sideways, 0 is where it belongs
constexpr int kFlyingShapes=9;                              // the list at 0C25DE50: one after another from the left and from the right, 6.4 away (the list itself says -6.4 and 6.4 in turn, in the units the letters are placed in). Each needs 19 updates and
                                                            // starts two after the one before, so everything is there after 36
struct LetterFlight {std::int32_t updates,shapes;};         // from +4 into the object
struct FlightScreen {
    virtual void background()=0;                            // shape 10
    virtual void shape(int number,float x)=0;
protected:
    ~FlightScreen()=default;
};
void update_letters(LetterFlight& f,const FlyingLetter* list,FlightScreen& out);            // 0C0CFF60
}   // namespace idas3
