#include "race_display.h"

namespace idas3 {

SidePicture prepare_display(RaceDisplay& now,const DisplaySetup& s){
    now={};now.no_section_yet=now.no_personal_best=1;now.show=0x1fffff;             // everything but the signs and notices
    for(int i=1;i<4;++i)now.split[i]=-1;                    // these sections have not begun
    now.player_behind=1;
    now.manual=s.manual;now.to_beat.has_card=s.has_card;
    if(s.race_mode==kTimeAttack||s.race_mode==kAllCourseAttack){
        now.to_beat={s.course_record,s.car_record,s.has_card?s.personal_best:0,s.has_card};
        if(!s.has_card)now.show&=~0x10000u;
    }
    // From engine level 5 the AE86 Trueno gets a dial that goes on to 12,000.
    const bool big_engine=s.car==0&&s.engine_level>4&&s.tuning_course<=2;
    now.dial=big_engine?3:s.dial_of_car[s.car];
    return s.beside_the_race==0?SidePicture::Map:s.beside_the_race==2?SidePicture::CupOfWater:SidePicture::Nothing;
}
}   // namespace idas3
