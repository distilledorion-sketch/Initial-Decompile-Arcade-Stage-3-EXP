// needs: story/screens_result.cpp story/selection.cpp
// Compares the points screen and the counter for dress-up parts, from its opening, with story/screens_result.cpp.
//   screens_result_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens_result.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d100000,kResult=0x0d101000,kShop=0x0d102000,kTable=0x0d102100,kPanel=0x0d102200,kLeaveTable=0x0d102300,kCounter=0x0d103000,kDial=0x0d103100,kShown=0x0d200000,kEvent=0x0d201000,kLeave=0x0d201002,kFresh=0x0d104000;
constexpr u32 kSound=0x0c141f80,kBank=0x0c31c9e4,kParts=0x0c31ca34,kFlags=0x0c31ce38,kClock=0x0c31ce34,kStart=0x0c92ed00;
constexpr u32 kFit=0x0c071300,kEngine=0x0c0710e0,kBuy=0x0c071160,kNext=0x0c0712c0,kOn=0x0c071200,kOff=0x0c071260,kLook=0x0c0717c0,kStay=0x0c078a00,kCar=0x0c078a20;
struct Output final:idas3::ResultOutput{
    CallLog& calls;int event=0;explicit Output(CallLog& c):calls(c){}
    void sound(int s)override{calls.made(kSound,s);}idas3::ShopEvent shop()override{return static_cast<idas3::ShopEvent>(event);}
    void fit_step()override{calls.made(kFit);}void raise_engine()override{calls.made(kEngine);}void buy_part()override{calls.made(kBuy);}void next_part()override{calls.made(kNext);}
    void show_part(bool on)override{calls.made(on?kOn:kOff);}void look_at_part()override{calls.made(kLook);}void stay()override{calls.made(kStay);}void look_at_car()override{calls.made(kCar);}void leave()override{calls.made(kLeave);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_result_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen,8,"screen"},{kScreen+276,32,"screen, end"},{kResult+52,20,"points"},{kCounter,92,"counter"},{kDial+4,4,"dial"},{kFresh+12,8,"new counter"},{kFresh+48,4,"new counter, points"},{kFresh+80,4,"new counter, choice"},{kClock,4,"clock"},{0x0c2fc494,12,"pedals"}};t.scratch={{kFresh,96,"new counter"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"},{0x0d105000,64,"exceptions"},{kScreen,0x100,"view"},{kShown,0x400,"what is shown"}};t.prepare();CallLog calls{t.cpu};
    calls.replace(kSound,1);calls.replace({kFit,kEngine,kBuy,kNext,kOn,kOff,kLook,kStay,kCar,kLeave},0);calls.replace(kEvent,-1);calls.replace({0x0c1d0880,0x0c1fcc60,0x0c1f6ac0,0x0c1f67e0,0x0c1fbd60,0x0c1f65c0,0x0c078680,0x0c078720,0x0c0c5200,kShown},-1);
    calls.replace({0x0c021960,0x0c145420,0x0c0219a0},-1,kShown);calls.replace(0x0c1416a0,-1);calls.replace(0x0c09c200,-1,kDial);t.cpu.watches.push_back({0x0c09c200,[&](Cpu& c){m.w32(kDial+4,c.r[6]);}});
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d105000;if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    Output out{calls};const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};for(u32 o=0;o<0x400;o+=4)m.w32(kShown+o,kShown);
    for(u32 o=0;o<0x40;o+=8){m.w32(kTable+o,0);m.w32(kTable+o+4,o==24?kEvent:kShown);m.w32(kLeaveTable+o,0);m.w32(kLeaveTable+o+4,kLeave);}m.w32(kShop,kTable);
    float* up=reinterpret_cast<float*>(m.at(kDial+64,4));float* down=reinterpret_cast<float*>(m.at(kDial+96,4));idas3::WheelDial dial{word(kDial+4),2,up,down};word(kDial+4)=0;idas3::lay_out_dial(dial,0);m.w32(kDial+20,2);m.w32(kDial+28,kDial+64);m.w32(kDial+32,kDial+96);
    u64 updates=0,bought=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<320;o+=4)m.w32(kScreen+o,kShown);m.w32(kScreen,0);m.w32(kScreen+4,0);const int earned=t.pick({0,1000,t.integer(0,20000)}),before=t.pick({t.integer(0,200000),999999000});m.w32(kScreen+8,u32(earned));m.w32(kScreen+276,u32(before));
        const int goal=std::max(before+t.integer(-1000,25000),0);m.w32(kScreen+284,u32(goal));m.w32(kScreen+280,0);m.w8(kScreen+288,0);m.w32(kScreen+296,0);m.w8(kScreen+300,0);const bool shop=t.chance(70);m.w32(kScreen+272,shop?kShop:0);m.w32(kScreen+304,kLeaveTable);m.w32(kScreen+252,kResult);m.w32(kScreen+264,kPanel);
        for(u32 o=52;o<72;o+=4)m.w32(kResult+o,0);m.w32(kResult+68,u32(t.integer(0,1)));word(kBank)=std::min(before+earned,999999999);m.w32(kFlags,t.rng());for(u32 k=0;k<15;++k)m.w8(kParts+k,u8(t.integer(0,4)));const int busy=t.pick({2,30}),hurry=t.pick({0,1});
        for(int n=0;n<3000;++n){
            out.event=t.chance(busy)?(t.chance(97)?t.integer(0,13):14):t.pick({0,0,15,-1});calls.returns(kEvent,u32(out.event));const bool press=t.chance(hurry);m.w8(kStart,u8(press?0x80:0x7f));if(word(kScreen+4)==2&&word(kScreen)<200&&t.chance(5))word(kScreen)+=t.integer(0,99);
            if(!t.compare("points",i*10000+u64(n),[&]{t.cpu.r[4]=kScreen;t.cpu.call(0x0c0709e0,kStack);return 0u;},[&]{
                idas3::ResultWork w{{word(kScreen),word(kScreen+4),earned,before,goal,word(kScreen+280),*m.at(kScreen+288,1),word(kScreen+296),*m.at(kScreen+300,1)},overlay<idas3::ShownPoints>(m,kResult+52),word(kBank),m.r32(kFlags),shop,*reinterpret_cast<const idas3::Parts*>(m.at(kParts,1)),out};
                idas3::update_result_screen(w,press);return 0u;}))return 1;
            const bool left=!calls.original.empty()&&calls.original.back()[0]==kLeave;if(!calls.same("points",i*10000+u64(n)))return 1;++updates;if(left)break;
        }
        {   // the counter opens
            const int car=t.integer(0,34);m.w32(0x0c31c9ac,u32(car));for(u32 o=0;o<96;o+=4)m.w32(kFresh+o,t.rng());auto& pedals=overlay<idas3::Pedals>(m,0x0c2fc494);for(u32 k=0;k<12;++k)m.w8(0x0c2fc494+k,u8(t.rng()));for(u32 k=0;k<3;++k)m.w16(0x0c92f0e0+2*k,t.rng()&0xffff);
            if(!t.compare("counter opens",i,[&]{t.cpu.r[4]=kFresh;t.cpu.call(0x0c1175a0,kStack);return 0u;},[&]{
                idas3::PartCounterWork w{overlay<idas3::PartCounter>(m,kFresh+12),dial,word(kClock),word(kFresh+80),word(kFresh+48),word(kFresh+88),0,word(kBank),out};idas3::open_part_counter(w);const u8 raw[3]={u8(m.r8(0x0c92f0e1)),u8(m.r8(0x0c92f0e3)),u8(m.r8(0x0c92f0e5))};idas3::start_pedals(pedals,raw);return 0u;}))return 1;
        }
        for(u32 o=0;o<92;o+=4)m.w32(kCounter+o,0);m.w32(kCounter+64,kDial);word(kDial+4)=0;m.w32(kCounter+72,kResult);const int price=t.integer(1,30)*100;m.w32(kResult+12,u32(price));word(kBank)=t.integer(price,100000);m.w32(kCounter+48,u32(word(kBank)));word(kClock)=t.integer(0,400);const float side=t.pick({0.5f,0.5f,t.real(0,1)});
        for(int n=0;n<900;++n){
            m.w16(0x0c92f0e0,u32((t.chance(97)?side:t.real(0,1))*255)<<8);word(0x0c9015e8)=128;const bool press=t.chance(1);m.w8(kStart,u8(press?0x80:0x7f));m.w16(0x0c92f0e2,u32(t.integer(0,90))<<8);auto& pedals=overlay<idas3::Pedals>(m,0x0c2fc494);int event=-1;
            if(!t.compare("counter",i*10000+u64(n),[&]{t.cpu.r[4]=kCounter;return event=int(t.cpu.call(0x0c117f40,kStack));},[&]{
                const float wheel=idas3::wheel_position(m.r8(0x0c92f0e1),128);const bool confirm=idas3::pressed(pedals,1)||press;for(u32 k=0;k<3;++k){pedals.before[k]=pedals.now[k];pedals.now[k]=u8(m.r8(0x0c92f0e1+2*k));}
                idas3::PartCounterWork w{overlay<idas3::PartCounter>(m,kCounter+12),dial,word(kClock),word(kCounter+80),word(kCounter+48),word(kCounter+88),price,word(kBank),out};return u32(idas3::update_part_counter(w,wheel,confirm));})||!calls.same("counter",i*10000+u64(n)))return 1;
            ++updates;if(event==3){++bought;word(kBank)-=price;}if(event==14)break;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu results, %llu parts bought, %llu updates",(unsigned long long)cases,(unsigned long long)bought,(unsigned long long)updates);t.report(0x0c0709e0,0x0c0710e0,summary,start);
}
