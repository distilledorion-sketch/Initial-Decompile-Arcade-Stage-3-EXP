#include "cup_of_water.h"
#include <algorithm>

namespace idas3 {

void update_cup(CupOfWater& cup,const ContactEvents& events,float movement,const Tilt (&tilts)[2][3]){
    if(cup.state!=kTiltingUp&&cup.state!=kTiltingDown)
        cup.state=events.on_rumble_strip?kShaking:movement>0.02f?kRippling:kStill;          // 0.02 metres per update is 4 km/h

    const auto tilt=[&](CupState state,int strength){cup.state=state;cup.strength=strength;cup.splash_up=cup.splash_down=-1;cup.tick=0;};
    if(events.gutter_steering_plus)tilt(kTiltingUp,0);
    if(events.gutter_not_plus)tilt(kTiltingDown,0);
    if(events.wall_hit_minus>0)tilt(kTiltingDown,events.wall_hit_minus<0.05f?1:2);
    if(events.wall_hit_plus>0)tilt(kTiltingUp,events.wall_hit_plus<0.05f?1:2);

    switch(cup.state){
    case kStill:cup.frame=29;break;
    case kRippling:{                                        // 26 to 33 and back, 14 updates
        const int t=cup.tick%14;cup.frame=t<=6?26+t:40-t;
        break;
    }
    case kShaking:{                                         // twice as fast and four times as far
        const int t=cup.tick%7;cup.frame=t<=2?22+4*t:36-4*(t-3);
        break;
    }
    case kTiltingUp:case kTiltingDown:{                     // over to one side, then back
        const bool up=cup.state==kTiltingUp;
        const Tilt& t=tilts[up?0:1][cup.strength];
        if(cup.tick<t.turn)cup.frame=up?30+t.step*cup.tick:29-t.step*cup.tick;
        else{const int back=t.step*(cup.tick-t.turn);cup.frame=up?t.furthest_frame-back:t.furthest_frame+back;}
        std::int32_t& splash=up?cup.splash_up:cup.splash_down;
        if(cup.strength==2)splash=cup.tick>=4&&cup.tick<=6?splash+1:-1;                     // a hard hit spills some
        if(cup.tick>=t.end){cup.state=kRippling;cup.unknown_24=0;splash=-1;}
        break;
    }
    default:break;
    }
    cup.frame=std::clamp(cup.frame,0,59);
    ++cup.tick;
}
}   // namespace idas3
