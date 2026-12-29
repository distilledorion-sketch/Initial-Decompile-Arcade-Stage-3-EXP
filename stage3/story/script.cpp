#include "script.h"
#include <cstdlib>
#include <cstring>

namespace idas3 {
namespace {

int rivals_beaten(const RivalRecords& r){int n=0;for(int i=Itsuki;i<Bunta-1;++i)n+=r.wins(i)!=0;return n;}      // not counting Takumi's second race

struct Condition {char open,close;std::int32_t Conditions::*group;bool (*holds)(const DialogueState&,const DialogueFacts&,int);};
#define HOLDS(expression) [](const DialogueState& d,const DialogueFacts& f,int n){(void)d;(void)f;(void)n;return static_cast<bool>(expression);}
const Condition kConditions[]={
    {'B','b',&Conditions::car,HOLDS(d.player_car==n)},
    {'V','v',&Conditions::beaten,HOLDS(f.records.wins(n))},
    {'Y','y',&Conditions::never_beaten,HOLDS(!f.records.wins(n))},
    {'L','l',&Conditions::lost,HOLDS(f.records.losses(n))},
    {'H','h',&Conditions::raced,HOLDS(f.records.record[n])},
    {'F','f',&Conditions::never_raced,HOLDS(!f.records.record[n])},
    {'T','t',&Conditions::tuning,HOLDS(f.tuning_level==n)},
    {'O','o',&Conditions::tuning_at_least,HOLDS(f.tuning_level>=n)},
    {'G','g',&Conditions::cheer,HOLDS(f.last_race.cheer==n)},
    {'S','s',&Conditions::far_behind,HOLDS(f.last_race.far_behind==n)},
    {'I','i',&Conditions::wall_hits,HOLDS(f.last_race.light_wall_hits==n)},
    {'<','>',&Conditions::wall_hits_at_least,HOLDS(f.last_race.light_wall_hits>=n)},
    {'A','a',&Conditions::blind_attack,HOLDS(((f.flags&0x2000000)!=0)==n)},
    {'$','#',&Conditions::oil_crash,HOLDS(((f.flags&0x1000000)!=0)==n)},
    {'[',']',&Conditions::tuning_course,HOLDS(f.tuning_course==n)},
    {'(',')',&Conditions::colour,HOLDS(f.colour==n)},
    {'@','!',&Conditions::cleared,HOLDS(course_cleared(f.records,n))},
    {'{','}',&Conditions::cleared,HOLDS(!course_cleared(f.records,n))},
    {'/','|',&Conditions::top_level,HOLDS(f.bunta_level[n]>14)},
    {'+','-',&Conditions::below_top,HOLDS(f.bunta_level[n]<=14)},
    {'Q','q',&Conditions::at_least_beaten,HOLDS(rivals_beaten(f.records)>=n)},
    {'Z','z',&Conditions::exactly_beaten,HOLDS(rivals_beaten(f.records)==n)},
};
#undef HOLDS
}   // namespace

int run_script(DialogueState& d,const char* const* rows,const DialogueFacts& facts,DialogueBox& box,ScriptRun mode){
    bool stop=false,line_started=false;
    const auto start_line=[&]{if(!line_started){line_started=true;box.start_line(d.speaker);}};
    const auto skip_to=[&](char mark){while(rows[d.row][0]!=mark)++d.row;};
    for(;;){
        const char* row=rows[d.row];
        const bool only_letter=std::strlen(row)==1;
        const auto number=[&]{return std::atoi(row+2);};

        const Condition* condition=nullptr;
        for(const Condition& c:kConditions)if(c.open==row[0])condition=&c;
        if(condition){
            std::int32_t& group=d.on.*condition->group;
            if(only_letter){
                if(!group)skip_to(condition->close);
                group=0;stop=true;
            }else if(condition->holds(d,facts,number())){
                group=1;
                if(row[0]=='Q'||row[0]=='Z')stop=true;
            }
        }else switch(row[0]){
        case 'C':
            d.speaker=number();
            for(auto& picture:d.showing)picture=0;
            box.new_speaker(d.speaker);
            line_started=true;stop=true;break;
        case 'P':
            if(!only_letter){
                d.picture=number();
                if(mode==ScriptRun::FindFirstPicture)return d.picture;
            }else if(d.picture_changed==1)d.next_picture=1;
            d.picture_changed=1;stop=true;break;
        case 'K':d.showing[number()]=0;box.empty_text();box.empty_name();break;
        case 'R':d.letters_first=box.letters();d.may_move=1;break;
        case 'W':{const int updates=number();box.stay(updates?updates:box.letters()*4+40);break;}
        case 'D':box.normal_size();d.letter_size=1;break;
        case 'N':stop=true;break;
        case 'E':d.ended=1;stop=true;break;
        case 'M':start_line();box.car_name(d.player_car);break;
        case 'U':
            start_line();
            if(!(facts.flags&3))box.no_player_name();
            else if(facts.name_length>0)box.player_name();
            break;
        case '_':box.jump_count(facts.last_race.jumps);break;
        case 'X':if(only_letter)d.on.car=1;else if(d.player_car==number())d.on.car=0;break;
        case 'J':{const bool wanted=number()!=0;if(wanted!=(facts.last_race.jumps!=0))skip_to('j');break;}
        default:
            if(!std::strchr("!#)->]abfghijloqstvyz|}",row[0])||!row[0]){start_line();box.text(d.row);}
        }
        if(mode==ScriptRun::FindFirstPicture){if(d.ended)return -1;}
        else if(stop){++d.row;return 0;}
        ++d.row;
    }
}
}   // namespace idas3
