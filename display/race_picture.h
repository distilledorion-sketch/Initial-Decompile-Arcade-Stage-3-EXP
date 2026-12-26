// In which order the picture of a race is put together. Three views, one on top of the other: the main one (AView), the rear-view mirror (ABackView), and everything
// that is flat (A2DView). How a car, the course and each effect are drawn is explained elsewhere; this is the list.
//
// The order matters for what is transparent: smoke and skid marks after the road, the glare of the headlights last of all.
#pragma once
#include <cstdint>

namespace idas3 {

struct RacePicture {
    std::int32_t mode;                  // RaceMode; in modes 2 and 3 there is no opponent
    bool night,wet;
    bool outside_view;                  // false: the driver's view, where your own car is not drawn, but has its shadow
    bool opponent_there;                // his car has been set up
    bool glare,no_flash;                // 1704  whether headlights may shine into the camera. Only until the countdown begins (0C05BBE0): while you drive, the mirror is
                                        // the only place where they do. 1740: no white flash
    std::int32_t unknown_1584;             // 1584  skid marks are drawn only while this is 2 or less. Only 0C06BC80 raises it and 0C06BC60 clears it, and no caller of either was found, so as far as the pages show it stays 0
    bool spot;                          // 1728
};
enum class BesideTheRace : std::int32_t {Map,Nothing,Cup}; // 1064, the player's choice

struct RacePictureScreen {
    virtual void look()=0;                                  // 0C1D0880  through the camera that is on
    virtual void rain_and_effects(bool camera_changed)=0;   // 0C17DFE0
    virtual void spotlight_ahead(bool on)=0;                // a light that goes with your car at night: 5 metres above it, 15 metres ahead of it (the pose is the drawn one, whose nose is at +z), tilted by 45 degrees
    virtual void light_from_course(bool own_car)=0;         // the way the car's shadow falls
    virtual void car(bool own)=0;
    virtual void shadow(bool own)=0;                        // 0C034E60
    virtual void course()=0;
    virtual void start_and_goal()=0;                              // 0C061A60  calls the course's method 7: the pieces at start and goal, draw_start_and_goal() in scenery/course_view.h
    virtual void leaves()=0;                                // 0C06A540
    virtual void smoke()=0;                                 // 0C13EFC0
    virtual void skid_marks()=0;                            // 0C151700
    virtual void glare(bool own,bool other_there)=0;        // 0C0D36A0, 0C0D3B00: effects/glare.h
    virtual void flash()=0;                                 // 0C0D3B80
    virtual void mirror_course()=0;
protected:
    ~RacePictureScreen()=default;
};
void draw_race(const RacePicture& r,RacePictureScreen& s);  // 0C069EC0
struct RaceCamera {std::int32_t now,before;};               // 304
void draw_main_view(const RacePicture& r,RaceCamera& camera,RacePictureScreen& s);  // 0C05B3E0
// In the mirror: the opponent, the course as models of its own, and his headlights. No smoke, no marks, no leaves, no car of yours. 0C05B4C0, 0C06A2E0
void draw_mirror(const RacePicture& r,RacePictureScreen& s);
constexpr float kMirrorHeight=0.8f;                         // 0C05B520  the mirror's camera sits in the middle of the car, 0.8 metres up

struct RaceDisplayScreen {virtual void display()=0;virtual void map()=0;virtual void cup()=0;protected:~RaceDisplayScreen()=default;};
void draw_flat_view(bool shown,BesideTheRace beside,RaceDisplayScreen& s);          // 0C05B580
}   // namespace idas3
