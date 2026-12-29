#include "link.h"
#include "../story/rivals.h"
#include <algorithm>

namespace idas3 {

// ---- Meeting points -----------------------------------------------------------------------------------------------------------------

void arrive(MeetingPoint& p,CabinetState& mine,std::uint32_t name){p.updates_since=0;p.name=name;mine.step=name;}

bool both_here(MeetingPoint& p,const CabinetState& other){
    if(p.updates_since||other.step==p.name)++p.updates_since;                   // once seen, the other one may already have moved on
    return static_cast<std::int32_t>(p.updates_since)>4;
}

bool both_at(const CabinetState& own_received,const CabinetState& other,std::uint32_t name){return own_received.step==name&&other.step==name;}

// ---- The race -----------------------------------------------------------------------------------------------------------------------

void share_cars(CabinetState& mine,const CarSnapshot& own,const CarSnapshot& other,bool own_active){
    mine.own_car=own;mine.other_car=other;mine.car_active=own_active;
}

void share_race(Cabinets& c,const RaceClock& limit,const RaceClock& elapsed,float lead){
    if(!c.host)return;
    c.mine.limit=limit.time;c.mine.elapsed=elapsed.time;c.mine.lead=lead;
}

// The guest takes over the host's clocks. Between two cabinets time is up only when both cars have rolled to a stop, or after five
// seconds; as in rules.cpp the clock stands still by then, so in practice it is the cars.
void update_linked_clocks(RaceRules& r,const Cabinets& c,const CarSnapshot& other_shown){
    const bool limit_stopped=r.clock_option==1||r.clock_option==2;
    if(r.limit.time<=0){
        const bool both_stopped=(r.seen().flags&kStoppedAfterCut)&&(other_shown.flags&kStoppedAfterCut);
        if(both_stopped||r.limit.time<=-5*kSecond)r.race.time_up=1;
        r.player_shown.flags|=kControlsCut;
        r.race_ending=1;
    }else{
        // A time extension that this cabinet has already counted and the host has not: keep the own clock until he has.
        if(!c.host&&c.of_host.extensions>=c.mine.extensions)r.limit.time=c.of_host.limit;
        if(!limit_stopped)r.limit.time+=r.limit.step;
        // Nobody can give up a race against another player, except with the clock stopped in the test menu.
        const auto just_pressed=[](int held){return held>=1&&held<=3;};
        if(limit_stopped&&just_pressed(r.race.start_held)&&just_pressed(r.race.view_held)){
            r.race.start_held=r.race.view_held=4;
            r.limit.time=0;
            r.result_flags|=kGaveUp;
        }
        if(r.limit.time>=kSecond&&r.limit.time<7*kSecond&&r.limit.time%kSecond==0)r.messages.last_seconds_beep();
    }
    if(!c.host)r.elapsed.time=c.of_host.elapsed;
    r.elapsed.time+=r.elapsed.step;
}

// Section times and checkpoints are private. A time extension counts for both as soon as one car crosses the line, and the race is over for
// both when the first car reaches the goal.
LinesCrossed linked_lines(const RaceProgress& race,const CourseMarks& marks,const CabinetState& other,int clock_option){
    const int course=race.course,at=race.player.segments;
    const auto reached=[&](int mark){return mark!=-1&&at>=mark;};
    LinesCrossed l{};
    l.section=reached(marks.section[course][race.next_section]);
    l.checkpoint=reached(marks.checkpoint[course][race.next_checkpoint]);
    l.extension=other.extensions>race.next_extension||reached(marks.extension[course][race.next_extension]);
    if(clock_option!=2&&!race.finished)l.goal=other.at_goal!=0||at>=marks.goal[course];
    return l;
}

// Only the host compares the two cars. That also means the host's view of a close finish is the one that counts.
void linked_places(RaceProgress& race,Cabinets& c){
    if(race.rival_finished)return;
    if(c.host)c.mine.player_behind=race.player_behind=!player_ahead(race);
    else race.player_behind=c.of_host.player_behind==0;
}

float linked_gap(const Cabinets& c){return c.host?c.mine.lead:-c.of_host.lead;}

// Nothing moves until both cabinets are here, plus nine updates. Then the host counts and the guest waits for his count.
StandbyStep update_linked_standby(LinkedStandby& s,Cabinets& c,std::int32_t& opponent_level,std::int32_t& champion_streak,bool champion_known){
    if(s.updates_together||c.other.step==kStandbyStep)++s.updates_together;
    if(s.updates_together<10){
        opponent_level=c.other.level;
        if(champion_known)champion_streak=c.other.streak;
        return StandbyStep::Waiting;
    }
    if(c.host)c.mine.standby_updates=s.updates;
    const bool done=c.of_host.standby_updates>239;
    ++s.updates;
    return done?StandbyStep::Done:StandbyStep::Running;
}

bool linked_result(RaceProgress& race,MeetingPoint& finish,const Cabinets& c,bool still_linked){
    if(!both_here(finish,c.other))return false;
    if(!c.host&&still_linked)race.player_behind=c.of_host.player_behind==0;     // once more, now that it is final
    return true;
}

void count_frame(Cabinets& c){
    CabinetState& m=c.mine;
    ++m.frames;
    const std::int32_t ahead=m.frames-c.other.frames;
    m.drifted=ahead!=m.frames_ahead;
    m.frames_ahead=ahead;
}

// ---- Loading, and the vote against the boost --------------------------------------------------------------------------------------

// Fade in, wait for each other, load, wait for each other, fade out. In the first quarter of a second of the fade-out both players can hold
// the brake down to race without the catch-up boost. It takes both of them. The title of the race shows the result (panels/title.h).
LoadingEvent update_linked_loading(std::int32_t& updates,std::uint8_t& loaded,MeetingPoint& meeting,Cabinets& c,int brake,int& curtain){
    constexpr int kFade=30,kVoting=15;
    LoadingEvent event=LoadingEvent::None;
    if(!loaded){
        if(updates<=kFade)curtain=255-static_cast<int>(static_cast<float>(updates)/30.0f*255.0f);
        else{
            curtain=0;
            if(both_here(meeting,c.other)){event=LoadingEvent::Load;loaded=1;arrive(meeting,c.mine,kLoadedStep);updates=0;}
        }
    }else if(!both_here(meeting,c.other)){
        curtain=0;updates=0;
    }else{
        curtain=static_cast<int>(static_cast<float>(std::min(updates,kFade))*255.0f/30.0f);
        if(updates<kVoting){c.mine.boost_vote=brake>128;count_boost_votes(c);}
        if(updates>kFade){
            c.mine.boost_vote=c.of_host.boost_off;        // from here on it holds the decision; the race reads it once (0C16DE40, D2S_NetMgr::getBoostOff)
            event=LoadingEvent::StartRace;
        }
    }
    ++updates;
    return event;
}

void count_boost_votes(Cabinets& c){if(c.host&&c.mine.boost_vote&&c.other.boost_vote)c.mine.boost_off=1;}

// ---- What the other cabinet is told about the player -----------------------------------------------------------------------------------

void share_standing(CabinetState& mine,const LinkedPlayer& p){
    const PlayerRecord& r=p.record;
    mine.wins=r.wins;mine.losses=r.losses;mine.level=r.level;mine.run=r.run;mine.streak=r.second_run;mine.story_progress=p.story_progress;
}

void share_player(CabinetState& mine,const LinkedPlayer& p,int mode){
    enum {kChoosingCar=7,kGearboxChosen=9,kNameKnown=10,kLeaving=15,kTooHigh=16};    // 7 from the car choice (0C12E520), 9 when the gearbox is chosen (0C1249A0), 10 from the name and the card check on (0C1281E0, 0C120080); 16 stands for any number above 15, and no caller hands one
    mine.mode=static_cast<std::int16_t>(mode<0?0:mode>15?kTooHigh:mode);
    if(mode>=kNameKnown&&mode<=kLeaving&&mode!=13){
        for(int i=0;i<6;++i)mine.name[i]=static_cast<std::uint8_t>(p.letter[i]);
        mine.letters=static_cast<std::uint8_t>(p.letters);
        mine.points=p.points;
        mine.bunta_challenge=p.bunta_challenge;
        mine.best_at_night[0]=mine.best_at_night[1]=0;
        for(int course=0;course<9;++course)for(int direction=0;direction<2;++direction)for(int wet=0;wet<2;++wet){
            const int slot=course*2+direction+wet*18;
            mine.best[course][direction][wet]=p.best[slot];
            if(p.night[slot])mine.best_at_night[wet]|=1<<(course*2+direction);
        }
        mine.car=p.car;
    }
    if(mode>=kChoosingCar&&mode<=kGearboxChosen)mine.car=p.car;
    share_standing(mine,p);
}

void share_car(CabinetState& mine,const LinkedPlayer& p,int cabinet,const Parts& parts,int colour){
    mine.cabinet=cabinet;mine.absent=0;
    for(int i=0;i<p.letters;++i)mine.name[i]=static_cast<std::uint8_t>(p.letter[i]);
    mine.name[p.letters]=0xdd;                              // end of the name
    mine.letters=static_cast<std::uint8_t>(p.letters);
    mine.car=p.car;
    constexpr PartKind kOrder[9]={FrontSpoiler,Mirrors,Bonnet,SideSkirts,RearBumper,RearWing,Muffler,Wheels,Sticker};
    for(int i=0;i<9;++i)mine.parts[i]=parts.fitted[kOrder[i]];
    mine.colour=colour;
    mine.extra[0]=parts.fitted[Extra]&1;mine.extra[1]=(parts.fitted[Extra]>>1)&1;
    mine.extensions=mine.at_goal=0;
}
}   // namespace idas3
