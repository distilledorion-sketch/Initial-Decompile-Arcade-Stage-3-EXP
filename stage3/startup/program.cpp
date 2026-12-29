#include "program.h"

namespace idas3 {

void reset_settings(Settings& s,SettingsMemory& m){
    s.game=kSettingsOfThisGame;s.revision=0;
    s.play=128u<<8|32u<<16|32u<<24|2;
    s.switches=(s.switches&~kSwitches)|kNormalSwitches;
    s.closing={0,{kNeverCloses,0},{}};
    for(auto& day:s.closing.by_weekday)day={kNeverCloses,0};
    m.write();
}

bool load_settings(Settings& s,SettingsMemory& m){
    if(m.too_small())return false;
    s.game=0;
    m.wait_for_board();
    const SettingsFound found=m.read(s);
    if(found==SettingsFound::Neither)reset_settings(s,m);
    if(s.game==kSettingsOfThisGame&&s.revision!=0)reset_settings(s,m);
    if(s.game!=kSettingsOfThisGame)reset_settings(s,m);               // the EEPROM of another game
    return true;
}

void run(Program& p,ProgramHelp& h){
    p.started=h.now();
    while(p.runs){
        h.read_buttons();
        if(h.shows_pictures()){
            h.begin_picture();
            h.update();
            h.exchange_with_other_cabinet();
            p.drawn=h.end_picture();
            while(!h.board_is_ready()){}
            if(!h.board_is_busy()){h.tell_board(static_cast<std::uint8_t>(p.updates));++p.updates;}
            h.wait_for_picture();
        }
        if(h.test_button())h.leave_for_test_menu();
    }
}

void begin_attract_mode(AttractBegin& h){
    h.first_screen();
    if(h.has_card_reader()){                                // a forgotten card comes out first. The program stands still until it is taken
        h.return_card();
        while(!h.reader_is_done()){
            switch(h.reader_answer()){
            case ReaderAnswer::CardInside:h.ask_for_card();break;
            case ReaderAnswer::CannotReturn:h.report_reader();break;
            default:break;
            }
            h.wait_for_picture();
        }
    }
    h.silence();
    h.clear_packet();
    if(h.endurance_test())h.restart_endurance_test();
}
}   // namespace idas3
