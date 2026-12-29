// Presents the game's memory to the readable race code, and records the sounds both sides ask for.
#pragma once
#include "test_course.h"
#include "../contact/contact.h"
#include <cmath>

namespace verify {
constexpr u32 kPlayer=0x0c900f00,kPlayerShown=0x0c9008a4,kReport=0x0c91fb0c,kContactWork=0x0caa94b4,kContactEvents=0x0c900e5c,kLogs=0x0d400000,kLogSize=0x10000;
constexpr u32 kSoundSwitch=0x0c31de55;
inline std::vector<u32> original_sounds,readable_sounds;

struct Sounds final:idas3::GameSounds{
    Memory& m;explicit Sounds(Memory& memory):m(memory){}
    void effect(int number)override{if(m.r8(kSoundSwitch)!=1)readable_sounds.push_back(u32(number));}
    void engine(int gear,float rpm,float accelerator)override{for(u32 v:{0xe0000000u|u32(gear),as_bits(rpm),as_bits(accelerator)})readable_sounds.push_back(v);}
};
inline void watch_sounds(Cpu& cpu){
    cpu.watches.push_back({0x0c141fc0,[](Cpu& c){original_sounds.push_back(c.r[4]);}});
    cpu.watches.push_back({0x0c142860,[](Cpu& c){for(u32 v:{0xe0000000u|c.r[5],c.fr[4],c.fr[6]})original_sounds.push_back(v);}});
}
inline bool same_sounds(const char* what,u64 index){
    const bool same=original_sounds==readable_sounds;
    if(!same){std::printf("MISMATCH in %s %llu, sounds: original",what,(unsigned long long)index);for(u32 v:original_sounds)std::printf(" %X",v);std::printf("  readable");for(u32 v:readable_sounds)std::printf(" %X",v);std::puts("");}
    original_sounds.clear();readable_sounds.clear();return same;
}
// The report points into lists of places, depths and times.
inline void place_logs(Memory& m,int wall_hits,int gutter_runs){
    auto& r=overlay<idas3::DriveReport>(m,kReport);const int walls=std::min(wall_hits,99),gutters=std::min(gutter_runs,98);
    r.next_wall_place=kLogs+12*walls;r.next_wall_depth=kLogs+0x4000+4*walls;r.next_wall_segment=kLogs+0x6000+4*walls;
    r.next_gutter_place=kLogs+0x8000+12*gutters;r.next_gutter_segment=kLogs+0xc000+4*gutters;
}
inline idas3::HitLog logs(Memory& m){
    return {{&overlay<idas3::Vec3>(m,kLogs),kLogs},{&overlay<float>(m,kLogs+0x4000),kLogs+0x4000},{&overlay<s32>(m,kLogs+0x6000),kLogs+0x6000},
        {&overlay<idas3::Vec3>(m,kLogs+0x8000),kLogs+0x8000},{&overlay<s32>(m,kLogs+0xc000),kLogs+0xc000}};
}
inline void run_contact(Memory& m){
    using namespace idas3;const RoadMesh road=course(m);const HitLog log=logs(m);Sounds sounds(m);
    Contact c{overlay<PlayerCar>(m,kPlayer),overlay<CarSnapshot>(m,m.r32(0x0c900954)),overlay<ContactWork>(m,kContactWork),overlay<ContactEvents>(m,kContactEvents),
        overlay<DriveReport>(m,kReport),log,overlay<CarShape>(m,0x0c2700f4+44*m.r32(0x0c901654)),s32(m.r32(0x0c92de30)),road,sounds};
    update_contact(c);
}
}   // namespace verify
