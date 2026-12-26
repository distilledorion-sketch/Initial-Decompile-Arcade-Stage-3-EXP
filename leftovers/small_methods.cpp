#include "small_methods.h"

namespace idas3 {

void update_bunta_loss(BuntaLossScreen& s,BuntaLossHost& host){
    host.read_input();
    if(s.state==0){
        if(host.start_pressed())host.hurry_talk();
        if(!host.talk_over())return;
        host.close_panel();
        s.state=2;
        host.stop_voice();
    }else if(s.state==2&&host.panel_closed()){
        host.music_by_rival();
        host.leave();
    }
}

void update_bunta_game_over(GameOverPicture& p,bool start_pressed,bool& leave){
    if(start_pressed&&p.updates<=269){p.phase=100;p.updates=270;}
    leave=p.updates>300;
    ++p.updates;
}

bool update_outer_screen(InnerScreen& inner){
    inner.update();
    return inner.take_finished();
}

void open_music_choice(MusicChoice& m,std::int32_t suggested,std::uint32_t& player_flags,const std::uint8_t (&option)[2]){
    m.track=suggested;m.changed=0;
    player_flags&=~0x2000u;
    m.kind=option[0];
    if(m.kind==2)m.track=option[1];                         // 2 = always my own choice
}
}   // namespace idas3
