#include "screens_upgrade.h"

namespace idas3 {
namespace {
constexpr int kLook=40,kShort=60,kHalf=30,kLong=120;
template<class Row>const Row& row(const UpgradeWork& w,int index){return static_cast<const Row*>(w.rows)[index];}
template<class Row>std::uint32_t address(const UpgradeWork& w,int index){return w.rows_address+static_cast<std::uint32_t>(index)*sizeof(Row);}
bool has_engine(const UpgradeWork& w,int level){return w.parts.fitted[Engine]>=level;}
bool already_fitted(const UpgradeWork& w,const TuningStep& s){return s.part==Engine&&has_engine(w,s.number);}
bool already_fitted(const UpgradeWork& w,const EngineLevel& l){return has_engine(w,l.level);}

// The step that was reached, and the next one worth naming as a goal. Engine levels the car already has are passed over.
template<class Row>void find_rows(UpgradePage& p,const UpgradeWork& w,std::uint32_t& now,std::uint32_t& next){
    p.step=w.parts.step;p.ahead=1;now=0;
    if(p.step>=p.rows)return;                                // `next` keeps its old value
    now=address<Row>(w,p.step);next=0;
    for(;p.step+p.ahead<p.rows;++p.ahead)if(!already_fitted(w,row<Row>(w,p.step+p.ahead))){next=address<Row>(w,p.step+p.ahead);return;}
}
const TuningStep* step_at(const UpgradeWork& w,std::uint32_t at){return at==0?nullptr:&row<TuningStep>(w,static_cast<int>((at-w.rows_address)/sizeof(TuningStep)));}
void go(UpgradePage& p,int phase){p.phase=phase;p.updates=0;}
void show_fitted(UpgradePage& p,const TuningStep* part){     // its number, unless it is an engine, and the rival who has it
    if(part->part!=Engine)p.show|=kMakersLogo;
    p.show|=kPartName;
    if(p.rival>=0)p.show|=kOldRival;
}
}

void open_step_page(UpgradePage& p,const UpgradeWork& w,const Shop& shop,std::int32_t bank){
    p.updates=p.phase=0;p.car=shop.car;p.courses=shop.course_count;p.course=w.parts.course;p.step=w.parts.step;p.ahead=1;
    p.bank=bank;p.rows=shop.steps[p.course];p.show=kPanel;p.now=p.next=0;
}
void open_engine_page(UpgradePage& p,const UpgradeWork& w,const Shop& shop,std::int32_t bank,std::uint32_t steps){
    open_step_page(p,w,shop,bank);
    p.rows=shop.level_count;p.now=steps+static_cast<std::uint32_t>(p.step)*sizeof(TuningStep);
}

ShopEvent update_step_page(UpgradePage& p,const UpgradeWork& w,UpgradeLabel& label){
    enum Phase {Panel,Name,Fit,Next,Pause,Wait,Closed,ListComplete,ListWait,SecondPart};
    ShopEvent event=kNoEvent;
    switch(p.phase){
    case Panel:case SecondPart:{                             // SecondPart: two steps for the same points come together
        const bool second=p.phase==SecondPart;
        if(p.updates==(second?130:kLook))event=kLookAtPart;
        if(p.updates<=(second?150:kShort))break;
        find_rows<TuningStep>(p,w,p.now,p.next);
        if(second)p.show=kPanel;
        const TuningStep* part=step_at(w,p.now);
        if(part){
            label.name(part->part==Engine?100.0f:second?240.0f:250.0f,part->name);
            p.number=part->number;p.rival=part->rival;event=kTextSound;
        }
        if(second){p.show|=kPointsReached;show_fitted(p,part);event=kTextSound;}
        go(p,second?Fit:Name);
        break;}
    case Name:
        p.show|=kPointsReached;
        if(p.updates==kLook)event=kLookAtPart;
        if(p.updates>kShort){show_fitted(p,step_at(w,p.now));event=kTextSound;go(p,Fit);}
        break;
    case Fit:if(p.updates>kShort){event=kFitStep;go(p,Next);}break;
    case Next:
        if(p.updates>kHalf){
            const TuningStep* next=step_at(w,p.next);
            p.goal=-1;go(p,Pause);
            if(next){
                p.goal=next->points;
                if(step_at(w,p.now)->points==next->points)p.phase=SecondPart;
                else{p.show|=kNextGoal;event=kNextGoalSound;}
            }
        }
        break;
    case Pause:if(p.updates>kHalf)go(p,Wait);break;
    case Wait:
        if(p.updates<=kLong)break;
        go(p,Closed);
        if(w.flags&kCourseFinished){
            p.phase=ListComplete;p.show=kPanel|kListComplete;p.slide=-4.8f;p.unknown_96=p.unknown_100=0;event=kListCompleteSound;
        }else if(p.next!=0&&p.goal<=p.bank&&p.now!=0&&step_at(w,p.now)->points==step_at(w,p.next)->points){
            p.phase=Panel;p.show=kPanel;event=kNextStepAtOnce;           // cannot happen: phase Next has already dealt with it
        }
        break;
    case Closed:event=kShopCloses;break;
    case ListComplete:                                       // slides in from the left
        p.slide=static_cast<float>(30-p.updates)*-4.8f/20.0f;
        if(p.updates==1)event=kLookAtPart;
        if(p.updates>20){p.slide=0;event=kTextSound;go(p,ListWait);}
        break;
    case ListWait:if(p.updates>240)go(p,Closed);break;
    default:break;
    }
    ++p.updates;
    return event;
}

ShopEvent update_engine_page(UpgradePage& p,const UpgradeWork& w,UpgradeLabel& label){
    enum Phase {Panel,Name,Raise,Next,Pause,Wait,Closed};
    ShopEvent event=kNoEvent;
    const auto level_at=[&](std::uint32_t at)->const EngineLevel&{return row<EngineLevel>(w,static_cast<int>((at-w.rows_address)/sizeof(EngineLevel)));};
    switch(p.phase){
    case Panel:case Name:
        if(p.phase==Name)p.show|=kPointsReached;
        if(p.updates==kLook)event=kLookAtPart;
        if(p.updates<=kShort)break;
        event=kTextSound;
        if(p.phase==Name)p.show|=kPartName;
        else{
            find_rows<EngineLevel>(p,w,p.level_now,p.level_next);
            if(p.level_now!=0)label.name(90,level_at(p.level_now).name);
        }
        go(p,p.phase+1);
        break;
    case Raise:if(p.updates>kShort){event=kRaiseEngine;go(p,Next);}break;
    case Next:
        if(p.updates>kHalf){
            go(p,Pause);p.goal=-1;
            if(p.level_next!=0){p.goal=level_at(p.level_next).points;p.show|=kNextGoal;event=kNextGoalSound;}
        }
        break;
    case Pause:if(p.updates>kHalf)go(p,Wait);break;
    case Wait:if(p.updates>kLong){if(w.flags&kEngineFinished)event=kEngineCompleteSound;go(p,Closed);}break;
    case Closed:event=kShopCloses;break;
    default:break;
    }
    ++p.updates;
    return event;
}
}   // namespace idas3
