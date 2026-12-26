// needs: display/cup_of_water.cpp
// Compares the cup of water with display/cup_of_water.cpp, over runs of consecutive updates.
//   cup_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../display/cup_of_water.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cup_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):1000000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kObject=0x0d010000,kMovement=0x0d011000,kEvents=0x0c900e5c;
    t.regions={{kObject,76,"cup"}};t.prepare();t.cpu.stubs.push_back({0x0c1fa9e0,0});auto& cup=overlay<idas3::CupOfWater>(m,kObject+4);auto& events=overlay<idas3::ContactEvents>(m,kEvents);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%500==0)cup={t.integer(0,100),t.integer(0,59),t.integer(-1,2),t.integer(-1,2),t.integer(0,5),t.integer(0,9),t.integer(0,2)};
        const auto depth=[&]{return t.chance(97)?0.0f:t.pick({-0.1f,0.0499f,0.05f,0.0502f,t.real(0,0.1f)});};
        events={depth(),depth(),t.chance(1),t.chance(1),t.chance(i/200%3?2:90)};const float x=t.chance(90)?t.real(0,1):t.pick({0.0f,0.02f,0.0201f,0.0199f});m.wf(kMovement,x);m.wf(kMovement+4,0);m.wf(kMovement+8,0);
        if(!t.compare("cup",i,[&]{t.cpu.r[4]=kObject;t.cpu.r[5]=kMovement;return t.cpu.call(0x0c17d2a0,kStack)*0;},[&]{idas3::update_cup(cup,events,x,overlay<idas3::Tilt[2][3]>(m,0x0c323be4));return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the cup of water",(unsigned long long)cases);t.report(0x0c17d2a0,0x0c17d600,summary,start);
}
