// What the petrol station looks like: three people, a speech bubble that is as wide as its text, and, behind the talk about the card, the logos of 41 makers
// of parts that scroll by in two rows. Who says what, and when, is in petrol_station.h. Class iGasStand.
//
// The bubble is put together from a left end, a middle that is stretched and a right end, and there are three sets of these for one, two and three lines.
#pragma once
#include "petrol_station.h"
#include "../panels/pictures.h"

namespace idas3 {

struct StationScreen {
    virtual void cover(std::uint32_t colour)=0;             // 0C0C5200
    virtual void place_drawing()=0;                         // 0C112E60  the background: one picture (57, the game's logo on blue), repeated in a grid
    virtual void write(const char* text,int letters,float x,float y)=0;             // 0C1CB200  the Latin alphabet of panels/text.h, in pixels
    virtual float text_width(const char* text)=0;           // 0C1CB420  pixels
    Sheet &people,&subject;                                 // two sheets; the second one is v3sA00etc: 0 bars above and below, 1 shade, 2 to 4 the headings of the three talks
protected:
    ~StationScreen()=default;
    StationScreen(Sheet& p,Sheet& s):people(p),subject(s){}
};
constexpr int kMakersOfParts=41;                         // six of them, 34 to 39, are blank white signs on the export disc
// `bubble`: where the artist put it. `scroll`: how far the makers have come, in hundreds of pixels. `makers`: 0C2FBEB4, the order in which they come.   0C0D0F60
void draw_station(const PetrolStation& s,const StationTalk& talk,Spot bubble,float& scroll,const std::int32_t (&makers)[kMakersOfParts],StationScreen& screen);
}   // namespace idas3
