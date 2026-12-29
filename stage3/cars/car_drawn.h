// How a car appears: from the snapshot the physics publishes to the parts on the screen.
#pragma once
#include "../camera/turns.h"
#include "../driving/car_snapshot.h"

namespace idas3 {

// ---- Where it stands ----------------------------------------------------------------------------------------------------------------

struct DrawnWheels {
    float height[4];                    // 2F4  suspension. Order in this file: front +x, front -x, rear +x, rear -x, seen by the model
    float rolling[4];                   // 304  radians
    float steering;                     // 314  of both front wheels, radians. Full lock is 42 degrees
    float brake_glow[4];                // 33C  of the discs, 0 to 1
};
struct DrawnCar {
    Pose place;                         // the model faces backwards, so this is half a turn from the car's own direction
    Vec3 position,angles;               // 9A8, 9B8
    DrawnWheels wheels;
    bool braking;                       //  50
    Vec3 lamps,lamps_direction;         // A1C, A34  the point of the headlights' cone, 3 metres behind the car, so that it is wide enough in front
};
struct GlowOverride {std::int32_t once;float strength;};                    // AF0  one update of a given glow, for scenes
DrawnCar place_car(const CarSnapshot& car,GlowOverride& glow);              // 0C034840

// The model's origin is on the wheel axles, so the whole car is lifted by a height per model (0C2F4ED8, 0.27 to 0.33 metres), away from the road
// and not simply upwards. 0C034C20
Pose stand_on_road(const Pose& view,const Pose& place,const Vec3& road_normal,float axle_height);

// ---- Pop-up headlights --------------------------------------------------------------------------------------------------------------

struct PopUpLights {                    // 6BC
    std::int32_t fitted;                //   8  0: this car has none, or an aftermarket nose covers them
    std::int32_t open,updates;          //  12  counts from 0 (shut) to `updates` (open): 40, two thirds of a second. -1: not known yet
    std::int32_t angle;                 //  20  65,536 to a turn. 0 when open
    std::int32_t up;                    //  24
    float share;                        //  28  0 shut, 1 open. Without pop-ups: 1 when the lights are on
};
void move_lights(PopUpLights& l,bool lights_on,int shut_angle);             // part of 0C026D80

// ---- The parts ----------------------------------------------------------------------------------------------------------------------

// Which of up to six versions of each part is fitted; 0 = standard. Packed into one word at 2D4.
struct Fitted {
    int front_spoiler,mirrors,bonnet,side_skirts,rear_bumper,rear_wing,muffler,wheels,colour,stickers;
};
Fitted unpack(std::uint32_t word);

struct Mount {Vec3 scale,angles,position;};                                 // 36 bytes, angles in degrees
enum MountIndex {kFrontPlate=0,kRearPlate=6,kLampsUp=12,kLampsDown=13,kFrontWheel=14,kRearWheel=15,kCalipers=16,kLoose=20};   // plates: one place per bumper
struct CarLook {
    std::int32_t model;
    Fitted fitted;
    const std::int32_t* replaced;       // 358  212 part numbers; kDrawAnyway marks parts to draw besides the list
    float wider_front,wider_rear;       // 318  extra track of tuned wheels, metres
    const Mount* mounts;                // 2F0  23, or none
    bool lights_on,braking;             //  51, 50
    PopUpLights lights;
    int layers;                         //  E0  bit 0 and 1: draw the car's outside once or twice more, with other parts
};
constexpr std::int32_t kDrawAnyway=1000;

struct Canvas {
    virtual void part(int number,const Pose& place)=0;                      // 0C025FE0
    virtual void loose_part(int number,const Pose& place)=0;                // 0C026040  a part that moves by itself
    virtual void number_plate(const Pose& place)=0;                         // 0C026160
    virtual void disc_glow(float strength,const Pose& place)=0;             // 0C029EE0
protected:
    ~Canvas()=default;
};
void draw_car(const CarLook& look,const DrawnWheels& wheels,const Pose& place,Canvas& canvas);                  // 0C026D80
}   // namespace idas3
