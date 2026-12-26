#include "lobby.h"

namespace idas3 {

Lobby update_lobby(LobbyWait& w,Cabinets& c,ModeFlags& f,bool time_up){
    constexpr int kPatience=10;                             // updates
    CabinetState& mine=c.mine;const CabinetState& other=c.other;
    if(!mine.drifted)++w.updates;
    if(other.mode>kAlone){                                  // he is further along: ask or wait only if he can be challenged
        mine.mode=f.on(kOtherOpen)?kWaitsForOther:kAlone;
        if(other.mode>kRacing)mine.mode=kAlone;
    }
    if(w.updates>kPatience||time_up)mine.mode=kAlone;
    // Both have just started: cabinet 0 goes first
    if((other.mode==kStarting&&other.cabinet==1)||other.mode==kAlone)mine.mode=kGoesFirst;
    switch(mine.mode){
    case kGoesFirst:return Lobby::Ask;
    case kWaitsForOther:return Lobby::WaitForOther;
    case kAlone:return Lobby::Alone;
    default:return Lobby::Undecided;
    }
}

ChallengeResult update_challenge(ChallengeScreen& s,int choice,bool confirmed,bool time_up,const CabinetState& other,ModeFlags& f,bool& done_choosing){
    constexpr int kFade=15,kSettle=40,kSorry=180;
    const bool gone=opponent_gone(other,f);
    done_choosing=false;
    const auto leave=[&](ChallengeStep next){s.updates=0;s.curtain=true;s.step=next;done_choosing=true;};
    switch(s.step){
    case ChallengeStep::FadeIn:
        if(--s.curtain_time<0){s.curtain_time=0;s.curtain=false;s.step=ChallengeStep::Choosing;}
        break;
    case ChallengeStep::Choosing:
        s.challenge=choice;
        if(gone){s.step=ChallengeStep::Waiting;break;}
        if(!confirmed&&!time_up)break;
        if(s.challenge){f.set(kWantsRace);s.step=ChallengeStep::Waiting;}
        else{s.accepted=true;s.step=ChallengeStep::Chosen;}
        break;
    case ChallengeStep::Waiting:
        if(gone){f.clear(kWantsRace);s.challenge=0;s.updates=0;s.step=ChallengeStep::Gone;break;}
        if(!f.on(kOtherWantsRace)&&other.mode==kRacing)break;
        s.accepted=true;s.step=ChallengeStep::Chosen;
        return ChallengeResult::JoinSession;
    case ChallengeStep::Gone:
        if(++s.updates>kSorry)leave(ChallengeStep::FadeOutAfterGone);
        break;
    case ChallengeStep::Chosen:
        if(++s.updates>kSettle)leave(ChallengeStep::FadeOut);
        break;
    case ChallengeStep::FadeOut:case ChallengeStep::FadeOutAfterGone:
        if(++s.curtain_time<=kFade)break;
        s.curtain_time=kFade;
        if(s.updates++<=3)break;
        if(s.step==ChallengeStep::FadeOutAfterGone)return ChallengeResult::OpponentGone;
        if(!s.challenge)return ChallengeResult::PlayAlone;
        f.set(kChallenger);
        return ChallengeResult::Race;
    }
    return ChallengeResult::None;
}
}   // namespace idas3
