// needs: time_attack/ranking_screens.cpp
// Compares which ranking table is shown when with time_attack/ranking_screens.cpp.
//   time_attack_ranking_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../time_attack/ranking_screens.h"
using namespace verify;
namespace {constexpr u32 kScreen=0x0d010000,kShow=kScreen+0x58,kTail=kScreen+124,kTable=0x0d011000,kObject=0x0d012000,kLast=0x0c2ef2a0,kSetup=0x0c31c99c,kLeave=0x0c380010,kRest=0x0c380020,kTen=0x0c1bda20,kCars=0x0c1bdc00,kChoice=0x0c1bd9a0;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: time_attack_ranking_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kShow,36,"show"},{kLast,4,"last course"},{kTail,1,"changed"},{kTail+36,4,"time left"}};t.scratch={{kObject,0x100,"object"},{kScreen+324,32,"screen"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    calls.replace({0x0c02fa60,0x0c04be00,0x0c04bf00,0x0c04bfe0,0x0c078680,0x0c078720,0x0c1f65c0,0x0c1f6610,0x0c1f67e0,0x0c1f6ac0,0x0c1fbd60,0x0c1fcc60,kRest},-1);calls.replace(kLeave,1);calls.replace(kChoice,3);
    cpu.stubs.push_back({kTen,0});cpu.stubs.push_back({kCars,0});for(u32 routine:{kTen,kCars})cpu.watches.push_back({routine,[&calls,&m,routine](Cpu& c){calls.original.push_back({routine,c.r[5],c.r[6],c.r[7],m.r32(c.r[15]),routine==kTen?m.r32(c.r[15]+4):0});}});
    m.w32(kScreen+12,kTable);m.w32(kTable+40,0);m.w32(kTable+44,kLeave);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        auto& screen=overlay<idas3::RankingScreenInMemory>(m,kScreen);auto& show=screen.show;const int table=t.integer(0,17);show={table/2,t.pick({0,1,1,2,899,t.integer(0,900)}),table,1,t.integer(0,1),t.integer(0,1),t.integer(0,3),t.pick({0,1,120}),0};screen.page=kObject;m.w32(kLast,u32(t.chance(80)?show.item:t.integer(0,8)));screen.changed=u8(t.integer(0,1));screen.step=7;screen.total_left=t.pick({0,1,-1,100});
        m.w8(0x0c92ed40,u8(t.chance(30)?t.pick({0x10,0x20,0x30}):0x8f&t.rng()));m.w8(0x0c92ed00,u8(t.chance(30)?0x10:0xef&t.rng()));
        if(!t.compare("show",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c02f1c0,kStack);return 0u;},[&]{bool changed=screen.changed!=0,leave=false;const auto p=idas3::update_ranking_show(show,overlay<s32>(m,kLast),screen.total_left,changed,u8(m.r8(0x0c92ed40)),u8(m.r8(0x0c92ed00)),leave);screen.changed=changed;
            calls.made(kChoice,kObject,p.page,p.by_car);if(p.by_car)calls.made(kCars,p.course,p.direction,p.wet,p.page,0);else calls.made(kTen,p.course,p.direction,p.wet,-1,0);if(leave)calls.made(kLeave,kScreen);return 0u;})||!calls.same("show",i))return 1;
        // after a time attack
        const int updates=t.integer(0,300),place=t.integer(0,9),course=t.integer(0,8),direction=t.integer(0,1),wet=t.integer(0,1);m.w32(kSetup+28,u32(course*2+t.integer(0,1)));m.w32(kSetup+12,u32(direction));m.w32(kSetup+32,u32(wet));
        m.w32(kScreen+324,kObject);m.w32(kScreen+328,kObject);m.w32(kScreen+332,u32(updates));m.w32(kScreen+336,u32(place));m.w32(kScreen+340,0);m.w32(kScreen+344,kObject);m.w32(kObject+16,1);
        if(!t.compare("own row",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c07f340,kStack);return 0u;},[&]{calls.made(kTen,course,direction,wet,place,idas3::own_row_lit(updates,place)?place:-1);return 0u;})||!calls.same("own row",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of both screens",(unsigned long long)cases);t.report(0x0c02f1c0,0x0c02f7a0,summary,start);
}
