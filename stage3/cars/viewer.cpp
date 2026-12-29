#include "viewer.h"
#include "../camera/turns.h"

namespace idas3 {
namespace {
constexpr int kDelay=10,kInterval=5;

// True when the key goes down, and then again and again while it is held.
bool again(CarViewer& v,ViewerKeys k,ViewerKey key,int interval=kInterval){
    if(k.pressed&key){v.held=0;return true;}
    if(!(k.held&key))return false;
    ++v.held;
    return v.held>kDelay&&(v.held-kDelay)%interval==0;
}
void back_to_menu(CarViewer& v,ViewerKeys k){if(!(k.pressed&kYes)&&k.pressed&kBack)v.page=kViewerMenu;}
void choose_line(CarViewer& v,ViewerKeys k,int last){
    if(again(v,k,kNextLine))++v.line;
    if(again(v,k,kLineBefore))--v.line;
    if(v.line<0)v.line=last;
    if(v.line>last)v.line=0;
}
const Choice kChoiceOf[11]={FS,MR,BN,SS,RB,RW,MF,TI,ST,E1,E2};
void step_colour(CarViewer& v,int by,const ViewerTables& t){
    const int last=t.catalogue[t.cars[v.car]].colour_count-1;
    v.colour+=by;
    if(by>0&&v.colour>last)v.colour=last;
    if(by<0&&v.colour<0)v.colour=0;
    const std::uint8_t* c=t.colours[t.cars[v.car]][v.colour];
    v.red=c[0];v.green=c[1];v.blue=c[2];
}
std::uint32_t mixed(const CarViewer& v){return static_cast<std::uint32_t>(v.red<<16|v.green<<8|v.blue);}
}   // namespace

void viewer_menu(CarViewer& v,ViewerKeys k){
    constexpr int kItems=6;
    if(k.pressed&kYes)v.page=kPickCar+v.item;
    else if(k.pressed&kBack)v.page=kWatching;
    if(again(v,k,kNextLine))++v.item;
    if(again(v,k,kLineBefore))--v.item;
    if(v.item<0)v.item+=kItems;
    if(v.item>=kItems)v.item-=kItems;
}

void viewer_pick_car(CarViewer& v,ViewerKeys k,ViewerCar& car){
    if(k.pressed&kYes)car.load();
    else if(k.pressed&kBack)v.page=kViewerMenu;
    if(again(v,k,kNextLine))++v.car;
    if(again(v,k,kLineBefore))--v.car;
    if(v.car<0)v.car+=v.cars;
    if(v.car>=v.cars)v.car-=v.cars;
}

void viewer_light(CarViewer& v,ViewerKeys k,const std::uint16_t (&levers)[8]){
    if(k.pressed&(kMore|kLess))v.night=v.night==0;
    const auto lever=[&](int i){return static_cast<float>(levers[i]>>10)/63.0f;};                      // six bits are enough
    const auto raise=[&](int i){return static_cast<int>(16384.0f-lever(i)*32768.0f);};                 // from straight above to straight below
    v.azimuth=-(levers[3]>>10)*1024;v.height=raise(4);v.height_2=raise(6);
    const auto away_from=[&](int height){Pose p({0,0,0});yaw_turns(p,v.azimuth);pitch_turns(p,height);return p.ahead;};
    const auto place=[](ViewerLight& l,const Vec3& d){l.to_light={-d.x,-d.y,-d.z};};
    place(v.light[0],away_from(v.height));
    // Two weaker lights stand a third and two thirds of a turn from the main one.
    Pose third({0,0,0});yaw_turns(third,0x5555);
    Vec3 d=third.turn_to_world(away_from(v.height_2));place(v.light[1],d);
    d=third.turn_to_world(d);place(v.light[2],d);
    const auto dim=[](ViewerLight& l,float to){l.unknown_28=0;for(float& c:l.colour)c=to;};
    dim(v.light[0],lever(5));dim(v.light[1],lever(7));dim(v.light[2],lever(7));
    back_to_menu(v,k);
}

void viewer_material(CarViewer& v,ViewerKeys k,const ViewerTables& t,ViewerCar& car){
    constexpr int kOwnColours=4;
    if(again(v,k,kNextLine))++v.slider;
    if(again(v,k,kLineBefore))--v.slider;
    if(v.slider<0)v.slider=kOwnColours;
    if(v.slider>kOwnColours)v.slider=0;
    if(v.slider<kOwnColours){
        std::int32_t& value=(&v.red)[v.slider];
        if(k.held&kMore)value=value+1>255?255:value+1;
        if(k.held&kLess)value=value-1<0?0:value-1;
    }else for(int by:{1,-1})if(k.pressed&(by>0?kMore:kLess)){
        step_colour(v,by,t);
        car.choose(kColour,v.colour);car.refresh();
    }
    car.set_colour(mixed(v));
    car.set_background(static_cast<std::uint32_t>(v.background)*0x01010101u);
    if(k.pressed&kBack)v.page=kViewerMenu;
}

void viewer_env_map(CarViewer& v,ViewerKeys k,const std::uint16_t (&levers)[8],std::int32_t& small_picture,ViewerCar& car){
    for(int i=0;i<4;++i)v.strength[i]=levers[4+i]>>8;
    const auto part=[&](int i){return static_cast<float>(v.strength[i])/255.0f;};
    car.set_strength(false,-1,part(0));car.set_strength(false,kReflectedWindows,part(1));
    car.set_strength(true,-1,part(2));car.set_strength(true,kTunnelWindows,part(3));
    if(k.pressed&kYes)small_picture=1-small_picture;         // "Env J 128" or "Env J 256". Nothing else looks at it: its address (0C2EFCD0) stands in the program only in this routine
    else if(k.pressed&kBack)v.page=kViewerMenu;
}

void viewer_parts(CarViewer& v,ViewerKeys k,ViewerCar& car){
    static constexpr int kVersions[12]={6,6,6,6,6,6,6,8,3,2,2,32};
    constexpr int kRival=11;
    back_to_menu(v,k);
    choose_line(v,k,kRival);
    bool changed=false;
    if(k.pressed&kMore){if(++v.choice[v.line]>=kVersions[v.line])v.choice[v.line]=0;changed=true;}
    if(k.pressed&kLess){if(--v.choice[v.line]<0)v.choice[v.line]=kVersions[v.line]-1;changed=true;}
    if(!changed)return;
    for(int i=0;i<kRival;++i)car.choose(kChoiceOf[i],v.choice[i]);
    car.set_rival(v.choice[kRival]-1);
    car.refresh();
}

void viewer_parts_by_points(CarViewer& v,ViewerKeys k,const ViewerTables& t,ViewerCar& car){
    enum Line {kCourse,kPoints,kCarColour};
    constexpr int kMost=121000,kStep=1000;
    const CarCatalogue& shop=t.catalogue[t.cars[v.car]];bool changed=false;
    back_to_menu(v,k);
    choose_line(v,k,kCarColour);
    if(v.line==kCourse){                                     // 0 is standard. The last list of every car, with only 5 steps, cannot be reached
        if(k.pressed&kMore){if(++v.course>shop.course_count-1)v.course=0;changed=true;}
        if(k.pressed&kLess){if(--v.course<0)v.course=shop.course_count-1;changed=true;}
    }
    if(v.line==kPoints){
        if(again(v,k,kMore,1)){v.points=clamp(v.points+kStep,v.points+kStep,kMost);changed=true;}
        if(again(v,k,kLess,1)){v.points=v.points-kStep<0?0:v.points-kStep;changed=true;}
    }
    if(v.line==kCarColour)for(int by:{1,-1})if(k.pressed&(by>0?kMore:kLess)){
        step_colour(v,by,t);
        car.set_colour(mixed(v));                            // only the paint: stripes and the like stay
    }
    if(!changed)return;
    for(Choice c:kChoiceOf)car.choose(c,0);
    car.refresh();                                           // a slip: too early. choose_places sees the parts chosen below only after the next change
    if(v.course<=0)return;
    const int steps=t.courses(shop)[v.course-1].count;
    for(int i=0;i<steps-1;++i){                              // the last step of a course is left out; it is always an engine level, which cannot be seen
        const TuningStep& s=t.steps(shop,v.course-1)[i];
        if(s.points>=v.points)continue;
        const auto put=[&](int line){v.choice[line]=v.course;car.choose(kChoiceOf[line],v.course);};
        switch(s.part){
        case FrontSpoiler:put(0);break;case Mirrors:put(1);break;case Bonnet:put(2);break;case SideSkirts:put(3);break;
        case RearBumper:put(4);break;case RearWing:put(5);break;case Muffler:put(6);break;case Wheels:put(7);break;case Sticker:put(8);break;
        case Extra:put(9);put(10);break;
        }
    }
}

float viewing_distance(const CarModels& car,int models,int view_angle){
    float furthest=0;
    for(int place=0;place<models;++place)if(const Model* m=car.at(place)){  // a slip: as many places as there are models, but the numbers of places go further
        const Vec3& c=m->centre;
        const float square=std::fma(c.z,c.z,std::fma(c.x,c.x,c.y*c.y));
        if(square>furthest)furthest=square;
    }
    return std::sqrt(furthest)/sine_of_turns(view_angle/2);
}
}   // namespace idas3
