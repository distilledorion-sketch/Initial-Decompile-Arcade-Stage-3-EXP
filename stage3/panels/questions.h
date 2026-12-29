// The questions between two races. What the answers do is in story/screens.cpp and credits/credits.h.
//
// Every question has two answers next to each other. The one that is selected stands at full size and bright, the other at 80% and dark. When it is
// confirmed, the mark on it flickers: two updates off in every eight. The clock is honest here: 60 updates are a second.
//
// The row of opponents' faces (iSelAllFace) is left over from an older menu: nothing in the program makes one, and the list in panels3d/ has taken
// its place. It cut the faces out of two sheets, and put one sign on an opponent beaten once and two on one beaten more often.
#pragma once
#include "pictures.h"

namespace idas3 {

struct QuestionScreen {
    virtual void words(int picture,Spot at)=0;              // the sheet of the questions
    virtual void answer(int picture,Spot at,float size,bool bright)=0;               // of the same sheet
    virtual void dark_cover(int picture)=0;                 // the sheet of the clock (continue): the race behind is darkened
    virtual void clock(int picture,Spot at)=0;
protected:
    ~QuestionScreen()=default;
};
struct Question {std::int32_t selected;bool confirmed;std::int32_t confirmed_for,clock;};
void draw_clock(int updates,QuestionScreen& out);           // 0C0F0600
void draw_continue_after_loss(const Question& q,QuestionScreen& out);                // 0C0F0C00  iRivalWon: the rival won
void draw_continue_after_win(const Question& q,QuestionScreen& out);                 // 0C0F1BC0  iRivalLost
// After a loss "how about a rematch?", rematch or refuse; after a win "accept your opponent's challenge?", accept or refuse. Below the answer stands what follows: "start battle" or
// "go to another area". `shown` counts updates: after four seconds a reminder blinks once a second.
void draw_who_next(const Question& q,bool lost,std::int32_t& shown,QuestionScreen& out);                              // 0C0F0F20, 0C0F1EC0
void draw_continue_time_attack(const Question& q,QuestionScreen& out);               // 0C080DA0  the clock is drawn elsewhere

struct FaceRow {                                            // iSelAllFace
    std::int32_t frame_selected[2],frame[2];                // the second one from Happogahara on
    std::int32_t frame_met,over_met,sign,second_sign;       // -1 = none
    float step_selected,step,x,y,size;                      // pixels / 100 from the top left corner
    float z;
};
enum class FaceState {New,Met,Beaten,BeatenAgain};          // two bits for every opponent. Nothing sets Met: the one place that makes the bits (0C132380) writes 0, 2 or 3
struct FaceScreen {
    virtual void picture(int number,Spot at,float size)=0;
    virtual void face(int sheet,bool selected,int number,int frame,Spot at,float size)=0;           // sheets with 15 faces and more
protected:
    ~FaceScreen()=default;
};
void draw_faces(const FaceRow& row,const std::int32_t* face_of,const std::int32_t* rivals,int course,int selected,
    std::uint32_t states,bool shifted,FaceScreen& out);     // 0C111DA0
}   // namespace idas3
