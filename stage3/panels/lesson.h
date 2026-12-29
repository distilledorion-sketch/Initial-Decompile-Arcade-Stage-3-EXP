// The lesson after a time attack, on the screen: the times, the map of the course, and three bends in turn drawn large with the line you drove. What
// is noted while you drive and what is put on the maps is in display/advice_map.h; which advice is given is in story/screens_lesson.h.
//
// One bend after the other, in the direction of the course:
//   2 s         the whole course with a mark at every mistake
//   3/4 s       a frame blinks around the bend, four times a second
//   3/4 s       the frame grows into the large picture, while the course fades away and your line begins to run along the road
//   then        the large picture. By now the line is nearly complete: it runs along a 45th of the bend in every update, however long you took. Its
//               colour is the pedals: see line_colour()
// It stays there until VIEW CHANGE is pressed, which goes back to the whole course for 3/4 of a second and on to the next bend. A mark for a wall or
// a gutter appears when the line gets to it.
#pragma once
#include "pictures.h"
#include "../display/advice_map.h"

namespace idas3 {

struct LessonShow {                                         // lesson object + 120
    std::int32_t bends;                                     // 120  0 = only the map of the course; 1 and 2 show the bends, both in the same way (0C18E160). The same word as LessonPage::kind
    std::int32_t unknown_124[4];
    std::int32_t blink,updates;                             // 140
    std::int32_t bend;                                      // 148  0 to 2
    std::int32_t step;                                      // 152
};
struct BendViews {                                          // lesson object + 124524
    float unknown_0;
    float extent[3],smallest,largest;                       // how large the bends are on the course
    Vec3 corner[3][4],middle[3];                            // on the map of the course
    float x,y,unknown_212;                                  // of the picture while it grows
    float larger[3];                                        // how many times larger than on the map
    float size;                                             // now
};
static_assert(sizeof(LessonShow)==36&&sizeof(BendViews)==232);

struct LessonScreen : Sheet {
    virtual void course_map(float opacity)=0;               // 0C18E4E0: the course's picture (its number from the list at 0C338798), 0.24 lower. 0C18FA00: picture 41 turned to the start arrow's angle for this course and direction
    virtual void course_marks(float opacity)=0;             // 0C18EB00
    virtual void fade_arrow(float opacity)=0;               // 0C1909E0, picture 41
    virtual void bend_frame(int bend)=0;                    // 0C18E560
    virtual void frame_between(int bend,const Vec3 (&corner)[4],float opacity)=0;    // 0C18E7A0
    virtual void bend_picture(int bend,const Vec3 (&corner)[4],float opacity)=0;     // 0C18E9E0
    virtual void large_bend(int bend)=0;
    virtual void forget_bend(int bend)=0;                   // the picture back to its full size
    virtual void begin_line(float width)=0;
    virtual void line(const Vec3& from,const Vec3& to,std::uint32_t colour)=0;       // places on the map of the bend
    virtual void end_line()=0;
    virtual void mistakes(int bend,bool growing,float opacity,float size)=0;         // 0C18ECA0, 0C18EFA0
protected:
    ~LessonScreen()=default;
};
struct LessonMap {
    LessonShow& show;BendViews& views;DrivenLines& lines;MistakeMarks& marks;
    int course,direction;const std::int32_t* samples;       // BendLog::samples
};
void draw_lesson_map(LessonMap& m,bool view_pressed,LessonScreen& out);              // 0C18E160
void draw_bend(LessonMap& m,int bend,bool growing,LessonScreen& out);                // 0C18F3C0
void start_bend_again(LessonMap& m,int bend,LessonScreen& out);                      // 0C18F2A0
Vec3 growing_corner(BendViews& v,int bend,int updates,const Vec3& corner);           // 0C190740
float line_width(const BendViews& v,int bend);              // 0C190700

struct LessonItem {Spot at;std::int32_t picture;};          // a digit or a word of the table of times; -1 = none
struct LessonTable {                                        // lesson object + 412
    LessonItem a[3],b[6],c[6],d[3],e[3],f[8];               // a: a whole value (0C18BBE0). b, c: the shares 0C91FB14 and 0C91FB10 times 100, at y 212 and 227. d: the mistakes, at 242. e: the count 0C91FB2C, at 257. f: the total time 0C91FB50 (0C18C560). All laid out at Init (0C18B8xx, pages 0C188000.txt 793-800)
    LessonItem line[10];                                    //  876  two for every section and one for the total
    LessonItem heading[5];                                  // 1036
    LessonItem time[2][5][8];                               // 1116  now and before; five rows; seven digits and the marks
    LessonItem faster[5];                                   // 2396
};
static_assert(sizeof(LessonTable)==2064);
void draw_lesson_table(const LessonTable& t,int sections,Sheet& out);                // 0C18DBC0
}   // namespace idas3
