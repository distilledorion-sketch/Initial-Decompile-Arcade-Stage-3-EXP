#include "versus.h"

namespace idas3 {

// ---- Switches ----------------------------------------------------------------------------------------------------------------------------

namespace {
constexpr int kUnknownFlag=17;          // the original turns requests to change flags 13 and 14, which belong to the other cabinet, into this
int own_flag(int flag){return flag==kOtherOpen||flag==kOtherWantsRace?kUnknownFlag:flag;}
std::uint32_t bit(int flag){return 1u<<flag;}
void show(CabinetState& mine,int flag,bool value){
    if(flag==kOpen)mine.open_to_challenge=value;
    if(flag==kWantsRace)mine.wants_race=value;
}
}   // namespace

bool ModeFlags::on(int flag){
    if(flag>=kOtherOpen&&flag<=kOtherUnknown){
        const std::uint8_t shown[3]={other.open_to_challenge,other.wants_race,other.unknown_103};
        if(linked_cabinet&&shown[flag-kOtherOpen])bits|=bit(flag);
        else bits&=~bit(flag);
    }
    return bits&bit(flag);
}
void ModeFlags::set(int flag){show(mine,flag,true);bits|=bit(own_flag(flag));}
void ModeFlags::clear(int flag){show(mine,flag,false);bits&=~bit(own_flag(flag));}

bool challenge_accepted(ModeFlags& f,std::uint32_t& result_flags){
    if(f.on(kOtherWantsRace)&&((f.on(kMayBeChallenged)&&(f.on(kScreenClear)||f.on(kRaceShown)))||f.on(kAskAgain)))f.set(kWantsRace);
    f.clear(kAskAgain);
    if(!f.on(kWantsRace))return false;
    result_flags&=~kSpecialRival;
    return true;
}

// ---- Screens -----------------------------------------------------------------------------------------------------------------------------

// The winner stays: he goes back to his own game, with the challenge still open, until his streak reaches the limit. The loser pays or leaves.
// A loser who pays can challenge the same winner again at once, now as the challenger.
VersusScreen next_versus_screen(VersusScreen now,VersusGame& g){
    ModeFlags& f=g.flags;
    const bool won=f.on(kWonLast);
    const auto lose_streak=[&]{g.record.second_run=0;};
    switch(now){
    case VersusScreen::Select:
        return VersusScreen::Confirm;
    case VersusScreen::CourseLoad:
        f.clear(kOpen);f.clear(kWantsRace);
        return VersusScreen::Race;
    case VersusScreen::Result:{
        if(won&&g.record.second_run<g.streak_limit){
            f.set(kOpen);f.clear(kChallenger);f.clear(kWonLast);
            return VersusScreen::Leave;
        }
        if(!won)lose_streak();
        return g.may_continue?VersusScreen::Continue:won?VersusScreen::EjectCard:VersusScreen::LoserWait;
    }
    case VersusScreen::LoserWait:
        return VersusScreen::EjectCard;
    case VersusScreen::Continue:
        if(!g.paid)return VersusScreen::EjectCard;
        f.set(kOpen);
        if(!won&&f.on(kWantsRace)){f.set(kChallenger);return VersusScreen::Select;}
        f.clear(kWantsRace);f.clear(kChallenger);
        if(won)lose_streak();
        return VersusScreen::Leave;
    case VersusScreen::GameOver:
        return VersusScreen::Leave;
    default:
        return static_cast<VersusScreen>(static_cast<int>(now)+1);
    }
}

void agree_on_race(Cabinets& c,RaceSetup& s,std::int32_t& music,int loading_picture){
    if(c.host){
        CabinetState& m=c.mine;
        m.course=s.course;m.course_model=s.course*2+s.night;m.direction=s.direction;m.night=s.night;m.wet=s.wet;m.music=music;
        m.player_behind=0;
        m.standby_updates=loading_picture;
    }else{
        const CabinetState& h=c.of_host;
        s.course=h.course;s.course_model=h.course_model;s.direction=h.direction;s.night=h.night;s.wet=h.wet;music=h.music;
    }
    c.mine.own_car={};
}

bool opponent_ready(const CabinetState& other,int updates){return updates>179&&other.step==step_name("CNFM");}
bool loser_may_leave(const CabinetState& other){constexpr int kRaceOver=14;return other.mode!=kRaceOver;}      // CabinetMode in lobby.h

bool opponent_gone(const CabinetState& other,ModeFlags& f){return other.mode<=4||other.mode>13||!f.on(kOtherOpen);}
Rematch rematch(const CabinetState& other,ModeFlags& f){
    constexpr int kRacing=13;                               // CabinetMode in lobby.h: he is still in his own race
    if(opponent_gone(other,f)){f.clear(kWantsRace);return Rematch::OpponentGone;}
    return f.on(kOtherWantsRace)||other.mode!=kRacing?Rematch::Race:Rematch::Wait;
}

bool stop_waiting(int updates_left,bool start_pressed,const CabinetState& other,int players){
    const bool time_left=updates_left!=0&&!start_pressed&&other.taking_part==0;
    return players==2||(!time_left&&!other.wants_race);         // everyone is here, or nobody else is on his way
}
}   // namespace idas3
