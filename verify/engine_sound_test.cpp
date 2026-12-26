// needs: sound/engine_sound.cpp
// Compares the engine sound, over runs of consecutive updates, and the choice of engine equipment with sound/engine_sound.cpp.
//   engine_sound_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sound/engine_sound.h"
using namespace verify;
namespace {
constexpr u32 kSound=0x0ca9b4e8,kState=0x0c2fb3a4,kPops=0x0c2fbb1c,kParts=0x0c31ca34,kSelected=0x0c900954,kCar=0x0d010000,kPlayer=0x0d011000,kLoops=0x0d012000,kEnding=0x0c2f4de0;
constexpr u32 kCommand=0x0c1ed6a0,kPop=0x0c1424a0,kBlowOff=0x0c1424e0,kRandom=0x0c1f9e60,kSequence=0x0c1416a0,kPrepare=0x0c142580,kRace=0x0c31c99c;
struct Output final:idas3::EngineOutput{
    CallLog& calls;u32 random_value=0;explicit Output(CallLog& c):calls(c){}
    void loudness(int c,int v)override{calls.made(kCommand,c,0x10a5,v);}
    void pitch(int c,int v)override{calls.made(kCommand,c,0xa6,v);}
    void echo(int c,int v)override{calls.made(kCommand,c,0x40a5,v);}
    void pop()override{calls.made(kPop,7);}
    void blow_off()override{calls.made(kBlowOff,0);}
    int random()override{return int(random_value);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: engine_sound_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSound,0x60,"engine sound"},{kState,48,"its state"},{kPops,8,"pops"}};t.prepare();CallLog calls{t.cpu};calls.replace(kCommand,3);calls.replace(kPop,1);calls.replace(kBlowOff,1);calls.replace(kRandom,-1);calls.replace(kSequence,1);calls.replace(kPrepare,2);
    Output out{calls};auto& sound=overlay<idas3::EngineSound>(m,kSound);auto& state=overlay<idas3::EngineSoundState>(m,kState);auto& parts=overlay<idas3::Parts>(m,kParts);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(int again=0;again<40;++again){  // equipment
            for(u32 k=0;k<15;++k)m.w8(kParts+k,u8(t.rng()));m.w8(kParts,u8(t.integer(0,3)));for(u32 k=0;k<11;++k)if(t.chance(50))m.w8(kParts+4+k,0);m.w8(kParts+12,u8(t.pick({0,1,2,3,4,5,6,63,t.integer(0,255)})));
            const int car=t.integer(0,34);m.w32(kRace+16,u32(car));
            if(!t.compare("choice",i,[&]{return t.cpu.call(0x0c067a00,kStack)*0;},[&]{const auto c=idas3::choose_engine_sound(car,parts);calls.made(kSequence,4);calls.made(kPrepare,c.car,c.tuning);return 0u;})||!calls.same("choice",i))return 1;
            sound={};sound.car=t.integer(0,35);sound.model=sound.car;sound.tuning=t.integer(0,4);
            if(!t.compare("equipment",i,[&]{return t.cpu.call(0x0c0c3c60,kStack)*0;},[&]{idas3::choose_engine_equipment(sound,parts);return 0u;}))return 1;
        }
        if(t.chance(30))sound.misfires=1;
        // a drive
        for(int k=0;k<4;++k)sound.sent[k]={int(t.rng()),k,0,0};
        state={};state.lift_updates=30;state.lift_over=1;m.w32(kPops,0);m.w32(kPops+4,0);
        m.w32(kPlayer+8,kLoops);m.w32(kPlayer+12,u32(t.integer(1,2)));m.w32(kLoops+24,u32(t.pick({255,240,254})));m.w32(kLoops+52,u32(t.pick({255,240,254})));m.w32(kSelected,kCar);m.w8(kEnding,u8(t.chance(10)));
        if(t.chance(50)){sound.sent[2].loudness=t.integer(0,1);sound.sent[2].pitch=t.integer(0,1);}if(t.chance(50)){state.boost=t.integer(0,102);state.lift_over=0;state.lift_updates=t.integer(0,31);state.recover_updates=t.integer(0,2);}const float redline=m.rf(0x0c25cd08+24*u32(sound.model));int gear=t.integer(0,2);const float half=800+(redline-1200)*0.5f;float rpm=t.real(700,redline),pedal=t.real(0,1),target=1,slope=0;int surface=0;
        for(int update=0;update<300;++update){
            if(t.chance(3))target=float(t.pick({0,1,1,0,2}))*0.5f;if(t.chance(3))slope=t.real(-150,150);if(t.chance(2))gear=t.integer(0,6);if(t.chance(2))surface=t.pick({0,2,4,6,6,7});if(t.chance(1))m.w8(kEnding,u8(t.chance(10)));
            pedal=t.chance(10)?target:pedal+(target-pedal)*t.real(0,1);if(t.chance(20))pedal=t.pick({0.0f,0.01f,0.01005f,0.0101f,0.02f,0.02005f,0.0202f,0.6f,0.795f,0.798f,0.804f,0.9f,0.905f,0.96f,1.0f});rpm=std::min(std::max(rpm+slope,t.chance(1)?0.0f:600.0f),redline*1.05f);if(t.chance(5))rpm=half+t.real(0,80);
            for(u32 k=0;k<4;++k)m.w8(kCar+116+k,u8(t.chance(90)?surface:t.integer(0,255)));out.random_value=u32(t.integer(0,32767));calls.returns(kRandom,out.random_value);
            if(!t.compare("engine",i*1000+u64(update),[&]{auto& c=t.cpu;c.r[4]=kPlayer;c.r[5]=u32(gear);c.fr[4]=as_bits(rpm);c.fr[5]=as_bits(pedal);t.cpu.call(0x0c0c4360,kStack);return 0u;},[&]{
                idas3::EngineSoundWork w{sound,state,overlay<std::int32_t>(m,kPops),overlay<std::int32_t>(m,kPops+4),reinterpret_cast<const std::uint16_t*>(m.at(0x0c2fbb14,4)),overlay<idas3::EngineCurves>(m,m.r32(0x0c2fba84+4*u32(sound.model))),redline,
                    reinterpret_cast<const idas3::SoundLoop*>(m.at(kLoops,4)),int(m.r32(kPlayer+12)),overlay<idas3::CarSnapshot>(m,kCar),m.r8(kEnding)!=0,out};
                idas3::update_engine_sound(w,gear,rpm,pedal);return 0u;})||!calls.same("engine",i*1000+u64(update)))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& s:calls.seen)std::printf("%08X %llu  ",s.first,(unsigned long long)s.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu cars, each driven for five seconds",(unsigned long long)cases);t.report(0x0c0c4360,0x0c0c5100,summary,start);
}
