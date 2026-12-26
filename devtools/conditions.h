// The three pages of choices in front of a test: "Bunta Challenge Test", "Rival Scene Test" and "Equip Car". START goes to the next column, up and down change it,
// and behind the last column the test begins.
//
// Their text is not shown any more: the routine they print with (0C075EA0) is empty in the finished program. The choices still work, blind.
#pragma once
#include "desk.h"

namespace idas3 {

constexpr int kAllCars=35,kAllRivals=31;
inline int turned(int now,int by,int count){return (now+count+by)%count;}   // round and round

// ---- mBuntaSelectCondition: COURSE, SITUATION, HIT, CAR --------------------------------------------------------------------------------------------------------
struct BuntaConditions {                // 0C33FFD4
    std::int32_t column;
    std::uint32_t unknown_4[2];
    std::int32_t car,course,hits,changed,held;
    std::int32_t car_unchanged;         // set to 0 by a change of the car. Nothing we found reads it
    std::int32_t given;                 // 1: skip the page. Nothing sets it
    std::int32_t situation;             // MEET, WIN, LOSE: what is shown after the page
};
struct BuntaConditionResults {          // 0CAAF4C0
    std::int32_t ready,situation;
    std::int32_t levels[8];             // one for every course, 0 to 15: SHOT2 in the first column
};
struct BuntaConditionHelp {
    virtual void publish(const BuntaConditions& c,int level)=0;             // into the player's data and the choice of the race
    virtual void publish_level(int course,int level)=0;
    virtual void begin()=0;
protected:
    ~BuntaConditionHelp()=default;
};
void open_bunta_conditions(BuntaConditions& c,BuntaConditionResults& r);    // 0C1B2FC0
void update_bunta_conditions(BuntaConditions& c,BuntaConditionResults& r,const Desk& d,BuntaConditionHelp& h);                  // 0C1B3000

// ---- SelectCondition: RIVAL, SCENE, and behind SHOT3 the details -----------------------------------------------------------------------------------------------
struct RivalConditions {                // 0C31F7B4
    std::int32_t column,rival,held,changed;
    std::int32_t given;                 //  16  as above, but the columns for engine and gap still work
    std::int32_t car,tuning_course,engine,colour,gap;       // gap ("ADVANTAGE"): 0 less than 25 m, 1 more
    std::int32_t scene;                 //  40  FIRST_MEET .. TIMEUP_NO, 24 of them
    std::int32_t hits,oil_spin,blind_attack,jump;           // hits 0 to 13. The other three: 0 = "Do", 1 = "Do Not"
    std::int32_t details;               //  60
};
struct RivalMarks {std::int32_t won[kAllRivals],lost[kAllRivals];};         // 0C31F854, 0C31F8D0: -1 = "W" or "L" stands behind the name, 1 = not
struct RivalConditionHelp {
    virtual int tuning_courses(int car)=0;                  // 0C0DDA80
    virtual int colours(int car)=0;
    virtual int engines(int car,int course)=0;              // 0C0DDAA0
    virtual void forget_rivals()=0;                         // the counts of victories and defeats of all 31
    virtual void publish(const RivalConditions& c,bool first)=0;
    virtual void publish_details(int engine,int gap)=0;     // at once, without waiting for a change
    virtual void count_victory(int rival)=0;                // 0C1343A0
    virtual void count_defeat(int rival)=0;                 // 0C134480
    virtual void begin()=0;
protected:
    ~RivalConditionHelp()=default;
};
void open_rival_conditions(RivalConditions& c,std::int32_t& ready);         // 0C154F80
void update_rival_conditions(RivalConditions& c,RivalMarks& marks,std::int32_t& ready,const Desk& d,RivalConditionHelp& h);     // 0C154FC0

// ---- AContinueEC: CAR, COURSE, COLOR, TUNE, POWER ---------------------------------------------------------------------------------------------------------------
struct UpgradeConditions {std::int32_t column,given,car,tuning_course,colour,step,engine,changed,held;};    // 0C31FFDC
struct UpgradeConditionHelp {
    virtual int tuning_courses(int car)=0;
    virtual int colours(int car)=0;
    virtual int steps(int car,int course)=0;
    virtual int engines(int car)=0;                          // 0C0DDBA0, and six more
    virtual void publish(const UpgradeConditions& c)=0;     // new parts, a million points more every time, "the last race was won"
    virtual void two_visits()=0;                            // as if the shop had been seen twice since the last upgrade
    virtual void begin()=0;
protected:
    ~UpgradeConditionHelp()=default;
};
void open_upgrade_conditions(UpgradeConditions& c,int engine);              // 0C16AF60
void update_upgrade_conditions(UpgradeConditions& c,const Desk& d,UpgradeConditionHelp& h); // 0C16AFA0

// ---- What follows on the pages ------------------------------------------------------------------------------------------------------------------------------------
// All of them make more pages than they show.
// "Rival Scene Test" makes: choice, talk, choice, loading, race and talk. Only the first two are ever shown, in turn; there is no race. 0C154CA0
constexpr int after_rival_page(int page){return page==0?1:0;}
// "Bunta Challenge Test" makes: choice, talk with Bunta, choice, won, lost. The third is never shown. 0C1B2D20
constexpr int after_bunta_page(int page,int situation){return situation?situation+2:page==0?1:0;}
// "Equip Car" makes: choice, results of a time attack with the upgrade, choice. The third is never shown. 0C16ABE0
constexpr int kNextInOrder=-1;          // for whoever changes the page, 0C0759C0 (sequence/turns.h)
constexpr int after_upgrade_page(int page){return page==2?1:page==1?0:kNextInOrder;}
}   // namespace idas3
