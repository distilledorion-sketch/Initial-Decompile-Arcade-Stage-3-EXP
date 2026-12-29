// needs: sound/tyre_sound.cpp
// Compares the tyre squeal with sound/tyre_sound.cpp.
//   tyre_sound_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sound/tyre_sound.h"
using namespace verify;
namespace {
constexpr u32 kStart=0x0c1435c0,kLoudness=0x0c143400,kStop=0x0c1433c0,kRandom=0x0c1f9e60,kObjects=0x0c8ff1cc;
struct Output final:idas3::TyreOutput{
    CallLog& calls;int value=0;explicit Output(CallLog& c):calls(c){}
    void start(int s)override{calls.made(kStart,77,s,1);}
    void loudness(int v)override{calls.made(kLoudness,77,v);}
    void stop()override{calls.made(kStop,77);}
    int random()override{return value;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: tyre_sound_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{0x0c8ff1c0,0x2c,"tyre sound"},{0x0c31de54,16,"request"}};t.prepare();CallLog calls{t.cpu};calls.replace(kStart,3);calls.replace(kLoudness,2);calls.replace(kStop,1);calls.replace(kRandom,-1);
    Output out{calls};idas3::TyreSound s{};idas3::TyreSquealRequest q{};m.w32(kObjects+4,77);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%600==0){s.phase=t.integer(0,2);s.updates=t.integer(0,200);}
        if(t.chance(3))q.surface=t.pick({0,2,4});if(t.chance(5))q.strength=t.pick({t.real(0,0.03f),t.real(0.28f,0.36f),t.real(0.45f,0.55f),t.real(0,1),0.0264f,0.024f,0.33f,0.3f,0.5f});
        q.requested=t.chance(i/600%2?99:60);q.muted=t.chance(1);out.value=t.integer(0,32767);calls.returns(kRandom,u32(out.value));
        m.wf(0x0c8ff1c0,q.strength);m.wf(0x0c8ff1c4,s.loudness);m.w8(0x0c8ff1c8,q.requested);m.w32(0x0c8ff1e4,u32(s.phase));m.w32(0x0c8ff1e8,u32(s.updates));m.w8(0x0c31de55,q.muted);m.w32(0x0c31de60,u32(q.surface));
        if(!t.compare("tyre sound",i,[&]{return t.cpu.call(0x0c142120,kStack)*0;},[&]{idas3::update_tyre_sound(s,q,out);m.wf(0x0c8ff1c4,s.loudness);m.w8(0x0c8ff1c8,q.requested);m.w32(0x0c8ff1e4,u32(s.phase));m.w32(0x0c8ff1e8,u32(s.updates));return 0u;})||!calls.same("tyre sound",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the tyre squeal",(unsigned long long)cases);t.report(0x0c142120,0x0c1423f0,summary,start);
}
