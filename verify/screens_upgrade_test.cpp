// needs: story/screens_upgrade.cpp
// The two pages after a race that improve the car: how they open, and whole shows, update by update, with the game's own lists of parts.
//   screens_upgrade_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens_upgrade.h"
using namespace verify;
namespace {
constexpr u32 kPage=0x0d100000,kParts=0x0c31ca34,kFlags=0x0c31ce38,kCatalogue=0x0c30ecc0,kLabel=0x0d101000,kLabelTable=0x0d101100,kClear=0x0c0ff000,kPlace=0x0c0c6c20,kWrite=0x0c0c6a00,kRestore=0x0c0c6ca0;
struct Label final:idas3::UpgradeLabel{CallLog& calls;u32 write=0;explicit Label(CallLog& c):calls(c){}void name(float x,u32 text)override{calls.made(kPlace,kLabel,as_bits(x));calls.made(write,kLabel,text);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_upgrade_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kNew=0x0d102000;t.regions={{kPage+12,100,"page"},{kNew+12,100,"new page"}};t.scratch={{kNew,12,"new page"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"},{0x0d103000,64,"exceptions"}};t.prepare();CallLog calls{t.cpu};
    calls.replace({0x0c021960,0x0c145420,0x0c0219a0},-1,kLabel);{const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d103000;if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}Label label{calls};label.write=kWrite;calls.replace(kPlace,-1);t.cpu.watches.push_back({kPlace,[&](Cpu& c){calls.original.push_back({kPlace,c.r[4],c.fr[4]});}});calls.replace(kWrite,2);calls.replace(kClear,-1);calls.replace(kRestore,-1);
    m.w32(kLabel,kLabelTable);m.w32(kLabelTable+40,0);m.w32(kLabelTable+44,kClear);
    auto& p=overlay<idas3::UpgradePage>(m,kPage+12);auto& parts=overlay<idas3::Parts>(m,kParts);u64 updates=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const bool engine=t.chance(40);const int car=t.integer(0,34);const auto cat=[&](u32 o){return m.r32(kCatalogue+32*u32(car)+o);};
        for(u32 o=0;o<100;o+=4)m.w32(kPage+12+o,t.rng());p.updates=p.phase=0;p.show=idas3::kPanel;p.car=car;p.course=t.integer(0,int(cat(4))-1);p.label=kLabel;p.next=0;p.level_next=0;
        const u32 rows=engine?cat(24):m.r32(cat(0)+8*u32(p.course));p.rows=s32(engine?cat(28):m.r32(cat(0)+8*u32(p.course)+4));for(auto& f:parts.fitted)f=u8(t.integer(0,3));
        parts.step=u8(t.integer(0,p.rows-(t.chance(85)?1:0)));parts.fitted[8]=u8(engine?t.pick({5+parts.step,5+parts.step,t.integer(0,63)}):t.integer(0,5));p.bank=t.integer(0,200000);
        const u32 flags=t.pick({0u,0u,0x400u,0x800u,0xc00u,u32(t.rng())});m.w32(kFlags,flags);const idas3::UpgradeWork w{parts,flags,m.at(rows,4),rows};
        {   // how it opens
            const auto& c=overlay<idas3::CarCatalogue>(m,kCatalogue+32*u32(car));std::vector<s32> steps;for(int k=0;k<c.course_count;++k)steps.push_back(s32(m.r32(c.courses+8*u32(k)+4)));const idas3::Shop shop{car,nullptr,steps.data(),c.course_count,nullptr,0,nullptr,c.level_count};
            const auto course=parts.course;parts.course=u8(p.course);m.w32(0x0c31c9ac,u32(car));m.w32(0x0c31c9e4,u32(p.bank));for(u32 o=0;o<112;o+=4)m.w32(kNew+o,t.rng());auto& q=overlay<idas3::UpgradePage>(m,kNew+12);
            if(!t.compare("opens",i,[&]{t.cpu.r[4]=kNew;t.cpu.call(engine?0x0c116a20:0x0c115a20,kStack);return 0u;},[&]{q.font=0;if(engine)idas3::open_engine_page(q,w,shop,p.bank,m.r32(c.courses+8*u32(p.course)));else idas3::open_step_page(q,w,shop,p.bank);return 0u;}))return 1;
            parts.course=course;
        }
        if(parts.step>=p.rows&&!engine)p.phase=t.pick({5,6,7});                 // the step page would read the part at address 0
        for(int n=0;n<1100&&p.phase!=6;++n){
            if(n==20&&t.chance(20)&&p.phase==0)parts.step=u8(t.integer(0,p.rows-1));
            if(!t.compare(engine?"engine page":"step page",i*10000+u64(n),[&]{t.cpu.r[4]=kPage;return t.cpu.call(engine?0x0c116ea0:0x0c115f60,kStack);},[&]{return u32(engine?idas3::update_engine_page(p,w,label):idas3::update_step_page(p,w,label));})||!calls.same("upgrade",i))return 1;
            if(p.phase==9&&p.updates==140&&parts.step+1<p.rows)++parts.step;    // what the result screen has done in the meantime
            ++updates;
        }
        if(!t.compare("closed",i,[&]{t.cpu.r[4]=kPage;return t.cpu.call(engine?0x0c116ea0:0x0c115f60,kStack);},[&]{return u32(engine?idas3::update_engine_page(p,w,label):idas3::update_step_page(p,w,label));}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu upgrades, %llu updates",(unsigned long long)cases,(unsigned long long)updates);t.report(0x0c115ea0,0x0c117090,summary,start);
}
