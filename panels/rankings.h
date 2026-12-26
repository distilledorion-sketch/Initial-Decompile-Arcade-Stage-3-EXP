// The tables of the best times, while nobody plays and after a time attack that got into one. d3yRanking in the original. When which table is up is
// in time_attack/ranking_screens.h.
//
// - A row comes in from the right in a sixth of a second, eight updates after the row above it. On its way it glows: it starts dark orange and ends
//   white.
// - Every second row has a shade behind it. Your own row has a bright bar instead and blinks.
// - Snowy Akina is always marked as night: the table puts it in while drawing, whatever the record says.
// - The names use an alphabet of 256 letters on one texture. One of them, D2, is drawn upside down and a little lower (?).
//
// The class ARanking (0C06D2E0) could draw the same tables in an older layout, ten records on a page (0C06D580) and all cars on four pages
// (0C06D720). Nothing makes one any more.
#pragma once
#include "pictures.h"

namespace idas3 {

struct RankedTime {                     // 16 bytes
    std::uint32_t time;
    std::uint8_t name[5];               // DD = the end
    std::uint8_t unknown_9[2],car;      // car * 4
    std::uint32_t kind;                 // bit 0 manual gear box, bit 1 at night
};
static_assert(sizeof(RankedTime)==16);

struct LetterBox {float u[4],v[4];};    // the corners on the texture: right top, right bottom, left top, left bottom
struct RankingScreen : Sheet {
    // One piece of a row. `glow` is its colour, or 0 for the picture as it is; `letter` cuts one letter out of picture 40.
    virtual void piece(int picture,Spot at,std::uint32_t glow,const LetterBox* letter)=0;
    virtual void car_name(int picture,Spot at,std::uint32_t glow)=0;                 // from the sheet with the names of the cars
protected:
    ~RankingScreen()=default;
};
struct RankingLists {
    const std::int32_t* course_title;   // 0C2AAF0C
    const std::int32_t* direction_name; // 0C2AAF30
    const std::int32_t* car_picture;    // 0C2AAE80
    const std::int32_t* car_order;      // 0C2AADBC  all cars, sorted by maker
    const std::int32_t (*makers)[2];    // 0C2AAE48  first and last of each of the seven makers in it
    virtual const RankedTime& of_place(int course,int direction,int wet,int place)const=0;       // 0C032680
    virtual const RankedTime& of_car(int course,int direction,int wet,int car)const=0;           // 0C0326C0
protected:
    ~RankingLists()=default;
};
std::uint32_t row_glow(float still_to_go);                  // part of 0C1BDD40
void draw_ranking_heading(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,RankingScreen& out);                   // 0C1BD8C0
void draw_ranking_row(const RankedTime& r,const RankingLists& l,int updates,float y,RankingScreen& out);                                      // 0C1BDE80
void draw_top_ten(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,int own_place,bool own_lit,
    RankingScreen& out);                                    // 0C1BDA20  own_place -1 = none
void draw_best_by_car(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,int page,RankingScreen& out);              // 0C1BDC00
void draw_page_marks(int page,bool shown,RankingScreen& out);                        // 0C1BD9A0  the empty table of this page with its makers, the title "by model", and the keys
}   // namespace idas3
