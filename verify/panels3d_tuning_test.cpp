// needs: panels3d/stage.cpp panels3d/tuning.cpp
// Compares the pages for the tuning course and for the name with panels3d/tuning.cpp: every model, its place, size and shade, and the letters' pictures.
//   panels3d_tuning_test <idas3_main_0C020000.bin> [cases] [seed]
#include "menu_stage.h"
#include "../panels3d/tuning.h"
#include "../cars/street_lights.h"
using namespace verify;using idas3::Shade;
namespace {
constexpr u32 kSelf=Stage3d::kSelf,kChosen=0x0d020000,kCorners=0x0d020100,kPackets=0x0d020200,kChannels=0x0d020300,kU=0x0d020340,kV=0x0d020360,kMapping=0x0d020400,kEditor=0x0d020500,kEditorTable=0x0d020600,kPlaces=0x0d020700,
    kFirstPacket=0x0c1d4be0,kNextPacket=0x0c1d4c40,kSetPicture=0x0c0d19a0,kBind=0x0d0f0000,kColour=0x0d0f0010,kResize=0x0c1ba1a0,kLetter=0x02000000,kThrough=0x03000000;
struct NameScreen final:idas3::NameStage{
    Stage3d& s;explicit NameScreen(Stage3d& r):s(r){}
    void start(int v)override{s.start(v);}void show(idas3::MenuModel m,idas3::Placement p,Shade h)override{s.show(m,p,h);}void grey(Shade h,int l)override{s.grey(h,l);}
    void show_glowing(idas3::MenuModel m,idas3::Placement p,int v)override{s.show_glowing(m,p,v);}void show_coloured(idas3::MenuModel m,idas3::Placement p,u32 c)override{s.show_coloured(m,p,c);}
    void show_transparent(idas3::MenuModel m,idas3::Placement p,int o)override{s.calls.readable.push_back(Stage3d::shown(m.set,m.number,kThrough|u32(o),p));}
    static CallLog::Call picture(const idas3::LetterPicture& l){return {kSetPicture,u32(l.model),as_bits(l.left),as_bits(l.right),as_bits(l.left),as_bits(l.right),as_bits(l.top),as_bits(l.top),as_bits(l.bottom),as_bits(l.bottom)};}
    void letter(const idas3::LetterPicture& l,idas3::Placement p)override{s.calls.readable.push_back(picture(l));s.calls.readable.push_back(Stage3d::shown(idas3::kLetters,u32(l.model),kLetter,p));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels3d_tuning_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,520,"page"},{kPlaces,20,"places"}};t.scratch.push_back({kPackets,256,"model"});t.scratch.push_back({kU,16,"picture"});t.scratch.push_back({kV,16,"picture"});t.prepare();
    static Stage3d stage(t);static NameScreen name(stage);const auto start=std::chrono::steady_clock::now();
    // A model with one material and four corners, gone through packet by packet; what is written into it decides its shade.
    u32 model=0,step=0;bool typing=false;stage.calls.replace({kFirstPacket,kNextPacket,kSetPicture,kBind,kColour},-1);
    stage.on(kFirstPacket,[&](Cpu& c){model=c.r[4];step=0;for(u32 o=0;o<256;o+=4)m.w32(kPackets+o,o==12?0x00345678u:0);});
    stage.on(kNextPacket,[&](Cpu& c){
        static const u32 kinds[7]={2,1,3,3,3,3,0x80000000};m.w32(c.r[5],kinds[step]);m.w32(c.r[6],0);
        const u32 packet=kPackets+(kinds[step]==3?32*(step-1):kinds[step]==1?0:32*6);
        if(step==6){
            const u32 a=m.r32(kPackets+32+24),b=m.r32(kPackets+64+24),material=m.r32(kPackets+12);if(m.r32(kPackets+96+24)!=a||m.r32(kPackets+128+24)!=b)throw Fault("unknown corners");
            if(typing){if((material&0xffffff)!=0x345678)throw Fault("the colour changes");stage.shade_of[model]=kThrough|material>>24;}
            else if(a==0xffffffff&&b==a)stage.shade_of[model]=u32(Shade::Chosen);else if(a==0xff000000&&b==0xffcccccc)stage.shade_of[model]=u32(Shade::Other);else throw Fault("unknown corners");
        }
        stage.calls.returns(kNextPacket,packet);++step;
    });
    stage.on(kSetPicture,[&](Cpu& c){
        if(c.r[4]!=kChannels||c.r[6]!=kMapping||c.r[5]>>12!=(Stage3d::kModels+0x20000)>>12)throw Fault("wrong letter");
        CallLog::Call call{kSetPicture,c.r[5]>>4&15};for(u32 at:{kU,kV})for(u32 k=0;k<4;++k)call.push_back(m.r32(at+4*k));stage.calls.original.push_back(call);
    });
    m.w16(kEditorTable+16,8);m.w32(kEditorTable+20,kBind);m.w16(kEditorTable+24,8);m.w32(kEditorTable+28,kColour);u32 bound=0;
    stage.on(kBind,[&](Cpu& c){if(c.r[4]!=kEditor+8)throw Fault("wrong editor");bound=c.r[5];});stage.on(kColour,[&](Cpu& c){if(c.r[4]!=kEditor+8)throw Fault("wrong editor");stage.shade_of[bound]=kLetter;});
    stage.calls.replace(kResize,2);stage.calls.replace(0x0c055d60,-1);
    const auto draw=[&](const char* what,u64 i,u32 routine,const std::function<void()>& readable){return t.compare(what,i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;})&&stage.same(what,i);};
    const auto set=[&](const char* what,u64 i,u32 routine,std::initializer_list<u32> arguments,const std::function<void()>& readable){
        return t.compare(what,i,[&]{t.cpu.r[4]=kSelf;u32 k=5;for(u32 a:arguments)t.cpu.r[k++]=a;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;});
    };
    const idas3::TuningPageData d{&overlay<s32>(m,0x0c2a6ebc),&overlay<s32>(m,0x0c2a6f38)};const auto* keys=&overlay<idas3::KeyPlace>(m,0x0c33fce0);
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<520;o+=4)m.w32(kSelf+o,u32(t.rng()));
        bool ok=true;typing=i%2!=0;
        if(!typing){
            auto& p=overlay<idas3::TuningPage>(m,kSelf+424);p.courses=t.pick({3,4,5,1});p.selected=t.integer(0,p.courses-1);const bool none=t.chance(20);for(auto& k:p.makers)k=none||t.chance(30)?-1:t.integer(0,41);
            p.rival=t.integer(-1,30);p.confirmed=t.chance(40)?0.0f:t.chance(50)?t.real(0,1):t.pick({0.00999f,0.01f});p.updates=t.integer(0,40);p.notice=t.chance(50)?kSelf+0x8000:0;p.shade_colours=kChosen;for(auto& k:p.kinds)k=t.chance(50);p.last_kind=t.chance(50);
            stage.shades({{Shade::Chosen,kChosen}});
            const int to=t.integer(0,11),rival=t.integer(-3,34);const int makers[3]={t.integer(-3,90),t.integer(-3,90),t.integer(-3,90)};const float c=t.real(-0.5f,1.5f);
            ok=draw("tuning course",i,0x0c1af680,[&]{idas3::draw_tuning_page(p,d,stage);})
                &&set("choosing a course",i,0x0c1af560,{u32(to)},[&]{idas3::select_tuning_course(p,to);})&&set("rival",i,0x0c1af640,{u32(rival)},[&]{idas3::set_tuning_rival(p,rival);})
                &&set("makers",i,0x0c1af5a0,{u32(makers[0]),u32(makers[1]),u32(makers[2])},[&]{idas3::set_tuning_makers(p,makers[0],makers[1],makers[2]);})
                &&t.compare("confirming",i,[&]{t.cpu.r[4]=kSelf;t.cpu.fr[4]=as_bits(c);t.cpu.call(0x0c1af660,kStack);return 0u;},[&]{idas3::set_tuning_confirmed(p,c);return 0u;});
            const int courses=t.integer(1,5);for(u32 k=0;k<5;++k)m.w32(kPlaces+4*k,0);m.w32(kSelf+484,kSelf+0x100);m.w32(kSelf+0x100+40,kPlaces);
            ok=ok&&set("marks",i,0x0c1b0800,{u32(courses)},[&]{idas3::place_tuning_marks(courses,&overlay<float>(m,kPlaces));stage.calls.made(kResize,kSelf+0x100,courses);})&&stage.same("marks",i);
        }else{
            auto& p=overlay<idas3::NamePage>(m,kSelf+412);p.key=t.integer(-1,63);p.letters_shown=t.integer(0,3);p.unknown_8[0]=kChannels;p.unknown_8[1]=kMapping;p.unknown_8[2]=kEditor;p.count=t.integer(0,5);
            m.w32(kChannels+24,kU);m.w32(kChannels+28,kV);m.w32(kEditor,kEditorTable);
            for(auto& l:p.letters)l=t.chance(80)?t.integer(0,223):t.pick({0,63,64,127,128,191,192,207,208});
            auto& x=overlay<idas3::Fader>(m,kSelf+468);auto& y=overlay<idas3::Fader>(m,kSelf+488);for(auto* f:{&x,&y})*f={-0.5f,0.25f,t.real(-2,6),t.real(-2,6),0};auto& pulse=overlay<float>(m,kSelf+508);pulse=t.real(0,60);
            ok=draw("name",i,0x0c1b1300,[&]{idas3::draw_name_page(p,x,y,pulse,keys,name);});
        }
        if(!ok)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pages for a tuning course or a name",(unsigned long long)cases);t.report(0x0c1af000,0x0c1bb000,summary,start);
}
