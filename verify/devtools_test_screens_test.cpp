// needs: devtools/test_screens.cpp
// Seven test screens of the developer menu: what they do in each update with the buttons and sliders. Racing, sound and pictures behind them are replaced.
//   devtools_test_screens_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../devtools/test_screens.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kScreen=0x0d010000,kThing=0x0d011000,kPart=0x0d012000,kOther=0x0d012800,kTables=0x0d013000,kNew=0x0d014000,kKeys=0x0c92ece0,kSliders=0x0c92f0e0,kSetup=0x0c31c99c,kParts=0x0c31ca30,kRecordingList=0x0c31f250,kTuneList=0x0c31df04,kTuneNow=0x0c31de08;
constexpr u32 kCode=0x0c0ff000,kBegin=kCode,kStep=kCode+16,kNext=kCode+32,kPicture=kCode+48,kAll=kCode+64;
constexpr u32 kPrint=0x0c1faae0,kReset=0x0c059f80,kRace=0x0c05d240,kBanks=0x0c1416a0,kVolume=0x0c141e40,kPickTune=0x0c141ec0,kPlayTune=0x0c142fc0,kStopTune=0x0c143140,kTuneVolume=0x0c143100,kPick=0x0c141cc0,kPlay=0x0c141d40,kStop=0x0c141d80,
    kLoad=0x0c0c3e20,kMake=0x0c0c4260,kEngine=0x0c0c4360,kTurbo=0x0c0c4340,kDrop=0x0c1ed200,kFree=0x0c021aa0,kProgress=0x0c0ac320,kFrame=0x0c157640,kAgain=0x0c157540,kCopyCar=0x0c157580,kSample=0x0c0d6da0,kRemember=0x0c0d6920,kBlendNow=0x0c0d6bc0,kBlend=0x0c0d6ea0,kExpose=0x0c0d6e40,kPage=0x0c0d76a0,kGrab=0x0c0d7700,
    kHurry=0x0c0fad20,kSaid=0x0c0faa80,kEnd=0x0c0faaa0,kFade=0x0c1431e0,kWins=0x0c134500,kLosses=0x0c134520,kFolders=0x0c056260;
