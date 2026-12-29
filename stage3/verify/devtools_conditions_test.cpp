// needs: devtools/conditions.cpp
// The three pages of choices in front of the Bunta test, the rival scene test and Equip Car, column by column.
//   devtools_conditions_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../devtools/conditions.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kScreen=0x0d010000,kTable=0x0d010100,kLeave=0x0c0ff000,kKeys=0x0c92ece0,kBunta=0x0c33ffd4,kBuntaOut=0x0caaf4c0,kRival=0x0c31f7b4,kMarks=0x0c31f854,kReady=0x0ca9c3b4,kUpgrade=0x0c31ffdc,kPlayer=0x0c31c99c,kFlags=0x0c31ce38,kScene=0x0c2f4b74;
constexpr u32 kCourses=0x0c0dda80,kEngines=0x0c0ddaa0,kColours=0x0c133b00,kMostEngine=0x0c0ddba0,kProfile=0x0c133ca0,kGroupDone=0x0c134200,kWon=0x0c1343a0,kLost=0x0c134480,kNewParts=0x0c133800,kPages=0x0c0ff100,kChange=0x0c0ff200,kList=0x0d011000,kPage=0x0d011100;
Harness t;Memory& m=t.m;CallLog calls{t.cpu};int courses,colours,engines;
struct Bunta final:BuntaConditionHelp{
    void publish(const BuntaConditions& c,int level)override{m.w32(kPlayer+4,u32(c.course));publish_level(c.course,level);m.w8(0x0c31ce48,u32(c.hits));m.w32(kPlayer+16,u32(c.car));}
    void publish_level(int course,int level)override{m.w32(0x0c31cdd4+4*u32(course),u32(level));}void begin()override{calls.made(kLeave,kScreen);}
};
struct Rival final:RivalConditionHelp{
    int tuning_courses(int car)override{calls.made(kCourses,car);return courses;}int colours(int car)override{calls.made(kColours,car,0);return ::colours;}int engines(int car,int course)override{calls.made(kEngines,car,course);return ::engines;}
    void forget_rivals()override{std::memset(m.at(0x0c31ca10,1),0,31);}
    void publish(const RivalConditions& c,bool first)override{
        m.w8(0x0c31ce48,u32(c.hits));calls.made(kProfile,c.rival);m.w32(kPlayer+16,u32(c.car));m.w8(0x0c31ca34,u32(c.tuning_course));m.w32(kPlayer+64,u32(c.colour));u32 f=m.r32(kFlags)&~0x03000000u;if(!c.oil_spin)f|=0x01000000;if(!c.blind_attack)f|=0x02000000;m.w32(kFlags,f);
        m.w8(0x0c31ce47,(c.jump!=0)!=first);if(!first)m.w32(kScene,u32(c.scene));}
    void publish_details(int engine,int gap)override{m.w8(0x0c31ca40,u32(engine));m.w8(0x0c31ce46,u32(gap));}void count_victory(int r)override{calls.made(kWon,r);}void count_defeat(int r)override{calls.made(kLost,r);}void begin()override{calls.made(kLeave,kScreen);}
};
struct Upgrade final:UpgradeConditionHelp{
    int tuning_courses(int car)override{calls.made(kCourses,car);return courses;}int colours(int car)override{calls.made(kColours,car,0);return ::colours;}int steps(int car,int course)override{calls.made(kEngines,car,course);return ::engines;}int engines(int car)override{calls.made(kMostEngine,car);return ::engines+6;}
    void publish(const UpgradeConditions& c)override{calls.made(kNewParts);m.w32(kPlayer+72,m.r32(kPlayer+72)+1000000);m.w32(kFlags,m.r32(kFlags)|2);m.w32(kPlayer+16,u32(c.car));m.w8(0x0c31ca34,u32(c.tuning_course));m.w32(kPlayer+64,u32(c.colour));m.w8(0x0c31ca35,u32(c.step));m.w8(0x0c31ca40,u32(c.engine));}
    void two_visits()override{m.w8(0x0c31ca37,2);}void begin()override{calls.made(kLeave,kScreen);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_conditions_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kBunta,44,"Bunta's page"},{kBuntaOut,40,"Bunta's choice"},{kRival,64,"rival's page"},{kMarks,248,"marks"},{kReady,4,"ready"},{kUpgrade,36,"upgrades"},{kPlayer,0x4b0,"player"},{kScene,4,"scene"}};t.prepare();
    m.w32(kScreen+12,kTable);m.w32(kTable+44,kLeave);calls.replace({kLeave,kMostEngine,kCourses,kProfile,kWon,kLost},1);calls.replace({kColours,kEngines},2);calls.replace({0x0c075ea0,0x0c1fa9e0,kGroupDone},-1);calls.replace(kNewParts,0);
    auto& bunta=overlay<BuntaConditions>(m,kBunta);auto& bunta_out=overlay<BuntaConditionResults>(m,kBuntaOut);auto& rival=overlay<RivalConditions>(m,kRival);auto& marks=overlay<RivalMarks>(m,kMarks);auto& ready=overlay<s32>(m,kReady);auto& upgrade=overlay<UpgradeConditions>(m,kUpgrade);Bunta bh;Rival rh;Upgrade uh;
    m.w32(kTable+48,0);m.w32(kTable+52,kPages);m.w32(kTable+56,0);m.w32(kTable+60,kChange);calls.replace(kPages,1);calls.replace(kChange,2);for(u32 a:{0x0c1faae0u,0x0c059f80u})c.stubs.push_back({a,0});c.watches.push_back({kChange,[](Cpu& r){m.w32(kPage+16,r.r[5]);}});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<0x4b0;o+=4)m.w32(kPlayer+o,t.rng());for(u32 o=0;o<44;o+=4)m.w32(kBunta+o,t.rng());for(u32 o=0;o<64;o+=4)m.w32(kRival+o,t.rng());for(u32 k=0;k<62;++k)m.w32(kMarks+4*k,t.chance(15)?0xffffffffu:1u);
        courses=t.integer(1,5);colours=t.integer(1,8);engines=t.integer(1,9);calls.returns(kCourses,u32(courses));calls.returns(kColours,u32(colours));calls.returns(kEngines,u32(engines));calls.returns(kMostEngine,u32(engines));
        Desk d{};d.first.held=t.chance(70)?t.pick({kUp,kDown}):0;d.first.pressed=t.chance(60)?t.pick({kStart,kShot1,kShot2,kShot3,kShot4}):0;if(t.chance(5)){d.first.held=u16(t.rng());d.first.pressed=u16(t.rng());}m.w16(kKeys,d.first.held);m.w16(kKeys+32,d.first.pressed);
        const s32 held=t.chance(50)?t.pick({0,1,-1}):t.integer(-40,40),changed=t.integer(0,1),given=t.chance(15);const int what=t.integer(0,5);
        const auto same=[&](const char* name,u32 routine,const std::function<void()>& mine){return t.compare(name,i,[&]{c.r[4]=kScreen;c.call(routine,kStack);return 0u;},[&]{mine();return 0u;})&&calls.same(name,i);};bool ok=true;
        if(what<=1){
            bunta.column=t.integer(0,5);bunta.car=t.integer(0,34);bunta.course=t.integer(0,7);bunta.hits=t.integer(0,9);bunta.changed=changed;bunta.held=held;bunta.given=given;bunta.situation=t.integer(0,2);bunta_out.ready=t.chance(90);bunta_out.situation=t.integer(0,2);for(s32& l:bunta_out.levels)l=t.integer(0,15);
            ok=t.chance(3)?same("open Bunta's page",0x0c1b2fc0,[&]{open_bunta_conditions(bunta,bunta_out);}):same("Bunta's page",0x0c1b3000,[&]{update_bunta_conditions(bunta,bunta_out,d,bh);});
        }else if(what<=3){
            rival={t.integer(0,12),t.integer(0,30),held,changed,given,t.integer(0,34),t.integer(0,4),t.integer(0,8),t.integer(0,7),t.integer(0,1),t.integer(0,23),t.integer(0,13),t.integer(0,1),t.integer(0,1),t.integer(0,1),t.integer(0,1)};ready=t.chance(90);if(t.chance(30))rival.column=0;
            ok=t.chance(3)?same("open the rival's page",0x0c154f80,[&]{open_rival_conditions(rival,ready);}):same("rival's page",0x0c154fc0,[&]{update_rival_conditions(rival,marks,ready,d,rh);});
        }else{
            upgrade={t.integer(0,6),given,t.integer(0,34),t.integer(0,4),t.integer(0,7),t.integer(0,8),t.integer(0,14),changed,held};
            ok=t.chance(3)?same("open upgrades",0x0c16af60,[&]{open_upgrade_conditions(upgrade,int(m.r8(0x0c31ca40)));}):same("upgrades",0x0c16afa0,[&]{update_upgrade_conditions(upgrade,d,uh);});
        }
        if(!ok)return 1;
        // Which page follows
        const int test=t.integer(0,2),page=t.integer(0,5),situation=t.chance(60)?0:t.integer(1,2);const bool over=t.chance(70);constexpr u32 kFollows[3]={0x0c154ca0,0x0c1b2d20,0x0c16abe0};
        m.w32(kScreen+32,kList);m.w32(kScreen+36,kPage);m.w32(kScreen+68,kPage);m.w32(kPage+16,u32(page));m.w8(kPage+28,over);bunta_out.situation=situation;rival.scene=0;bunta.course=t.integer(0,7);c.r[4]=kScreen;c.call(kFollows[test],kStack);++t.compared;
        for(std::size_t k=0;k<calls.original.size();)if(calls.original[k][0]==kPages||calls.original[k][0]==kChange)++k;else calls.original.erase(calls.original.begin()+long(k));    // coming back to the first page also picks another car or opponent at random
        calls.made(kPages,kScreen);if(over)calls.made(kChange,kScreen,test==0?after_rival_page(page):test==1?after_bunta_page(page,situation):after_upgrade_page(page));if(!calls.same("next page",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of three pages",(unsigned long long)cases);t.report(0x0c154f80,0x0c1b3600,summary,start);
}
