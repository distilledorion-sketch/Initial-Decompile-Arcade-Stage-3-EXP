// Cameras that stand beside the road, or ride on a car, and keep a car in the picture. The replays and the attract mode use them.
#pragma once
#include "camera.h"

namespace idas3 {

// ---- Stands still and turns to follow a point on the car (iLCLating in the program's own class names, the base of the next ones) ----------------------------------

struct TrackShot {                      // 68 bytes
    std::int32_t kind,smooth_joint,shakes;
    Vec3 position;
    float field_of_view,smoothing;
    Vec3 angles;
    Shake shake;
    Vec3 offset;                        // the point on the car to look at, seen from the car
};
struct TrackCamera {                    // 356 bytes
    Camera camera;
    std::uint32_t car[2];               // 248
    TrackShot shot;                     // 256
    std::int32_t fastest_turn;          // 324  728 = 4 degrees per update
    Vec3 offset;                        // 328
    Shake shake;                        // 340
    std::int32_t car_in_view;           // 352  the point is inside the picture's angle
};
static_assert(sizeof(TrackCamera)==356);
Vec3 looked_at(const TrackCamera& c,const FollowedCar& car);                // 0C09EB00
// `target` is what looked_at() gives; the camera for two cars below has its own idea of it.
void set_up(TrackCamera& c,const TrackShot& shot,const Vec3& target);       // 0C09E8E0
void update(TrackCamera& c,const Vec3& target,Random& random);              // 0C09EC00
void cut_to_wanted(TrackCamera& c,const Vec3& target);                      // 0C09F040

// ---- The same, and zooms so that the car keeps its size in the picture ---------------------------------------------------------------

struct SizeFixShot {TrackShot track;float size;};                           // metres
struct SizeFixCamera {TrackCamera track;SizeFixShot shot;float size;};      // 432 bytes
static_assert(sizeof(SizeFixCamera)==432);
void set_up(SizeFixCamera& c,const SizeFixShot& shot,const Vec3& target);   // 0C0A01C0
void update(SizeFixCamera& c,const Vec3& target,Random& random);            // 0C0A03C0
void cut_to_wanted(SizeFixCamera& c,const Vec3& target);                    // 0C0A02E0

// ---- The same with two cars: follows whichever is nearer. iLCHomingCar ---------------------------------------------------------------

struct CarLink {std::uint32_t previous,next,unknown_8[2],car[2];};          // the two cars, in a ring
struct HomingCamera {                   // 556 bytes
    SizeFixCamera fix;
    SizeFixShot shot;                   // 432
    CarLink cars[2];                    // 504
    std::uint32_t followed;             // 552  -> one of them
};
static_assert(sizeof(HomingCamera)==556);
bool other_car_is_nearer(const HomingCamera& c,const FollowedCar& other);   // first half of 0C0A12E0; then the camera changes cars

// ---- The same with two cars: both in one picture while they are close together --------------------------------------------------------

struct OneFrameShot {SizeFixShot fix;float closest_together;};
struct OneFrameCamera {                 // 560 bytes
    SizeFixCamera fix;
    OneFrameShot shot;                  // 432
    CarLink cars[2];                    // 508
    std::uint32_t followed;             // 556
};
static_assert(sizeof(OneFrameCamera)==560);
struct Framing {Vec3 target;float size;bool other_car;};                    // other_car: follow the other one from now on
Framing frame_two_cars(const OneFrameCamera& c,const FollowedCar& followed,const FollowedCar& other,const Pose& world_to_camera);      // 0C0A1580

// ---- Slides along a line while it turns. iLCRailCam ----------------------------------------------------------------------------------

struct RailTrackShot {TrackShot track;Vec3 direction;std::int32_t updates;};
struct RailCamera {                     // 460 bytes
    TrackCamera track;
    RailTrackShot shot;                 // 356
    std::int32_t updates_left;          // 440
    Vec3 step;                          // 444
    float limit;
};
static_assert(sizeof(RailCamera)==460);
void set_up(RailCamera& c,const RailTrackShot& shot,const Vec3& target);    // 0C0A1FA0
void update(RailCamera& c,const Vec3& target,Random& random,bool attract_mode);             // 0C0A2120
void cut_to_wanted(RailCamera& c,const Vec3& target);                       // 0C0A2080
void glide_from(RailCamera& c);         // 0C0A68E0  it does not glide: like a cut

// ---- Rides on the car. iLCLoadCar ----------------------------------------------------------------------------------------------------

struct LoadCarShot {TrackShot track;Vec3 position_offset;};
struct LoadCarCamera {TrackCamera track;LoadCarShot shot;};                 // 436 bytes
static_assert(sizeof(LoadCarCamera)==436);
void set_up(LoadCarCamera& c,const LoadCarShot& shot,const Vec3& target);   // 0C0A3380
void update(LoadCarCamera& c,const FollowedCar& car,Random& random);        // 0C0A34E0

// ---- From one car to the other. iLCCar2Car -------------------------------------------------------------------------------------------

struct CarToCarShot {std::int32_t kind,smooth_joint,shakes;float field_of_view;Vec3 first_offset,second_offset;};
struct CarToCarCamera {Camera camera;CarToCarShot shot;std::uint32_t cars[4];};             // 304 bytes
static_assert(sizeof(CarToCarCamera)==304);
void set_up(CarToCarCamera& c,const CarToCarShot& shot,const FollowedCar& first,const FollowedCar& second);        // 0C0A0840
void update(CarToCarCamera& c,const FollowedCar& first,const FollowedCar& second);          // 0C0A0C40

// ---- Stands at a part of the distance to the car -------------------------------------------------------------------------------------

struct ZoomShot {std::int32_t kind,unknown_4[2];Vec3 position;float field_of_view;Vec3 offset;float zoom,smoothing;};
struct ZoomCamera {                     // 328 bytes
    Camera camera;
    std::uint32_t car[2];
    float smoothing;                    // 256  of the position; Camera::weight and keep only smooth the target
    std::int32_t unknown_260[3];
    ZoomShot shot;                      // 272
    float first_zoom,first_smoothing;   // 320
};
static_assert(sizeof(ZoomCamera)==328);
void set_up(ZoomCamera& c,const ZoomShot& shot,const FollowedCar& car);     // 0C09F8E0
void update(ZoomCamera& c,const FollowedCar& car);                          // 0C09FBA0
void cut_to_wanted(ZoomCamera& c,const FollowedCar& car);                   // 0C09FD40
void glide_from(ZoomCamera& c);         // 0C09FD00  it does not glide either

struct ZoomSizeShot {ZoomShot zoom;float size;};
struct ZoomSizeCamera {ZoomCamera zoom;ZoomSizeShot shot;float size;};      // 384 bytes. Stays `size` metres from the car, in the direction of its own place
static_assert(sizeof(ZoomSizeCamera)==384);
void set_up(ZoomSizeCamera& c,const ZoomSizeShot& shot,const FollowedCar& car);             // 0C09FFA0
void update(ZoomSizeCamera& c,const FollowedCar& car);                      // 0C09FBA0 with 0C0A0040
}   // namespace idas3
