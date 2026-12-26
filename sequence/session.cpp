#include "session.h"

namespace idas3 {

// ---- The whole program --------------------------------------------------------------------------------------------------------------

void update_program(Program& p,ProgramHost& host,ProgramPart now,bool& finished){
    p.event=host.next_event();                              // one per update, so two coins at once are heard one after the other
    const bool coin=p.event==1||p.event==2;
    p.coin_shown=coin;
    host.run_part();
    if(finished){
        finished=false;
        if(now==ProgramPart::Attract)host.forget_play();
        host.next_part();
    }
    if(coin)host.coin_sound();
}

// ---- One play ----------------------------------------------------------------------------------------------------------------------

void open_play(Play& p,const TestMenu& menu,PlayHost& host){
    p.taking_part=1;
    host.sounds(kMenuSounds);
    host.forget_player();
    host.clear_flags();
    if(!host.linked_cabinet())host.show(Part::Single);
    else{
        const std::uint32_t linking=menu.word_12>>6&3;      // a test menu setting: 2 = give a second player ten seconds to join
        host.show(linking==2?Part::Awaiting:Part::Single);
        host.mode(kStarting);
    }
    constexpr std::uint32_t kOutsideView=0x80;              // another setting: the view a player without a card starts with
    p.flags=(menu.word_8>>6&3)==1?p.flags|kOutsideView:p.flags&~kOutsideView;
    p.attack.time=p.attack.time_left=p.attack.behind_record=p.attack.unknown=p.unknown_total=p.unknown_carried=0;
}

// A race between two players can begin from both ends: the challenger arrives with kChallenger set, the champion is torn out of his own game.
void update_play(Play& p,Part finished,PlayHost& host){
    bool over=false;
    switch(finished){
    case Part::Unnamed0:host.show(Part::Awaiting);break;
    case Part::Awaiting:host.show(host.flag(kWantsRace)?Part::Link:Part::Single);break;
    case Part::Single:
        if(!host.flag(kWantsRace))over=true;
        else if(host.flag(kChallenger))host.show(Part::Link);
        else{                                               // he was challenged: remember what he was doing and tell him
            host.keep_choice();
            host.show(Part::Interrupt);
            host.sounds(kInterruptSounds);
        }
        break;
    case Part::Link:                                        // whoever is still in the game goes back to the computer
        if(!host.flag(kOpen))over=true;
        else if(!host.flag(kWantsRace)){
            host.restore_choice();
            host.show(Part::Single);
            host.sounds(kMenuSounds);
            host.set_flag(kMayBeChallenged);
        }
        break;
    case Part::Interrupt:
        if(!host.linked_cabinet())host.show(Part::Single);  // the cable was pulled meanwhile
        else{host.open_session();host.show(Part::Link);host.sounds(kMenuSounds);}
        break;
    default:host.show(Part::None);
    }
    if(over){
        host.leave();
        host.mode(kNobody);
        p.play_over=1;
    }
}

namespace {
// The number is a GameMode; 3 is a race between two players and starts nothing here.
void start_game(std::int32_t game_mode,PlayHost& host){
    if(game_mode==0)host.show(Part::Visit);
    if(game_mode==1)host.show(Part::TimeAttack);
    if(game_mode==2)host.show(Part::Bunta);
}
}   // namespace

void open_single(StepsDone done,std::int32_t game_mode,PlayHost& host){
    if(done==kCarChosen)host.show(Part::Select2);
    else if(done>=kModeChosen&&done<=kRaceLoaded)start_game(game_mode,host);
    else host.show(Part::Select1);
}

void update_single(Part finished,std::int32_t game_mode,PlayHost& host){
    switch(finished){
    case Part::Select1:if(host.flag(kWantsRace))host.leave();else host.show(Part::Select2);break;       // a challenger never gets to the game mode
    case Part::Select2:if(host.flag(kWantsRace))host.leave();else start_game(game_mode,host);break;
    case Part::Visit:case Part::TimeAttack:case Part::Bunta:host.leave();break;                         // whatever is over, the play is over
    default:host.show(Part::None);
    }
}

// The car is not put back: it cannot have changed. Nor is the opponent, although a race between two players may overwrite him (?).
void restore_choice(Choice& now,const RaceSetup& kept,std::uint8_t kept_steps,std::int32_t kept_music){
    if(now.steps_done<=kCarChosen){now.race.game_mode=0;return;}                                        // he had not chosen a game yet
    now.race.game_mode=kept.game_mode;now.race.course=kept.course;now.race.night=kept.night;now.race.direction=kept.direction;
    now.race.course_model=kept.course_model;now.race.wet=kept.wet;
    now.steps_done=kept_steps;now.music=kept_music;
}

// ---- The story ---------------------------------------------------------------------------------------------------------------------

void open_story(Story& s,StepsDone done,StoryHost& host){
    s.outcome=static_cast<int>(Outcome::TimeUpBehind);
    s.paid=1;s.next=NextAction::None;
    const bool go_on=done==kRaceChosen||done==kRaceLoaded;   // after an interruption: the race the player was about to start, or was driving
    if(go_on)host.set_up_race();
    host.show(go_on?Scene::RivalAppear:Scene::Select);
    host.set_flag(kMayBeChallenged);
}

void update_story(const Story& s,Scene finished,std::uint8_t& steps_done,std::uint32_t flags,StoryHost& host){
    if(finished==Scene::Select){host.mode(kInGame);steps_done=kRaceChosen;}
    if(finished==Scene::RivalAppear)host.clear_flag(kMayBeChallenged);      // from the opponent's introduction to the end of the race nobody may interrupt
    if(finished==Scene::CourseLoad)steps_done=kRaceLoaded;

    const bool has_card=(flags&3)!=0;
    const Scene next=next_scene(finished,s.outcome,s.paid,s.next,has_card);
    if(finished==Scene::Continue&&s.paid)host.count_continue();
    if(next==Scene::Leave){
        host.count_play();
        host.mode(kGameOver);
        host.leave();
        return;
    }
    if(next==finished)return;                               // ActionSelect without an answer
    host.show(next);
    const bool back_to_the_menu=next==Scene::Select;
    if(back_to_the_menu){host.set_flag(kMayBeChallenged);host.mode(kInGame);}
}

// ---- Two cabinets ------------------------------------------------------------------------------------------------------------------

void update_join_screen(JoinScreen& s,JoinView& v,JoinHost& host){
    const std::uint8_t coin=v.other.coin,sees_invitation=v.other.inviting;
    if(sees_invitation&&coin)host.restart_timer(kJoinUpdates);
    if(s.phase==0){if(++s.updates>=30)s.phase=1;}
    else if(s.phase==2){if(--s.updates==-3)host.leave();}

    if(s.over||!v.host||!v.player_ready)return;
    if(!stop_waiting(v.updates_left,v.start_pressed,v.other,v.players))return;
    host.close_list();
    v.mine.open_to_challenge=0;v.mine.wants_race=0;         // while a cabinet waits here, the first of these means "come and join"
    s.over=1;
}

bool still_invited(CabinetState& mine,const CabinetState& other){
    if(other.open_to_challenge)return true;
    mine.inviting=0;
    return false;
}

bool relay_goes_on(std::uint32_t step){return step==step_name("RSTB")||step==step_name("RCTD")||step==step_name("RMAI");}

LinkPart open_link(std::int32_t& game_mode,bool host){
    game_mode=3;
    return host?LinkPart::Select1:LinkPart::Versus;
}
std::uint32_t link_step(int step,int menu){return step==3&&menu==1?kBuyingCard:kStillSelecting;}
}   // namespace idas3
