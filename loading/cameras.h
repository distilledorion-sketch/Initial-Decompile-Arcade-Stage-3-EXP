// How a scene gets its cameras: from a file, by number, or one by one. What each camera does is explained in camera/. See README.md.
#pragma once
#include "../camera/director.h"
#include "../camera/trackside.h"

namespace idas3 {

// The numbers are those in the camera files; the names in brackets are the original's classes.
enum class CameraKind : std::int32_t {
    Race,                               // iRaceCamera: behind the car or on its bumper
    Fixed,                              // iLCFixed: stands still
    Following,                          // iLCLating: beside the road, turns after the car
    Zoom,ZoomSize,                      // iLCZoom, iLCZoomSize
    SameSize,                           // iLCSizeFix: the car keeps its size in the picture
    AroundCar,                          // iLCCarAround: circles the car
    CarToCar,                           // iLCCar2Car: rides on one car and looks at the other
    Counted,                            // iLCCntChange: moves for a number of updates
    Nearest,                            // iLCHomingCar: whichever car is nearer
    BothCars,                           // iLCOneFrame: both cars in one picture
    FixedShaking,                       // iLCFixedShake: stands still, but shakes when a car goes past
    Rail,                               // iLCRailCam: slides along a line
    OnCar,                              // iLCLoadCar: the eye is a fixed place in the car's own coordinates, turned into the world with the car (0C0A33E0)
    Count
};
// Cameras that no file can ask for; a scene makes them itself: iLCRailCam2 (the two shots before the start), iLCControl and iLCControl2 (moved by hand, for the
// developers), iGarageCam, iRotateCam and iUpDownCam (menus).
constexpr int kCameraBytes[14]={300,288,356,328,384,432,384,304,392,556,560,432,460,436};

struct CameraFile {
    virtual void camera(CameraKind kind,const std::int32_t* shot)=0;        // 0C0AA000. The shot begins with the kind; the rest is as in camera/camera.h and trackside.h
    virtual void stretch(const Stretch& s)=0;               // 0C0ACDE0  where on the course the camera of the same number is on
protected:
    ~CameraFile()=default;
};
// A camera file: how many, then for each a length in bytes and the shot, then a stretch for each. Returns what follows the shots. 0C0ABFA0, 0C0ACBA0
const std::int32_t* read_shots(const std::int32_t* file,CameraFile& out);
void read_trackside_file(const std::int32_t* file,CameraFile& out);

// y_camdata_CD.bin.nz, course and direction. Akina in the snow uses Akina's. Course 9 is the ending: o_ending_camera_00.bin.nz. 0C192280
constexpr int kEndingCameras=9;
int camera_file(int course,int direction);                  // place in the list at 0C33B920

// Two cameras for the "manga" picture, picked by course and direction. 0C0A7D80
inline int manga_shots(int course_model,int direction){return course_model/2*2+direction;}
}   // namespace idas3
