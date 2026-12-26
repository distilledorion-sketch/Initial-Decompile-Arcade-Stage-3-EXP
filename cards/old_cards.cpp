#include "old_cards.h"
#include <algorithm>

namespace idas3 {
namespace {

// The first version had 23 cars.
constexpr Car kFirstCars[23]={TruenoAE86,LevinAE86,MR2,MRS,GTR_R32,GTR_R34,SilviaKsS13,SilviaKsS14,SilviaS15,Nissan180SX,Sileighty,CivicEK9,CivicEG6,IntegraDC2,
    S2000,RX7TypeR,RX7FC3S,RoadsterNB,ImprezaVI,ImprezaGDB,EvoIII,EvoIV,EvoVII};
constexpr int kNoLetter=77;

// It also had fewer letters: A to Z, 0 to 9 and one sign.
int letter_from_first(int code){
    constexpr int kA=162,k1=188,k0=197,kSign=210;
    if(code<0||code>=40)return kBlank;
    if(code<26)return kA+code;
    if(code==26)return k0;
    if(code<36)return k1+code-27;
    return code==36?kSign:code==37?kBlank:221;
}

// Two cars had their paint list put in another order.
int new_colour(int car,int colour,bool first_version){
    constexpr int kS15[6]={3,4,5,0,1,2},kIntegra[8]={4,0,1,2,3,3,4,5};
    if(car==SilviaS15)return kS15[colour];
    if(car==IntegraDC2&&first_version)return kIntegra[colour];
    return colour;
}

int length_without(const std::int32_t* letters,int blank){int n=5;while(n&&letters[n-1]==blank)--n;return n;}
void set_flag(PlayerData& p,std::uint32_t flag,bool on){p.flags=on?p.flags|flag:p.flags&~flag;}
}   // namespace

void take_over(PlayerData& p,const FirstCard& c){
    p.car=c.car<23?kFirstCars[c.car]:TruenoAE86;
    choose_maker(p,p.car);
    p.colour=new_colour(p.car,c.colour,true);p.manual=c.manual;
    p.round=0;p.points=c.points;
    // The numbers of the tuning courses, too, changed for two cars. A number that does not exist leaves the course as it was.
    const int course=c.tuning_course;
    if(p.car==Nissan180SX){if(course<2)p.parts.course=static_cast<std::uint8_t>(course+1);}
    else if(p.car==RX7TypeR){if(course<3)p.parts.course=static_cast<std::uint8_t>(course==0?0:course+1);}
    else p.parts.course=static_cast<std::uint8_t>(course);
    p.parts.step=0;

    std::int32_t letters[5];std::uint32_t left=c.name;
    for(auto& letter:letters){letter=static_cast<int>(left%78);left/=78;}
    std::copy(letters,letters+length_without(letters,kNoLetter),p.name);
    for(int i=0;i<5;++i)letters[i]=letter_from_first(p.name[i]);
    p.name_length=length_without(letters,kBlank);
    std::copy(letters,letters+p.name_length,p.name);

    std::fill(p.beaten_in_course,p.beaten_in_course+4,0);
    std::fill(p.rivals,p.rivals+18,std::uint8_t{0});
    for(int id=0;id<8;++id){p.best_time[id]=p.at_night[id]=0;std::fill(p.section_time[id],p.section_time[id]+(id<2?2:3),0);}
    p.best_time[18]=0;                                      // that place held the time for all courses in a row
    std::fill(p.unknown_932+4,p.unknown_932+11,0);
    std::fill(p.parts.fitted,p.parts.fitted+10,std::uint8_t{0});
    p.parts.visits=p.parts.offer=0;
    set_flag(p,kRetired,c.retired);p.flags&=~(kTuningDone|kMaintenanceDone);
    p.uses_left=c.uses_left+kUses;                          // not limited to the 127 that fit on the new card
    std::fill(p.course_printed,p.course_printed+4,std::uint8_t{0});
    if(c.ero)p.flags|=kEro;
    p.player_number=c.player_number;set_flag(p,kOutsideView,c.outside_view);
}

void take_over(PlayerData& p,const SecondCard& c){
    p.car=c.car;choose_maker(p,c.car);
    p.colour=new_colour(c.car,c.colour,false);p.manual=c.manual;
    p.round=0;p.points=c.points;
    p.parts.course=c.tuning_course;p.parts.step=0;

    std::int32_t letters[5];
    for(int i=0;i<5;++i)letters[i]=c.name[i]>221?kBlank:c.name[i];
    p.name_length=length_without(letters,kBlank);
    std::copy(letters,letters+p.name_length,p.name);

    set_flag(p,kRetired,c.retired);
    p.uses_left=std::min<int>((c.uses_left|c.uses_left_64<<6)+kUses,127);
    std::fill(p.course_printed,p.course_printed+6,std::uint8_t{0});
    if(c.ero)p.flags|=kEro;
    p.player_number=c.player_number;set_flag(p,kOutsideView,c.outside_view);
    p.local_version=1;
}
}   // namespace idas3
