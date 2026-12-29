// needs: versus/opening.cpp
// Compares the first moment of the screens for two cabinets, and the pages on which one waits for the other, with versus/opening.cpp.
//   versus_opening_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../versus/opening.h"
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kMethod=BuildStage::kMethod,kClock=0x0c31ce34,kPage=0x0d230000,kMenuSettings=0x0d302000,kTables=0x0d231000,kLeave=0x0d221000,kDraw=0x0d222000,kTune=0x0c31de08;
constexpr u32 kStep=0x0c05a640,kBothHere=0x0c05a280,kSetTimer=0x0c1642c0,kTimeLeft=0x0c1642e0,kStopTune=0x0c143140,kFadeTune=0x0c1431e0,kFlagOn=0x0c16d1e0;
struct Host final:idas3::ConfirmHost,idas3::ConfirmPageHost{
    CallLog& calls;int left=0;explicit Host(CallLog& c):calls(c){}
    void draw()override{calls.made(kDraw,kPage);}
    void restart_timer(int u)override{calls.made(kSetTimer,kObject,u);}
    int time_left()override{calls.made(kTimeLeft,kObject);return left;}
    void settle_music()override{calls.made(kFadeTune,kObject);}
    void stop_tune()override{calls.made(kStopTune,kObject);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_opening_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};CallLog& calls=stage.calls;Host host{calls};
    for(u32 r:{0x0c139460u,0x0c123a60u,0x0c141d40u,0x0c141d80u})stage.real.push_back({r,r+1});
    for(const auto& r:std::initializer_list<std::pair<u32,u32>>{{0x0c16f2e0,0x0c16f640},{0x0c171e20,0x0c172880},{0x0c139e80,0x0c13a880},{0x0c08a040,0x0c08a100},{0x0c08a580,0x0c08a620},{0x0c08ad00,0x0c08ade0},{0x0c139380,0x0c139460},{0x0c139460,0x0c1394a0},{0x0c123a60,0x0c123aa0},{0x0c178360,0x0c1791c0}})stage.replace_calls(r.first,r.second);
    calls.returns(0x0c04fcc0,kMenuSettings);stage.note(kStep,-1);stage.note(kBothHere,-1);stage.note(kSetTimer,2);stage.note(kTimeLeft,1);stage.note(kStopTune,1);stage.note(kFadeTune,1);stage.note(kFlagOn,-1,0);
    for(u32 r:{kLeave,kDraw}){t.cpu.stubs.push_back({r,kObject});t.cpu.watches.push_back({r,[&calls,r](Cpu& c){calls.original.push_back({r,c.r[4]});}});}
    const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};
    // a page with tables of its own: drawing it and leaving it can be told from everything else
    const auto page=[&](u32 at){m.w32(at+12,kTables);m.w32(at+28+336,kTables+0x100);};
    for(u32 o=0;o<0x200;o+=8){m.w16(kTables+o,0);m.w32(kTables+o+4,kMethod);}m.w32(kTables+24+4,kDraw);m.w32(kTables+40+4,kLeave);
    const std::vector<Region> none;const Region clock{kClock,4,"clock"};u64 called=0,left=0;
    const auto run=[&](u32 entry){return [&t=t,entry]{t.cpu.r[4]=kSelf;t.cpu.call(entry,kStack);return 0u;};};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<1800;o+=4)m.w32(kSelf+o,kObject);
        // the two questions
        const u32 settings=t.rng();m.w32(kMenuSettings+12,settings);
        for(u32 entry:{0x0c16f2e0u,0x0c171e20u})if(!stage.same("question",i,{clock},{{kSelf+444,60,"the page"},{kSelf+1724,20,"the page"}},run(entry),[&]{word(kClock)=idas3::question_clock({0,settings,0});return 0u;}))return 1;
        // your car behind his card
        const idas3::WaitingControls in{u8(t.integer(0,255)),u8(t.integer(0,255)),u8(t.integer(0,255)),0};m.w16(0x0c92f0e0,u16(in.wheel<<8|t.integer(0,255)));m.w16(0x0c92f0e2,u16(in.accelerator<<8|t.integer(0,255)));m.w16(0x0c92f0e4,u16(in.brake<<8));
        if(!stage.same("waiting page",i,{{kSelf+192,16,"words"},{kSelf+232,24,"car"},clock},{{kSelf+40,16,"fade"},{kSelf+208,16,"where the names begin"},{kSelf+224,8,"car"},{kSelf+292,28,"the page"}},run(0x0c139e80),[&]{
            idas3::open_waiting_page(overlay<idas3::WaitingCar>(m,kSelf+232),overlay<idas3::SlidingWord>(m,kSelf+192),word(kClock),in);return 0u;}))return 1;
        // waiting for him
        for(int k=0;k<2;++k){
            const auto kind=idas3::WaitKind(k);page(kPage);m.w32(kSelf+12,kTables);
            const u32 his=t.pick({idas3::step_name("CARD"),idas3::step_name("CNFM"),idas3::step_name("CNFM"),idas3::step_name("SLCT")});calls.returns(kStep,his);
            word(kPage+28)=5;word(kPage+40)=t.integer(0,4);word(kPage+52)=0;word(kSelf+88)=t.chance(30);word(kSelf+92)=t.pick({t.integer(0,250),29,30,179,180});m.w32(kSelf+(k?104:84),kPage);
            if(!stage.same("wait for him",i,{{kPage+28,4,"buying"},{kPage+40,4,"phase"},{kPage+52,4,"fading"},{kSelf+88,8,"wait"}},none,run(k?0x0c08a580:0x0c08a040),[&]{
                auto& w=overlay<idas3::WaitForHim>(m,kSelf+88);const int before=w.called;host.draw();const bool over=idas3::update_wait_for_him(kind,w,{word(kPage+28),word(kPage+40),word(kPage+52)},his);called+=before!=w.called;
                if(over){calls.made(kLeave,kSelf);++left;}return 0u;}))return 1;
        }
        // the race that is coming
        auto& coming=overlay<idas3::ComingRacePage>(m,kPage+380);coming={t.integer(0,4),t.integer(0,500),t.integer(0,17),t.integer(0,1)};
        const bool both=t.chance(70),closing=t.chance(30);host.left=t.chance(30)?0:t.integer(1,180);calls.returns(kBothHere,both);calls.returns(kTimeLeft,u32(host.left));m.w32(kTune,kObject);
        m.w32(kSelf+12,kTables);m.w32(kSelf+84,kPage);word(kSelf+88)=closing;
        if(!stage.same("confirm",i,{{kPage+380,16,"page"},{kSelf+88,4,"closing"}},none,run(0x0c08ad00),[&]{if(idas3::update_confirm(coming,word(kSelf+88),both,host)){calls.made(kLeave,kSelf);++left;}return 0u;}))return 1;
        m.w32(kPage+28+336,kTables+0x100);m.w32(kTables+0x100+48+4,kDraw);
        if(!stage.same("confirm page",i,{{kPage+380,16,"page"}},none,[&]{t.cpu.r[4]=kPage;t.cpu.call(0x0c139380,kStack);for(auto& c:calls.original)if(c[0]==kDraw)c[1]=kPage;return 0u;},[&]{idas3::update_confirm_page(coming,host);return 0u;}))return 1;
        // "Continue?"
        const bool won=t.chance(50);calls.returns(kFlagOn,won);m.w8(kSelf+516,1);
        if(!stage.same("continue",i,{{kSelf+128,4,"step"}},{{kSelf+136,4,"coins missing"},{kSelf+140,1,"credit"},{kSelf+248,4,"answer shown"},{kSelf+492,4,"answer"},{kSelf+516,1,"open"},clock},run(0x0c178360),[&]{word(kSelf+128)=int(idas3::first_continue_step(won));return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("he was ready %llu times, a page ended %llu times\n",(unsigned long long)called,(unsigned long long)left);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu times eight screens",(unsigned long long)cases);t.report(0x0c08a000,0x0c179000,summary,start);
}
