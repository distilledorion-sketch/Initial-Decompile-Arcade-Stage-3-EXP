// The rest of the lesson after a time attack (lesson.h): how the numbers get into its table, the arrow on the map, and how the page begins and ends.
//
// The table is laid out in pixels, digit by digit from right to left, as on squared paper: a digit is 8 pixels wide and rows are 15 or 26 pixels apart.
#pragma once
#include "lesson.h"

namespace idas3 {

// ---- From one way of measuring to another ---------------------------------------------------------------------------------------------------
Spot pixel_to_sheet(float x,float y,float z);               // 0C190820, 0C1908C0 (z = -0.14)  pixels from the top left -> hundreds of pixels from the middle
Vec3 map_to_pixel(const Vec3& p);                           // 0C190500  a place on the drawing of the course, 1 = 256 pixels, middle at 315, 291
Spot map_pixel_to_sheet(float x,float y);                   // 0C190940  both signs the other way than pixel_to_sheet, so the map is turned half round, not mirrored; and 0.24 added, as the course's picture is moved by -0.24 (0C18E4E0). Why it is turned is not known
struct Turned {Vec3 right,up,ahead,origin;};                // 0C338158, a matrix for every course: turns it so that it fits into its field
Vec3 course_to_map(const Turned& t,float extent,const Vec3& p);                     // 0C190460  metres -> the drawing. extent: BendViews::unknown_0

// ---- Numbers in the table -------------------------------------------------------------------------------------------------------------------
struct LessonSheet {                    // the pictures of digits and their depth
    virtual float depth_of(int picture)=0;                  // 0C1466E0
protected:
    ~LessonSheet()=default;
};
int lesson_digit(int digit);                                // 0C1909C0  -1 = a dash
void lay_out_value(LessonItem (&items)[3],float value,LessonSheet& sheet);          // 0C18BBE0  whole number, what is behind the point is cut off
void lay_out_share(LessonItem (&items)[6],float share,float y,LessonSheet& sheet);  // 0C18BE00  a share of 100 with two decimals, rounded up, at most 100.00
void lay_out_count(LessonItem (&items)[3],int count,float y,LessonSheet& sheet);    // 0C18C060  0 to 99; anything more is shown as 100
constexpr float kFirstShareAt=212,kSecondShareAt=227,kFirstCountAt=242,kSecondCountAt=257;         // 0C18BD80, 0C18BDC0, 0C18BFE0, 0C18C020
void lay_out_time(LessonItem (&items)[8],std::uint32_t time,bool known,float x,float y,LessonSheet& sheet);         // 0C18C720, 0C18C560. Unknown: dashes
// The two columns of times: the best run on the left, this one on the right, section by section and the total below.
struct LessonTimes {std::uint32_t total,section[4];};       // 0C91FB68 the best, 0C91FB54 this run; clocks of 6,000 a second. As SectionTimes in story/screens_lesson.h
void lay_out_times(LessonTable& t,const LessonTimes& best,bool has_best,const LessonTimes& now,int sections,LessonSheet& sheet);     // 0C18C940

// ---- The arrow ------------------------------------------------------------------------------------------------------------------------------
// It shows where the course begins and which way it goes: a place for every course and direction (0C290560) and two angles that belong together (0C3386A0).
struct StartArrow {float x,y,turn;};
float arrow_angle(const StartArrow& a,float base);          // part of 0C18FA00, radians
constexpr int kArrow=41;

// ---- The page -------------------------------------------------------------------------------------------------------------------------------
struct LessonPage {                     // lesson object + 120
    std::int32_t kind,phase,unknown_128,darkness;           // darkness: 0 to 15
    std::int32_t cover_shown,updates;                       // 136
};
struct LessonPageOutput {
    virtual bool time_is_up()=0;                            // 0C134680 says how much is left on the clock of all menus; 0 = up
    virtual void next_screen()=0;
    virtual void frame()=0;                                 // 0C18DA60  background, headings and the clock
    virtual void table()=0;                                 // 0C18DBC0
    virtual void cover(std::uint32_t colour)=0;
    virtual void advice()=0;                                // 0C18E0A0
    virtual void map()=0;                                   // 0C18E160
protected:
    ~LessonPageOutput()=default;
};
void update_lesson_page(LessonPage& p,bool start_pressed,LessonPageOutput& out);     // 0C18D880, 0C18FB80
struct AdviceOutput {virtual void line(int number,int letters,float x,float y)=0;protected:~AdviceOutput()=default;};
void draw_advice(const int (&letters)[3],AdviceOutput& out);                         // 0C18E0A0  up to three lines of advice, 23 pixels apart
}   // namespace idas3
