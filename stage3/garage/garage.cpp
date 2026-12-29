#include "garage.h"

namespace idas3 {
namespace {

const TuningStep& step_at(const Parts& p,const Shop& shop,int index){return shop.courses[p.course][index];}

// How many of the later engine levels the car already has.
int levels_reached(const Parts& p,const Shop& shop){
    int reached=0;
    while(reached<shop.level_count&&p.fitted[Engine]>=shop.levels[reached].level)++reached;
    return reached;
}
// `step` now counts engine levels. If the last one is fitted, stay on it and remember that the engine is finished.
void continue_with_engine(Parts& p,const Shop& shop,std::uint32_t& flags){
    int next=levels_reached(p,shop);
    if(next==shop.level_count){--next;flags|=kEngineFinished;}
    p.step=static_cast<std::uint8_t>(next);
}
}   // namespace

// ---- What the shop offers --------------------------------------------------------------------------------------------------------

// Tuning is never paid for: a step is yours once your points reach its total. Dress-up parts are bought, and that is what can
// take you back below a total. The shop shows one thing per race.
OfferResult choose_offer(Parts& p,const Shop& shop,std::int32_t bank,std::uint32_t& flags,RandomNumber& random){
    constexpr std::int32_t kNoGoal=0x7fffffff;
    const int visits=p.visits;

    // A random dress-up part that is not on the car. It gives up after as many tries as there are parts.
    bool found=false;
    if(shop.dress_up_count){
        const std::uint32_t count=static_cast<std::uint32_t>(shop.dress_up_count);
        std::uint32_t choice=random.next()%count,tries=0;
        const auto fitted=[&]{return p.fitted[shop.dress_up[choice].part]==shop.dress_up[choice].number;};
        while(fitted()&&tries<count){choice=random.next()%count;++tries;}
        found=tries<count;
        p.offer=static_cast<std::uint8_t>(found?choice:0);
    }
    if(!(flags&kHasCard))return {Offer::Nothing,kNoGoal};

    if(!(flags&kCourseFinished)){
        const TuningStep& next=step_at(p,shop,p.step);
        return {bank>=next.points?Offer::TuningStep:Offer::Nothing,next.points};
    }
    std::int32_t goal=kNoGoal;
    if(!(flags&kEngineFinished)){
        if(shop.levels[p.step].level<p.fitted[Engine])continue_with_engine(p,shop,flags);
        goal=shop.levels[p.step].points;
        if(bank>=goal&&!(flags&kEngineFinished))return {Offer::EngineLevel,goal};
    }
    // Dress-up parts only come up once the tuning list is finished, and at most every third race.
    if(bank<shop.dress_up[p.offer].cost||visits<=1||!found){
        if(visits<=1)p.visits=static_cast<std::uint8_t>(visits+1);
        return {Offer::Nothing,goal};
    }
    p.visits=0;
    return {Offer::DressUp,goal};
}

// ---- Fitting it ----------------------------------------------------------------------------------------------------------------------

void fit_tuning_step(Parts& p,const Shop& shop,std::uint32_t& flags){
    const TuningStep& step=step_at(p,shop,p.step);
    const int course=p.course,car=shop.car;

    bool raised=false;
    if(step.part==Engine){
        // On some cars an engine step also changes how the car looks: `Extra` chooses among the parts of its own, such as a roll bar (cars/ASSEMBLY.md).
        if(car==EvoIII&&course==0&&step.number==5)p.fitted[Extra]=1;
        if(car==LevinAE86&&course==0&&step.number==5)p.fitted[Extra]=LevinAE86;
        const bool extra_at_four=car==MRS||car==S2000||(car==RX7TypeR&&course==1)||(car==RoadsterNA&&course!=0)||car==RoadsterNB||car==Cappuccino;
        if(extra_at_four&&step.number==4&&course!=shop.course_count-1)p.fitted[Extra]=1;
        if(p.fitted[Engine]<step.number){p.fitted[Engine]=static_cast<std::uint8_t>(step.number);raised=true;}
    }
    if(step.part==Sticker)p.fitted[Sticker]=static_cast<std::uint8_t>(p.fitted[Sticker]*2+1);         // one more each time
    else if(!raised){
        // Each course has its own version of a part, except where two courses share one. (An engine step that is already fitted
        // would end up here and lower the engine, but steps like that are passed over below.)
        int version=course+1;
        if((car==MR2&&course==3&&step.part==Wheels)||(car==MRS&&course==2&&step.part==Wheels))version=1;
        else if(car==LevinAE86&&course==2&&step.part==Muffler)version=course;
        else if(car==LevinAE86&&course==0&&step.part==Bonnet)version=2;
        else if(car==CivicEG6&&course==1&&step.part==Wheels)version=course;
        else if(car==CivicEK9&&course==1&&step.part==Mirrors)version=course;
        p.fitted[step.part]=static_cast<std::uint8_t>(version);
    }
    if(step.part==Wheels)p.offer=static_cast<std::uint8_t>(course+2);

    // On to the next step, passing over engine steps the car already has.
    const int count=shop.steps[course];
    int next=p.step+1;
    while(next<count&&step_at(p,shop,next).part==Engine&&p.fitted[Engine]>=step_at(p,shop,next).number)++next;
    p.step=static_cast<std::uint8_t>(next);
    if(next<count)return;
    flags|=kCourseFinished;
    p.step=0;
    if(p.fitted[Engine]>=shop.levels[0].level)continue_with_engine(p,shop,flags);
}

// After the list comes the long tail: 58 more engine levels, 15,000 points apart, up to 990,000. Each adds 0.03 km/h of top speed. The
// first five added 0.3 km/h each.
void raise_engine(Parts& p,const Shop& shop,std::uint32_t& flags){
    p.fitted[Engine]=static_cast<std::uint8_t>(shop.levels[p.step].level);
    if(p.step+1<shop.level_count)++p.step;
    else flags|=kEngineFinished;
}

void buy_dress_up(Parts& p,const Shop& shop,std::int32_t& bank){
    const DressUp& part=shop.dress_up[p.offer];
    bank-=part.cost;
    p.fitted[part.part]=static_cast<std::uint8_t>(part.number);
}
void show_next_dress_up(Parts& p,const Shop& shop){p.offer=static_cast<std::uint8_t>(p.offer+1<shop.dress_up_count?p.offer+1:0);}
}   // namespace idas3
