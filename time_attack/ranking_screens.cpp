#include "ranking_screens.h"
#include "../rules/lights.h"

namespace idas3 {
namespace {

// Dry, wet, then the other direction, then the next course. Snowy Akina has no dry table.
void next_table(RankingShow& s,std::int32_t& last_item){
    if(!s.wet)s.wet=1;
    else{
        s.wet=0;
        if(++s.table>17)s.table=0;
        if(s.table%2==0&&++s.item>8)s.item=0;
        if(kCourseMenu[s.item]==AkinaSnow)s.wet=1;
    }
    if(s.time_left>0)last_item=s.item;                      // the player asked for it
}
}   // namespace

RankingPage update_ranking_show(RankingShow& s,std::int32_t& last_item,std::int32_t& total_left,bool& changed,std::uint8_t turned,std::uint8_t pressed,bool& leave){
    constexpr int kPages=4,kCarDelay=120;
    if(turned&kTurnPage){                                   // top ten, four pages of cars, top ten again
        if(!s.by_car){s.by_car=1;s.page=0;}
        else if(++s.page>=kPages)s.by_car=0;
        s.time_left=kTableUpdates;changed=true;
    }
    if((pressed&kViewButton)||--s.time_left<0){
        next_table(s,last_item);
        s.time_left=kTableUpdates;s.car_delay=kCarDelay;changed=true;
    }
    if(s.car_delay)--s.car_delay;
    leave=last_item!=s.item||total_left--<0;
    last_item=s.item;
    return {s.by_car!=0,kCourseMenu[s.item],s.table&1,s.wet,s.page};
}

bool own_row_lit(int updates,int place){
    const int since=updates-(8*place+18);
    return since>=0&&since%60<15;
}
}   // namespace idas3
