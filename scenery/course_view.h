// Which pieces of a course are drawn. A course is cut into 8 to 30 sections. Near the car its detailed pieces are shown, further away simple ones, and most
// of the mountain not at all.
#pragma once
#include "../cars/street_lights.h"
#include <cstddef>
#include "../story/rivals.h"

namespace idas3 {

// ---- Which set of models ------------------------------------------------------------------------------------------------------------------

// The original has a class for each; the names in brackets are its own.
enum CourseModel : std::int32_t {
    MyogiDay,MyogiDark,                 // ACourse_EZ_21, ACourse_EZ2_21
    UsuiDay,UsuiDark,                   // ACourse_NM_3, ACourse_NM2_3
    AkagiDay,AkagiDark,                 // ACourse_HD21, ACourse_HD2_21
    AkinaDay,AkinaDark,                 // ACourse_DF_21, ACourse_DF2_21
    HappogaharaAlways,                  // ACourse_VH. A later one, ACourse_VH_3, is in the program but nothing ever creates it
    IrohazakaDay,IrohazakaDark,         // ACourse_UH_21, ACourse_UH2_21
    ShomaruDay,ShomaruDark,             // ACourse_SY_3, ACourse_SY2_3
    TsuchisakaDay,TsuchisakaDark        // ACourse_TU_3, ACourse_TU2_3
};
struct CourseModels {CourseModel model;bool snow_falls;};
CourseModels course_models(int course,bool night,bool rain);            // part of 0C042700

// ---- Where the car is ---------------------------------------------------------------------------------------------------------------------

// The course's path is cut at the points in `cuts`, which end with -1 or, on a ring, -2. 0C03AA80
struct SectionOfCourse {int section,percent;};
SectionOfCourse section_at(int point,const std::int32_t* cuts,bool other_direction,int points_on_course);

// ---- What is drawn --------------------------------------------------------------------------------------------------------------------------

struct CourseState {
    CourseModel model;
    bool night,rain,other_direction;    // other_direction: uphill, or the outer course (?)
    int section;
};
struct Places {std::int32_t count,unknown_4;Vec3 place[1];};                      // a file: where the spectators of one section stand, or all lamps
struct CourseFiles {
    const Places* const* spectators;    // by section; null = none
    const Places* lamps;                // Usui, Irohazaka and Happogahara
    bool no_special_rival;              // Tsuchisaka has oil on the road in one bend (piece 104, at night 105), but not in the rain. driving.cpp has the same conditions for the grip. 1 unless the card's flag 0x10000000 (kSpecialRival, story/rivals.h) is set when the course is made (0C1A6180)
    int start_point,goal_point,points_on_course;            // 0C29E254, 0C29E2C0 by course*3 + direction
    int point;                          // where the car is
};
struct TreeRange {int from,from_again,to,to_again;};        // sections from `from` up to but not including `to`

struct CourseOutput {
    virtual void piece(int number)=0;                       // one piece, where the course has it
    virtual bool can_see(int number)=0;                     // 0C19CE80  is this figure in the picture?
    virtual void stand_at(const Vec3& place,bool sunk)=0;   // what follows stands here and faces the camera; sunk: 3 centimetres lower
    virtual void trees(int kind,const TreeRange* range,int first_model)=0;      // -1: keep the model that was set
    virtual void turning_piece(int number,int angle)=0;     // Akagi: the blades of a wind wheel, 11.7 m across, turned by this angle, at (1916, 474, -1793): on the roof of the house with the red roof, at the upper end
    virtual void lone_tree(int number)=0;                   // Tsuchisaka: one tree beside the road, half size, at (354, 481, 828). The road is that high there
    virtual void crows()=0;                                 // crows.h
    virtual void raised_piece(int number)=0;                // 5 centimetres higher: the oil on the road, so that it does not flicker in the mirror (?)
    virtual void sky(int number)=0;                         // 1: the plainer one for the mirror
protected:
    ~CourseOutput()=default;
};
void draw_course(const CourseState& s,const CourseFiles& f,std::int32_t& turning,CourseOutput& out);
void draw_course_in_mirror(const CourseState& s,const CourseFiles& f,CourseOutput& out);
void draw_start_and_goal(const CourseState& s,const CourseFiles& f,CourseOutput& out);                                // the last thing in both pictures

// Happogahara at night: of ten lamps beside the road only the two nearest to the car shine. 0C041320
void light_two_nearest(CourseLamp* const (&lamps)[10],const Vec3& car);

// The part every course begins with, as it lies in memory.
struct CourseInMemory {                 // ACourse, 108 bytes; the classes of the single courses go on behind it
    std::uint32_t methods,model_methods,light_methods;      //   0  the second one is where the tests put the course's own table of pieces
    float car_light[3];                 //  12  0.3 each: handed to every car, which stores it in its own row of lights as the light from all sides (0C0354E0)
    std::uint32_t line;                 //  24  CAIniDCourse: the line through the course
    std::uint32_t unknown_28,road;      //  28  unknown_28: the drive path (ADrivePath). road: the road's file once it is loaded and made the current road; handed on to the driving when a race starts (0C03A380, 0C03A860)
    std::uint32_t section_ends;         //  36  points of the line where the sections end; -1 or -2 ends the list. 0: none
    std::uint32_t unknown_40;
    std::uint32_t light_at_points;      //  44  CourseShade::light in shade.h
    std::int32_t other_direction,night,rain;                //  48  CourseState
    std::uint32_t lights;               //  60  ALightManagerArray
    std::int32_t point;                 //  64  where the car is, for section_at()
    std::int32_t view_point;            //  68  CourseFiles::point: where the view is, for what is drawn
    std::int32_t section,share_of_section;                  //  72  CourseState::section; SectionOfCourse::percent
    std::uint32_t unknown_80[4];
    std::uint8_t ground_ready,unknown_97[3];                //  96  1 once the road's file, the drive path's files and the line are all loaded (0C03A860). The next two: the loader of the road's file, and the file
    std::uint32_t road_loader,road_file;                    // 100  AFileLoader
};
static_assert(sizeof(CourseInMemory)==108&&offsetof(CourseInMemory,line)==24&&offsetof(CourseInMemory,point)==64);
}   // namespace idas3
