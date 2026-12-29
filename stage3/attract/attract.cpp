#include "attract.h"

namespace idas3 {

std::int32_t next_screen(std::int32_t finished,bool partner_is_ready,bool replay_recorded){
    if(partner_is_ready)return SegaLogo;                    // both cabinets start the round together
    switch(finished){
    case Caution:return replay_recorded?Title3:Title1;      // a race was just played: its replay runs instead of the demo, once
    case Ranking:case Waiting:return SegaLogo;
    case Replay:case Relay:return Title2;
    default:return kNextInList;
    }
}

void update_attract(Attract& a,const AttractInput& input,bool free_play,bool partner_is_ready,const LinkedCabinet& other,AttractHost& host){
    const auto show=[&](std::int32_t screen){host.show(screen);};
    if(a.screen_finished){
        const std::int32_t next=next_screen(a.screen,partner_is_ready,a.replay_recorded);
        const bool use_replay=next==Title3;
        if(use_replay)host.describe_race_to_replay();
        if(!partner_is_ready&&a.screen==Ranking)a.ranking_requested=false;
        show(next);
        if(use_replay)a.replay_recorded=false;
    }

    // Starting is possible from the Sega logo on. In free play that takes the START button; otherwise a paid credit is enough.
    if((!free_play||input.start_pressed)&&a.screen>FirstSync&&host.pay())host.begin_game();

    // While the other cabinet loads or races, show a title and then live pictures of that race, unless somebody asked for the ranking.
    if(!a.ranking_requested&&other.linked&&other.taking_part&&other.racing()&&a.screen>FirstSync&&a.screen!=Title4&&a.screen!=Relay)show(Title4);
    if((a.coin==1||a.coin==2)&&a.screen!=Waiting&&a.screen>FirstSync)show(Title2);
    // The gear lever pulled down shows the ranking at once.
    if(input.down_pressed&&(a.screen==Demo||a.screen==Replay||a.screen==Relay||a.screen==GasStand)){a.ranking_requested=true;show(Ranking);}
}

bool closing_soon(const ClosingTimes& t,Clock now){
    int hour=now.hour,weekday=now.weekday;
    if(hour<=6){weekday=weekday==0?6:weekday-1;hour+=24;}   // the small hours belong to the evening before: closing at 25:00 is 1 a.m.
    if(t.mode==0)return false;
    const auto& closes=t.mode==1?t.every_day:t.by_weekday[weekday];
    int closing_hour=closes.hour,closing_minute=closes.minute-15;
    if(closing_minute<0){--closing_hour;closing_minute+=60;}
    return hour>closing_hour||(hour==closing_hour&&now.minute>=closing_minute);
}

// Several reasons take turns, six seconds each. Every notice goes dark for a third of a second in every three.
Notice notice_to_show(const NoticeReasons& r,std::uint32_t ticks){
    Notice reasons[3];std::uint32_t count=0;
    if(r.race_in_progress)reasons[count++]=Notice::RaceInProgress;
    if(r.closing_soon)reasons[count++]=Notice::ClosingSoon;
    if(r.cards_sold_out)reasons[count++]=Notice::NoCardsLeftA;
    if(count==0||ticks%180>159)return Notice::None;
    const Notice chosen=reasons[ticks/360%count];
    return chosen==Notice::NoCardsLeftA&&(ticks/90)%2?Notice::NoCardsLeftB:chosen;
}
}   // namespace idas3
