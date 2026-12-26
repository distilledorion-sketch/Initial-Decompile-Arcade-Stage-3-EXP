#include "conditions.h"

namespace idas3 {

// All three publish the choice before this update's step is applied to it: what is used lags one update behind the page, which nobody can notice.

void open_bunta_conditions(BuntaConditions& c,BuntaConditionResults& r){c.column=0;c.changed=0;r.ready=0;}

void update_bunta_conditions(BuntaConditions& c,BuntaConditionResults& r,const Desk& d,BuntaConditionHelp& h){
    enum {kCourse,kSituation,kHits,kCar,kDone};
    constexpr int kCourses=8,kSituations=3,kMostHits=10,kLevels=16;
    const auto publish=[&]{h.publish(c,r.levels[c.course]);};
    if(!r.ready){c.column=0;c.changed=0;publish();r.ready=1;}
    const int by=condition_step(c.held,d.first);
    if(by)c.changed=1;
    if(c.changed)publish();
    if(c.given&&c.column>=kCourse&&c.column<=kCar)h.begin();
    else switch(c.column){
    case kCourse:c.course=turned(c.course,by,kCourses);break;
    case kSituation:c.situation=turned(c.situation,by,kSituations);break;
    case kHits:c.hits=turned(c.hits,by,kMostHits);break;
    case kCar:c.car=turned(c.car,by,kAllCars);if(by)c.car_unchanged=0;break;
    case kDone:r.ready=0;r.situation=c.situation;h.begin();break;
    }
    if(d.first.hits(kStart))++c.column;
    if(c.column!=kCourse)return;
    std::int32_t& level=r.levels[c.course];
    if(d.first.hits(kShot2)&&++level==kLevels)level=0;
    h.publish_level(c.course,level);
}

void open_rival_conditions(RivalConditions& c,std::int32_t& ready){c.column=c.changed=c.tuning_course=c.colour=0;ready=0;}

void update_rival_conditions(RivalConditions& c,RivalMarks& marks,std::int32_t& ready,const Desk& d,RivalConditionHelp& h){
    enum {kRival,kScene,kCar,kCourse,kColour,kEngine,kGap,kHits,kOil,kBlind,kJump,kDone};
    constexpr int kScenes=24,kMostHits=14,kYesNo=2;
    const int courses=h.tuning_courses(c.car),colours=h.colours(c.car),engines=h.engines(c.car,c.tuning_course);                // counted before anything changes
    if(!ready){c.column=c.changed=c.tuning_course=c.colour=0;h.forget_rivals();h.publish(c,true);ready=1;}
    if(c.details)h.publish_details(c.engine,c.gap);
    const int by=condition_step(c.held,d.first);
    if(by)c.changed=1;
    if(c.changed)h.publish(c,false);
    if(c.given&&c.column<kDone&&c.column!=kEngine&&c.column!=kGap)h.begin();
    else switch(c.column){
    case kRival:c.rival=turned(c.rival,by,kAllRivals);break;
    case kScene:c.scene=turned(c.scene,by,kScenes);break;
    case kCar:c.car=turned(c.car,by,kAllCars);if(by)c.tuning_course=c.colour=0;break;
    case kCourse:c.tuning_course=turned(c.tuning_course,by,courses);break;
    case kColour:c.colour=turned(c.colour,by,colours);break;
    case kEngine:c.engine=turned(c.engine,by,engines);break;
    case kGap:c.gap=turned(c.gap,by,kYesNo);break;
    case kHits:c.hits=turned(c.hits,by,kMostHits);break;
    case kOil:c.oil_spin=turned(c.oil_spin,by,kYesNo);break;
    case kBlind:c.blind_attack=turned(c.blind_attack,by,kYesNo);break;
    case kJump:c.jump=turned(c.jump,by,kYesNo);break;
    }
    if(d.first.hits(kStart)){
        ++c.column;
        if(c.column==kDone||(c.column>kScene&&!c.details)){ready=0;h.begin();}
    }
    if(d.first.hits(kShot3))c.details=1-c.details;          // "Press 1P SHOT3 to set detail."
    if(c.column!=kRival)return;
    if(d.first.hits(kShot2))marks.won[c.rival]=-marks.won[c.rival];
    if(d.first.hits(kShot4))marks.lost[c.rival]=-marks.lost[c.rival];
    if(d.first.hits(kShot1))for(int i=0;i<kAllRivals;++i)marks.won[i]=marks.lost[i]=1;
    for(int i=0;i<kAllRivals;++i){                          // in every update, so a marked opponent collects victories until his counter is full
        if(marks.won[i]==-1)h.count_victory(i);
        if(marks.lost[i]==-1)h.count_defeat(i);
    }
}

void open_upgrade_conditions(UpgradeConditions& c,int engine){c.column=c.changed=c.held=0;c.engine=engine;}

void update_upgrade_conditions(UpgradeConditions& c,const Desk& d,UpgradeConditionHelp& h){
    enum {kCar,kCourse,kColour,kStep,kEngine,kDone};
    const int courses=h.tuning_courses(c.car),colours=h.colours(c.car),steps=h.steps(c.car,c.tuning_course),engines=h.engines(c.car);
    const int by=condition_step(c.held,d.first);
    if(by)c.changed=1;
    if(c.changed)h.publish(c);
    switch(c.column){
    case kCar:
        if(c.given){h.begin();break;}
        c.car=turned(c.car,by,kAllCars);
        if(by)c.tuning_course=c.colour=0;
        break;
    case kCourse:c.tuning_course=turned(c.tuning_course,by,courses);break;
    case kColour:c.colour=turned(c.colour,by,colours);break;
    case kStep:c.step=turned(c.step,by,steps);break;
    case kEngine:c.engine=turned(c.engine,by,engines);break;
    case kDone:h.two_visits();h.begin();break;
    }
    if(d.first.hits(kStart))++c.column;
}
}   // namespace idas3
