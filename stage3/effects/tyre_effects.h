// Tyre smoke, spray, dust and skid marks. There are enough for one car only: yours if you can see it, otherwise your opponent's.
#pragma once
#include "../driving/car_snapshot.h"

namespace idas3 {

struct TyreEffects {                    // 1,272 bytes into the race
    std::uint32_t smoke[8];             // one per wheel, 0 = none: first your car's, then the opponent's
    std::uint32_t mark_store;           // where new marks come from
    std::uint32_t mark[8];              // the skid mark each wheel is drawing or drew last
    std::uint32_t unknown_68;
    std::int32_t drawing[8];
};
enum SmokeKind : std::int32_t {kNoSmoke,kTyreSmoke,kRoadsideDust};
struct EffectScene {
    bool outside_view;                  // false: the driver's view, where your own car is not drawn
    std::int32_t mode;                  // RaceMode; in modes 2 and 3 there is no opponent
    std::int32_t course;                // 0 to 8
    bool night,wet;
    const CarSnapshot *own,*opponent;
    // Each by course: 0C2F4BF0, 0C2F4C14, 0C2F4C38, 0C2F4C80
    const float *smoke_strength,*mark_threshold,*mark_strength,*mark_strength_inside;
};
struct EffectOutput {
    virtual std::uint32_t new_smoke()=0;                    // 0C140320  0 if there is none left
    virtual void start_smoke(std::uint32_t smoke,int wheel,float size,std::uint32_t color)=0;       // 0C140660
    virtual void move_smoke(std::uint32_t smoke,int wheel,float opacity)=0;                          // 0C140980
    virtual void end_smoke(std::uint32_t smoke)=0;                                                   // 0C13E940
    virtual std::uint32_t new_mark()=0;                     // 0C1514E0
    virtual void extend_mark(std::uint32_t mark,int wheel,int darkness)=0;                           // 0C150B80  0 to 255
protected:
    ~EffectOutput()=default;
};
void update_tyre_smoke(TyreEffects& e,std::int32_t (&kind)[8],const EffectScene& s,EffectOutput& out);              // 0C060860
void update_skid_marks(TyreEffects& e,const EffectScene& s,EffectOutput& out);                                      // 0C0610C0
void update_tyre_effects(TyreEffects& e,std::int32_t (&kind)[8],const EffectScene& s,EffectOutput& out);
}   // namespace idas3
