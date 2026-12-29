#include "bunta.h"

namespace idas3 {

// Always at night. Turning the list shows each course with your level on it.
void update_challenge_menu(ChallengeMenuWork& w,const MenuInput& in){
    enum {Opening,Choosing,Showing,Closing,Leaving,Closed};
    ChallengeMenu& m=w.menu;
    switch(m.phase){
    case Opening:
        if(--m.fade<0){m.fade=0;m.fading=0;++m.phase;}
        break;
    case Choosing:{
        const int course=bunta_menu_course(m.selected,w.bunta_level[m.selected]);     // the one shown so far; a turn counts from the next update
        run_menu_clock(w.clock);
        if(w.clock==0)w.out_of_time=1;
        const int now=turn_list(w.list,in.wheel,w.repeat);
        if(m.selected!=now){w.out.sound(kMoveSound);m.selected=now;}
        w.out.play_music_of(course);
        if(!in.confirm&&!w.out_of_time)break;
        ++m.phase;m.fading=1;m.updates=0;
        w.out.sound(kConfirmSound);w.out.settle_music();
        set_up_bunta_race(w.setup,course,w.bunta_level,w.rivals,w.records,w.flags);
        break;}
    case Showing:
        if(m.updates++>kShowChoice){++m.phase;m.updates=0;}
        break;
    case Closing:
        if(++m.fade>kFade){m.fade=kFade;m.updates=0;++m.phase;}
        break;
    case Leaving:
        if(m.updates++>3)++m.phase;
        break;
    case Closed:w.closed=1;break;
    }
}

// Snowy Akina uses Akina's level, but only above 10. Below that the original reads the ninth entry of a list of eight. The menu offers snowy Akina
// only above 10, so in the game this does not happen before a race or after a win.
static int level_for_talk(int course,const std::int32_t* bunta_level){return course==AkinaSnow&&bunta_level[Akina]>10?Akina:course;}

int bunta_talk_before(int course,const std::int32_t* bunta_level){return bunta_level[level_for_talk(course,bunta_level)];}

// The level has already gone up. 16 only marks the last win, and becomes 15 again here.
int bunta_talk_after_win(int course,std::int32_t* bunta_level){
    std::int32_t& level=bunta_level[level_for_talk(course,bunta_level)];
    if(course!=AkinaSnow&&level==16)level=15;
    return level+16;
}

// On snowy Akina the original reads the ninth entry of a list of eight. It is always zero (cards/player_data.h), and Bunta says
// what he would say to a beginner.
int bunta_talk_after_loss(int course,const std::int32_t* bunta_level){return bunta_level[course]+32;}

void update_challenge_end(ChallengeEnd& e,bool start_pressed,bool talk_over,bool panel_gone,ChallengeEndOutput& out){
    if(e.phase==0){
        if(start_pressed)out.hurry_talk();
        if(talk_over){out.close_talk();e.phase=2;out.stop_music();}
    }else if(e.phase==2&&panel_gone)out.leave();
}
}   // namespace idas3
