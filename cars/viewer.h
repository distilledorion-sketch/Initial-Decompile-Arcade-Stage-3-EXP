// The developers' car viewer, ACarViewer in the program: one car in front of an empty background, and six pages to change everything about it. It is one
// of the test screens that are still in the game (../startup). Its texts gave the names of the parts in assembly.h.
#pragma once
#include "assembly.h"

namespace idas3 {

enum ViewerKey : std::uint8_t {kBack=1,kYes=2,kMore=4,kLess=8,kNextLine=16,kLineBefore=32};           // 0C92ECE0 held, 0C92ED00 just pressed
enum ViewerPage : std::int32_t {kWatching,kViewerMenu,kPickCar,kLight,kMaterial,kEnvMap,kParts,kPartsByPoints};    // the last six are the menu's own words

struct ViewerLight {                    // 60 bytes, the common light of the program
    std::uint32_t unknown_0[6];
    std::uint8_t on,unknown_25[3];      // 24
    float unknown_28,colour[3];         // 32  red, green, blue
    Vec3 to_light;                      // 44
    std::uint32_t unknown_56;
};
struct CarViewer {                      // 808 bytes
    std::uint32_t unknown_0[6];
    std::int32_t cars;                  //  24  how many folders there are in /driveA/model/car. The viewer shows what is on the disc, not a list in the program
    std::uint32_t names;
    std::int32_t page,item;             //  32
    std::int32_t held;                  //  40  updates a key has been held: after 10 it repeats, 12 times a second
    std::int32_t car,line;              //  44  number of the folder
    std::int32_t red,green,blue,background;                                 //  52  0 to 255
    std::int32_t colour,slider;         //  68  the car's own colours; which of the five lines is chosen
    std::uint32_t unknown_76[100];      //  76  camera and view
    std::uint32_t model;                // 476
    std::uint32_t unknown_480[15];
    ViewerLight light[3];               // 540
    std::int32_t azimuth,height,height_2,night;                             // 720
    std::int32_t strength[4];           // 736  of the reflections: body, windows; tunnel light: body, windows. 0 to 255
    std::int32_t choice[12];            // 752  FS MR BN SS RB RW MF TI ST E1 E2 and the opponent
    std::int32_t points,course;         // 800
};
struct ViewerKeys {std::uint8_t held,pressed;};
struct ViewerCar {                      // what the pages do to the car; see assembly.h
    virtual void load()=0;                                                  // 0C0377C0
    virtual void choose(Choice what,int choice)=0;
    virtual void set_rival(int rival)=0;
    virtual void refresh()=0;                                               // 0C029040
    virtual void set_colour(std::uint32_t rgb)=0;                           // 0C028DA0
    virtual void set_strength(bool tunnel,int place,float strength)=0;      // 0C028B80, 0C028C80
    virtual void set_background(std::uint32_t grey)=0;                      // 0C1F7E40
protected:
    ~ViewerCar()=default;
};
struct ViewerTables {
    const std::int32_t* cars;           // 0C2EFD34  which Car a folder is
    const CarCatalogue* catalogue;      // 0C30ECC0
    const std::uint8_t (*const* colours)[36];               // 0C33B1A0
    const TuningStep* (*steps)(const CarCatalogue& car,int course);         // the list of tuning steps of a course
    const TuningCourse* (*courses)(const CarCatalogue& car);
};

// One update of a page. All of them also print their values. The numbers in 0C92F0E0 are the wheel, the pedals and four more levers of a developer's desk (?).
void viewer_menu(CarViewer& v,ViewerKeys k);                                // 0C037D00
void viewer_pick_car(CarViewer& v,ViewerKeys k,ViewerCar& car);             // 0C037E40
void viewer_light(CarViewer& v,ViewerKeys k,const std::uint16_t (&levers)[8]);                      // 0C037FE0  3 turns the light, 4 and 6 raise it, 5 and 7 dim it
void viewer_material(CarViewer& v,ViewerKeys k,const ViewerTables& t,ViewerCar& car);               // 0C0387A0
void viewer_env_map(CarViewer& v,ViewerKeys k,const std::uint16_t (&levers)[8],std::int32_t& small_picture,ViewerCar& car);    // 0C038B60
void viewer_parts(CarViewer& v,ViewerKeys k,ViewerCar& car);                // 0C038CE0
void viewer_parts_by_points(CarViewer& v,ViewerKeys k,const ViewerTables& t,ViewerCar& car);        // 0C039020
// So far away that the whole car is in the picture.                        end of 0C0377C0
float viewing_distance(const CarModels& car,int models,int view_angle);
}   // namespace idas3
