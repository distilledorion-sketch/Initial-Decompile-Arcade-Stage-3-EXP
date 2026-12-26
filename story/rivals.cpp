#include "rivals.h"
#include <algorithm>

namespace idas3 {

// ---- Who, where and in what weather ----------------------------------------------------------------------------------

// The table gives every rival a home course, time of day, direction and car. The weather depends on how you did before: as a rule
// it is dry until you have beaten him, and raining when you come back.
void set_up_rival(RaceSetup& s,int rival,const RivalEntry* rivals,const RivalRecords& records,std::uint32_t& flags){
    const RivalEntry& r=rivals[rival];
    s.rival=rival;
    flags&=~kSpecialRival;
    if(s.game_mode==kBuntaMode)flags|=kSpecialRival;        // in the Bunta Challenge only the car is his; the player chose the course
    else{
        s.night=r.night;s.direction=r.direction;s.course=r.course;s.course_model=r.course_model;
        s.wet=records.wins(rival)?r.wet_after_winning:records.losses(rival)?r.wet_after_losing:r.wet_first_time;
    }
    s.rival_car=r.car;
    if(rival==Kyoko||rival==Ryosuke2||rival==Bunta)flags|=kSpecialRival;
}

// After a win the game offers the next number. The last three have to be earned one by one, and Bunta is followed by Itsuki.
int next_rival(int beaten,std::uint32_t flags){
    const int next=beaten==Bunta?Itsuki:beaten+1;
    if(next==Keisuke2&&!(flags&kAllRivalsBeaten))return Itsuki;
    if(next==Takumi2&&!(flags&kBeatRival28))return Itsuki;
    if(next==Bunta&&!(flags&kBeatRival29))return Itsuki;
    return next;
}

// Asked right after a win, when that win is already on the record. A course is newly cleared if it is complete now and this was
// the first win against this rival.
bool course_was_cleared_before(int course,int just_beaten,const RivalRecords& records){
    for(int i=0;i<kCourseRivals[course].count;++i){
        const int rival=kCourseRivals[course].first+i,wins=records.wins(rival);
        if(rival==just_beaten?wins==1:wins==0)return false;
    }
    return true;
}

// ---- Points -----------------------------------------------------------------------------------------------------------

namespace {
int points_for_gap(const PointTables& t,int course,float gap){
    if(!(gap>0))return 0;
    return std::min(static_cast<std::int32_t>(gap*t.per_metre[course]),t.gap_limit[course]);
}
}   // namespace

// You are paid for turning up, for winning, and by the metre for the gap. The second win against a rival pays the most (and is
// in the rain). From the third on it is worth less than the first.
void story_points(RacePoints& p,const PointTables& t,const RaceSetup& s,int outcome,float gap,const RivalRecords& records,int bank){
    const std::int32_t* rival=t.per_rival[s.rival];
    p.unfinished=outcome>1;
    p.for_racing=rival[0];
    p.for_winning=p.for_the_gap=0;
    if(outcome==static_cast<int>(Outcome::Won)){
        const int wins=records.wins(s.rival);               // this one included
        p.for_winning=rival[wins==1?1:wins==2?2:3];
        p.for_the_gap=points_for_gap(t,s.course,gap);
    }
    p.total=p.for_racing+p.for_winning+p.for_the_gap;
    p.bank=bank+p.total;
}

namespace {
int bunta_step(int level){return level>9?2:level>4?1:0;}
}   // namespace

// The Bunta Challenge pays more, and a defeat costs points. The bank never goes below zero.
void bunta_points(RacePoints& p,const PointTables& t,const RaceSetup& s,int outcome,float gap,const std::int32_t* bunta_level,int bank){
    const int course=s.course==AkinaSnow?Akina:s.course,step=bunta_step(bunta_level[course]);
    p.unfinished=outcome>1;
    p.for_racing=p.for_winning=p.for_the_gap=0;
    p.lost_points=outcome!=static_cast<int>(Outcome::Won);
    if(!p.lost_points){
        p.for_winning=t.bunta_prize[step];
        p.for_the_gap=points_for_gap(t,s.course,gap);
        p.total=p.for_winning+p.for_the_gap;
        p.bank=bank+p.total;
    }else{
        p.total=std::min(bank,-t.bunta_penalty[step]);
        p.bank=bank-p.total;
    }
}

// Between two cabinets the winner is paid by the streak: a challenger 2,000 for every win he ends, a champion a bonus once he
// reaches the limit set on the cabinet. Otherwise 3,000.
void versus_points(RacePoints& p,const VersusStanding& v,int outcome,float gap,int bank){
    p.unfinished=outcome>1;
    p.for_racing=1000;p.for_winning=p.for_the_gap=0;
    if(v.won){
        constexpr int kPerWin=2000,kPlain=3000,kMost=20000;
        int prize=kPlain;
        if(v.challenger){if(v.champions_wins>0)prize=v.champions_wins*kPerWin;}
        else if(v.wins_in_a_row>=v.streak_limit&&v.streak_limit>1)prize=v.streak_limit*kPerWin;
        p.for_winning=std::min(prize,kMost);
        if(!p.unfinished)p.for_the_gap=std::clamp(static_cast<std::int32_t>(gap*10.0f),0,1500);
    }
    p.total=p.for_racing+p.for_winning+p.for_the_gap;
    p.bank=bank+p.total;
}

// Whether the bank covers one more defeat at the lowest level reached.
bool can_afford_another(const std::int32_t* bunta_level,int bank){
    constexpr int kCost[3]={1000,2000,4000};
    int lowest=15;
    for(int i=0;i<8;++i)lowest=std::min(lowest,bunta_level[i]);
    return bank>kCost[bunta_step(lowest)];
}

// ---- Bunta Challenge ---------------------------------------------------------------------------------------------------

// Akina turns into snowy Akina once it is above level 10.
int bunta_menu_course(int item,int level){
    constexpr int kOrder[8]={Myogi,Usui,Akagi,Akina,Irohazaka,Happogahara,Shomaru,Tsuchisaka};
    return item==3&&level>10?AkinaSnow:kOrder[item];
}

// Bunta only shows up from level 11. Before that he sends Takumi, first as he was at Akina, then the later one.
void set_up_bunta_race(RaceSetup& s,int course,const std::int32_t* bunta_level,const RivalEntry* rivals,const RivalRecords& records,std::uint32_t& flags){
    const int level=bunta_level[course==AkinaSnow?Akina:course];
    s.course=course;
    s.course_model=course*2+1;
    s.direction=course==Happogahara;
    s.night=1;
    s.wet=level>9&&course==AkinaSnow;
    set_up_rival(s,level>10?Bunta:level>5?Takumi2:Takumi1,rivals,records,flags);
}

// ---- What comes next ---------------------------------------------------------------------------------------------------

Scene next_scene(Scene now,int outcome,bool paid,NextAction action,bool has_card){
    switch(now){
    case Scene::Result:return outcome==static_cast<int>(Outcome::Won)?Scene::RivalLose:Scene::RivalWin;
    case Scene::RivalWin:case Scene::RivalLose:
        if(action==NextAction::Ending)return Scene::Ending;
        if(!paid)return Scene::EjectCard;
        return action==NextAction::RaceNext?Scene::CourseLoad:Scene::Select;
    case Scene::Ending:return Scene::EjectCard;
    case Scene::EjectCard:return Scene::GameOver;
    case Scene::GameOver:return Scene::Leave;
    // Scenes below exist in the code. Nothing found so far leads into this branch in normal play.
    case Scene::ConquestPass:return Scene::RivalChallenge1;
    case Scene::Continue:return paid?Scene::ActionSelect:Scene::RivalChallenge2;
    case Scene::RivalChallenge1:return Scene::Continue;
    case Scene::RivalChallenge2:return Scene::BuyCard;
    case Scene::RivalChallenge3:return Scene::CourseLoad;
    case Scene::ActionSelect:return action==NextAction::RaceNext?Scene::RivalChallenge3:action==NextAction::ChooseRival?Scene::Select:now;
    case Scene::BuyCard:return has_card?Scene::EjectCard:Scene::GameOver;
    default:return static_cast<Scene>(static_cast<int>(now)+1);     // Select, RivalAppear, CourseLoad, Race, SessionClose, Result
    }
}

BuntaScene next_bunta_scene(BuntaScene now,int outcome,bool has_card){
    if(now==BuntaScene::Result)return outcome==static_cast<int>(Outcome::Won)?BuntaScene::Win:BuntaScene::Lose;
    if(now==BuntaScene::Win||now==BuntaScene::Lose)return has_card?BuntaScene::EjectCard:BuntaScene::GameOver;
    return static_cast<BuntaScene>(static_cast<int>(now)+1);
}
}   // namespace idas3
