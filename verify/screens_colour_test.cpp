// needs: story/selection_colour.cpp story/selection.cpp
// The menu for a car's colour (0C170C40, D2S_SelColor), played from beginning to end.
//   screens_colour_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/selection_colour.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d100000,kDial=0x0d101000,kTable=0x0d102000,kCars=0x0d103000,kColour=0x0c31c9dc,kClock=0x0c31ce34,kDone=0x0c31ce60,kStart=0x0c92ed00,kWheel=0x0c0d43a0,kPress=0x0c0d4300,kCount=0x0c133b00,
    kSound=0x0c141f80,kPaint=0x0c028660,kRefresh=0x0c029040,kView=0x0c0ff000;
struct Out final:idas3::MenuOutput{CallLog& calls;explicit Out(CallLog& c):calls(c){}void sound(int s)override{calls.made(kSound,s);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_colour_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen,544,"screen"},{kDial+4,4,"dial"},{kColour,4,"colour"},{kClock,4,"clock"},{kDone,4,"done"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;Out out{calls};float wheel=.5f;
    for(u32 a:{0x0c10f420u,0x0c10f460u,0x0c1136c0u,kView,kWheel})calls.replace(a,-1);calls.replace(kPress,-1);calls.replace(kCount,-1);calls.replace(kSound,1);calls.replace(kPaint,2);calls.replace(kRefresh,1);t.cpu.watches.push_back({kWheel,[&](Cpu& c){c.fr[0]=as_bits(wheel);}});
    const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};
    float* up=reinterpret_cast<float*>(m.at(kDial+64,4));float* down=reinterpret_cast<float*>(m.at(kDial+96,4));idas3::WheelDial dial{word(kDial+4),2,up,down};
    m.w32(kTable+48,0);m.w32(kTable+52,kView);u64 updates=0,finished=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<544;o+=4)m.w32(kScreen+o,0);word(kDial+4)=0;idas3::lay_out_dial(dial,0);m.w32(kDial+20,2);m.w32(kDial+28,kDial+64);m.w32(kDial+32,kDial+96);auto& screen=overlay<idas3::ColourScreenInMemory>(m,kScreen);screen.screen.common_methods=kTable;screen.cars=kCars;m.w32(kCars,0x1234);m.w32(kScreen+492,kDial);
        auto& menu=screen.menu;menu.lever=t.chance(80)?0x0d104000:0;menu.fade=15;menu.closing=1;const int colours=t.integer(1,7);word(kColour)=t.integer(0,colours-1);menu.chosen=menu.original=word(kColour);menu.answer=0;screen.screen.done_menu=0x0101;screen.screen.other_menu=0x0202;
        word(kClock)=t.pick({3279,900,500,479,480,100});calls.returns(kCount,u32(colours));const u32 changing=t.chance(30);m.w8(0x0c31ce44,u8(changing?1:t.pick({0,2})));
        static_assert(sizeof(idas3::ColourMenu)==80);
        for(int n=0;n<5000&&(screen.screen.route&4)==0;++n){overlay<idas3::ColourScreenInMemory>(m,kScreen);
            const bool press=t.chance(2),begin=t.chance(1);const u8 lever=u8(t.chance(5)?t.pick({32,16,48,1}):0);wheel=t.chance(3)?t.real(-.1f,1.1f):wheel;m.w8(kStart,begin?0x80:0x7f);m.w8(0x0c92ed40,lever);calls.returns(kPress,press);
            idas3::MenuInput in{wheel,press||begin,false,lever&32?1:lever&16?-1:0};
            idas3::ColourMenuWork w{menu,screen.screen.route,word(kClock),word(kColour),colours,dial,changing!=0,0x0101,0x0202,overlay<std::uint32_t>(m,kDone),out};
            if(!t.compare("colour",i*10000+u64(n),[&]{r[4]=kScreen;t.cpu.call(0x0c170c40,kStack);return 0u;},[&]{const int paint=idas3::update_colour_menu(w,in);if(paint>=0){calls.made(kPaint,0x1234,paint);calls.made(kRefresh,0x1234);}return 0u;})||!calls.same("colour",i))return 1;
            ++updates;
        }
        finished+=(screen.screen.route&4)!=0;m.w32(kDone,0);
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu menus, %llu finished, %llu updates",(unsigned long long)cases,(unsigned long long)finished,(unsigned long long)updates);t.report(0x0c170c40,0x0c170fc0,summary,start);
}
