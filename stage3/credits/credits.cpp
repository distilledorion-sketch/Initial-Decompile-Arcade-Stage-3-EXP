#include "credits.h"
#include "../story/screens.h"
#include "../versus/lobby.h"

namespace idas3 {

// ---- Money ---------------------------------------------------------------------------------------------------------------------------

void ask_for(Credits& c,int slot,Purchase what){
    c.state.request[slot]=static_cast<int>(what);
    c.board.ask();
}

bool pay(Credits& c,int slot,Purchase what){
    constexpr std::uint8_t kEnough=2;
    ask_for(c,slot,what);
    if(c.status[slot].answer!=kEnough)return false;
    const int purse=c.settings.separate_slots?slot:0;
    if(c.settings.free_play!=1){
        if(c.settings.separate_slots)c.state.last_payment[purse]=0;
        else c.state.last_payment[0]=c.state.last_payment[1]=0;
        c.state.credits[purse]-=c.settings.price[static_cast<int>(what)];
    }
    c.board.ask();
    std::uint32_t& sold=c.sold[slot][static_cast<int>(what)];
    if(sold!=0xffffffff)++sold;                             // free games are counted, too
    c.kept[purse]=c.state.credits[purse];
    c.board.save();
    return true;
}

std::int32_t next_event(CreditState& s){
    if(s.event_next==s.event_end)return 0;
    const std::int32_t event=s.event[s.event_next];
    s.event_next=(s.event_next+1)&15;
    return event;
}

// In coins, rounded up: price less credits less the coins that do not make a whole credit yet.
int coins_missing(const CreditSettings& s,const CreditStatus& now,Purchase what){
    const float taken=static_cast<float>(s.coins_taken),given=static_cast<float>(s.credits_given);
    float missing=static_cast<float>(s.price[static_cast<int>(what)])*taken/given;
    missing-=static_cast<float>(now.credits)*taken/given;
    missing-=static_cast<float>(now.coins)*taken/static_cast<float>(now.coins_per_credit)/given;
    const int coins=static_cast<int>(missing+0.99f);
    return coins<0?0:coins;
}

// ---- "Continue?" ---------------------------------------------------------------------------------------------------------------------

namespace {
constexpr int kYes=0,kNo=1;

// The money is there: a card bought in this session counts as an ordinary one from now on.
void go_on(ContinueKind kind,ContinueWork& w,bool gone){
    constexpr std::uint32_t kOldCard=1,kNewCard=2;
    ContinueScreen& s=w.screen;
    w.host.welcome();
    w.paid=1;
    if(w.flags&kNewCard)w.flags=(w.flags&~kNewCard)|kOldCard;
    w.clock=kCarTime;
    s.waited=0;
    if(kind==ContinueKind::TimeAttack&&!(w.flags&(kNewCard|kOldCard)))w.name_length=0;     // without a card somebody else may be playing now
    s.step=ContinueStep::Closing;
    if(kind!=ContinueKind::TwoPlayers||w.mode_flags->on(kWonLast))return;
    // The loser has to wait for the champion's answer. His request shows on the other screen at once.
    s.step=ContinueStep::ForChampion;
    if(!gone)w.mode_flags->set(kWantsRace);
}
void stop(ContinueWork& w){w.paid=0;w.screen.step=ContinueStep::Closing;}

void decided(ContinueKind kind,ContinueWork& w,bool gone){
    ContinueScreen& s=w.screen;
    if(s.choice!=kYes||w.clock<=0)stop(w);
    else if(w.host.free_play())go_on(kind,w,gone);
    else{s.step=ContinueStep::Coins;w.clock=kCarTime;s.waited=0;}
}

void wait_for_champion(ContinueWork& w){
    ContinueScreen& s=w.screen;
    switch(rematch(*w.other,*w.mode_flags)){
    case Rematch::OpponentGone:                             // the money is not lost: it buys a game against the computer
        w.host.sound(kRefusedSound);
        s.step=ContinueStep::ChampionGone;s.choice=kYes;s.waited=0;
        break;
    case Rematch::Race:s.step=ContinueStep::Closing;w.host.enter_session();break;
    case Rematch::Wait:break;
    }
}
}   // namespace

void update_continue(ContinueKind kind,ContinueWork& w,const ContinueInput& in){
    ContinueScreen& s=w.screen;
    const bool gone=kind==ContinueKind::TwoPlayers&&opponent_gone(*w.other,*w.mode_flags);      // looked at in every update, which keeps the switches fresh
    switch(s.step){
    case ContinueStep::OtherChoosing:if(w.other->mode!=kRaceOver)s.step=ContinueStep::Opening;break;
    case ContinueStep::Opening:if(in.curtain_open)s.step=ContinueStep::Choosing;break;
    case ContinueStep::Choosing:{
        run_menu_clock(w.clock);
        const int now=w.host.choice_under_wheel();
        if(now!=s.choice){w.host.sound(kMoveSound);s.choice=now;}
        if(!in.confirm&&w.clock!=0)break;
        w.host.sound(kConfirmSound);
        if(kind==ContinueKind::Bunta){decided(kind,w,gone);break;}
        s.step=ContinueStep::Chosen;s.shown=0;
        if(w.clock==0)s.choice=kNo;                         // no answer means no
        break;}
    case ContinueStep::Chosen:if(++s.shown>kAnswerShown)decided(kind,w,gone);break;
    case ContinueStep::Coins:
        if(in.event==1||in.event==2)w.clock=kCarTime;       // every coin buys the time for the next one
        if(s.waited++>kStartHurriesAfter&&in.start)hurry_clock(w.clock);
        else run_menu_clock(w.clock);
        if(w.host.pay())go_on(kind,w,gone);
        else if(w.clock==0)stop(w);
        break;
    case ContinueStep::ForChampion:wait_for_champion(w);break;
    case ContinueStep::ChampionGone:
        if(++s.waited>kGoneShown){s.step=ContinueStep::Closing;w.host.playing_alone();}
        break;
    case ContinueStep::Closing:if(in.curtain_closed)w.host.leave();break;
    }
}

// ---- GAME OVER -----------------------------------------------------------------------------------------------------------------------

bool update_game_over(GameOver& g,bool start){
    if(g.updates<=269&&start){g.letters=100;g.updates=270;} // START jumps to the last half second
    return g.updates++>300;
}

bool update_linked_game_over(LinkedGameOver& g,bool other_is_here){
    bool over=false;
    if(g.step==0){if(other_is_here){g.step=1;g.updates=0;}} // so that both cabinets end together
    else if(g.step==1)over=g.updates==180;
    ++g.updates;
    return over;
}
}   // namespace idas3
