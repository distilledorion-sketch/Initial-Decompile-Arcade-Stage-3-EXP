// Which camera is on: the two views of a race, the two shots before the start, and the trackside cameras of a replay.
#pragma once
#include "camera.h"
#include "../sequence/lists.h"
#include <cstddef>

namespace idas3 {

enum class Change : std::int32_t {None,Cut,Glide};

struct CameraList {                     // CCamMgr, 308 bytes
    Camera* const* cameras;             //        the original keeps a linked list
    std::int32_t count;                 // 300
    std::int32_t& current;              // 304
    Change& change;                     //  48  how the current camera takes over at the next update
    Camera& left;                       //  52  the camera before it, as it was
};
void next_camera(CameraList& l);        // 0C0A9DA0  after the last comes the first
void previous_camera(CameraList& l);    // 0C0A9E40

// The things that differ from kind to kind.
struct CameraMethods {
    virtual void cut_to_wanted()=0;
    virtual void glide_from(const Camera& previous)=0;
    virtual void update()=0;
    virtual Pose place()=0;
protected:
    ~CameraMethods()=default;
};
void update_current(CameraList& l,CameraMethods& current,CameraLens& lens);                 // 0C0A9EE0

// ---- During a race ------------------------------------------------------------------------------------------------------------------

constexpr int kBumper=0,kChase=1;
constexpr std::uint32_t kChaseViewWanted=0x80;                              // in the result flags, 0C31CE38: remembered from race to race
inline int first_race_view(std::uint32_t flags){return flags&kChaseViewWanted?kChase:kBumper;}

// ---- Before the start ---------------------------------------------------------------------------------------------------------------

// Two slow slides past the grid, two seconds each: from behind the cars, then from in front of them. 0C064260, 0C0A8C60
struct StartGrid {
    Vec3 own,other;                     // alone on the course both are the player's place
    Vec3 road;                          // the direction of the road there
    int course,direction;
};
void aim_start_shots(RailShot (&shots)[2],const StartGrid& grid,int updates=120);

// ---- Along the course: CLiveCamMgr --------------------------------------------------------------------------------------------------

// Every camera has a stretch of the course. Progress along the course is 0 at one end and 1 at the other.
struct Stretch {float end,start;};
struct LiveCameras {                    // CLiveCamMgr, 360 bytes
    CameraList cameras;
    const Stretch* stretches;
    std::int32_t& stretch;              // 348  always the current camera's
    float progress;                     // 352
    std::uint8_t &follow,&lost;         // 356
};
void choose_by_progress(LiveCameras& l);                                    // first half of 0C0ACA20
void close_gaps(Stretch* stretches,int count);                              // 0C0AC3C0

// ---- The same objects as they lie in memory -----------------------------------------------------------------
struct CameraListInMemory {             // CCamMgr, 308 bytes
    std::uint32_t methods;
    Address<Camera> camera;             //   4  the one in use
    ListInMemory cameras;               //   8  what is in the list is the part of a camera 4 bytes in
    Address<CameraLens> lens;           //  44
    Change change;                      //  48
    Camera left;                        //  52
    std::int32_t count,current;         // 300
};
struct StretchInMemory {                // a member of the list of stretches
    Member member;
    std::uint32_t unknown_16;
    Stretch stretch;                    //  20
};
struct LiveCamerasInMemory {            // CLiveCamMgr, 360 bytes
    CameraListInMemory list;
    std::uint32_t unknown_308;
    ListInMemory stretches;             // 312
    Address<StretchInMemory> stretch;   // 348  the current camera's
    float progress;                     // 352
    std::uint8_t follow,lost,unknown_358[2];                // 356
};
static_assert(sizeof(CameraListInMemory)==308&&sizeof(StretchInMemory)==28&&sizeof(LiveCamerasInMemory)==360&&offsetof(LiveCamerasInMemory,stretch)==348);
}   // namespace idas3
