#include "name_entry.h"
#include <cstring>
#include <string>

namespace idas3 {
namespace {

constexpr int kLetters=5,kKeysPerKeyboard=61;
enum Cell {kFirstRowEnd=19,kSecondRowEnd=35,kSpace=50,kErase=51,kEnd=52,kDots=59,kCircle=60,kToHiragana=998,kToLatin=999};
constexpr int kA=162,kE=166,kG=168,kS=180;                  // codes of Latin letters, which are also the keys here

struct Entering {
    NameEntry& e;LetterWheel& wheel;const NameTables& t;
    bool full()const{return e.count>=kLetters;}

    // With five letters in place the wheel only offers erase and end, and one cell of whichever row it is in.
    void only_end(){wheel.limit(kDots,kEnd);wheel.jump(kEnd);wheel.endless(false);}
    void all_letters(){wheel.limit(0,kEnd);wheel.endless(true);}
    void add(NameLetter l){e.letters[e.count++]=l;if(full())only_end();}
    void erase(){if(full())all_letters();--e.count;}

    void add_key(){
        if(full())return;
        const int first=e.keyboard==1?kKeysPerKeyboard:e.keyboard==2?2*kKeysPerKeyboard:0;
        const int key=e.place.cell+first;
        add({t.keys[key].code,key});
    }
    // Dots or circle: changes the last letter, if there is such a letter.
    void add_mark(bool dots){
        if(e.count<=0)return;
        NameLetter& last=e.letters[e.count-1];const NameKey& key=t.keys[last.key];
        if(dots?key.has_dots:key.has_circle)last.code=key.code+(dots?key.add_dots:key.add_circle);
    }
    void finish(PlayerData& p);
};

void Entering::finish(PlayerData& p){
    if(e.count==0){                                         // no name: SEGA
        constexpr int kSega[4]={kS,kE,kG,kA};
        for(int code:kSega)e.letters[e.count++]={code,code};
    }
    while(e.count>0&&e.letters[e.count-1].code==kBlank)--e.count;

    // The list of forbidden names is in katakana, so hiragana is compared as if it were katakana. Only whole names count.
    constexpr int kHiragana=81;
    std::string name;
    for(int i=0;i<e.count;++i){
        const int code=e.letters[i].code;
        name.append(t.letters[code>=kHiragana&&code<2*kHiragana?code-kHiragana:code],2);
    }
    for(const ForbiddenName* f=t.forbidden;*f->name;++f)if(name==f->name){
        p.flags|=kEro;                                      // stays on the card for good
        e.count=0;
        for(const char* c=f->instead;*c;c+=2){
            int code=0;while(std::strncmp(t.letters[code],c,2)!=0)++code;
            e.letters[e.count++].code=code;
        }
        break;
    }
    e.confirmed=1;++e.phase;
}

// To the row above or below. The rows have 20, 16 and 17 cells.
int next_row(int cell,bool up){
    if(up){
        if(cell<=kFirstRowEnd)return cell+36>kEnd?kEnd:cell+36;
        if(cell<=kSecondRowEnd)return cell-20;
        return cell-16>kSecondRowEnd?16:cell-16;
    }
    if(cell<=kFirstRowEnd)return cell+20>kSecondRowEnd?kEnd:cell+20;
    return cell<=kSecondRowEnd?cell+16:cell-36;
}
}   // namespace

void enter_name(NameEntry& e,PlayerData& p,NameButtons b,LetterWheel& wheel,NameHelp& help,const NameTables& t){
    Entering now{e,wheel,t};
    const LetterPlace place=wheel.turn();
    if(e.place.cell!=place.cell)help.sound(5);
    e.place=place;
    if(now.full()){
        if(place.cell<=kFirstRowEnd)wheel.limit(kFirstRowEnd,kFirstRowEnd);
        else if(place.cell<=kSecondRowEnd)wheel.limit(kSecondRowEnd,kSecondRowEnd);
        else wheel.limit(e.keyboard==2?kErase:kDots,kEnd);
    }
    const bool on_erase_or_end=place.cell==kErase||place.cell==kEnd;
    if((b.up||b.down)&&!(now.full()&&on_erase_or_end))wheel.jump(next_row(place.cell,!b.down));

    const auto go_to_end=[&]{wheel.jump(kEnd);};
    const auto at_end=[&]{e.place=wheel.turn();e.place.cell=kEnd;};
    if(help.time_left()==0){                                // whatever is there becomes the name
        e.time_up=1;
        wheel.limit(kDots,kEnd);go_to_end();wheel.endless(false);at_end();
    }
    if(b.erase&&e.count>0){now.erase();return;}
    if(!b.accept&&!e.time_up)return;
    if(e.time_up||e.place.cell==kEnd){go_to_end();at_end();help.sound(3);}
    else help.sound(2);

    switch(e.place.cell){
    case kToHiragana:case kToLatin:{const int to=e.place.cell==kToHiragana?1:2;e.keyboard=e.keyboard==to?0:to;break;}
    case kDots:case kCircle:if(e.keyboard==2)now.add_key();else now.add_mark(e.place.cell==kDots);break;
    case kErase:if(e.count>0)now.erase();break;
    case kEnd:now.finish(p);break;
    case kSpace:
        if(e.count==0)break;                                // a name cannot start with a space
        if(now.full())now.erase();
        else now.add({kBlank,kSpace});
        break;
    default:now.add_key();
    }
}
}   // namespace idas3
