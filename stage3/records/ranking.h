// The cabinet's time rankings: a top ten and the best time per car, for each course, direction and weather.
#pragma once
#include "../rules/race_flow.h"

namespace idas3 {

// The same driver means: same name, car and gearbox (bit 0 of `flags`).
struct SaveRange {virtual void save(const void* first,std::size_t bytes)=0;protected:~SaveRange()=default;};
int top_ten_place(const CourseRecords& records,int time);                                  // 0C032000; 10 = not in it
void enter_time(CourseRecords& records,TimeRecord& time,const std::int32_t (&sections)[4],SaveRange& save);     // 0C032160

int attack_place(const AttackRecords& records,int time);                                   // 0C0320C0
void enter_attack(AttackRecords& records,AttackRecord& time,const std::int32_t (&sections)[16],bool has_card,SaveRange& save);     // 0C032400  nothing found that calls it: the all-course rankings are never filled
}   // namespace idas3
