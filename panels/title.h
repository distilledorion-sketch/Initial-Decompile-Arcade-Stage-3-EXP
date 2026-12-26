// The title before a race: who drives against whom, on which course. It stands over the first pictures of the race while the cars wait on the grid.
//
// Three kinds: against an opponent of the story or Bunta (iStart2D1P), against the other cabinet with the numbers of both players (iStart2DVS), and for a
// time attack, only the course (iStart2DTA). Everything comes from one sheet, /driveA/model/start2d/start2d, except the names, which are written with letters.
//
// How it runs: nothing for a third of a second. Then your name comes in from the right and stops after a second. Half a second behind it comes the other one from
// the left. 1.7 seconds after the first name began to move, an animation of 30 pictures runs in the middle of the lower half (the letters VS turn and settle), and against the other cabinet the
// numbers fade in.
#pragma once
#include "numbers.h"

namespace idas3 {

struct TitleSheet : Sheet,DigitScreen {
    virtual void show_beside(int picture,int anchor,float right,float up)=0;       // measured from the place of another picture. 0C145A00, 0C145AE0
protected:
    ~TitleSheet()=default;
};

struct TitleRace {std::int32_t mode,course,night,backwards,wet;};                   // 0C31C99C. mode 2: the Bunta Challenge
// ---- The course ------------------------------------------------------------------------------------------------------------------------------
constexpr int kAnyCourse=9;                                 // the last two opponents, Takumi2 and Bunta in story/rivals.h, have 9 in the list and so no course of their own: its name is left out
struct RivalRace {std::int32_t course,number,words,night;};                         // 0C2FC77C, 31 opponents. number: which one on his course, from 0
struct CourseWords {std::uint32_t methods,sheet;std::int32_t rival;};               // iCrsNameObj. rival -1: a course only, -2: Bunta
void draw_course_name(int course,Spot screen,TitleSheet& sheet);                    // 0C0DA440
void draw_which_rival(const RivalRace& r,TitleSheet& sheet);                        // 0C0DA520  the word for "opponent" and his number. Numbers 5 and 6 are pictures of their own
void draw_race_words(const CourseWords& w,const RivalRace* rivals,const TitleRace& race,TitleSheet& sheet);          // 0C0DA700  direction, day or night, weather

// ---- The page --------------------------------------------------------------------------------------------------------------------------------
struct NamePlace {float x,y,opacity;};                      // 0C31EE90, 80 steps from 600 pixels away to the middle
struct TitleName {float x,y,z;};
struct TitleScreen {                    // 264 bytes
    std::uint32_t methods,words;
    std::int32_t updates;               //   8
    float x,y;                          //  12  moves the course's name and words
    std::uint32_t unknown_20,letters,own_text,other_text,sheet,rival_name;          // 20
    std::uint32_t own_colour,other_colour;                  //  44  opacity in the top byte
    std::int32_t phase,unknown_56;      //  52
    TitleName own,other;                //  60
    char name[3][16];                   //  84  yours; the other's, in up to two lines
    std::int32_t letters_in[3];         // 132
    std::int32_t shown_for,emblem;      // 144  emblem: the picture of the animation, -1 = none yet
    std::int32_t own_step,other_step;   // 152
    std::uint32_t path;                 // 160
    std::int32_t value[6];              // 164  races, races won, share won in tenths of a percent; yours, then the other player's
    std::uint32_t number[6];            // 188
    std::uint32_t digit[11];            // 212  the decimal point and the ten digits, as pictures whose colour can be changed
    std::uint32_t digit_colour;std::int32_t digit_opacity;  // 256
};
static_assert(sizeof(TitleScreen)==264);
struct TitleText {                      // the names. which: 0 yours, 1 the other's
    virtual void write(int which,int name,float x,float y,std::uint32_t colour)=0;                 // in place of what was there
    virtual void add(int which,int name,float x,float y)=0;
    virtual void draw(int which)=0;
protected:
    ~TitleText()=default;
};
void start_versus_numbers(TitleScreen& t,int wins,int losses,int other_races,int other_wins);     // part of 0C14C4C0
void move_title(TitleScreen& t,const NamePlace* path);      // 0C14B700
void update_title(TitleScreen& t,const NamePlace* path,TitleText& text);           // 0C14C1E0  against a rival
struct DigitPictures {virtual void colour(int digit,std::uint32_t argb)=0;protected:~DigitPictures()=default;};
void update_versus_title(TitleScreen& t,const NamePlace* path,TitleText& text,DigitPictures& digits);               // 0C14D4C0

struct VersusNumbers {virtual void draw(int which,std::uint32_t packed)=0;protected:~VersusNumbers()=default;};     // draw_real_number()
void draw_rival_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,TitleSheet& sheet,TitleText& text);              // 0C14C380
void draw_versus_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,bool boost_off,TitleSheet& sheet,VersusNumbers& numbers,
    TitleText& text);                                       // 0C14D560
void draw_time_attack_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,int course_model,TitleSheet& sheet);       // 0C14D900
}   // namespace idas3