Harness t;Memory& m=t.m;CallLog calls{t.cpu};int wrapped=0,blend=0;
struct Engine final:EngineTestHelp{
    void show_cars(int chosen)override{for(int i=0;i<35;++i)calls.made(kPrint,i==chosen?'>':' ');}
    void start_race(bool manual,bool own)override{const auto& e=overlay<EngineTest>(m,kScreen+424);m.w32(0x0c31c9e0,manual);m.w8(0x0c31ca34,u32(e.tuning_course));m.w8(0x0c31ca40,u32(e.engine_level));m.w32(0x0c31c9ac,u32(e.car));for(u32 a:{0x0c31c9a0u,0x0c31c9a4u,0x0c31c9b8u,0x0c31c9a8u})m.w32(a,0);
        calls.made(kRace,kNew,kScreen+48,2);m.w32(kScreen+52,kThing);calls.made(kReset,0x0c2f4b94);calls.made(kBegin,kThing);calls.made(kBanks,4);if(own)m.w32(kPart+2396,kScreen+60);}
    void update_race()override{m.w32(kOther+104,0x80000000u);calls.made(kStep,kThing);}void set_music(int v)override{calls.made(kVolume,v);}
};
struct Sound final:SoundTestHelp{
    s16& volume_of(bool tune,int n)override{return *reinterpret_cast<s16*>(m.at(tune?kTuneList+80*u32(n)+76:kRecordingList+72*u32(n)+70,2));}
    void play_tune(int n)override{calls.made(kPickTune,n);calls.made(kPlayTune,kNew);}void stop_tune()override{calls.made(kStopTune,kNew);}void set_tune_volume(int v)override{calls.made(kTuneVolume,kNew,v);}
    void play_recording(int n)override{calls.made(kPick,n);}void start_recording()override{calls.made(kPlay);}void stop_recording()override{calls.made(kStop);}void set_recording_volume(int v)override{calls.made(kVolume,v);}
};
struct EngineSound final:EngineSoundHelp{
    void load(int car)override{calls.made(kLoad,car,2,1,0);calls.made(kMake,kNew);m.w32(kScreen+24,kNew);}
    void play(const EngineSoundInput& in)override{m.w32(kThing,64);m.w32(kPart,u32(in.volume[0]));m.w32(kPart+28,u32(in.volume[1]));calls.made(kEngine,kThing,in.gear,as_bits(in.rpm),0x3f800000);calls.made(kTurbo,in.turbo[0],in.turbo[1]);}
    void unload()override{calls.made(kDrop,1);calls.made(kDrop,2);calls.made(kFree,kThing);}void set_music(int v)override{calls.made(kVolume,v);}
};
struct Run final:TestRunHelp{
    void set_progress()override{calls.made(kProgress,kNew,m.r32(kOther+92));m.w32(kOther+104,0x80000000u);}
    void play()override{calls.made(kFrame,kPart);if(wrapped)calls.made(kAgain,kPart);calls.made(kCopyCar,kPart,kScreen+60,0);calls.made(kCopyCar,kPart,kScreen+228,1);calls.made(kStep,kThing);}
    void follow_with_camera()override{calls.made(kSample,0x5555);}void remember_cars()override{calls.made(kRemember,0x5555);}void start_blending()override{calls.made(kBlendNow,0x5555);}int blend()override{calls.made(kBlend,0x5555);return ::blend;}
    void next_exposure()override{calls.made(kExpose,0x5555);}void show_page()override{calls.made(kPage,0x5555);}void grab_screen()override{calls.made(kGrab,0x5555);}
};
struct Talk final:TalkHelp{bool said=false,over=false;
    void hurry()override{calls.made(kHurry,kThing);}void update()override{calls.made(kStep,kThing);}bool said_everything()override{calls.made(kSaid,kThing);return said;}void end_talk()override{calls.made(kEnd,kThing);calls.made(kFade,kNew);}bool gone()override{return over;}void next_screen()override{calls.made(kNext,kScreen);}
};
void method(u32 table,int slot,u32 routine){m.w32(table+u32(slot),0);m.w32(table+u32(slot)+4,routine);}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_test_screens_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kScreen,872,"screen"},{kSetup,0x60,"setup"},{kParts,0x20,"parts"},{kRecordingList,72*18,"recordings"},{kTuneList,80*39,"tunes"},{kThing,4,"loudness"},{kPart,32,"volumes"},{kPart+2396,4,"own look"},{kOther+104,4,"mark"}};t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{0x0c2f4b74,4,"scene"}};t.prepare();
    calls.replace({kReset,kBanks,kVolume,kPickTune,kPlayTune,kStopTune,kPick,kBegin,kStep,kNext,kMake,kDrop,kFree,kFrame,kAgain,kSample,kRemember,kBlendNow,kBlend,kExpose,kPage,kGrab,kHurry,kSaid,kEnd,kFade},1);calls.replace({kRace,kCopyCar},3);calls.returns(kRace,kThing);calls.replace(kTurbo,2);calls.replace(kLoad,4);calls.replace({kPlay,kStop},0);
    calls.replace({kPrint,kTuneVolume,kEngine,kProgress,0x0c1fa9e0,0x0c021ee0,0x0c0c41e0,0x0c021a60,kPicture,kAll,kFolders,0x0c0241e0,0x0c056400,0x0c0f8340,0x0c0f8780},-1);calls.replace({kWins,kLosses},-1);calls.returns(0x0c021ee0,kNew);calls.returns(0x0c021a60,kNew);c.stubs.push_back({0x0c021960,kNew});
    c.watches.push_back({kPrint,[&](Cpu& r){if(r.r[4]==0x0c2aab20)calls.original.push_back({kPrint,r.r[5]});}});c.watches.push_back({kTuneVolume,[&](Cpu& r){calls.original.push_back({kTuneVolume,r.r[4],r.r[5]});}});c.watches.push_back({kEngine,[&](Cpu& r){calls.original.push_back({kEngine,r.r[4],r.r[5],r.fr[4],r.fr[5]});}});c.watches.push_back({kProgress,[&](Cpu& r){calls.original.push_back({kProgress,r.r[4],r.fr[4]});}});
    m.w32(kThing+12,kTables);method(kTables,16,kBegin);method(kTables,24,kStep);m.w32(kScreen+12,kTables+0x100);method(kTables+0x100,40,kNext);method(kTables+0x200,40,kPicture);method(kTables+0x200,48,kAll);
    Engine engine;Sound sound;EngineSound engine_sound;Run run;Talk talk;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=16;o<872;o+=4)m.w32(kScreen+o,t.rng());for(u32 k=0;k<8;++k)m.w16(kSliders+2*k,t.rng()&0xffff);m.w32(kTuneNow,kNew);m.w32(kThing+1048,kPart);m.w32(kThing+1404,kOther);m.w32(kThing+8,kPart);m.wf(kOther+92,t.real(0,1));
        Desk d{};for(DeskPanel* p:{&d.first,&d.second}){p->held=t.chance(30)?u16(1<<t.integer(0,15)):0;p->pressed=t.chance(60)?u16(1<<t.integer(0,7)):0;if(t.chance(5))p->pressed=u16(t.rng());}m.w16(kKeys,d.first.held);m.w16(kKeys+32,d.first.pressed);m.w16(kKeys+64,d.second.held);m.w16(kKeys+96,d.second.pressed);
        std::uint16_t sliders[8];for(u32 k=0;k<8;++k)sliders[k]=u16(m.r16(kSliders+2*k));wrapped=t.chance(20)?t.integer(1,2):0;blend=t.integer(0,2);calls.returns(kFrame,u32(wrapped));calls.returns(kBlend,u32(blend));
        const int what=t.integer(0,6);const char* const names[]={"engine test","sound test","engine sound","test run","pictures","talk","which scene"};const auto same=[&](u32 routine,const std::function<void()>& mine){return t.compare(names[what],i,[&]{c.r[4]=kScreen;c.call(routine,kStack);return 0u;},[&]{mine();return 0u;})&&calls.same(names[what],i);};
        bool ok=true;
        if(what==0){auto& e=overlay<EngineTest>(m,kScreen+424);e={t.integer(0,5),t.integer(0,5),t.chance(30)?t.pick({0,34}):t.integer(0,34),t.pick({0,0,0,1,2,3})};if(e.step>1)m.w32(kScreen+52,kThing);ok=same(0x0c1bcb80,[&]{update_engine_test(e,d,sliders[3],engine);});}
        else if(what==1){auto& s=overlay<SoundTest>(m,kScreen+24);s.tunes=t.integer(0,1);s.tune=t.chance(30)?t.pick({0,38}):t.integer(0,38);s.recording=t.chance(30)?t.pick({0,17}):t.integer(0,17);s.tune_volume=t.chance(30)?t.pick({0,127}):t.integer(0,127);s.recording_volume=t.chance(30)?t.pick({0,127}):t.integer(0,127);s.just_changed=u8(t.integer(0,1));ok=same(0x0c1522a0,[&]{update_sound_test(s,d,sound);});}
        else if(what==2){auto& s=overlay<EngineSoundTest>(m,kScreen+28);s={t.integer(0,3),t.chance(20)?21:t.integer(0,21)};m.w32(kScreen+24,s.step?kThing:0);const auto in=read_sliders(sliders,int(m.r32(0x0c26eb34+24*u32(s.car))));ok=same(0x0c1531e0,[&]{update_engine_sound_test(s,d,in,engine_sound);});}
        else if(what==3){m.w32(kScreen+52,kThing);m.w32(kScreen+404,kPart);m.w32(kScreen+408,0x5555);m.w32(kScreen+420,u32(t.integer(0,4)));m.w32(kThing+1040,kNew);ok=same(0x0c14f9c0,[&]{update_test_run(overlay<s32>(m,kScreen+420),d,run);});}
        else if(what==4){
            auto& b=overlay<PictureBrowser>(m,kScreen+568);b={{t.integer(1,6),t.integer(1,6)},0,t.integer(0,1),t.integer(0,2)};b.item=t.integer(0,b.count[b.list]-1);const bool open=t.chance(20);d.first.pressed=d.first.held=0;m.w16(kKeys,0);m.w16(kKeys+32,0);m.w32(kScreen+36,open);m.w32(kScreen+620,1);m.w32(kScreen+624,kNew);m.w32(kScreen+628,t.chance(50)?kNew:0);m.w32(kNew,kTables+0x200);m.w32(kScreen+32,kNew+0x100);
            static bool replaced=false;if(!replaced){replaced=true;for(u32 a:{0x0c1fcc60u,0x0c1fbd60u,0x0c1f65c0u,0x0c1d0880u,0x0c1f7e40u})c.stubs.push_back({a,0});}
            ok=same(0x0c1473c0,[&]{browse_pictures(b,d,open);});
        }else if(what==5){talk.said=t.chance(20);talk.over=t.chance(20);calls.returns(kSaid,talk.said);m.w32(kScreen+80,kThing);m.w32(kThing+20,talk.over?t.rng()|8u:t.rng()&~8u);ok=same(0x0c051ee0,[&]{update_talk_scene(d,talk);});}
        else{const int wins=t.chance(50)?0:t.integer(1,3),losses=t.chance(50)?0:t.integer(1,3);calls.returns(kWins,u32(wins));calls.returns(kLosses,u32(losses));c.r[4]=kScreen;c.call(0x0c051ce0,kStack);calls.original.clear();++t.compared;if(int(m.r32(0x0c2f4b74))!=first_scene(wins,losses)){std::puts("the first scene differs");return 1;}}
        if(!ok)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of seven screens",(unsigned long long)cases);t.report(0x0c146000,0x0c1be000,summary,start);
}
