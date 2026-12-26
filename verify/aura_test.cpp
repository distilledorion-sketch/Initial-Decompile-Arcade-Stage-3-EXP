// needs: display/aura.cpp
// Compares the choice of aura for every driver level with display/aura.cpp.
//   aura_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../display/aura.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: aura_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kSelf=0x0d010000,kOwn=0x0d011000,kOther=0x0d012000;
    t.regions={{kSelf+176,16,"colours and strengths"}};t.scratch.push_back({kSelf,176,"other fields"});t.scratch.push_back({kSelf+192,64,"other fields"});t.scratch.push_back({0x0c380780,0x100,"exception records"});t.scratch.push_back({0x0cb53400,0x400,"exception records"});t.prepare();
    // Loading the model is replaced; the memory for its copy is refused, which ends the routine right after the choice.
    for(u32 r:{0x0c021960u,0x0c057920u,0x0c05a8e0u,0x0c1d4be0u,0x0c1d07e0u,0x0c021a60u})t.cpu.stubs.push_back({r,0});
    t.cpu.stubs.push_back({0x0c1d4c40,0});t.cpu.watches.push_back({0x0c1d4c40,[&](Cpu& c){m.w32(c.r[5],0x80000000);}});
    auto& self=overlay<idas3::AuraInMemory>(m,kSelf);self.car[0]=kOwn;self.car[1]=kOther;m.w32(kOwn,kOwn+16);m.w32(kOther,kOther+16);m.w32(kOwn+16+844,3);m.w32(kOther+16+844,5);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int level[2]={t.integer(-1,40),t.integer(-1,40)},streak[2]={t.integer(0,20),t.integer(0,20)};for(u32 k=0;k<2;++k){self.level[k]=level[k];self.streak[k]=streak[k];self.strength[k]=0;}
        if(!t.compare("aura",i,[&]{t.cpu.r[4]=kSelf;return t.cpu.call(0x0c17b0a0,kStack)*0;},[&]{
            for(u32 k=0;k<2;++k){const auto a=idas3::aura_for(level[k],streak[k],k==0);self.color[k]=a.color;self.strength[k]=a.strength;}return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pairs of drivers",(unsigned long long)cases);t.report(0x0c17b0a0,0x0c17b7e0,summary,start);
}
