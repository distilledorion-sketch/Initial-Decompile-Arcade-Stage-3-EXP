// The cameras. Every view in the game, from the bumper camera to the trackside cameras of a replay, is one of the kinds here or in
// trackside.h. They share one idea: a camera has a pose it wants and a pose it has, and every update it moves part of the way.
//
// Some of the original's class names survive in the program: CCamera, iRaceCamera, iLCCarAround, iLCCar2Car, iLCHomingCar, iLCRailCam,
// iLCLoadCar, iGarageCam, iRotateCam, iUpDownCam. ("LC" (?) for live camera.) Its debug text also names the fields of a shot: kind,
// smoothJoint, isShake, pos, angle_rad, wait, rot, shake_vel, shake_conv, shake_r, offset, objSize.
#pragma once
#include "../driving/car_snapshot.h"
#include "../driving/game_math.h"

namespace idas3 {

// Cameras look along their own -z axis. Cars are drawn the same way round: seen from a car, +z is behind it.
struct CameraPose {                     // 52 bytes
    Vec3 position,target;               // target: the point looked at. For a camera fixed to a car: the car, and `position` is seen from it
    Vec3 angles;                        // 24  x pitch, y yaw, z roll, radians
    float zoom;                         // 36  zoom cameras stand at 1/zoom of the distance to their target
    float smoothing;                    // 40  1 = go there at once; n = go 2/(n+1) of the remaining way every update
    float field_of_view;                // 44  radians
    float unknown_48;
};
static_assert(sizeof(CameraPose)==52);

enum CameraFlags : std::uint32_t {
    kSmoothJoint=1,                     // no cut between this camera and the next one in the list: the next starts from this one's pose
    kByAngles=2,                        // the direction comes from `angles`, not from `target`
    kGliding=4,                         // still on the way from the previous camera
    kShakes=8
};

struct Camera {                         // CCamera, 248 bytes. Constructor: 0C09CBC0
    std::uint32_t links[5];             //   0  method tables and the list of cameras
    CameraPose now;                     //  20
    CameraPose before;                  //  72  after the previous update
    CameraPose wanted;                  // 124
    Vec3 unknown_176;
    Vec3 target_velocity;               // 188  the shaking of `target`...
    Vec3 angle_velocity;                // 200  ...and of `angles`
    float unknown_212[4];
    float weight,keep;                  // 228  this update's smoothing, see blend()
    std::int32_t unknown_236;
    std::uint32_t flags;                // 240
    std::uint32_t lens;                 // 244  -> CameraLens
};
static_assert(sizeof(Camera)==248);

struct CameraLens {                     // where the result goes; the drawing code reads it
    float matrix[16];                   //   0  right, up, back, position
    std::uint8_t unknown_64[88];
    std::uint32_t field_of_view;        // 152  65,536 to a turn
};

// What a camera knows about a car.
struct FollowedCar {
    const Pose& place;                  // the car as drawn
    const Vec3& angles;
    const Vec3& movement;               // since the last update, metres
};

// ---- What all cameras do ------------------------------------------------------------------------------------------------------------

// One step of the way from `before` to `wanted`.
Vec3 blend(const Camera& c,const Vec3& wanted,const Vec3& before);          // 0C09C960
// Bring the previous angles within half a turn of the wanted ones, so that a camera never turns the long way round.
void take_short_way_round(Camera& c);

// An update is: begin_update, the camera's own update, its place, end_update. 0C09D100
void begin_update(Camera& c,CameraLens& lens);
Pose place_of(const Camera& c);         // 0C09D2C0
void end_update(Camera& c,const Pose& place,CameraLens& lens);

void stop_shaking(Camera& c);           // 0C09D020  after every switch
void glide_from(Camera& c,const Camera& previous);                          // 0C09E020, 0C09DB20, 0C09EFA0
void cut_to_wanted(Camera& c);          // 0C09E0C0

// Camera shake: the point is on a spring, and noise pulls at it. 0C09C9C0
struct Shake {float spring,damping,noise;};
struct Random {virtual float next()=0;protected:~Random()=default;};        // 0C1F9EA0  0 to 1
Vec3 shake_step(const Vec3& wanted,const Vec3& before,Vec3& velocity,const Shake& s,Random& random);

// ---- Fixed cameras ------------------------------------------------------------------------------------------------------------------

struct FixedShot {                      // 40 bytes
    std::int32_t kind,smooth_joint,shakes;
    Vec3 position;
    float field_of_view;
    Vec3 angles;
};
struct FixedCamera {Camera camera;FixedShot shot;};                         // 288 bytes
void set_up(FixedCamera& c,const FixedShot& shot);                          // 0C09DCE0
void update(FixedCamera& c);            // 0C09DF00

// Shakes when a car goes past close and fast. Only the moment it arrives gives a push.
struct PassingShake {float radius,minimum_speed,strength,limit;};           // metres, metres per update
struct FixedShakeShot {FixedShot fixed;Shake shake;Vec3 offset;PassingShake passing;};
struct FixedShakeCamera {               // 432 bytes
    FixedCamera fixed;
    FixedShakeShot shot;                // 288
    PassingShake passing;               // 368
    Vec3 offset;std::uint32_t unknown_396;                                  // 384  the point on the car that counts
    Shake shake;                        // 400
    std::uint32_t cars[4];              // 412
    std::uint8_t car_is_near,unknown_429[3];
};
static_assert(sizeof(FixedShakeCamera)==432);
void set_up(FixedShakeCamera& c,const FixedShakeShot& shot);                // 0C0A1B20
void update(FixedShakeCamera& c,const FollowedCar* const (&cars)[2],Random& random);        // 0C0A1C20

// ---- Cameras fixed to the player's car ----------------------------------------------------------------------------------------------

struct RaceShot {                       // 44 bytes
    std::int32_t kind,smooth_joint,shakes;
    float field_of_view,smoothing;
    Vec3 position,target;               // position: seen from the car
};
struct RaceCamera {                     // iRaceCamera, 300 bytes
    Camera camera;
    std::uint32_t car[2];               // 248
    RaceShot shot;                      // 256
};
static_assert(sizeof(RaceCamera)==300);
extern const RaceShot kBumperView,kChaseView;                               // 0C0A9900
void set_up(RaceCamera& c,const RaceShot& shot,const FollowedCar& car);     // 0C09D640
void update(RaceCamera& c,const FollowedCar& car);                          // 0C09D7C0
Pose place_of(const RaceCamera& c);                                         // 0C09DA80
void cut_to_wanted(RaceCamera& c,const FollowedCar& car);                   // 0C09DBC0

// Circles the car.
struct CarAroundShot {RaceShot race;std::int32_t turn,first_yaw,climb,first_pitch;};        // 65,536 to a turn, per update
struct CarAroundCamera {                // iLCCarAround, 384 bytes
    RaceCamera race;
    CarAroundShot shot;                 // 300
    std::int32_t turn,first_yaw,yaw;    // 360
    std::int32_t climb,first_pitch,pitch;                                   // 372  only used by the attract mode
};
static_assert(sizeof(CarAroundCamera)==384);
void set_up(CarAroundCamera& c,const CarAroundShot& shot,const FollowedCar& car,bool attract_mode);     // 0C0A04E0
void update(CarAroundCamera& c,const FollowedCar& car,bool attract_mode);   // 0C0A05E0
Pose place_of(const CarAroundCamera& c,bool attract_mode);                  // 0C0A06A0
void cut_to_wanted(CarAroundCamera& c,const FollowedCar& car,bool attract_mode);            // 0C0A0640

// ---- Sliding cameras ----------------------------------------------------------------------------------------------------------------

struct RailShot {                       // 52 bytes
    std::int32_t kind,smooth_joint;
    Vec3 target,position;
    float field_of_view;
    Vec3 direction;                     // its length is the top speed
    std::int32_t updates;
};
struct RailCamera2 {                    // iLCRailCam2, 320 bytes. The two shots before the start of a race
    Camera camera;
    RailShot shot;                      // 248
    std::int32_t updates_left;          // 300
    Vec3 step;                          // 304
    float limit;
};
static_assert(sizeof(RailCamera2)==320);
void set_up(RailCamera2& c,const RailShot& shot);                           // 0C0A2220
void update(RailCamera2& c,bool attract_mode);                              // 0C0A23E0
// Moves `position` in a straight line: picks up speed to a limit, holds it for a number of updates, then slows down and stops.
void slide(Vec3& position,Vec3& step,const Vec3& direction,float limit,std::int32_t& updates_left,bool attract_mode);

// Slides and turns.
struct CountChangeShot {FixedShot fixed;Vec3 direction,turn_direction;std::int32_t updates;};
struct CountChangeCamera {              // 392 bytes
    FixedCamera fixed;
    CountChangeShot shot;               // 288
    std::int32_t updates_left;          // 356
    Vec3 step,turn_step;                // 360
    float limit,turn_limit;             // 384
};
static_assert(sizeof(CountChangeCamera)==392);
void set_up(CountChangeCamera& c,const CountChangeShot& shot);              // 0C0A0F20
void update(CountChangeCamera& c,bool attract_mode);                        // 0C0A1040
void restart(CountChangeCamera& c);     // 0C0A5460, 0C0A5540  the same for a cut and for a glide

// ---- Menu cameras -------------------------------------------------------------------------------------------------------------------

struct GarageShot {std::int32_t kind,smooth_joint,shakes;float field_of_view,smoothing;Vec3 position,target,angles;};
struct GarageCamera {Camera camera;GarageShot shot;};                       // iGarageCam, 304 bytes
void set_up(GarageCamera& c,const GarageShot& shot);                        // 0C0A26C0
void update(GarageCamera& c);           // 0C0A2880
Pose place_of(const GarageCamera& c);   // 0C0A2A00

struct TurntableShot {                  // 40 bytes. Angles: 65,536 to a turn
    std::int32_t kind;float field_of_view;Vec3 position,target;
    std::int32_t pace;                  // iRotateCam: the turn per update. iUpDownCam: the updates one nod takes
    std::int32_t swing;                 // iUpDownCam: how far
};
struct TurntableCamera {                // iRotateCam turns round and round, iUpDownCam nods
    Camera camera;
    TurntableShot shot;                 // 248
    std::int32_t phase;                 // 288
    std::int32_t turn;                  // 292  iRotateCam only
};
void set_up_rotating(TurntableCamera& c,const TurntableShot& shot);         // 0C0A2C60
void set_up_nodding(TurntableCamera& c,const TurntableShot& shot);          // 0C0A2FE0
void update_rotating(TurntableCamera& c);                                   // 0C0A2D80
void update_nodding(TurntableCamera& c);                                    // 0C0A3100
Pose place_of_rotating(const TurntableCamera& c);                           // 0C0A2DA0
Pose place_of_nodding(const TurntableCamera& c);                            // 0C0A3140
}   // namespace idas3
