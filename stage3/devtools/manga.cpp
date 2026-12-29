#include "manga.h"
#include <cmath>

namespace idas3 {
namespace {
Vec3 times(const Vec3& v,float f){return {v.x*f,v.y*f,v.z*f};}
void add(Vec3& v,const Vec3& w){v.x+=w.x;v.y+=w.y;v.z+=w.z;}
void take_away(Vec3& v,const Vec3& w){v.x-=w.x;v.y-=w.y;v.z-=w.z;}
}   // namespace

void remember_cars(MangaPage& p,const CarSnapshot& car,const CarSnapshot* other){
    constexpr float kShare=-0.08f;                          // of the way in one update: all fourteen exposures cover a little more than one update, backwards
    p.shown[0]=car;p.shown[1]=other?*other:car;
    for(int i=0;i<2;++i){
        p.stopped[i]=p.shown[i];
        p.step[i]=times(p.shown[i].movement,kShare);
        take_away(p.shown[i].position,times(p.step[i],kExposures/2));        // half of them before the moment, half after it
    }
    ++p.moments;
}
void next_exposure(MangaPage& p){for(int i=0;i<2;++i)add(p.shown[i].position,p.step[i]);}

int update_manga_page(MangaPage& p,MangaDrawing& d){
    enum {kCourse,kCars,kTogether,kDone};
    constexpr int kUpdates=5;                               // everything is drawn five times, because the graphics chip shows a picture later (?)
    constexpr float kInFront=0.1f,kBehind=100;
    p.news=kWaiting;
    const bool enough=++p.updates>=kUpdates;
    switch(p.phase){
    case kCourse:
        d.begin(0);d.draw_course();d.end();
        if(enough){p.updates=0;p.side=1;p.news=kNextExposure;++p.phase;}
        break;
    case kCars:
        d.begin(p.side);d.draw_cars();d.draw_picture(p.side^1,kInFront);d.end();
        if(!enough)break;
        p.updates=0;p.news=kNextExposure;p.side^=1;
        if(++p.exposures>=kExposures){++p.phase;p.opacity=255;}
        break;
    case kTogether:                                         // the sharp car and the course once more in front of everything
        d.begin(p.side);p.last_side=p.side;d.draw_course();d.draw_cars();d.draw_picture(p.side^1,kBehind);d.end();
        if(enough){++p.phase;p.news=kPageFinished;}
        break;
    case kDone:p.news=kPageFinished;break;
    }
    return p.news;
}

std::vector<Puff> smoke_of(const CarSnapshot& car,int puffs,RandomNumbers& random){
    constexpr float kPart=0.2f,kFull=0.4f,kHalfTurn=3.14159274f,kWholeTurn=6.28318548f;
    const auto about=[&](float middle,float width){return std::fma(random.next()-0.5f,width,middle);};
    Vec3 place=car.position,angles={car.pitch,car.facing,car.roll};
    const Vec3 way=times(car.movement,kPart);
    // It should go back to the angles of the update before, a fifth of the way per puff. The fifth was forgotten: the car seems to spin on.
    Vec3 turned={angles.x-car.previous_rotation[0],angles.y-car.previous_rotation[1],angles.z-car.previous_rotation[2]};
    for(float* a:{&turned.x,&turned.y,&turned.z})if(std::fabs(*a)>kHalfTurn)*a-=*a<0?-kWholeTurn:kWholeTurn;
    std::vector<Puff> smoke;
    for(int i=0;i<puffs;++i){
        for(int wheel=2;wheel<4;++wheel){
            const std::uint8_t strength=wheel==2?car.slip_effect_a[0]:car.slip_effect_a[1];
            if(!strength)continue;
            Puff p;p.car=place;p.car_angles=angles;p.wheel=wheel;
            p.size.x=about(kFull,kPart);
            p.size.y=i<6?std::fma(static_cast<float>(i)/6.0f,kPart,kPart):about(kFull,0.1f);                // the first six grow
            p.size.z=about(kFull,kPart);
            p.turn.x=about(-0.3f,kPart);
            const float half=kHalfTurn*random.next();p.turn.y=half+half;
            p.turn.z=kFull*(random.next()-0.5f);
            smoke.push_back(p);
        }
        take_away(place,way);take_away(angles,turned);
    }
    return smoke;
}
}   // namespace idas3
