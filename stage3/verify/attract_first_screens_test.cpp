// needs: attract/first_screens.cpp
// Compares the notice "only for Japan" and the first title with attract/first_screens.cpp. Two cabinets walk through the title together.
//   attract_first_screens_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/first_screens.h"
using namespace verify;
namespace {
constexpr u32 kWarning=0x0d010000,kMark=0x0cbfbf00,kCountry=0x0d010100,kTitle=0x0d010200,kSprite=0x0d010400,kMethods=0x0d010500,kLinkSlot=0x0d010600,kNetwork=0x0d010700,kPairs=0x0d010800,kPackets=0x0d011000,kLeave=0x0d020000,kPart=0x0d020010;
constexpr u32 kPrint=0x0c1faae0,kLoaded=0x0c02e620,kTell=0x0c05a600,kStepOfOther=0x0c05a640,kMode=0x0c160160,kDark=0x0c0c5200;
struct Link final:idas3::FirstTitleLink{
    CallLog& calls;u32 step=0,master_step=0;explicit Link(CallLog& c):calls(c){other=nullptr;master=false;}
    void tell(u32 s)override{calls.made(kTell,kLinkSlot,s);}
    u32 step_of_other()override{calls.made(kStepOfOther,kLinkSlot);return step;}
    u32 step_of_master()override{return master_step;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_first_screens_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kWarning,256,"warning"},{kMark,4,"mark"},{kTitle+84,8,"title"}};t.scratch={{kTitle+340,4,"a waiting time that is always 0"}};t.prepare();
    CallLog calls{t.cpu};calls.replace(kPrint,2);calls.replace(kTell,2);calls.replace(kStepOfOther,1);calls.replace(kDark,2);calls.replace(kPart,2);calls.replace(kLeave,1);
    calls.replace({0x0c1fa9e0u,0x0c1d0880u,kLoaded,kMode},-1);calls.replace(0x0c202140,-1,kCountry);calls.replace(0x0c05a300,-1,kLinkSlot);calls.replace(0x0c161b20,-1);
    t.cpu.watches.push_back({0x0c161b20,[&](Cpu& c){calls.returns(0x0c161b20,kPairs+8*c.r[5]);}});
    if(m.r32(0x0c2f4f70)!=kMark||m.r32(0x0c2f4f64)!=u32(idas3::kTitleFade)||m.r32(0x0c2f4f68)!=u32(idas3::kTitleFade)){std::puts("other numbers in the program");return 1;}
    m.w32(kLinkSlot,kNetwork);for(u32 i=0;i<4;++i){m.w32(kPairs+8*i,kPackets+0x400*i-0x100);m.w32(kPairs+8*i+4,0x100);}
    m.w32(kTitle+332,kSprite);m.w32(kTitle+336,kSprite+4);m.w32(kSprite,kMethods);m.w32(kMethods+44,kPart);m.w32(kTitle+12,kMethods+0x40);m.w32(kMethods+0x40+44,kLeave);
    const auto packet=[&](u32 i)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPackets+0x400*i);};
    Link link{calls};const auto start=std::chrono::steady_clock::now();u64 titles=0;
    try{for(u64 i=0;i<cases;++i){
        // the notice
        for(u32 o=0;o<256;o+=4)m.w32(kWarning+o,t.rng());auto& w=overlay<idas3::Warning>(m,kWarning+84);
        w.updates=t.integer(-2,200);w.length=w.updates+t.integer(-1,2);if(t.chance(5))w.updates=0x7fffffff;m.w32(kCountry,u32(t.chance(70)?0:t.integer(1,3)));m.w32(kMark,t.chance(70)?t.rng():0x12345678);
        t.cpu.r[4]=kWarning;m.w32(kWarning+12,kMethods+0x40);
        if(!t.compare("notice",i,[&]{t.cpu.call(0x0c095d80,kStack);return 0u;},[&]{
            if(idas3::update_warning(w,m.r32(kCountry),overlay<u32>(m,kMark)))calls.made(kLeave,kWarning);else for(u32 row=0;row<11;++row)calls.made(kPrint,0x0c24a368,0x0c2f4f74+40*row);return 0u;})||!calls.same("notice",i))return 1;
        // the title, one update in a random state
        auto& title=overlay<idas3::FirstTitle>(m,kTitle+84);title.phase=idas3::FirstTitle::Phase(t.integer(0,4));title.updates=t.chance(80)?t.integer(0,32):t.integer(0,2000);
        const int count=t.integer(2,4),own=t.integer(0,count-1),mode=own==0?1:2;m.w32(kNetwork+12,u32(count));m.w32(kNetwork+16,u32(own));
        for(u32 k=0;k<4;++k){auto& p=packet(k);p.absent=t.chance(25);p.taking_part=t.chance(15);p.step=t.pick<u32>({0x544c3144,0x544c3144,0x544c3147,0x544c3153,0x44454d4f,0x534c4354});}
        // at least one of the others is there: the original would read address 0
        {const u32 k=own==count-1?0:u32(count-1);bool any=false;for(int j=0;j<count;++j)any|=j!=own&&!packet(u32(j)).absent;if(!any)packet(k).absent=0;}
        link.other=nullptr;for(int j=0;j<count&&!link.other;++j)if(j!=own&&!packet(u32(j)).absent)link.other=&packet(u32(j));
        link.master=mode==1;link.master_step=packet(0).step;link.step=t.chance(60)?0x544c3144:t.rng();calls.returns(kStepOfOther,link.step);calls.returns(kMode,u32(mode));
        const bool loaded=t.chance(50);calls.returns(kLoaded,u32(loaded?1:t.integer(0,1)*2));
        if(!t.compare("first title",i,[&]{t.cpu.r[4]=kTitle;t.cpu.call(0x0c083340,kStack);return 0u;},[&]{
            const auto p=idas3::update_first_title(title,loaded,link);if(p.finished)calls.made(kLeave,kTitle);calls.made(kPart,kSprite,1);calls.made(kPart,kSprite,0);calls.made(kDark,kSprite+4,u32(p.darkness)<<24);return 0u;})||!calls.same("first title",i))return 1;
        ++titles;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the notice and of the first title",(unsigned long long)titles);t.report(0x0c083340,0x0c095f00,summary,start);
}
