// The sheet with times and points after a race. How the points are counted up is in story/screens_result.h; this says what stands where, and the
// sign that flies in when a dress-up part is on offer.
//
// Four versions of one panel. The names are the original's:
//   iResult2DAll    only the times. After a time attack over several courses
//   iResult2DTA     times and points. After a time attack
//   iResult2DVisit  times, points, won or lost, and the gap. After a race against somebody, on one cabinet or two
//   iResult2DPnt    what the last two have in common
//
// Everything is in one column on the right, one line below the other:
//
//     total time             0'00"000
//     section 1 to 4         0'00"000      there are two, three or four of them. The labels 1 to 4 are the same pictures as the digits
//     gap                         0.0      only after a race against somebody, with + for ahead, - for behind, +/- for level
//     points for racing             0      after a time attack the words on the background are others: for the course,
//     points for winning            0      for finishing
//     points for the gap            0      and for a record
//     this race together            0      in another colour and with a minus sign if they are lost
//     all points                    0      counts up; blinks once there are enough for the next tuning step
#pragma once
#include "numbers.h"

namespace idas3 {

struct ResultSheet {                                        // what a race ended with, 72 bytes
    std::int32_t outcome;               //  0  the sign is picture 9 + outcome
    std::int32_t sections;              //  4
    std::int32_t time[5];               //  8  total, then the sections; 0 = not reached
    float gap;                          // 28  in front (+) or behind (-)
    std::int32_t no_gap;                // 32  the time ran out
    std::int32_t points[4];             // 36  for racing, for winning, for the gap, and together (see RacePoints in story/rivals.h)
    std::int32_t bank;                  // 52  what the player has. It counts up on the screen
    std::uint8_t lost_points,unknown_57[3];
    std::int32_t circuit;               // 60  1 on Myogi (3 sections) and Usui (2), 0 on the others (4): set by course in 0C0915C0, 0C177A60, 0C187FA0. Chooses the background picture
    std::int32_t goal_reached;          // 64  there is enough for the next tuning step
    std::int32_t part_offered;          // 68  a dress-up part is on sale after this
};
struct ResultPanel {                    // 312 bytes; the last eight only in iResult2DVisit
    std::uint32_t methods;
    Spot corner;                       //  4  the place of the sheet's picture 19, a zero. Everything is measured from it
    std::uint32_t sheet;                // 16
    std::uint32_t time[5],no_time[5];   // 20  TimeRow and NoTimeRow, total first
    Spot digits[9];                    // 60  only used while the panel is made
    Spot section_label,lost_label;     // 168
    std::uint32_t points[5],points_beyond[5];               // 192 NumberRow: the last eight digits, and the ninth. The fifth is the bank
    std::uint32_t reached[2],lost[2];   // 232 the same in the other colour
    std::int32_t blink;                 // 248
    Spot total_label;                  // 252
    std::int32_t offer_updates;         // 264
    Spot offer;                        // 268
    std::int32_t flash_on;              // 280
    std::uint32_t flash_colour;
    std::int32_t flash_phase,flash_opacity;
    std::uint32_t flash_copy,flash;     // 296
    std::uint32_t gap,no_gap;           // 304
};
static_assert(sizeof(ResultSheet)==72&&sizeof(ResultPanel)==312);

// ---- Making it ---------------------------------------------------------------------------------------------------------------------------------
struct ResultRows {                                         // makes one row of digits; `made` gets it
    virtual void number(std::uint32_t& made,int digits,const Spot* places,int zero)=0;
    virtual void time(std::uint32_t& made,int digits,const Spot* places,int zero,int marks)=0;
    virtual void no_time(std::uint32_t& made,int digits,const Spot* places,int dash,int marks)=0;                   // marks -1 = none
    virtual void real_number(std::uint32_t& made,int digits,const Spot* places,int zero,int decimals)=0;
    virtual void flash(ResultPanel& p)=0;                   // a copy of picture 1 whose colour can be changed
protected:
    ~ResultRows()=default;
};
void open_times_only(ResultPanel& p,Spot corner,ResultRows& rows);                  // 0C0EF020
void open_time_attack_result(ResultPanel& p,Spot corner,ResultRows& rows);          // 0C0EEDA0
void open_race_result(ResultPanel& p,Spot corner,ResultRows& rows);                 // 0C0EE600
void lay_out_times(ResultPanel& p,float x,float y,ResultRows& rows);                 // 0C0EC480  x, y: from the corner
void lay_out_points(ResultPanel& p,float x,float y,ResultRows& rows);                       // 0C0ECF60

// ---- Drawing it --------------------------------------------------------------------------------------------------------------------------------
struct ResultScreenOut : Sheet {
    virtual void colour(std::uint32_t c)=0;                 // of the whole sheet, for fading
    virtual void time(int row,int time)=0;                  // row 0 = total
    virtual void no_time(int row)=0;
    virtual void number(std::uint32_t row,int digits,std::uint32_t packed)=0;
    virtual void gap(std::uint32_t packed)=0;
    virtual void no_gap()=0;
    virtual void flash(std::uint32_t colour)=0;
protected:
    ~ResultScreenOut()=default;
};
void draw_result_times(const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out);                               // 0C0ECD20, alone 0C0EF220
void draw_result_points(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out);              // 0C0EDFE0, with the times
void draw_time_attack_result(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out);         // 0C0EEFC0
void draw_race_result(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out);                // 0C0EEC80
}   // namespace idas3
