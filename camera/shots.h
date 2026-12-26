// The way of a shot into a camera and out of it again, and the copy of a whole camera.
//
// A shot is what a camera file holds: a block that begins with the kind of camera (../loading/cameras.h). Every class of camera has routines of its own to take a
// shot, to give it back and to make a copy of itself. All of them do the same; only the numbers in the table below differ. Taking a shot sets the camera up at once
// (`set_up` in camera.h and trackside.h). Giving it back is for the developers' camera editor, which writes the files.
#pragma once
#include "../loading/cameras.h"

namespace idas3 {

struct CameraType {
    const char* name;                   // the class in the original
    std::uint32_t methods;              // its table of methods, to look the routines up: +76 takes a shot, +60 gives it back, +68 copies the camera
    const char* title;                  // what the camera calls itself (method +92). The camera tool shows it
    int bytes;                          // of the whole camera
    int shot_at,shot_bytes;             // the camera keeps its shot, unchanged
    int cars;                           // how many cars it is told about
};
constexpr int kCameraTypes=20;
extern const CameraType kCameraTypeList[kCameraTypes];
constexpr int kPlainCamera=0;           // the first in the list: CCamera, the base of all others. It takes and gives nothing. Then follow the 14 kinds of the files in their order

// 0C09D5C0, 0C09DC80, 0C09E880, 0C09F860, 0C09FF20, 0C0A0160, 0C0A0460, 0C0A0780, 0C0A0EE0, 0C0A11E0, 0C0A1480, 0C0A1A80, 0C0A1F40, 0C0A2640, 0C0A2C00,
// 0C0A2F80, 0C0A3320; the empty one of CCamera 0C0A3920
struct CameraSetUp {
    virtual void set_up(const std::int32_t* shot,int bytes,const std::uint32_t* cars,int count)=0;
protected:
    ~CameraSetUp()=default;
};
void take_shot(const CameraType& t,const std::int32_t* shot,std::uint32_t first_car,std::uint32_t second_car,CameraSetUp& out);

// Returns the length in bytes, which goes into the file in front of the shot. `to`: room for it.
// 0C0A3A00, 0C0A4180, 0C0A44E0, 0C0A4880, 0C0A4B40, 0C0A4E00, 0C0A5620, 0C0A5140, 0C0A5C40, 0C0A6260, 0C0A1AE0, 0C0A69A0, 0C0A6D20,
// 0C0A6F40, 0C0A7160, 0C0A7360, 0C0A3CE0; CCamera 0C0A37C0
int give_shot(const CameraType& t,const void* camera,void* to);

// A new camera with the same contents, bit for bit. That includes the links of the list the old one is in, which are renewed when the copy is put into a list.
// It also includes the ring of the two cars in iLCHomingCar and iLCOneFrame, and nobody renews that: the copy's ring leads into the *old* camera.
// 0C0A37E0, 0C0A3A40, 0C0A3D20, 0C0A3E80, 0C0A4040, 0C0A41C0, 0C0A4520, 0C0A48C0, 0C0A4B80, 0C0A4E40, 0C0A5180, 0C0A5660, 0C0A5C80, 0C0A62A0, 0C0A6680, 0C0A69E0,
// 0C0A6D60, 0C0A6F80, 0C0A71A0, 0C0A73A0
void copy_camera(const CameraType& t,const void* camera,void* to);

// Let a camera follow other cars from now on, without changing the shot. 0C0A3B80 (race views), 0C0A4300 (beside the road), 0C0A4680 (zoom), 0C0A0800 (car to car).
// The kinds without a car do nothing here. A camera remembers two addresses for each car: the car itself and its body, 2,404 bytes further.
constexpr std::uint32_t kBodyOfCar=0x964;
void follow_cars(RaceCamera& c,std::uint32_t car);
void follow_cars(TrackCamera& c,std::uint32_t car);         // for two-car cameras too, but these take their cars from the ring: the change is lost with the next exchange (?)
void follow_cars(ZoomCamera& c,std::uint32_t car);
void follow_cars(CarToCarCamera& c,std::uint32_t first,std::uint32_t second);
}   // namespace idas3
