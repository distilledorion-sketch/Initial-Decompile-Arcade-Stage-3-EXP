// needs: cards/card.cpp cards/course_times.cpp
// The layout of the two older cards: the program's own leftover routines pack random players, and every field described in cards/old_formats.h must hold what it says.
// Nothing here writes such a card; the packed bytes are only looked at.
//   cards_old_formats_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../cards/old_formats.h"
using namespace verify;
using namespace idas3;
namespace {constexpr u32 kPlayer=0x0c31c99c,kCard=0x0d010000,kLimits=0x0c31ffac;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_old_formats_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);t.prepare();c.stubs={{0x0c055d60,0},{0x0c1aa2e0,0},{0x0c167e20,0}};
    auto& p=overlay<PlayerData>(m,kPlayer);const auto start=std::chrono::steady_clock::now();
    const char* wrong=nullptr;const auto is=[&](const char* what,u64 in_card,u64 expected){if(!wrong&&in_card!=expected){wrong=what;std::printf("%s: in the card %llX, expected %llX\n",what,(unsigned long long)in_card,(unsigned long long)expected);}};
    try{
        c.r[4]=1;c.r[5]=0xffff;c.call(0x0c168280,kStack);is("shortest",m.r32(kLimits),kOldTimes.shortest);is("longest",m.r32(kLimits+4),kOldTimes.longest);is("shortest, all courses",m.r32(kLimits+8),kOldTimesForAll.shortest);is("longest, all courses",m.r32(kLimits+12),kOldTimesForAll.longest);
        for(u64 i=0;i<cases&&!wrong;++i){
            for(u32 o=0;o<sizeof(PlayerData);o+=4)m.w32(kPlayer+o,t.rng());for(u32 o=0;o<196;o+=4)m.w32(kCard+o,t.rng());p.name_length=t.integer(0,5);p.points=t.chance(80)?u32(t.integer(0,999999999)):t.rng();
            for(auto& time:p.best_time)time=t.chance(20)?0:t.integer(500000,1600000);for(auto& n:p.at_night)n=t.integer(0,1);for(auto& s:p.section_time)for(auto& x:s)x=t.integer(0,600000);for(auto& b:p.course_printed)b=u8(t.integer(0,1));
            // The eight variants driven last are taken from the courses the old card knew.
            std::vector<u8> first={0,1,2,3,4,5,6,7,8,9,10,11,18,19,20,21,22,23},rest;std::shuffle(first.begin(),first.end(),t.rng);for(std::size_t k=8;k<first.size();++k)rest.push_back(first[k]);first.resize(8);for(int v=12;v<36;++v)if(v<18||v>23)rest.push_back(u8(v));std::shuffle(rest.begin(),rest.end(),t.rng);
            for(int k=0;k<36;++k)p.recent[k]=k<8?first[std::size_t(k)]:rest[std::size_t(k-8)];
            const PlayerData before=p;const u32 old_points=m.r32(kCard);c.r[4]=kCard;const bool second=t.chance(50);c.call(second?0x0c165e20:0x0c164b80,kStack);t.compared++;const auto flag=[&](u32 f){return u32((before.flags&f)!=0);};
            if(!second){
                const auto& d=overlay<FirstCardData>(m,kCard);u32 name=0,letters[5]={1,78,6084,474552,37015056};for(int k=0;k<5;++k)name+=u32(k<before.name_length?s32(s8(before.name[k])):77)*letters[k];
                is("points",d.points,before.points<=999999999?before.points:old_points);is("name",d.name,name);for(int r=0;r<kFirstRivals;++r)is("rivals",d.rivals[r/4]>>(r%4*2)&3,u32((before.rivals[r]>>4)!=0)|u32((before.rivals[r]&15)!=0)<<1);
                for(int k=0;k<7;++k)is("fitted",d.fitted_0_to_6>>(2*k)&3,before.parts.fitted[k]&3);is("wheels",d.wheels,before.parts.fitted[7]&7);is("engine",d.engine,before.parts.fitted[Engine]&31);is("sticker",d.sticker,before.parts.fitted[Sticker]&3);
                is("retired",d.retired,flag(kRetired));is("tuning done",d.tuning_done,flag(kTuningDone));is("maintenance done",d.maintenance_done,flag(kMaintenanceDone));is("visits",d.shop_visits,before.parts.visits&3);is("offer",d.shop_offer,before.parts.offer&7);
                for(int course=0;course<4;++course)for(int direction=0;direction<2;++direction){const int v=variant_of(course,direction,0);is("best time",u32(d.best_time[course][direction]),u32(before.best_time[v]));is("night",d.at_night>>(2*course+direction)&1,u32(before.at_night[v]));
                    for(int k=0;k<(course?3:2);++k)is("section",u32(d.section_time[course?4+(course-1)*6+direction*3+k:direction*2+k]),u32(before.section_time[v][k]));}
                is("all courses",u32(d.all_courses),u32(before.best_time[18]));is("wins",d.wins,before.versus.wins&0xffff);is("losses",d.losses,before.versus.losses&0xffff);is("level",d.level,before.versus.level&0xffff);
                is("printed",d.course_printed,before.course_printed[0]|before.course_printed[1]*2u|before.course_printed[2]*4u|before.course_printed[3]*8u);is("manual",d.manual,before.manual&1);is("colour",d.colour,before.colour&7);is("round",d.round,before.round&7);is("tuning course",d.tuning_course,before.parts.course&3);is("step",d.tuning_step,before.parts.step&63);is("car",d.car,before.car&31);
                is("ero",d.ero,flag(kEro));is("number",d.player_number,before.player_number&1023);is("view",d.outside_view,flag(kOutsideView));is("uses",d.uses_left,before.uses_left&255);for(int k=0;k<7;++k)is("the seven",u32(d.unknown_164[k]),u32(before.unknown_932[4+k]));
            }else{
                const auto& d=overlay<SecondCardData>(m,kCard);is("points",d.points,std::min(before.points,999999999u));for(int k=0;k<5;++k)is("name",d.name[k],k<before.name_length?before.name[k]&255:220);
                for(int r=0;r<kSecondRivals;++r){const int wins=before.rivals[r]>>4,losses=before.rivals[r]&15;is("rivals",d.rivals[r/4]>>(r%4*2)&3,wins>1?3u:wins==1?2u:losses>0?1u:0u);}
                u32 printed=0;for(int k=0;k<6;++k)printed|=u32(before.course_printed[k]!=0)<<k;is("printed",d.course_printed,printed);is("manual",d.manual,before.manual&1);is("view",d.outside_view,flag(kOutsideView));is("always 0",d.unused_16,0);is("colour",d.colour,before.colour&7);is("tuning course",d.tuning_course,before.parts.course&7);is("step",d.tuning_step,before.parts.step&63);is("number",d.player_number,before.player_number&1023);
                is("car",d.car,before.car&31);is("ero",d.ero,flag(kEro));is("retired",d.retired,flag(kRetired));is("tuning done",d.tuning_done,flag(kTuningDone));is("maintenance done",d.maintenance_done,flag(kMaintenanceDone));is("visits",d.shop_visits,before.parts.visits&3);is("uses",d.uses_left,before.uses_left&63);is("wins",d.wins,before.versus.wins&1023);is("losses",d.losses,before.versus.losses&1023);
                is("level",d.level,before.versus.level&127);is("run",d.run,before.versus.run&127);is("round",d.round,before.round&7);is("music set",d.music_set,before.options[kMusicSet]&3);is("music",d.music,before.options[kMusic]&15);is("navigator",d.navigator,before.options[kNavigator]&3);is("steering",d.steering,before.options[kSteering]&15);is("time display",d.time_display,before.options[kTimeDisplay]&1);is("may give up",d.may_give_up,before.options[kMayGiveUp]&1);is("tuning off",d.tuning_off,before.options[kTuningOff]&1);
                for(int k=0;k<8;++k)is("fitted",d.fitted_0_to_7>>(3*k)&7,before.parts.fitted[k]&7);is("engine",d.engine|d.engine_32<<5,before.parts.fitted[Engine]&63);is("sticker",d.sticker,before.parts.fitted[Sticker]&7);is("extras",d.extras,before.parts.fitted[Extra]&3);
                for(int k=0;k<4;++k)is("Bunta",d.bunta_level>>(5*k)&31,u32(before.bunta_level[k])&31);is("stars",d.stars,before.star_rank&31);is("versus points",d.versus_points,before.versus.points&127);is("best level",d.best_level,before.versus.best_level&31);is("table",d.table,1);is("uses, 64",d.uses_left_64,before.uses_left>>6&1);is("round, 8",d.round_8,before.round>>3&1);is("offer",d.shop_offer,before.parts.offer&31);is("version",d.local_version,before.local_version&15);is("always 0",d.unused_192,0);
                int at=0;const auto bits=[&](int n){u32 v=0;for(;n>0;--n,++at)v=v<<1|(d.times[at/32]>>at%32&1);return v;};
                is("the 8",bits(5),8);for(int k=0;k<8;++k)is("driven last",bits(5),before.recent[k]);
                for(int k=0;k<kSecondVariants;++k){const int v=p.recent[k];is("time",bits(19),old_code(u32(before.best_time[v]),kOldTimes)&0x7ffff);if(v<24)is("night",d.night>>v&1,u32(before.at_night[v]));if(k<8)bits(17*(kSecondSections[v/2%9]-1));}
                is("time for all",bits(22),old_code(u32(before.best_time[18]),kOldTimesForAll));is("the end",u32(at),5+40+24*19+22+[&]{int n=0;for(int k=0;k<8;++k)n+=17*(kSecondSections[p.recent[k]/2%9]-1);return n;}());
            }
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    if(wrong)return 1;
    char summary[120];std::snprintf(summary,sizeof summary,"%llu players on old cards, field by field",(unsigned long long)cases);t.report(0x0c164b80,0x0c168300,summary,start);
}
