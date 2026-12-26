// The menus between the coin and the race are not made of pictures but of small flat models in front of a camera. This is what they are drawn with.
//
// A place is in units of 100 pixels, x to the right and y UP from the top left corner of the 640 x 480 screen: x from 0 to 6.4, y from 0 down to -4.8. Models with
// a greater z are nearer and cover the others; the steps are so small (0.001 to 0.05) that nobody sees them. Most models are modelled at their own place, so
// "nowhere in particular" (Placement{}) is where the artist put it.
//
// The models come in sets, one file each. The file names tell who made what: v3s = version 3 selection, then K for the story (kodo?), T for time attack, B for the
// Bunta Challenge, V for races between cabinets and S for what they share, then the number of the screen (slot table 0C2A9648). Names of files are the game's own.
#pragma once
#include <cstdint>

namespace idas3 {

enum ModelSet : int {
    kBuntaSet=1,                        // v3sB01course
    kCourseWords=2,                     // v3sK00common     names of the courses and of the pieces of music
    kRivalFaces=3,                      // v3sK00rivalface
    kCoursePictures=4,                  // v3sK01course
    kRivalWords=5,                      // v3sK02rival
    kSharedParts=8,                     // v3sS00common     background, clock digits, the cursor
    kEmblems=9,                         // v3sS00emblem
    kSmallCars=10,                      // v3sS00minicar
    kMakerWords=12,                     // v3sS04maker
    kCarWords=13,                       // v3sS05cars
    kMissionParts=14,                   // v3sS06mission
    kTuningWords=15,                    // v3sS07tune
    kNameParts=16,                      // v3sS08name
    kModeParts=19,                      // v3sS11mode
    kTimeAttackParts=20,                // v3sT00common     small names of the cars
    kRouteParts=23,                     // v3sT02route
    kWeatherParts=24,                   // v3sT03weather
    kTimeOfDayParts=25,                 // v3sT04time
    kLetters=32                         // select0302
};
struct MenuModel {ModelSet set;int number;};

// Where a model goes, and how large it is drawn. moved() and sized() do what the original's matrix routines do to an upright model (0C1F6AC0, 0C1F69D0).
struct Placement {
    float x=0,y=0,z=0,width=1,height=1;
    Placement moved(float dx,float dy,float dz=0)const{return {x+width*dx,y+height*dy,z+dz,width,height};}
    Placement sized(float w,float h)const{return {x,y,z,width*w,height*h};}
    Placement sized(float both)const{return sized(both,both);}
};
inline Placement at_pixel(float x,float y,float z){return {x*0.01f,y*-0.01f,z};}

// What can be chosen is made of four corners with a colour each. Chosen: all white, so the picture looks as painted. Other: two corners are black and
// two light grey, so it sinks into the background. Which two depends on the page: black on the left when continuing and for route, weather and time of day,
// black on the right for accepting a challenger, black at the top on the page of the tuning courses.
enum class Shade {AsPainted,Chosen,Other,OtherBack};

struct MenuStage {
    virtual void start(int view_angle=0)=0;                 // points the camera and draws what every menu has: the clock and, on some, the cursor. menu_camera()
    virtual void show(MenuModel m,Placement at={},Shade shade=Shade::AsPainted)=0;
    virtual void grey(Shade which,int level)=0;             // from now on this shade is an even grey, 0..255
    virtual void show_glowing(MenuModel m,Placement at,int strength)=0;                 // fading out, 0..255
    virtual void show_coloured(MenuModel m,Placement at,std::uint32_t rgb)=0;           // the colour of the material is replaced
protected:
    ~MenuStage()=default;
};

// While you choose, the frame around the chosen thing is steady. Once you have confirmed, `confirmed` runs from 0 to 1 and the frame flickers: six pictures
// of every eight.
constexpr float kAlmostNothing=0.01f;
inline bool frame_is_on(float confirmed,int updates){return kAlmostNothing>confirmed||(updates&6)!=0;}

// The camera stands in front of the middle of the screen, as far away as it has to be for the screen to fill the view. A wide angle brings it closer, which
// only matters for things that stand out of the plane. Angles in 65536ths of a turn. 0C1B90E0
struct MenuCamera {float from[3],to[3];};
struct ScreenWindow {float top,bottom,left,right;};         // pixels, in the original's order
MenuCamera menu_camera(const ScreenWindow& w,int angle);

// The mark under the chosen entry: a soft light that follows with a delay and breathes.
struct GlidingMark {float x,y,z,target,shown;std::uint32_t unknown_20;float width;};
Placement gliding_mark(GlidingMark& m,int& phase);              // 0C1B9940, class krSelCursor. `phase` 0C340000 is shared by all of them
// The same for entries that are not evenly spaced. `lean` 0..1 (0.5 = straight on) lets it hang towards the side the wheel is turned to, by up to a twentieth
// of the row.
struct EntryMark {float x,y,z;std::int32_t entries,chosen;std::uint32_t places;float lean,shown;std::uint32_t unknown_32;float width;};
Placement entry_mark(EntryMark& m,const float* places,int& phase);                      // 0C1BA2A0, class krSelCursor2, phase 0C340004
constexpr MenuModel kMark{kSharedParts,0x34};

// The clock: whole seconds from 0 to 99, a single digit in the middle. 0C1BABC0, class krSelDigit
struct MenuClock {float x,y,z;std::int32_t seconds;};
void draw_menu_clock(const MenuClock& c,MenuStage& out);
}   // namespace idas3
