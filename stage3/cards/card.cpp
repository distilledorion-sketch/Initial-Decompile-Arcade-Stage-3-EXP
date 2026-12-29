#include "card.h"
#include <algorithm>
#include <iterator>

namespace idas3 {
namespace {

constexpr int kTopLevels=8;                                 // courses in the Bunta challenge
constexpr int kRival28=28,kRival29=29,kBunta=30;             // the rivals outside the normal ladder of 28

void set_flag(PlayerData& p,std::uint32_t flag,bool on){p.flags=on?p.flags|flag:p.flags&~flag;}
int wins(const PlayerData& p,int rival){return p.rivals[rival]>>4;}
int losses(const PlayerData& p,int rival){return p.rivals[rival]&15;}
bool cleared(const PlayerData& p,int course){return course_cleared(RivalRecords{const_cast<std::uint8_t*>(p.rivals)},course);}

// The original uses the same routine as after a won race. What else that does is overwritten further down.
void add_win(PlayerData& p,int rival){if(wins(p,rival)<15)p.rivals[rival]=static_cast<std::uint8_t>(p.rivals[rival]+16);}
void add_loss(PlayerData& p,int rival){if(losses(p,rival)<15)++p.rivals[rival];}
}   // namespace

// ---- Writing ------------------------------------------------------------------------------------------------------------------------

void write_card(Card& c,PlayerData& p,const SectionShares& s){
    c.car=p.car;c.colour=p.colour;c.manual=p.manual;c.round=p.round;
    c.ero=(p.flags&kEro)!=0;c.player_number=p.player_number;c.outside_view=(p.flags&kOutsideView)!=0;
    c.points=std::min(p.points,999999999u);
    c.tuning_course=p.parts.course;c.tuning_step=p.parts.step;

    // Only "beaten more than once", "beaten", "lost" and "not met" survive. How often you lost, which slows a rival down, does not.
    std::fill(std::begin(c.rivals),std::end(c.rivals),std::uint8_t{0});
    for(int i=0;i<kStoryRivalCount;++i){
        const int result=wins(p,i)>1?3:wins(p,i)==1?2:losses(p,i)>0?1:0;
        c.rivals[i/4]=static_cast<std::uint8_t>(c.rivals[i/4]|result<<(2*(i%4)));
    }
    for(int i=0;i<5;++i)c.name[i]=static_cast<std::uint8_t>(i<p.name_length?p.name[i]:kBlank);

    c.wins=p.versus.wins;c.losses=p.versus.losses;c.level=p.versus.level;c.run=p.versus.run;
    c.versus_points=p.versus.points;c.best_level=p.versus.best_level;
    c.stars_printed=p.star_rank;                            // the card has one number for both (Sega: "dr_level"): the rank goes onto it, and reading it back sets the rank and the stars printed
    write_times(c,p,s);

    const std::uint8_t* part=p.parts.fitted;
    c.front_spoiler=part[FrontSpoiler];c.bonnet=part[Bonnet];c.mirrors=part[Mirrors];c.side_skirts=part[SideSkirts];
    c.rear_bumper=part[RearBumper];c.rear_wing=part[RearWing];c.muffler=part[Muffler];c.wheels=part[Wheels];
    c.engine=part[Engine];c.sticker=part[Sticker];c.extra_1=part[Extra];c.extra_2=part[Extra]>>1;
    c.retired=(p.flags&kRetired)!=0;c.tuning_done=(p.flags&kTuningDone)!=0;c.maintenance_done=(p.flags&kMaintenanceDone)!=0;
    c.shop_visits=p.parts.visits;c.shop_offer=p.parts.offer;
    c.uses_left=p.uses_left;

    c.course_printed=0;
    for(int i=0;i<9;++i)if(p.course_printed[i])c.course_printed|=1u<<i;
    c.music_set=p.options[kMusicSet];c.music=p.options[kMusic];c.navigator=p.options[kNavigator];c.steering=p.options[kSteering];
    c.time_display=p.options[kTimeDisplay];c.may_give_up=p.options[kMayGiveUp];c.tuning_off=p.options[kTuningOff];
    c.local_version=p.local_version;
    for(int i=0;i<kTopLevels;++i)c.bunta_level=(c.bunta_level&~(15u<<4*i))|(static_cast<std::uint32_t>(p.bunta_level[i])&15)<<4*i;
}

// ---- Reading ------------------------------------------------------------------------------------------------------------------------

void choose_maker(PlayerData& p,int car){
    enum {Toyota,Nissan,Honda,Mitsubishi,Mazda,Subaru,Suzuki};
    struct Maker {int first,cars;};                         // the last four cars were added at the end of the list, so they need a rule of their own
    constexpr Maker kMakers[7]={{0,7},{7,9},{15,4},{19,5},{22,6},{27,3},{30,1}};
    int maker=Toyota;
    if(car==Skyline25GT)maker=Nissan;
    else if(car==EvoV||car==EvoVI)maker=Mitsubishi;
    else if(car==RX8)maker=Mazda;
    else if(car<=Cappuccino)while(maker<Suzuki&&car>=kMakers[maker+1].first)++maker;
    p.maker=maker;p.maker_cars=kMakers[maker].cars;p.maker_first_car=kMakers[maker].first;
}

namespace {
void read_story(PlayerData& p,const Card& c){
    for(int i=0;i<kStoryRivalCount;++i)switch(c.rivals[i/4]>>(2*(i%4))&3){
        case 3:add_win(p,i);add_win(p,i);break;
        case 2:add_win(p,i);break;
        case 1:add_loss(p,i);break;
        default:p.rivals[i]=0;
    }

    constexpr int kLadder[9]={3,3,3,5,3,3,3,4,1};           // without Tsuchisaka's two extra races
    int beaten=0;
    for(int course=0;course<9;++course){
        int count=0;
        while(count<kLadder[course]&&wins(p,kCourseRivals[course].first+count))++count;
        beaten+=count;p.beaten_in_course[course]=count;
    }

    // Everyone beaten, and Bunta has been raced: the story starts again from the first rival, up to seven times.
    int courses=0;for(int course=0;course<9;++course)courses+=cleared(p,course);
    if(courses==9&&(wins(p,kBunta)||losses(p,kBunta))){
        std::fill(std::begin(p.rivals),std::end(p.rivals),std::uint8_t{0});
        if(p.round<7)++p.round;
    }
    if(p.round>0){p.flags|=kAllRivalsBeaten|kBeatRival28|kBeatRival29;return;}          // the extra races stay open
    if(beaten==28){p.flags|=kAllRivalsBeaten;p.beaten_in_course[7]=6;}
    if(wins(p,kRival28)>0){p.flags|=kBeatRival28;p.beaten_in_course[7]=5;}
    if(wins(p,kRival29)>0){p.flags|=kBeatRival29;p.beaten_in_course[3]=5;}
}

void read_name(PlayerData& p,const std::uint8_t (&letters)[5]){
    int code[5],length=5;
    for(int i=0;i<5;++i)code[i]=letters[i]>221?kBlank:letters[i];
    while(length&&code[length-1]==kBlank)--length;
    p.name_length=length;
    std::copy(code,code+length,p.name);
}
}   // namespace

void read_card(PlayerData& p,Card& c,const SectionShares& s,const CabinetTimes& cabinet){
    choose_maker(p,c.car);
    p.car=c.car;p.colour=c.colour;p.manual=c.manual;
    p.round=std::min<int>(c.round,7);p.points=c.points;
    p.parts.course=c.tuning_course;p.parts.step=c.tuning_step;
    read_story(p,c);
    read_name(p,c.name);

    p.versus.wins=c.wins;p.versus.losses=c.losses;p.versus.level=c.level;p.versus.run=c.run;
    p.versus.points=c.versus_points;p.versus.best_level=c.best_level;
    p.star_rank=c.stars_printed;
    read_times(p,c,s);

    std::uint8_t* part=p.parts.fitted;
    part[FrontSpoiler]=c.front_spoiler;part[Bonnet]=c.bonnet;part[Mirrors]=c.mirrors;part[SideSkirts]=c.side_skirts;
    part[RearBumper]=c.rear_bumper;part[RearWing]=c.rear_wing;part[Muffler]=c.muffler;part[Wheels]=c.wheels;
    part[Engine]=c.engine;part[Sticker]=c.sticker;part[Extra]=static_cast<std::uint8_t>(c.extra_1|c.extra_2<<1);
    set_flag(p,kRetired,c.retired);set_flag(p,kTuningDone,c.tuning_done);set_flag(p,kMaintenanceDone,c.maintenance_done);
    p.parts.visits=c.shop_visits;p.parts.offer=c.shop_offer;
    p.uses_left=c.uses_left;

    for(int i=0;i<9;++i)if(c.course_printed&1u<<i)p.course_printed[i]=1;
    if(c.ero)p.flags|=kEro;
    p.player_number=c.player_number;set_flag(p,kOutsideView,c.outside_view);

    p.highest_bunta_level=0;
    for(int i=0;i<kTopLevels;++i){
        p.bunta_level[i]=c.bunta_level>>4*i&15;
        p.highest_bunta_level=std::max(p.highest_bunta_level,p.bunta_level[i]);
    }
    p.stars_printed=p.star_rank;
    p.options[kMusicSet]=c.music_set;p.options[kMusic]=c.music;p.options[kNavigator]=c.navigator;p.options[kSteering]=c.steering;
    p.options[kTimeDisplay]=c.time_display;p.options[kMayGiveUp]=c.may_give_up;p.options[kTuningOff]=c.tuning_off;
    restore_section_times(p,cabinet);
    p.local_version=std::max<int>(c.local_version,1);
}
}   // namespace idas3
