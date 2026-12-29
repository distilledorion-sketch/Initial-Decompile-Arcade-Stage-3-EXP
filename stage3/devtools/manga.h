// "Test Run": a race turned into a page of a manga. The picture is stopped, the car is drawn fourteen times on its way, each time over the pictures before, with
// smoke behind its rear wheels, and the result is made grey. The finished game never does this. (iMangaSmoke is Sega's name for the smoke.)
//
// START stops the first moment, START again the second; the difference between the two is only another camera. Two pictures of 512 x 256 points are painted in turn:
// each shows the car a little further and the other picture, 81 percent opaque, in front of it. So the earlier ones fade away without ever being gone.
#pragma once
#include "../driving/car_snapshot.h"
#include <cstddef>
#include <vector>

namespace idas3 {

constexpr int kExposures=14;
struct MangaPage {                      // from 248 bytes into the object
    CarSnapshot shown[2];               // where the cars are drawn in this exposure
    CarSnapshot stopped[2];             // 584  the moment itself
    Vec3 step[2];                       // 920  from one exposure to the next
    std::uint32_t pictures[2];
    std::int32_t opacity;               // 952  of the other picture: 207 of 255, and 255 at the end
    std::uint32_t unknown_956[2],smoke,unknown_968,cameras;                 // 956  iMangaSmoke at 964, CCamMgr at 972
    std::int32_t phase,moments,unknown_984;                                 // 976
    std::int32_t news,updates,exposures,side,last_side;                     // 988
};
static_assert(sizeof(MangaPage)==760);
// The whole object as it lies in memory. It has no table of methods and no name of Sega's: iTestRun makes it (0C14F220, 1,036 bytes; 0C0D60E0
// fills it in). The line place near its end is a CAPathPos, the only part with a table.
struct MangaSceneInMemory {
    std::uint32_t race;                 //    0  ARace
    std::uint32_t smoke_models;         //    4  AModel
    float view[16];                     //    8  the camera
    std::uint8_t unknown_72[176];
    MangaPage page;                     //  248
    std::uint32_t unknown_1008;
    std::uint32_t line_place[2],line_methods;               // 1012  CAPathPos: where on the course the first car stopped
    Vec3 stopped_at;                    // 1024  its position
};
static_assert(sizeof(MangaSceneInMemory)==1036&&offsetof(MangaSceneInMemory,page)==248&&offsetof(MangaSceneInMemory,line_place)==1012);
// The other car can be missing; then the first one is taken twice.
void remember_cars(MangaPage& p,const CarSnapshot& car,const CarSnapshot* other);          // 0C0D6920
void next_exposure(MangaPage& p);       // 0C0D6E40

struct MangaDrawing {
    virtual void begin(int side)=0;     // 0C0D7020  draw into this picture from now on
    virtual void end()=0;               // 0C0D70A0
    virtual void draw_course()=0;       // 0C0D7340  and the shadows
    virtual void draw_cars()=0;         // 0C0D70E0  and the smoke
    virtual void draw_picture(int side,float distance)=0;   // 0C0D7540  the whole screen filled with a picture, this far away
protected:
    ~MangaDrawing()=default;
};
enum MangaNews {kWaiting,kNextExposure,kPageFinished};
int update_manga_page(MangaPage& p,MangaDrawing& d);        // 0C0D6EA0

// Fifteen puffs per rear wheel that slides or brakes, along the way the car has come.
struct Puff {Vec3 car,car_angles;int wheel;Vec3 size,turn;};                // size and turn are different for each
struct RandomNumbers {virtual float next()=0;protected:~RandomNumbers()=default;};         // 0C1F9EA0  0 to 1
std::vector<Puff> smoke_of(const CarSnapshot& car,int puffs,RandomNumbers& random);        // 0C0D5E40
}   // namespace idas3
