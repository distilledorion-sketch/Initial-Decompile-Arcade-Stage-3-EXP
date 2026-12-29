// needs: panels/talk.cpp
// Compares panels/talk.cpp: a rival's talk before and after a race, picture by picture and letter by letter.
//   panels_talk_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/talk_files.h"
using namespace verify;
namespace {
constexpr u32 kFont=0x0d010000,kTalk=0x0d011000,kShown=0x0d012000,kDrivers=0x0d013100,kMore=0x0d013200,kViews=0x0d013300,kScene=0x0d014000,kEffects=0x0d015400,kView=0x0d016000,kViewTable=0x0d016100,kFontTable=0x0d017000,
    kContext=0x0d018000,kPictures=0x0d019000,kName=0x0d01a000,kFlakesAt=0x0c31ac70,kMemory=0x0c31ac68,kRainAt=0x0ca9b564,kHeld=0x0c92ece0,kCourse=0x0c31c9a0,
    kScript=0x0c0f6d40,kBox=0x0c0f5940,kBoxStep=0x0c0f59c0,kReading=0x0c0c6fa0,kEmpty=0x0d0f0300,kOrigin=0x0c0c6ca0,kTalkStep=0x0c0f69e0,kLoad=0x0c0f4bc0,kChoose=0x0c0f4b40,kMove=0x0c0f4b20,
    kPicture=0x0c0f4c40,kRaining=0x0c0f4c60,kText=0x0c0f6880,kSign=0x0c0c6c20,kLetters=0x0c0c68e0,kDrawFont=0x0d0f0310,kBlack=0x0c0c5200,kUnit=0x0c1f9ea0,kAngle=0x0c1f9e60,kSetColour=0x0c1458c0,kViewStep=0x0d0f0320;
struct Numbers final:idas3::RandomUnit{std::vector<float> units;std::size_t at=0;float unit()override{return units[at++%units.size()];}int angle()override{return 0;}};
struct Out final:idas3::TalkOut,idas3::SceneOut,idas3::SceneScreen{
    Drawing& d;CallLog& calls;RecordedSheet effects;idas3::Talk& t;idas3::RivalScene& s;
    int moving=0,shown=0,event=0,box=0;bool reading=false;u32 colour=0,script_picture=0;
    Out(Drawing& drawing,idas3::Talk& talk,idas3::RivalScene& scene):d(drawing),calls(drawing.calls),effects(drawing,kEffects),t(talk),s(scene){}
    void run_script()override{calls.made(kScript,kTalk,0);script(d.t.m);}
    void script(Memory& m){m.w32(kTalk+472,script_picture);m.w8(kTalk+600,script_picture&1);m.w8(kTalk+601,script_picture>>1&1);}
    void put_box_away(int i)override{calls.made(kBox,t.boxes[i],as_bits(3000.0f),as_bits(3000.0f),0,0);calls.made(kBoxStep,t.boxes[i],1);}
    bool box_still_moves(int i)override{calls.made(kBoxStep,t.boxes[i],0);return moving>>i&1;}
    bool still_reading()override{calls.made(kReading,t.text);return reading;}
    int letters_shown()override{return shown;}
    void empty_text()override{calls.made(kEmpty,t.text+8);calls.made(kOrigin,t.text);}
    void empty_name()override{calls.made(kEmpty,t.name+8);}
    idas3::TalkEvent update_talk()override{calls.made(kTalkStep,s.talk);return idas3::TalkEvent(event);}
    int wanted_picture()override{return t.picture;}
    void load_picture()override{calls.made(kLoad,s.pictures);}
    void choose_picture(int n)override{calls.made(kChoose,s.pictures,n);}
    void move_picture()override{calls.made(kMove,s.pictures);}
    void leave()override{d.t.m.w32(kScene+20,8);}
    void picture()override{calls.made(kPicture,s.pictures);}
    void rain(idas3::Spot at)override{effects.show_moved(4,at);}
    void snow(idas3::Spot at,float size)override{
        static const float unused[]={250,200,100,250,100,200,250};            // the original sets another size afterwards, which nothing uses
        effects.set_size(size,size);effects.show_moved(1,at);effects.set_size(unused[flake%7],unused[flake%7]);++flake;
    }
    int flake=0;
    void text()override{calls.made(kText,s.talk);}
    void name_sign(float x,float y)override{calls.made(kEmpty,s.name_font+8);calls.made(kOrigin,s.name_font);calls.made(kSign,s.name_font,as_bits(x),as_bits(y));calls.made(kLetters,s.name_font,kScene+440);calls.made(kDrawFont,s.name_font+8,colour);}
    void frame()override{effects.show(18);effects.show(19);}
    void black(int o)override{calls.made(kBlack,s.black_cover,u32(o)<<24,0);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_talk_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;auto& text=overlay<idas3::TalkText>(m,kFont+52);auto& talk=overlay<idas3::Talk>(m,kTalk);auto& shown=overlay<idas3::ShownPicture>(m,kShown);auto& whole=overlay<idas3::RivalSceneInMemory>(m,kScene);auto& scene=whole.scene;
    auto& memory=overlay<idas3::PictureMemory>(m,kMemory);auto* flakes=reinterpret_cast<idas3::Spot*>(m.at(kFlakesAt,4));
    t.regions={{kFont,360,"text"},{kTalk,604,"talk"},{kShown+16,96,"picture"},{kScene,472,"scene"},{kScene+484,28,"scene"},{kMemory,8,"picture memory"},{kFlakesAt,2400,"snow"}};
    t.scratch.push_back({kRainAt,160,"rain"});t.scratch.push_back({kScene+472,12,"flake"});t.scratch.push_back({kStack,16,"arguments"});t.scratch.push_back({kContext,0x100,"error handling"});t.scratch.push_back({kShown,16,"list"});t.scratch.push_back({0x0c400780,4,"flags"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Out out{d,talk,scene};Numbers random;RecordedSheet drivers{d,kDrivers},more{d,kMore},views{d,kViews};for(u32 a:{kDrivers,kMore,kViews,kEffects})d.sheet(a);
    calls.replace({kScript,kBoxStep},2);calls.replace(kBox,-1);d.on(kBox,[&](Cpu& c){d.note({kBox,c.r[4],c.fr[4],c.fr[5],c.fr[6],c.fr[7]});});calls.replace({kReading,kEmpty,kOrigin,kTalkStep,kLoad,kMove,kPicture,kText},1);
    calls.replace({kChoose,kLetters,kDrawFont},2);calls.replace(kSign,-1);d.on(kSign,[&](Cpu& c){d.note({kSign,c.r[4],c.fr[4],c.fr[5]});});calls.replace(kBlack,3);
    calls.replace({kRaining,kUnit,kAngle,0x0c0b3280u,kSetColour,kViewStep,0x0c1f68a0u,0x0c1f6950u,0x0c1f6610u,0x0c021d00u},-1);calls.replace(0x0c221fc0,-1,kContext);
    d.on(kScript,[&](Cpu&){out.script(m);});d.on(kBoxStep,[&](Cpu& c){if(c.r[5]==0)calls.returns(kBoxStep,u32(out.moving>>out.box++&1));});d.on(kUnit,[&](Cpu& c){c.fr[0]=as_bits(random.unit());});
    m.w16(kFontTable+40,8);m.w32(kFontTable+44,kEmpty);m.w16(kFontTable+16,8);m.w32(kFontTable+20,kDrawFont);for(u32 a:{kName,kName+0x100,kName+0x200})m.w32(a,kFontTable);
    m.w16(kViewTable+48,8);m.w32(kViewTable+52,kViewStep);m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,30);bool same=true;const char* what="";random.units.clear();for(int k=0;k<20;++k)random.units.push_back(t.real(0,1));random.at=0;
        const auto original=[&](u32 routine){random.at=0;return t.cpu.call(routine,kStack);};
        for(u32 k=0;k<604;k+=4)m.w32(kTalk+k,u32(t.integer(0,3)));
        for(u32 k=0;k<10;++k){talk.boxes[k]=kPictures+16*k;talk.showing[k]=t.chance(20);}talk.text=kName;talk.name=kName+0x100;
        if(which<6){
            text.letters=t.integer(0,8);text.shown=t.integer(0,8);text.updates_per_letter=t.integer(0,12);text.updates=t.integer(0,14);text.pauses=t.integer(0,3);text.pause=t.integer(0,3);
            for(int k=0;k<4;++k){text.pause_after[k]=t.integer(0,8);text.pause_for[k]=t.integer(0,20);}const bool held=t.chance(30);m.w8(kHeld,held?0x10:0x80);calls.allow(kReading,true);
            same=t.compare(what="reading",i,[&]{r[4]=kFont;return original(kReading);},[&]{return u32(idas3::still_reading(text,held));});calls.allow(kReading,false);calls.original.clear();
        }else if(which<14){
            talk.phase=t.integer(0,4);talk.updates=t.chance(50)?t.integer(0,130):t.pick({59,60,61,119,120,121});talk.ended=u8(t.integer(0,1));talk.letters_first=t.integer(0,5);talk.name_sign=t.integer(0,2);
            out.moving=t.chance(50)?0:t.integer(0,1023);out.box=0;out.shown=t.integer(0,5);m.w32(kName+96,u32(out.shown));out.reading=t.chance(30);calls.returns(kReading,out.reading);calls.returns(kBoxStep,0);out.script_picture=u32(t.integer(0,3));
            calls.allow(kTalkStep,true);same=t.compare(what="talk",i,[&]{r[4]=kTalk;return original(kTalkStep);},[&]{return u32(idas3::update_talk(talk,out));});calls.allow(kTalkStep,false);
        }else if(which<20){                                 // a picture out of the game's own lists, or a made-up movement
            const bool made_up=t.chance(70);u32 page;int speaker=t.integer(0,31),number=0;const int kind=t.integer(0,3)*4+t.integer(0,3);
            const s32 count=s32(m.r32(0x0c31a00c+8*u32(speaker)));number=t.integer(0,count-1);page=m.r32(0x0c31a008+8*u32(speaker))+44*u32(number);auto& p=overlay<idas3::TalkPicture>(m,page);const auto saved=p;
            if(made_up){p.movement=idas3::Movement(t.integer(0,5));p.start=t.integer(0,20);p.end=p.start+t.integer(-3,60);for(float* v:{&p.driver_from,&p.driver_to,&p.view_from,&p.view_to})*v=t.real(-400,400);if(t.chance(20))p.view=-1;}
            const bool second=t.chance(50),bunta=speaker==31;idas3::PictureLists lists{reinterpret_cast<const s32*>(m.at(m.r32(0x0c31a6a8+4*u32(speaker)),4)),bunta?nullptr:reinterpret_cast<const s32*>(m.at(m.r32(0x0c31aa5c+4*u32(kind)),4)),
                !bunta&&kind%2?m.at(m.r32(0x0c31ab88+4*u32(kind/2)),1):nullptr,kDrivers,speaker==29&&second?kMore:0,kViews};
            m.w32(kContext+4,kContext+32);
            same=t.compare(what="new picture",i,[&]{r[4]=kShown;r[5]=kDrivers;r[6]=second?kMore:0;r[7]=kViews;m.w32(kStack,u32(speaker));m.w32(kStack+4,u32(kind));m.w32(kStack+8,u32(number));original(0x0c0f4d20);return 0u;},[&]{
                idas3::prepare_picture(shown,p,lists,lists.more_drivers&&p.driver>12?more:drivers,views);return 0u;});
            p=saved;calls.original.clear();
        }else if(which<25){
            shown.view=t.integer(0,9);shown.driver=t.integer(0,20);shown.driver_sheet=kDrivers;shown.view_sheet=kViews;const auto spot=[&]{return idas3::Spot{t.chance(80)?t.real(-3.5f,3.5f):t.pick({3.2f,-3.2f}),t.chance(80)?t.real(2,8):t.pick({2.4f,7.2000003f}),t.real(-1,0)};};
            shown.driver_at=spot();shown.view_at=spot();shown.updates=t.integer(0,20);shown.phase=t.integer(0,4);shown.start=t.integer(0,20);shown.end=t.integer(0,20);shown.movement=idas3::Movement(t.integer(0,5));
            shown.driver_step=t.chance(20)?0:t.real(-0.1f,0.1f);shown.view_step=t.chance(20)?0:t.real(-0.1f,0.1f);
            same=t.compare(what="movement",i,[&]{r[4]=kShown;original(0x0c0f53c0);return 0u;},[&]{idas3::update_movement(shown,drivers,views);return 0u;});
        }else{
            for(u32 k=0;k<512;k+=4)m.w32(kScene+k,u32(t.integer(0,9)));scene.black_cover=kPictures+0x200;scene.pictures=kPictures+0x240;scene.name_font=kName+0x200;scene.talk=kTalk;whole.effects=kEffects;whole.drivers=kDrivers;whole.common_methods=kViewTable;
            scene.fade=t.integer(-1,22);scene.phase=t.integer(0,3);scene.name_sign_on=u8(t.integer(0,2));scene.name_x=t.chance(80)?t.real(-3,2):t.pick({0.0f,-2.0f});scene.name_step=t.chance(80)?t.real(0,0.2f):t.pick({0.0f,-0.02f});scene.name_brake=t.real(-3,0);scene.hurry=t.chance(20);
            scene.black=t.chance(70);const u32 colour=u32(t.rng());whole.view_angle=s32(colour);out.colour=colour;
            if(which<28){
                memory={t.integer(-1,3),t.integer(0,3)};out.event=t.integer(0,4);calls.returns(kTalkStep,u32(out.event));whole.unknown_396=0;
                same=t.compare(what="scene",i,[&]{r[4]=kScene;original(0x0c0fad60);return 0u;},[&]{idas3::update_rival_scene(scene,memory,out);return 0u;});
            }else if(which==28)same=t.compare(what="new snow",i,[&]{original(0x0c0fb360);return 0u;},[&]{random.at=0;idas3::scatter_snow(flakes,random);return 0u;});
            else{
                scene.fade=t.integer(0,22);const bool snow=t.chance(20),rain=t.chance(50);m.w32(kCourse,snow?8u:u32(t.integer(0,7)));calls.returns(kRaining,rain);if(snow)for(int k=0;k<200;++k)flakes[k]={t.real(-8,8),t.chance(80)?t.real(-4.6f,3):-4.5f,0.0005f};
                same=t.compare(what="scene drawn",i,[&]{r[4]=kScene;original(0x0c0fb0c0);return 0u;},[&]{random.at=0;out.flake=0;idas3::draw_rival_scene(scene,snow,rain,flakes,random,out);return 0u;});
            }
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu steps of a talk",(unsigned long long)cases);t.report(0x0c0f4b00,0x0c0fb800,summary,start);
}
