#include "screens.h"

namespace idas3 {

Talk talk_before(int rival,const RivalRecords& r){return r.wins(rival)?kMeetAfterWinning:r.losses(rival)?kMeetAfterLosing:kFirstMeeting;}
Talk talk_after_win(int rival,const RivalRecords& r){return r.wins(rival)!=1?kWinAgain:r.losses(rival)?kWinAfterLosing:kFirstWin;}
Talk talk_after_loss(int rival,int outcome,const RivalRecords& r){
    if(outcome==static_cast<int>(Outcome::TimeUpInFront))return kTimeUpInTheLead;
    return r.wins(rival)?kLossAfterWinning:r.losses(rival)==1?kFirstLoss:kLossAgain;
}

// The original's table of limits covers only the first six courses. For Shomaru, Tsuchisaka and snowy Akina the count is always zero, so
// those menus start on the first opponent again after every win.
void find_first_unbeaten(std::int32_t* beaten_in_a_row,const RivalRecords& r){
    constexpr int kLimit[9]={4,4,4,4,4,4,0,0,0};
    for(int course=0;course<9;++course){
        int n=0;
        while(n<kLimit[course]&&r.wins(opponent_at(course,n)))++n;
        beaten_in_a_row[course]=n;
    }
}

void hurry_clock(std::int32_t& clock){clock=clock>kResultSecond?clock/kResultSecond*kResultSecond-1:0;}

namespace {
void new_screen(AfterRaceWork& w){w.choice=0;w.dial.selected=0;w.clock=kCarTime;}                                               // part of 0C0EF620, which also calls start_pedals()
constexpr int kAnswerShown=40,kShortPause=3;
enum Answer {kYes=0,kNo=1};

void turn(AfterRaceWork& w,const AfterRaceInput& in){
    const int now=turn_dial(w.dial,in.wheel);
    if(w.choice!=now){w.out.sound(kMoveSound);w.choice=now;}
}

// Another race costs a continue. Afterwards a card bought in this session counts as an ordinary one.
void go_on(AfterRaceWork& w){
    constexpr std::uint32_t kNewCard=2,kOldCard=1;
    w.out.restart_session();
    w.paid=1;w.steps_done=2;
    if(w.flags&kNewCard)w.flags=(w.flags&~kNewCard)|kOldCard;
}

// Both screens ask the same two questions: "Continue?", if necessary with a wait for coins, and then "The same race or another one?".
// Phases are the original's numbers minus 100 (lost) or 200 (won); the ones shared here are given by the screens.
struct Questions {int ask,asked,coins,paying,what_next,what_next_asked,last_words,leaving;bool won;};

void wait_for_coins(AfterRaceWork& w,const AfterRaceInput& in,const Questions& q){
    if(w.coin_inserted)w.clock=kCarTime;
    if(w.waited>180&&in.start)hurry_clock(w.clock);         // after three seconds START runs the clock down
    else run_menu_clock(w.clock);
    ++w.waited;
    if(w.out.pay()){w.screen.phase=q.paying;w.waited=0;}
    else if(w.clock==0){w.paid=0;w.screen.phase=q.paying;w.waited=0;}
}

bool ask(AfterRaceWork& w,const AfterRaceInput& in,const Questions& q){
    AfterRace& s=w.screen;
    if(s.phase==q.ask){
        run_menu_clock(w.clock);
        turn(w,in);
        if(!in.confirm&&w.clock!=0)return true;
        w.out.sound(kConfirmSound);s.phase=q.asked;w.shown=0;
        if(w.clock==0)w.choice=kNo;
    }else if(s.phase==q.asked){
        if(++w.shown<=kAnswerShown)return true;
        w.waited=0;
        if(w.choice==kYes&&w.clock>0){
            if(w.out.free_play()||w.out.pay())s.phase=q.paying;
            else{s.phase=q.coins;w.clock=kCarTime;}
        }else{w.paid=0;s.phase=q.paying;}
    }else if(s.phase==q.coins)wait_for_coins(w,in,q);
    else if(s.phase==q.paying){
        if(++w.waited<=kShortPause)return true;
        if(w.paid){go_on(w);s.phase=q.what_next;w.clock=kCarTime;}
        else{w.out.answer(2);s.phase=q.last_words;}
    }else if(s.phase==q.what_next){                         // no answer in time means the race on offer
        turn(w,in);
        run_menu_clock(w.clock);
        if(!in.confirm&&w.clock!=0)return true;
        w.out.sound(kConfirmSound);s.phase=q.what_next_asked;w.shown=0;
    }else if(s.phase==q.what_next_asked){
        run_menu_clock(w.clock);
        if(++w.shown<=kAnswerShown)return true;
        s.phase=q.last_words;
        if(w.choice!=kYes){w.out.answer(2);w.next=NextAction::ChooseRival;}
        else{
            w.next=NextAction::RaceNext;
            if(!q.won){w.out.answer(1);w.out.opponent(s.rival);}
            else{
                w.out.opponent(s.rival);
                if(in.more_to_say)w.out.answer(1);
                else{w.out.close_talk();w.out.stop_music();s.phase=q.leaving;}
            }
        }
    }else return false;
    return true;
}

void last_words(AfterRaceWork& w,const AfterRaceInput& in,const Questions& q){
    if(in.start)w.out.hurry_talk();
    if(in.talk_over){w.out.close_talk();w.out.stop_music();w.screen.phase=q.leaving;}
}

// The music of the next race follows the opponent, unless the player has picked one himself.
void leave(AfterRaceWork& w,const AfterRaceInput& in){
    constexpr std::uint32_t kOwnMusic=0x2000;
    if(!in.panel_gone)return;
    if(!(w.flags&kOwnMusic)&&!w.music_chosen)w.music=w.out.music_group(w.screen.rival);
    w.out.leave();
}

// Straight out of the session.
void end_story(AfterRaceWork& w,NextAction next,int leaving){w.paid=0;if(next!=NextAction::None)w.next=next;w.screen.phase=leaving;}
}   // namespace

void open_lost_screen(AfterRaceWork& w,const std::int32_t* lost_music){
    new_screen(w);
    w.screen.phase=100;
    w.out.meet(w.screen.rival,talk_after_loss(w.screen.rival,w.outcome,w.records));
    w.out.play_music(lost_music[w.screen.rival]);
}

void update_lost_screen(AfterRaceWork& w,const AfterRaceInput& in){
    enum {Talking=100,Ask,Asked,Coins,Paying,WhatNext,WhatNextAsked,LastWords,Leaving};
    constexpr Questions q{Ask,Asked,Coins,Paying,WhatNext,WhatNextAsked,LastWords,Leaving,false};
    AfterRace& s=w.screen;
    switch(s.phase){
    case Talking:
        if(in.start)w.out.hurry_talk();
        if(!in.talk_over)break;
        if(s.rival==Bunta){                                 // the race against Bunta ends the story, won or lost, if it was finished in time
            NextAction next=NextAction::None;
            if(w.outcome==static_cast<int>(Outcome::Won)||w.outcome==static_cast<int>(Outcome::Lost)){next=NextAction::Ending;w.replay_ready=0;}
            w.out.stop_music();w.out.close_talk();
            end_story(w,next,Leaving);
        }else if(w.continue_allowed){s.phase=Ask;w.shown=0;}
        else{w.out.answer(2);w.paid=0;s.phase=LastWords;}
        break;
    case LastWords:last_words(w,in,q);break;
    case Leaving:leave(w,in);break;
    default:ask(w,in,q);
    }
}

namespace {
void meet_next(AfterRaceWork& w){
    AfterRace& s=w.screen;
    new_screen(w);
    s.rival=next_rival(s.rival,w.flags);
    w.out.play_music(s.rival+3);
    w.out.opponent(s.rival);
    w.out.meet(s.rival,talk_before(s.rival,w.records));
}
}   // namespace

void open_won_screen(AfterRaceWork& w,std::int32_t* beaten_in_a_row){
    const int rival=w.screen.rival;
    new_screen(w);
    w.screen.phase=200;
    w.out.meet(rival,talk_after_win(rival,w.records));
    w.out.play_music(rival==Sudo1||rival==Miki||rival==Evo5?37:34);
    find_first_unbeaten(beaten_in_a_row,w.records);
    w.conquered=!course_was_cleared_before(w.course,rival,w.records)&&course_cleared(w.records,w.course);
    w.conquered_updates=0;
}

void update_won_screen(AfterRaceWork& w,const AfterRaceInput& in){
    enum {Talking=200,TalkedOut,NextTalking,Ask,Asked,Coins,Paying,WhatNext,WhatNextAsked,LastWords,Leaving,Conquered};
    constexpr Questions q{Ask,Asked,Coins,Paying,WhatNext,WhatNextAsked,LastWords,Leaving,true};
    AfterRace& s=w.screen;
    switch(s.phase){
    case Talking:
        if(in.start)w.out.hurry_talk();
        if(in.talk_over){s.phase=TalkedOut;w.out.close_talk();w.out.stop_music();}
        break;
    case TalkedOut:
        if(!in.panel_gone)break;
        if(w.conquered){w.out.show_conquered(w.course);s.phase=Conquered;}
        else if(s.rival==Bunta){w.out.stop_music();w.replay_ready=0;end_story(w,NextAction::Ending,Leaving);}
        else if(!w.continue_allowed){w.out.stop_music();w.out.close_talk();end_story(w,NextAction::None,Leaving);}
        else{meet_next(w);s.phase=NextTalking;}
        break;
    case NextTalking:
        if(in.start)w.out.hurry_talk();
        if(!in.talk_over)break;
        if(s.rival==Bunta&&!w.finished_before){             // the first time through, the race against Bunta follows at once, and it is free
            w.next=NextAction::RaceNext;w.out.opponent(Bunta);w.paid=1;
            w.out.close_talk();w.out.stop_music();s.phase=Leaving;
        }else if(w.continue_allowed)s.phase=Ask;
        else{w.out.answer(2);w.paid=0;s.phase=LastWords;}
        break;
    case Conquered:{                                        // five seconds for a course whose opponents are all beaten
        const int now=w.conquered_updates++;
        if(now>300){
            w.out.end_conquered();
            meet_next(w);s.phase=NextTalking;
            if(!w.continue_allowed){w.out.close_talk();end_story(w,NextAction::None,Leaving);}
        }else if(now==149)w.out.fade_music();
        break;}
    case LastWords:last_words(w,in,q);break;
    case Leaving:leave(w,in);break;
    default:ask(w,in,q);
    }
}
}   // namespace idas3
