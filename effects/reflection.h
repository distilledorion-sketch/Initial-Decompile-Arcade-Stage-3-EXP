// The reflections on the car's paint. The game does not reflect the real scenery. It paints a small picture, 64 by 32 points, of a box around
// the car: what is above, below, left and right. The four walls are strips drawn by the artists that slide past at the speed of the car, and the
// course says for every point which strip each wall shows: trees, rock, guard rail and so on. See README.md.
#pragma once
#include "../driving/car_state.h"
#include "../driving/game_math.h"

namespace idas3 {

enum Wall : int {kAbove,kBelow,kLeft,kRight,kWalls};         // files ..._t, _b, _l, _r in /driveA/envtex

struct ReflectionPicture {              // 108 bytes; the game's own name for it in debug texts is "envmap" or "envfake"
    std::uint32_t unknown_0;
    std::int32_t width,height;          // 64 and 32
    std::uint32_t picture;              // these seven are addresses in the original; see ReflectionStore
    std::uint32_t strips[kWalls],source,region;
    float slide;                        // 40   how far the strips have moved, 0 to 1
    float wipe[kWalls];                 // 44   how far the change to another strip is
    struct Strip {std::int32_t shown,next,direction;} strip[kWalls];         // 60   direction 0 no change, 1 driving forwards, -1 backwards
};
struct ReflectionPoint {std::int32_t x,y;};
struct ReflectionStore {
    std::uint16_t* picture;             // width * height
    const std::uint16_t* strips[kWalls];                // each a stack of pictures of width * height
    ReflectionPoint* source;            // for every direction, twice width by twice height: which point of a strip is seen there
    std::uint8_t* region;               // and which wall: quarter of the sphere * 4 + triangle
};

void make_reflection_table(const ReflectionPicture& p,ReflectionStore& store);                                     // 0C048700
void change_strip(ReflectionPicture& p,Wall wall,std::int32_t strip,float step);                                    // 0C049380, 0C0493C0, 0C049400, 0C049440
void move_strip(ReflectionPicture& p,int wall,float step);                                                         // 0C049320
// `to_camera` points from the car to the camera, `road` is the direction of the road.
void paint_reflection(ReflectionPicture& p,ReflectionStore& store,const Pose& road,Vec3& to_camera,float step);     // 0C048A60

// One update in a race.                                                                                           0C0693C0
struct ReflectionScene {
    bool outside_view;                  // false: the driver's view, where you see only the opponent's car
    std::int32_t mode,course;           // RaceMode; 0 to 8
    bool wet,backwards;                 // backwards: the course is driven from its end to its start
    std::int32_t point,points;          // where the car is on the course, and how many points the course has
    Vec3 camera,car,velocity,road;      // all for the car you look at
    const std::int8_t (*walls)[kWalls]; // which strip each wall shows, for every point of the course
    std::uint8_t own_surface;           // the kind of road under your car; 6 and 7 are a tunnel
};
struct ReflectionOutput {
    virtual void paint(const Vec3& road,const Vec3& to_camera,float step)=0;                // paint_reflection
    virtual void give_to_own_car()=0;                       // 0C049240: hand the picture to the graphics chip
    virtual void give_to_other_car()=0;
protected:
    ~ReflectionOutput()=default;
};
void update_reflection(ReflectionPicture& p,std::uint32_t& updates,const ReflectionScene& s,ReflectionOutput& out);
}   // namespace idas3
