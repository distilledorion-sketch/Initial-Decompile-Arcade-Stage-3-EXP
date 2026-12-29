#include "shots.h"
#include "by_hand.h"
#include <cstddef>
#include <cstring>

namespace idas3 {

// Sizes and places come from the structures themselves.
template<class C>constexpr CameraType kind(const char* name,std::uint32_t methods,const char* title,int cars){
    return {name,methods,title,int(sizeof(C)),int(offsetof(C,shot)),int(sizeof(C::shot)),cars};
}
const CameraType kCameraTypeList[kCameraTypes]={
    {"CCamera",0x0c386d5c,"NORMAL",int(sizeof(Camera)),0,0,0},
    kind<RaceCamera>("iRaceCamera",0x0c386cdc,"RACE",1),
    kind<FixedCamera>("iLCFixed",0x0c386c5c,"FIX",0),
    kind<TrackCamera>("iLCLating",0x0c386acc,"LATING",1),
    kind<ZoomCamera>("iLCZoom",0x0c386a44,"ZOOM",1),
    kind<ZoomSizeCamera>("iLCZoomSize",0x0c3869bc,"ZOOMSIZE",1),
    kind<SizeFixCamera>("iLCSizeFix",0x0c38692c,"SIZEFIX",1),
    kind<CarAroundCamera>("iLCCarAround",0x0c3868ac,"AROUND",1),
    kind<CarToCarCamera>("iLCCar2Car",0x0c38682c,"CAR2CAR",2),
    kind<CountChangeCamera>("iLCCntChange",0x0c3867ac,"COUNT",0),
    kind<HomingCamera>("iLCHomingCar",0x0c38671c,"HOMING",2),
    kind<OneFrameCamera>("iLCOneFrame",0x0c38668c,"ONE FRAME",2),
    kind<FixedShakeCamera>("iLCFixedShake",0x0c38660c,"FIX SHAKE",2),
    kind<RailCamera>("iLCRailCam",0x0c38657c,"RAIL",1),
    kind<LoadCarCamera>("iLCLoadCar",0x0c3862ec,"LOADCAR",1),
    // Not in any file. iLCRailCam2, the camera before the start, is missing: it kept the routines of CCamera, so it can neither take a shot nor be copied whole.
    {"iLCControl",0x0c386bdc,"FIX",288,248,40,0},
    {"iLCControl2",0x0c386b5c,"FIX",int(sizeof(HandCamera)),248,40,0},          // give_shot: after write_place_into_shot
    kind<GarageCamera>("iGarageCam",0x0c38647c,"GARAGE",0),
    {"iRotateCam",0x0c3863fc,"ROTATE",304,248,40,0},
    {"iUpDownCam",0x0c38637c,"UPDOWN",292,248,40,0},
};

void take_shot(const CameraType& t,const std::int32_t* shot,std::uint32_t first_car,std::uint32_t second_car,CameraSetUp& out){
    const std::uint32_t cars[2]={first_car,second_car};
    if(t.shot_bytes)out.set_up(shot,t.shot_bytes,cars,t.cars);
}

int give_shot(const CameraType& t,const void* camera,void* to){
    std::memcpy(to,static_cast<const char*>(camera)+t.shot_at,static_cast<std::size_t>(t.shot_bytes));
    return t.shot_bytes;
}

void copy_camera(const CameraType& t,const void* camera,void* to){std::memcpy(to,camera,static_cast<std::size_t>(t.bytes));}

static void follow(std::uint32_t* at,std::uint32_t car){at[0]=car;at[1]=car+kBodyOfCar;}
void follow_cars(RaceCamera& c,std::uint32_t car){follow(c.car,car);}
void follow_cars(TrackCamera& c,std::uint32_t car){follow(c.car,car);}
void follow_cars(ZoomCamera& c,std::uint32_t car){follow(c.car,car);}
void follow_cars(CarToCarCamera& c,std::uint32_t first,std::uint32_t second){follow(c.cars,first);follow(c.cars+2,second);}
}   // namespace idas3
