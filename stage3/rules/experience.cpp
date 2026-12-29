#include "experience.h"
#include <algorithm>
namespace idas3 {
namespace {
// Columns: how much higher the opponent's level is than yours, from three or more below (0) to three above (5) or more (6).
constexpr int kWin[3][7]={{20,20,20,20,20,20,40},{5,10,10,20,20,20,20},{1,5,5,10,10,10,10}};    // up to level 10, 30, above
constexpr int kLoss[3][7]={{-7,-7,-7,-5,-5,-5,-2},{-10,-10,-10,-7,-7,-7,-2},{-10,-10,-10,-10,-5,-5,-2}};     // up to 20, 30, above

int points_for(bool won,int level,int difference){
    const int column=difference<-3?0:difference>3?6:difference+3;
    if(won)return kWin[level<=10?0:level<=30?1:2][column];
    if(level<=10)return 2;                                  // beginners gain a little even when they lose
    return kLoss[level<=20?0:level<=30?1:2][column];
}
}   // namespace

LevelChange record_result(PlayerRecord& p,bool won){
    if(won){++p.wins;++p.run;++p.second_run;}
    else{++p.losses;p.run=p.second_run=0;}
    LevelChange change{};
    p.points+=points_for(won,p.level,p.opponent_level-p.level);
    if(p.points>99){
        if(++p.level>99){p.level=99;p.points=99;}
        else{change.up=true;p.points-=100;}
        p.best_level=std::max(p.best_level,p.level);
    }else if(p.points<0){
        --p.level;change.down=true;p.points+=100;
    }
    p.wins=std::clamp(p.wins,0,999);p.losses=std::clamp(p.losses,0,999);p.run=std::clamp(p.run,0,99);p.second_run=std::clamp(p.second_run,0,99);
    p.level=std::clamp(p.level,0,99);p.best_level=std::clamp(p.best_level,0,30);p.points=std::clamp(p.points,0,99);
    return change;
}
}   // namespace idas3
