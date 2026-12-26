// needs: panels/parts.cpp
// Compares panels/parts.cpp: the pages for a tuning step, an engine level and a dress-up part.
//   panels_parts_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/parts.h"
using namespace verify;
namespace {
constexpr u32 kPage=0x0d010000,kRow=0x0d011000,kNext=0x0d011100,kWords=0x0d012300,kLogos=0x0d012400,kClockSheet=0x0d012500,kAnswers=0x0d012600,kLabel=0x0d013000,kLabelTable=0x0d013100,kModels=0x0d014000,
    kColour=0x0c1458c0,kName=0x0d0f0200,kClock=0x0c134680,kCopy=0x0c1d5400,kTint=0x0c1153c0,kCopied=0x0d015000;
struct Screen final:idas3::PartsShopSheets{
    Drawing& d;CallLog& calls;RecordedSheet a,b,clock,answers;bool shop=false;
    explicit Screen(Drawing& drawing,Memory& m):PartsShopSheets(a,b,reinterpret_cast<const s32*>(m.at(0x0c31bc48,4)),reinterpret_cast<const s32*>(m.at(0x0c266848,4))),d(drawing),calls(drawing.calls),a(d,kWords),b(d,kLogos),clock(d,kClockSheet),answers(d,kAnswers){}
    void colour(u32 c)override{calls.made(kColour,kLogos,c);calls.made(kColour,kWords,c);if(shop){calls.made(kColour,kClockSheet,c);calls.made(kColour,kAnswers,c);}}
    void part_name(u32 c)override{calls.made(kName,kLabel+8,c);}
    bool first=true;
    void clock_digit(int n,idas3::Spot at)override{if(first)clock.set_size(0.8f,0.8f);first=false;clock.show_moved(n,at);}
    void choice(idas3::Buy w,idas3::Spot at,float size,bool bright)override{
        const u32 n=w==idas3::Buy::Yes?1:0;calls.made(kCopy,kModels+0x100+n);calls.made(kTint,kCopied+n,bright);answers.set_size(size,size);
        calls.made(Drawing::kMoved,kAnswers,n,as_bits(at.x),as_bits(at.y),as_bits(at.z),kCopied+n);last=w;
        if(w==idas3::Buy::No&&!bright)answers.set_size(1,1);
    }
    void cursor(idas3::Buy w,idas3::Spot at)override{answers.show_moved(w==idas3::Buy::Yes?3:2,at);if(w==idas3::Buy::No)answers.set_size(1,1);}
    idas3::Buy last{};
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_parts_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.scratch.push_back({kPage+40,4,"colour"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Screen screen{d,m};for(u32 a:{kWords,kLogos,kClockSheet,kAnswers})d.sheet(a);
    calls.replace({kColour,kName,kTint},2);calls.replace(kCopy,1);calls.replace(kClock,-1);calls.replace({0x0c0c6c60u,0x0c1fa9e0u},-1);
    d.on(kCopy,[&](Cpu& c){calls.returns(kCopy,kCopied+c.r[4]-kModels-0x100);});
    m.w16(kLabelTable+16,8);m.w32(kLabelTable+20,kName);m.w32(kLabel,kLabelTable);m.w32(kAnswers+16,kModels);m.w32(kModels,kModels+0x100);m.w32(kModels+4,kModels+0x101);
    auto& step=overlay<idas3::TuningStep>(m,kRow);auto& level=overlay<idas3::EngineLevel>(m,kRow);auto& next=overlay<idas3::EngineLevel>(m,kNext);auto& dress=overlay<idas3::DressUp>(m,kRow);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,2);const u32 colour=u32(t.rng()),show=t.chance(80)?u32(t.rng())&127:u32(t.rng());bool same;const char* what;
        const auto amount=[&]{return t.chance(80)?t.integer(0,1<<t.integer(1,19)):t.pick({0,9,1000,9999,10000,99999,100000,999999});};
        const auto w=[&](u32 o,u32 v){m.w32(kPage+o,v);};w(4,kLogos);w(8,kWords);w(84,kLabel);w(88,show);
        if(which==0){
            const int kind=t.integer(0,9);step={kind,t.chance(90)?t.integer(0,41):t.pick({-1,42,100}),amount(),0,0};
            idas3::StepPage p{t.chance(70)?19:t.integer(0,33),t.integer(1,5),t.integer(0,4),t.chance(60)?6:t.integer(0,12),t.chance(50)?27:t.integer(0,30),t.chance(20)?t.integer(-1,0):amount(),&step,show,{t.real(-5,0),0,0}};
            if(t.chance(5)&&!(show&(4|16)))p.now=nullptr;
            w(20,p.car);w(24,p.courses);w(28,p.course);w(32,p.step);w(64,p.rival);w(68,p.goal);w(76,p.now?kRow:0);w(92,as_bits(p.list_complete.x));w(96,0);w(100,0);screen.shop=false;
            same=t.compare(what="tuning step",i,[&]{r[4]=kPage;r[5]=colour;t.cpu.call(0x0c116360,kStack);return 0u;},[&]{idas3::draw_step_page(p,colour,screen);return 0u;});
        }else if(which==1){
            level={1,amount(),0};next={2,t.chance(20)?t.integer(-1,0):amount(),0};const idas3::EnginePage p{show,&level,&next};w(104,kRow);w(108,kNext);screen.shop=false;
            same=t.compare(what="engine level",i,[&]{r[4]=kPage;r[5]=colour;t.cpu.call(0x0c1170c0,kStack);return 0u;},[&]{idas3::draw_engine_page(p,colour,screen);return 0u;});
        }else{
            dress={0,t.integer(0,9),t.chance(90)?t.integer(0,41):t.pick({-1,42,100}),t.chance(80)?t.integer(0,99999):t.pick({0,9999,10000}),0,t.chance(40)?27:t.integer(-1,30)};
            const idas3::ShopPage p{t.integer(0,99*60+59),t.chance(90)?t.integer(0,1<<t.integer(1,29)):t.pick({-1,0,999999999,100000000,99999999}),&dress,t.chance(50)?idas3::Buy::Yes:idas3::Buy::No};
            calls.returns(kClock,u32(p.clock));w(48,u32(p.money));w(56,kClockSheet);w(60,kAnswers);w(72,kRow);w(76,kLabel);w(80,p.selected==idas3::Buy::No);screen.shop=screen.first=true;
            same=t.compare(what="shop",i,[&]{r[4]=kPage;r[5]=colour;t.cpu.call(0x0c118100,kStack);return 0u;},[&]{idas3::draw_shop_page(p,colour,screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pages of the garage",(unsigned long long)cases);t.report(0x0c116360,0x0c119000,summary,start);
}
