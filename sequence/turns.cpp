#include "turns.h"

namespace idas3 {
namespace {
SequencePart& on(PartList& l){return *l.parts[static_cast<std::size_t>(l.on)];}
void shut(PartList& l){on(l).state=0;on(l).close();}
void go_on(PartList& l){if(++l.on==static_cast<std::int32_t>(l.parts.size()))l.on=0;}
}   // namespace

void take_turn(PartList& l){
    if(l.on<0)return;
    if(!(on(l).state&kOpened)){on(l).state|=kOpened;on(l).open();}
    on(l).step();
    if(on(l).state&kFinished){shut(l);go_on(l);}
}

void change_part(PartList& l,int number){
    for(std::size_t i=0;i<l.parts.size();++i)if(l.parts[i]->number==number){
        if(l.on<0)return;                                   // an empty turn stays empty (?)
        shut(l);l.on=static_cast<std::int32_t>(i);
        return;
    }
}

void change_part_or_go_on(PartList& l,int number){
    if(number>=0){change_part(l,number);return;}
    shut(l);go_on(l);
}
}   // namespace idas3
