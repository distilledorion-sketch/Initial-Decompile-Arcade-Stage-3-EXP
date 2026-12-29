// The pages about courses and opponents: the row of courses, the page of a course in the story, the list of its opponents, and the Bunta Challenge.
#pragma once
#include "choices.h"
#include "../story/rivals.h"

namespace idas3 {

// ---- The row of courses: five pictures side by side, the chosen one larger ----------------------------------------------- class d3h_CourseSelectCourseList
struct CourseRow {                      // from +20
    std::int32_t selected,unknown_24;   // by place in the menu
    std::int32_t place;                 // where in the row the selected one stands, 0..4
    float confirmed;std::int32_t updates;
    std::int32_t slide_mark,slide_row;  // counts to 0 in five pictures: after a move either the mark moves or, at the ends, the whole row
};
struct CourseMenuList {const std::int32_t* courses;int count;};
void move_on_course_row(CourseRow& r,int selected,const CourseMenuList& menu);      // 0C194A00
void draw_course_row(CourseRow& r,const CourseMenuList& menu,MenuStage& out);       // 0C194C60
MenuModel course_name(int course);
MenuModel course_line_below(int course);
void draw_course_page_frame(MenuStage& out);                // 0C194B20
// Before the race: the name of the course and the map, and the piece of music.
void draw_course_name(int course,MenuStage& out);           // 0C199F60  d3h_CourseListDisp
void draw_music_title(int music,bool other_set,MenuStage& out);                     // 0C19A220  d3h_BGMListDisp. other_set: the card's kMusicSet is 1

// ---- The story ---------------------------------------------------------------------------------------------------------------------------------
struct StoryProgress {
    std::uint32_t flags;                // 0C31CE38
    std::int32_t round;                 // 0C31CA30  times the story was finished
    const RivalRecords& records;
};
void draw_story_course_page(CourseRow& r,int selected,const CourseMenuList& menu,const StoryProgress& s,MenuStage& out);     // 0C195780  d3h_CourseSelectKSDisp

// "(downhill / night / wet)", one word after the other. The models of the words are given, because every page has its own list of them.
enum class Weather {Dry,Wet,Snow};
struct RaceConditions {int course;int direction_word;bool backwards;int time_word;bool night;Weather weather;};
void show_conditions(const RaceConditions& c,Placement at,MenuStage& out);

struct OpponentRow {                    // 32 bytes, by course and place (0C33BD50). Numbers of models
    std::int32_t face,stars;            // stars: how good he is, 1 to 10
    std::int32_t name,team,car;         // read off the pictures. Seven have no team (-1): then an empty picture, 108, is drawn in its place
    std::int32_t number;                // "first opponent" ...
    std::int32_t direction,time_of_day;
};
struct OpponentPage {std::int32_t selected;float confirmed;std::int32_t updates;};  // from +28
struct OpponentPageData {
    int course;bool backwards,night;    // of the race that is being set up: 0C31C9A0, 0C31C9A8, 0C31C9A4
    const StoryProgress& story;
    const RivalEntry* rivals;
    const OpponentRow* rows;            // of this course
};
void draw_opponent_page_frame(MenuStage& out);              // 0C196C00  d3h_KS_RivalSelectStatic
void draw_opponent_list(OpponentPage& p,const OpponentPageData& d,MenuStage& out);  // 0C196CE0  d3h_KS_RivalSelectRivalList

// ---- Bunta Challenge -------------------------------------------------------------------------------------------------- class d3h_CourseSelectBuntaDisp
struct BuntaPage {std::int32_t course;std::uint32_t corner_colours,grey_colours;std::int32_t level,updates;};    // from +424
struct BuntaStage : MenuStage {
    virtual void light_corner(int corner,int level)=0;      // Bunta's picture has 14 corners, 0..255 each
protected:
    ~BuntaStage()=default;
};
void select_bunta_course(BuntaPage& p,int course);          // 0C19A940
void draw_bunta_page(CourseRow& r,int selected,const CourseMenuList& menu,BuntaPage& p,BuntaStage& out);            // 0C19A980
}   // namespace idas3
