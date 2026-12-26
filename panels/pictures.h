// What every menu and panel is made of: sheets of numbered pictures, and places on the screen.
//
// A place is given in units of 100 pixels from the middle of the 640 x 480 screen: x from -3.2 (left) to 3.2, y from -2.4 (bottom) to 2.4 (top), or
// as pixels from the top left for text (text.h). z decides what covers what: the picture with the greater z is in front.
//
// On a sheet every picture has a place of its own, stored in the sheet's file. So a screen mostly says "show picture 5", and the artist decided
// where. "Moved" is always relative to that place; that is why so many pictures are drawn "moved" by nothing but a little z: it only brings them in
// front of another one.
//
// The pictures are flat models in front of a camera. They are drawn larger the farther away they are, by exactly as much as distance makes them
// smaller, so z changes the order but not the size (0C145EC0).
#pragma once
#include <cstdint>

namespace idas3 {

struct Spot {float x,y,z;};                                 // a place on the screen
struct Sheet {                                              // iSprPol in the original
    virtual void show(int picture)=0;                       // where the sheet has it
    virtual void show_moved(int picture,Spot by)=0;        // 0C145EC0
    virtual void put(int picture,Spot at)=0;               // 0C146720  from now on its place is here
    virtual Spot place_of(int picture)=0;                  // 0C1466E0
    virtual void set_size(float width,float height)=0;      // 0C145900  for pictures shown "moved", until it is changed again
protected:
    ~Sheet()=default;
};
}   // namespace idas3
