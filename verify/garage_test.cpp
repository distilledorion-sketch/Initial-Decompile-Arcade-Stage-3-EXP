// needs: garage/garage.cpp story/screens_result.cpp story/selection.cpp story/rivals.cpp
// Compares the shop after a race with garage/garage.cpp, for all 35 cars and their real lists of parts; and how the points are banked before it (story/screens_result.cpp).
//   garage_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens_result.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kResult=0x0d011000,kObject=0x0d012000,kCarObject=0x0d013000,kTable=0x0d014000,kCode=0x0d015000,kHeap=0x0d016000;
constexpr u32 kParts=0x0c31ca34,kFlags=0x0c31ce38,kBank=0x0c31c9e4,kCar=0x0c31c9ac,kCatalogue=0x0c30ecc0;
struct Random final:idas3::RandomNumber{std::vector<u32> numbers;std::size_t at=0;u32 next()override{if(at>=numbers.size())throw Fault("out of random numbers");return numbers[at++];}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: garage_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kParts,16,"parts"},{kFlags,4,"flags"},{kBank,4,"points"},{kSelf+8,4,"earned"},{kSelf+276,4,"points before"},{kResult+52,16,"shown points"},{kSelf+272,4,"offer object"},{kSelf+284,12,"offer"}};
    t.scratch.push_back({kSelf,0x400,"result screen"});t.scratch.push_back({kResult,0x100,"result"});t.scratch.push_back({kObject,0x100,"offer"});t.scratch.push_back({0x0c380780,0x40,"exception records"});t.scratch.push_back({0x0cb53400,0x200,"exception records"});t.prepare();
    CallLog calls{t.cpu};for(u32 at=kCode;at<kCode+0x20;at+=8){m.w16(at,0x000b);m.w16(at+2,0x0009);}
    for(u32 slot:{16u,32u,40u}){m.w32(kTable+slot,0);m.w32(kTable+slot+4,slot==16?kCode+8:kCode);}
    calls.replace(kCode+8,1);calls.replace({kCode,0x0c059f80,0x0c1d0940,0x0c0c4f60,0x0c1416a0,0x0c141ec0,0x0c142fc0,0x0c029040,0x0c0283c0,0x0c028400,0x0c028480,0x0c0284c0,0x0c028500,0x0c028540,0x0c028580,0x0c0285c0,0x0c0286c0,0x0c028720,0x0c0287a0},-1);
    for(u32 a:{0x0c021960u,0x0c021ee0u,0x0c077c80u})calls.replace(a,-1,kHeap);calls.replace(0x0c0ec160,-1,kResult);for(u32 a:{0x0c1175a0u,0x0c116a20u,0x0c115a20u})calls.replace(a,-1,kObject);
    Random random;calls.replace(0x0c1f9e60,-1);t.cpu.watches.push_back({0x0c1f9e60,[&](Cpu&){calls.returns(0x0c1f9e60,random.next());}});
    u64 offers[4]{},fitted=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int car=t.integer(0,34);const auto& c=overlay<idas3::CarCatalogue>(m,kCatalogue+32*u32(car));m.w32(kCar,u32(car));
        std::vector<const idas3::TuningStep*> courses;std::vector<s32> steps;for(int k=0;k<c.course_count;++k){courses.push_back(&overlay<idas3::TuningStep>(m,m.r32(c.courses+8*u32(k))));steps.push_back(s32(m.r32(c.courses+8*u32(k)+4)));}
        const idas3::Shop shop{car,courses.data(),steps.data(),c.course_count,&overlay<idas3::DressUp>(m,c.dress_up),c.dress_up_count,&overlay<idas3::EngineLevel>(m,c.levels),c.level_count};
        auto& p=overlay<idas3::Parts>(m,kParts);p.course=u8(t.integer(0,c.course_count-1));const bool finished=t.chance(50);p.step=u8(finished?t.integer(0,c.level_count-1):t.integer(0,steps[p.course]-1));
        p.offer=u8(t.integer(0,std::max(0,c.dress_up_count-1)));p.visits=u8(t.integer(0,2));for(auto& f:p.fitted)f=u8(t.integer(0,3));p.fitted[idas3::Engine]=u8(finished?(t.chance(50)?shop.levels[p.step].level-t.integer(0,1):t.pick({5,62,63,6,t.integer(6,63)})):t.integer(0,t.chance(20)?63:5));
        m.w32(kFlags,(t.rng()&~0xc03u)|(finished?0x400u:0)|(finished&&t.chance(20)?0x800u:0)|(t.chance(90)?u32(t.integer(1,3)):0));m.w32(kBank,u32(t.chance(50)?t.integer(0,150000):t.integer(0,1000000)));
        m.w32(kSelf+268,kCarObject);
        {   // the offer
            const s32 bank=t.chance(3)?999999999+t.integer(-3000,3000):s32(m.r32(kBank)),earned=t.integer(0,20000);const bool lost=t.chance(20);
            for(u32 at=0;at<72;at+=4)m.w32(kResult+at,0);m.w32(kResult+48,u32(earned));m.w8(kResult+56,lost);m.w32(kResult+52,u32(bank));m.w32(kSelf+304,kTable);m.w32(kSelf+272,0);m.w32(kSelf+292,0);m.w32(kObject,kTable);
            random.numbers.clear();for(int k=0;k<40;++k)random.numbers.push_back(t.rng()>>1);random.at=0;
            if(!t.compare("offer",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c06fa00,kStack);m.w32(kSelf+288,0);return 0u;},[&]{random.at=0;
                const auto b=idas3::bank_points(overlay<idas3::ShownPoints>(m,kResult+52),earned,lost,overlay<s32>(m,kBank));m.w32(kSelf+8,u32(b.earned));m.w32(kSelf+276,u32(b.points_before));if(!idas3::result_has_music(0,m.r32(kFlags)))throw Fault("no music");
                const auto o=idas3::choose_offer(p,shop,s32(m.r32(kBank)),overlay<u32>(m,kFlags),random);m.w32(kSelf+284,u32(o.goal));m.w32(kSelf+288,0);if(o.offer!=idas3::Offer::Nothing){m.w32(kSelf+272,kObject);m.w32(kSelf+292,u32(o.offer));calls.made(kCode+8,kObject);}++offers[1+int(o.offer)];return 0u;})||!calls.same("offer",i))return 1;
        }
        const auto commit=[&](const char* what,u32 routine,const std::function<void()>& readable){return t.compare(what,i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;});};
        if(m.r32(kFlags)&0x400){
            if(p.step<c.level_count&&!commit("raise engine",0x0c0710e0,[&]{idas3::raise_engine(p,shop,overlay<u32>(m,kFlags));}))return 1;
        }else{++fitted;if(!commit("fit step",0x0c071300,[&]{idas3::fit_tuning_step(p,shop,overlay<u32>(m,kFlags));}))return 1;}
        if(c.dress_up_count){
            if(!commit("buy",0x0c071160,[&]{idas3::buy_dress_up(p,shop,overlay<s32>(m,kBank));}))return 1;
            if(!commit("next",0x0c0712c0,[&]{idas3::show_next_dress_up(p,shop);}))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("offered: nothing %llu, tuning step %llu, engine level %llu, dress-up %llu; steps fitted %llu\n",(unsigned long long)offers[0],(unsigned long long)offers[1],(unsigned long long)offers[2],(unsigned long long)offers[3],(unsigned long long)fitted);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu visits to the shop",(unsigned long long)cases);t.report(0x0c06fa00,0x0c0717c0,summary,start);
}
