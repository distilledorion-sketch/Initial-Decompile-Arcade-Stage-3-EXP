// What a camera file says, in the words of the tool that made it, and the lists the tool edits.
//
// The tool shows every number of a shot with a name. These names are Sega's; they also settle what the fields of the shots in camera/camera.h and trackside.h are.
// How a camera takes a shot and gives it back is in ../camera/shots.h.
#pragma once
#include "../camera/director.h"
#include <vector>

namespace idas3 {

// All the numbers a shot can have, in the order of the file. 0C25C610 lists them with their names, limits and steps.
enum class ShotField : int {
    Kind,                               // KIND
    SmoothJoint,Shake,                  // SMOOTH JOINT ?, SHAKE ?
    Position,LookAt,                    // POSITION, INTERESTING POS
    ViewAngle,                          // VIEW ANGLE  1 to 180 degrees
    Wait,                               // WAIT  the smoothing: 1 = at once, larger = lazier
    Rotation,                           // ROTATION
    ShakeVelocity,ShakeConvergence,ShakeRandom,              // SHAKE-VEL, SHAKE-CONV, SHAKE-RAND: Shake::spring, damping, noise
    Offset,                             // OFFSET POS  the point on the car to look at
    Zoom,ZoomWait,ZoomLength,           // ZOOM, ZOOM WAIT, ZOOM LENG
    ObjectSize,                         // OBJECT SIZE  metres that fill the picture
    PlaceOnCar,LookAtOnCar,             // POS OFS, ITR OFS
    TurnSpeed,FirstTurn,                // VELOSITY (Y ROT), FIRST Y ROT
    Speed,RotationSpeed,TimeCount,      // VELOSITY (POS), VELOSITY (ROT), TIME COUNT  metres and radians per update; up to 3,600 updates
    NearestLength,SpeedLimit,AddParameter,ParameterLimit,    // LIMIT OF LENGTH, LIMIT OF SPEED, ADD PARAMETER, LIMIT OF PARAM: PassingShake
    Count
};
constexpr int kShotFields=static_cast<int>(ShotField::Count),kShotKinds=14,kMostShotWords=43;
constexpr int kNumbersOf[kShotFields]={1,1,1,3,3,1,1,3,1,1,1,3,1,1,1,1,3,3,1,1,3,3,1,1,1,1,1};
// Which of them each kind of camera has, one bit per field. The tool's words for the kinds, 0C2FB01C:
// RACE, FIXED, LATING, ZOOM, ZOOMSIZE, SIZEFIX, AROUND, CAR2CAR, COUNT, HOMING, ONEFRAME, FIXSHAKE, RAIL, LOADING
constexpr std::uint32_t kFieldsOf[kShotKinds]={0x30067,0xaf,0xfef,0x382f,0x782f,0x8fef,0xf0067,0x30027,0x7000af,0x8fef,0x808fef,0x7800faf,0x500fef,0x10fef};
inline std::uint32_t fields_of(std::uint32_t kind){return kind<kShotKinds?kFieldsOf[kind]:7;}               // 0C0BBC20
int shot_words(std::uint32_t kind);     // so many words of four bytes does a shot take in a file

// The page has one row for every field, used or not. Changing the kind keeps what the fields hold, so a shot can be turned into another kind and back.
struct ShotPage {std::uint32_t numbers[kShotFields][3];};                   // whole numbers or real ones, see the list
int write_shot(const ShotPage& p,std::uint32_t fields,std::uint32_t* out);  // 0C0BBE40  returns the words written
void read_shot(ShotPage& p,std::uint32_t fields,const std::uint32_t* in);   // 0C0BBF80

// ---- The lists -------------------------------------------------------------------------------------------------------------------------------------

// CCamMgr. A camera is only a number here. `current` is its place in the list, `active` the camera itself.
struct EditedCameras {std::vector<std::uint32_t> cameras;std::int32_t current;std::uint32_t active;};
std::uint32_t camera_at(const EditedCameras& l,int place);                  // 0C0A9220  0 = there is none
void add_camera(EditedCameras& l,std::uint32_t camera);                     // 0C0A9260
void add_in_front(EditedCameras& l,std::uint32_t camera);                   // 0C0A92A0
void insert_after(EditedCameras& l,int place,std::uint32_t camera);         // 0C0A92E0
void remove_camera(EditedCameras& l,int place);                             // 0C0A9420

// CLiveCamMgr: the same, and for every camera the stretch of the course where it is on. CAdvCamMgr, the cameras of the attract film, has a cue of times for each
// instead, and no gaps to close. The second lists keep their own order; `on` is the entry in use, -1 = none.
struct EditedStretches {EditedCameras list;std::vector<Stretch> stretches;std::int32_t on;bool film;};
void add_camera(EditedStretches& l,std::uint32_t camera);                   // 0C0AC440, film 0C0AD480
void add_in_front(EditedStretches& l,std::uint32_t camera);                 // 0C0AC5E0, film 0C0AD620
void insert_after(EditedStretches& l,int place,std::uint32_t camera);       // 0C0AC780, film 0C0AD7C0; 0C0AC380 finds the entry of a place
void remove_camera(EditedStretches& l,int place);                           // 0C0AC960, film 0C0AD9A0

// One cue of the film as it stands in a file, behind the shots. Read as it is by 0C0ADCE0, written by 0C0ADAC0, which moves the times to begin at 0.
struct FilmCue {
    std::int32_t begins;                // always 0 in a file
    std::int32_t times[3];              // from there on
    std::int32_t began;                 // in the recording the cue was cut from
    std::int32_t unknown_20,unknown_24;
    struct {std::int32_t segment;float part;} from,to;      // two places on the course
};
static_assert(sizeof(FilmCue)==44);
FilmCue as_saved(FilmCue c);

// The file as the game reads it (loading/cameras.h): how many, for each camera its length in bytes and its shot, then the stretches. Returns the words written.
struct ShotWriter {virtual int write(std::uint32_t camera,std::uint32_t* out)=0;protected:~ShotWriter()=default;};                 // words of the shot
int write_camera_file(const EditedStretches& l,ShotWriter& w,std::uint32_t* out);           // 0C0ABF00, 0C0ACB20
}   // namespace idas3
