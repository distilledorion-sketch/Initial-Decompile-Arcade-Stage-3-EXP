#include "main_loop.h"

namespace idas3 {

void update_main_loop(MainLoop& loop,Cabinet& cabinet){
    cabinet.collect_input();
    ++loop.updates;
    const auto blink=[&](StartupMessage m){if(loop.updates%120<=109)cabinet.show(m);};        // on for 1.8 seconds, off for 0.2

    if(loop.card_reader!=1){
        const bool needed=cabinet.card_reader_needed();
        if(cabinet.card_reader_ready())loop.card_reader=1;
        switch(cabinet.card_reader_state()){
        case ReaderState::TakeCardOut:blink(StartupMessage::PleaseGetCard);break;             // left inside when the power went
        case ReaderState::Failed:
            blink(StartupMessage::CardReaderError);
            loop.card_reader=needed?2:1;                    // either stop here for good, or run without cards
            break;
        default:blink(StartupMessage::CardReaderStarting);break;
        }
    }else if(!loop.wheel_ready){
        blink(StartupMessage::WheelStarting);
        if(cabinet.move_wheel())loop.wheel_ready=1;
    }else cabinet.run_screen();
    cabinet.update_sound();

    // If the other cabinet's counter has not moved for 30 seconds, begin again from the start.
    if(cabinet.linked()){
        const std::int32_t now=cabinet.partner_updates();
        if(now!=loop.partner_updates){loop.partner_updates=now;loop.partner_silent=0;}
        else if(++loop.partner_silent>1799)cabinet.start_over();
    }
    cabinet.forget_input();
}
}   // namespace idas3
