// The two pages after a race on which the car gets better: a step of its tuning list, or one more engine level. Nothing is chosen here. The page
// runs its show and tells the result screen (screens_result.h) what to do and when. The third page, for dress-up parts, is in screens_result.h.
#pragma once
#include "screens_result.h"

namespace idas3 {

struct UpgradePage {                    // from +12
    std::int32_t updates,phase,car,courses,course,step,ahead,unknown_40[2],bank;    // courses: how many tuning courses the car has
    std::uint32_t font;                 // 52   for the names of the parts
    std::int32_t rows;
    std::int32_t number,rival;          // 60   of the part that is shown
    std::int32_t goal;                  // 68   points for the next step, -1 = none
    std::int32_t unknown_72;
    std::uint32_t now,next;             // 76   game addresses of a TuningStep, 0 = none
    std::uint32_t label,show;           // 84   show: UpgradePictures
    float slide;                        // 92   where the "list complete" picture is
    float unknown_96,unknown_100;
    std::uint32_t level_now,level_next; // 104  the same for an EngineLevel
};
static_assert(sizeof(UpgradePage)==100);
enum UpgradePictures : std::uint32_t {kPanel=1,kOldRival=2,kPointsReached=4,kMakersLogo=8,kPartName=16,kNextGoal=32,kListComplete=64};            // what is drawn for each: panels/parts.h
struct UpgradeWork {
    const Parts& parts;
    std::uint32_t flags;                // the result flags: kCourseFinished, kEngineFinished
    const void* rows;                   // the car's tuning list (TuningStep) or its engine levels (EngineLevel)
    std::uint32_t rows_address;         // where the game has them
};
// How the two open. The engine page is the other one with other rows; in `now` it even gets a tuning step (row `step` of the finished list), which nothing reads.
void open_step_page(UpgradePage& p,const UpgradeWork& w,const Shop& shop,std::int32_t bank);                           // 0C115A20, 0C115500
void open_engine_page(UpgradePage& p,const UpgradeWork& w,const Shop& shop,std::int32_t bank,std::uint32_t steps);     // steps: where the game has the finished list
                                                                                                                      // 0C116A20
struct UpgradeLabel {virtual void name(float x,std::uint32_t text)=0;protected:~UpgradeLabel()=default;};           // the part's name at (x, 388)
ShopEvent update_step_page(UpgradePage& p,const UpgradeWork& w,UpgradeLabel& label);                               // 0C115F60
ShopEvent update_engine_page(UpgradePage& p,const UpgradeWork& w,UpgradeLabel& label);                             // 0C116EA0
}   // namespace idas3
