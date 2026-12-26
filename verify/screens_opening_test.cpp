// needs: story/opening.cpp
// Compares the first moment of every menu before a race with story/opening.cpp.
//   screens_opening_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../story/opening.h"
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kClock=0x0c31ce34,kSetup=0x0c31c99c,kSession=0x0c31ce18,kParts=0x0c31ca34,kFlags=0x0c31ce38;
constexpr u32 kKeyboard=0x0c09bd80;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_opening_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};
    for(u32 r:{0x0c134760u,0x0c22b2e0u,0x0c0ddaa0u,0x0c0dda80u,0x0c134580u,0x0c1f69d0u})stage.real.push_back({r,r+32});
    for(const auto& r:std::initializer_list<std::pair<u32,u32>>{{0x0c12c800,0x0c12cb80},{0x0c124440,0x0c1249a0},{0x0c129cc0,0x0c12a820},{0x0c1703c0,0x0c170c40},{0x0c126c20,0x0c127920},{0x0c132c20,0x0c132f40},{0x0c1259c0,0x0c125e20},{0x0c114b20,0x0c114ee0}})
        stage.replace_calls(r.first,r.second);
    stage.note(kKeyboard,3);CallLog& calls=stage.calls;
    const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};const auto words=[&](u32 a){return reinterpret_cast<const std::int32_t*>(m.at(a,4));};
    const auto run=[&](u32 entry){return [&t=t,entry]{t.cpu.r[4]=kSelf;t.cpu.call(entry,kStack);return 0u;};};
    const Region clock{kClock,4,"clock"};const std::vector<Region> none;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<1200;o+=4)m.w32(kSelf+o,kObject);
        word(kClock)=t.integer(0,3000);
        // maker
        const int maker=t.integer(0,6);word(kSetup+40)=maker;word(kSession+52)=t.chance(30);word(0x0c31c634)=word(0x0c31c688)=t.integer(-1,5);
        if(!stage.same("maker",i,{{kSelf+440,56,"maker menu"},{0x0c31c634,4,"unknown a"},{0x0c31c688,4,"unknown b"},clock},none,run(0x0c12c800),[&]{
            auto& menu=overlay<idas3::MakerMenu>(m,kSelf+440);menu.unknown_468[3]=0;
            idas3::open_maker_menu(menu,maker,words(0x0c26a72c),{word(kSession+52),word(0x0c31c634),word(0x0c31c688)});return 0u;}))return 1;
        // transmission
        const int manual=t.integer(0,1);word(kSetup+68)=manual;
        if(!stage.same("transmission",i,{{kSelf+452,68,"transmission menu"},clock},none,run(0x0c124440),[&]{
            auto& menu=overlay<idas3::TransmissionMenu>(m,kSelf+452);menu.unknown_480=0;idas3::open_transmission_menu(menu,word(kClock),manual);return 0u;}))return 1;
        // tuning course
        const int car=t.integer(0,34),courses=int(t.cpu.call(0x0c0dda80,kStack,(t.cpu.r[4]=u32(car),1000)));const int course=t.integer(0,std::max(courses-1,0)),changing=t.pick({0,1,2});
        word(kSetup+16)=car;m.w8(kParts,u8(course));m.w8(kSession+44,u8(changing));
        if(!stage.same("tuning course",i,{{kSelf+456,12,"tuning course menu"},{kSelf+472,36,"tuning course menu, end"},{kSelf+636,1,"time is up"},clock},{{kSelf+508,8,"counts of parts"},{kSelf+604,32,"layout"},{kSelf+688,60,"places of the names"}},run(0x0c129cc0),[&]{
            idas3::open_tuning_course_menu(overlay<idas3::TuningCourseMenu>(m,kSelf+456),word(kClock),*m.at(kSelf+636,1),car,course,changing==1,courses,words(0x0c26b790));return 0u;}))return 1;
        // colour
        const int colour=t.integer(0,6);word(kSetup+64)=colour;
        if(!stage.same("colour",i,{{kSelf+460,20,"colour menu"},{kSelf+484,8,"phase"},{kSelf+520,14,"colour menu, end"},clock},none,run(0x0c1703c0),[&]{
            auto& menu=overlay<idas3::ColourMenu>(m,kSelf+456);menu.unknown_488[0]=0;idas3::open_colour_menu(menu,word(kClock),colour);return 0u;}))return 1;
        // name
        const int length=t.integer(0,5);word(kSetup+76)=length;for(u32 k=0;k<5;++k)word(kSetup+44+4*k)=t.integer(0,250);
        if(!stage.same("name",i,{{kSelf+472,48,"letters"},{kSelf+528,4,"count"},{kSelf+572,8,"fades"},{kSelf+584,13,"fades, end"},{kSelf+600,5,"page, time"},clock},{{kSelf+452,8,"cursor"},{kSelf+468,4,"shown key"},{kSelf+476,4,"unknown"}},run(0x0c126c20),[&]{
            idas3::NameEntry n{overlay<idas3::NameEntry::Letter[5]>(m,kSelf+480),word(kSelf+528),word(kSelf+600),word(kSelf+460),word(kSelf+472),word(kSelf+588),*m.at(kSelf+604,1)};
            const int key=idas3::open_name_entry(n,overlay<idas3::NameFades>(m,kSelf+572),word(kClock),words(kSetup+44),length,changing==2);calls.made(kKeyboard,kObject,53,key);return 0u;}))return 1;
        // left over: saving a card after the race
        word(kClock)=t.integer(0,3000);
        if(!stage.same("save",i,{{kSelf+444,12,"save screen"},{kSelf+460,5,"save screen, end"},clock},none,run(0x0c132c20),[&]{idas3::open_save_screen(overlay<idas3::SaveScreen>(m,kSelf+444),word(kClock));return 0u;}))return 1;
        // game mode
        for(u32 k=0;k<36;++k)word(0x0c31ca4c+4*k)=t.chance(1);word(0x0c31cadc)=t.chance(50);const int low=t.pick({0,8,18});for(u32 k=0;k<8;++k)word(0x0c31cdd4+4*k)=t.integer(low,low+12);
        if(!stage.same("mode",i,{{kSelf+444,8,"mode menu"},{kSelf+456,8,"mode menu"},{kSelf+468,4,"phase"},{kSelf+520,24,"mode menu, notices"},{kSelf+564,4,"choice"},{kSelf+572,1,"time is up"},clock},{{kSelf+544,4,"unknown"}},run(0x0c1259c0),[&]{
            auto& menu=overlay<idas3::ModeMenu>(m,kSelf+444);
            word(kSelf+540)=idas3::open_mode_menu(menu,word(kClock),words(0x0c31ca4c),words(0x0c31cdd4));return 0u;}))return 1;
        // course
        const int mode=t.integer(0,2);word(kSetup)=mode;
        if(!stage.same("course",i,{{kSelf+444,16,"course menu"},{kSelf+464,8,"course menu"},{kSelf+492,3,"course menu, end"},clock},{{kSelf+488,4,"unknown"}},run(0x0c114b20),[&]{
            idas3::open_course_menu(overlay<idas3::CourseMenu>(m,kSelf+444),overlay<idas3::CourseMenuStart>(m,kSelf+492),word(kClock),mode);return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu times eight menus opened",(unsigned long long)cases);t.report(0x0c114b20,0x0c170c40,summary,start);
}
