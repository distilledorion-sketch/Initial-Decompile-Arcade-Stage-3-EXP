#include "card_cleaning.h"

namespace idas3 {

void open_card_cleaning(CardCleaningScreen& s,CleaningHost& h){
    if(h.due())h.begin();
    s.updates=0;
}

// 0C035A60
static void note_cleaned(CardCleaningScreen& s,CleaningMarks& m,CleaningHost& h){
    m.cleaned=kCleanedSinceStart;m.asked_for=0;
    h.save_mark();
    s.wanted=0;
}

void update_card_cleaning(CardCleaningScreen& s,CleaningMarks& m,CleaningHost& h){
    if(!h.due()){s.wanted=0;h.leave();return;}
    if(h.finished()){
        h.forget_cards();h.save_mark();
        note_cleaned(s,m,h);
        h.leave();return;
    }
    if(h.text()==2){
        if(h.waits_for_card()){
            h.show(CleaningLine::InsertCard,0);
            s.updates=0;
        }else{
            h.show(CleaningLine::Cleaning,s.updates%100/10+1);              // up to ten dots, a new one every ten updates
            ++s.updates;
        }
    }
    if(h.text()==7)h.show(CleaningLine::GetCard,0);
}
}   // namespace idas3
