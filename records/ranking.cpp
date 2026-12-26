#include "ranking.h"
#include <algorithm>
#include <iterator>

namespace idas3 {
namespace {

bool same_driver(const TimeRecord& a,const TimeRecord& b){
    return a.name==b.name&&((a.car^b.car)&0xffff00ff)==0&&((a.flags^b.flags)&1)==0;
}

// Puts `entry` into the table. A driver appears once: an older, slower entry of his makes room. If he is already ahead of the new time,
// the table stays as it is and his older time replaces the new one.
template<class Entry,class Main>int place_in(Entry (&table)[10],Entry& entry,int place,bool one_per_driver,Main main){
    if(place>=10)return 10;
    int gone=9;
    if(one_per_driver)for(int i=0;i<10;++i)if(same_driver(main(table[i]),main(entry))){
        if(i<place){main(entry).time=main(table[i]).time;return 10;}
        gone=i;break;
    }
    std::copy_backward(table+place,table+gone,table+gone+1);
    table[place]=entry;
    return place;
}
}   // namespace

int top_ten_place(const CourseRecords& records,int time){
    int place=0;
    while(place<10&&records.best[place].time<=time)++place;
    return place;
}
int attack_place(const AttackRecords& records,int time){
    int place=0;
    while(place<10&&records.best[place].total.time<=time)++place;
    return place;
}

void enter_time(CourseRecords& records,TimeRecord& time,const std::int32_t (&sections)[4],SaveRange& save){
    const int found=top_ten_place(records,time.time);
    const int place=place_in(records.best,time,found,true,[](TimeRecord& r)->TimeRecord&{return r;});
    if(place<10)save.save(&records.best[place],(10-static_cast<std::size_t>(place))*sizeof(TimeRecord));
    if(place==0){                                           // a new course record also keeps its section times
        std::copy(std::begin(sections),std::end(sections),records.best_section);
        save.save(records.best_section,sizeof sections);
    }
    TimeRecord& own_car=records.by_car[time.car_model()];
    if(time.time<own_car.time){own_car=time;save.save(&own_car,sizeof own_car);}
}

void enter_attack(AttackRecords& records,AttackRecord& time,const std::int32_t (&sections)[16],bool has_card,SaveRange& save){
    const int found=attack_place(records,time.total.time);
    // Without a card every run counts as a different driver.
    const int place=place_in(records.best,time,found,has_card,[](AttackRecord& r)->TimeRecord&{return r.total;});
    if(place<10)save.save(&records.best[place],(10-static_cast<std::size_t>(place))*sizeof(AttackRecord));
    if(place==0){
        std::copy(std::begin(sections),std::end(sections),records.best_section);
        save.save(records.best_section,sizeof sections);
    }
    AttackRecord& own_car=records.by_car[time.total.car_model()];
    if(time.total.time<own_car.total.time){own_car=time;save.save(&own_car,sizeof own_car);}
}
}   // namespace idas3
