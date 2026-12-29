// What was left of the menus' drawing: the page where a course is chosen, three pages in front of it or behind it, and the fade they all share.
#pragma once
#include "stage.h"
#include "choices.h"

namespace idas3 {

struct PageFade {bool shown;std::int32_t updates;};         // a black sheet over the page while it comes or goes
constexpr int kMenuFade=15;                                 // 0C192560  updates from black to clear
std::uint32_t fade_colour(const PageFade& f);               // black, with the opacity in the top byte. 0C109680 and part of every page below

// ---- Choosing a course ------------------------------------------------------------------------------------------------------------------------
// Four questions one after the other on one page: the course, the direction, the weather, day or night. What has been answered stays on the page; the question that is
// being asked shows what the wheel points at.
struct CourseMenu {
    enum Question : std::int32_t {Course,Direction,Weather,TimeOfDay} asked,next;
    bool stays;                         // the page is being changed: go on showing the old question for this picture
    std::int32_t selected;
};
struct ChosenRace {std::int32_t course,backwards,wet;};     // 0C31C9A0, 0C31C9A8, 0C31C9BC: what has been answered so far
struct CourseMenuScreen {
    virtual void direction(int which)=0;                    // d3h_TA_RouteSelectDisp and so on, choices.h
    virtual void weather(int which)=0;
    virtual void time_of_day(int which)=0;
    virtual void course(int which)=0;                       // -1: no picture of a course
    virtual void menu()=0;                                  // 0C1BBCC0
    virtual void cover(std::uint32_t colour)=0;
protected:
    ~CourseMenuScreen()=default;
};
void draw_course_menu(CourseMenu& m,const ChosenRace& r,const PageFade& fade,CourseMenuScreen& screen);             // 0C138AE0
// The same page in a time attack also has three times: the best on the cabinet, the best with this car, the player's own. false: nothing to show yet.                 0C1356C0
struct BestTimes {BestTime of[3][9][2][2];};                // by course, direction, weather
bool best_times_for(const CourseMenu& m,const ChosenRace& r,const BestTimes& all,const BestTime* (&rows)[3]);

// ---- Waiting, and two questions about the card ------------------------------------------------------------------------------------------------
struct WaitingScreen {
    virtual void background(int picture)=0;
    virtual void message()=0;
    virtual void loading_picture(int number)=0;
    virtual void cover(std::uint32_t colour)=0;
protected:
    ~WaitingScreen()=default;
};
void draw_waiting_for_other(const PageFade& fade,int loading_picture,WaitingScreen& screen);        // 0C176940  D2S_SelWait

// "Saved data": the eight pages of what is on the card, with nothing to choose but OK. 0C10E800, 0C10E8C0; the same with a card that is being renewed 0C10EE60, 0C10EF40
struct CardQuestion {std::int32_t page,pages;bool renewed;int step;std::uint8_t new_card;};
struct CardQuestionScreen {
    virtual void start()=0;                                 // menu_camera()
    virtual void cover()=0;                                 // 0C109680
    virtual void card(float down)=0;                        // 0C109300, panels/card.h
    virtual void model(MenuModel m,Placement at)=0;
    virtual void page_name(int picture,float down)=0;
    virtual void inspection_done_sign()=0;                  // picture 89: inspection complete, the data is on the new card
protected:
    ~CardQuestionScreen()=default;
};
void draw_card_question(const CardQuestion& q,CardQuestionScreen& screen);
}   // namespace idas3
