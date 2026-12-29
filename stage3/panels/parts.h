// The three pages after a race on which the car gets better: a step of its tuning course (iPartsEquip), an engine level (iMaintenance), and the
// dress-up part you can buy (iWheelEquip). When each line appears is decided in story/screens_upgrade.cpp and story/screens_result.cpp; this says
// what the lines are.
//
// The three pages share a sheet of pictures: words, digits, the names of the rivals and the letters of the tuning courses. The makers' logos are on
// a sheet of their own. These pages write their numbers differently from all others: from left to right, so a shorter price moves the words behind
// it.
#pragma once
#include "pictures.h"
#include "../garage/garage.h"

namespace idas3 {

struct PartsSheets {
    Sheet &words,&logos;
    const std::int32_t* rival_names;                        // 0C31BC48  the picture with a rival's name, -1 = none: Miki has no part of his own
    const std::int32_t* maker_logos;                        // 0C266848  42 makers of parts
    virtual void colour(std::uint32_t c)=0;                 // of all sheets, for fading
    virtual void part_name(std::uint32_t colour)=0;         // the text made by UpgradeLabel::name()
protected:
    PartsSheets(Sheet& w,Sheet& l,const std::int32_t* names,const std::int32_t* makers):words(w),logos(l),rival_names(names),maker_logos(makers){}
    ~PartsSheets()=default;
};

// ---- A step or a level -------------------------------------------------------------------------------------------------------------------------
enum StepLines : std::uint32_t {kStepPoints=4,kStepRival=2,kStepMaker=8,kStepName=16,kStepNextGoal=32,kStepListComplete=64};  // UpgradePage::show
struct StepPage {
    std::int32_t car,courses,course,step;                   // courses: how many tuning courses the car has
    std::int32_t rival,goal;                                // whose car has this part, or -1; points for the next step
    const TuningStep* now;
    std::uint32_t show;
    Spot list_complete;                                    // slides in from the left
};
void draw_step_page(const StepPage& p,std::uint32_t colour,PartsSheets& out);        // 0C116360
struct EnginePage {std::uint32_t show;const EngineLevel *now,*next;};
void draw_engine_page(const EnginePage& p,std::uint32_t colour,PartsSheets& out);    // 0C1170C0

// ---- The shop ------------------------------------------------------------------------------------------------------------------------------------
enum class Buy {Yes,No};
struct PartsShopSheets : PartsSheets {
    virtual void clock_digit(int digit,Spot at)=0;         // from the sheet of the "Continue?" clock, at 80% of its size
    virtual void choice(Buy which,Spot at,float size,bool bright)=0;                // the answer that is not selected is smaller and grey
    virtual void cursor(Buy which,Spot at)=0;              // around the selected one (?)
protected:
    using PartsSheets::PartsSheets;
    ~PartsShopSheets()=default;
};
struct ShopPage {std::int32_t clock,money;const DressUp* part;Buy selected;};
void draw_shop_page(const ShopPage& p,std::uint32_t colour,PartsShopSheets& out);    // 0C118100
}   // namespace idas3
