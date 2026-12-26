// needs: driving/start.cpp
// Compares the start of a race for the driving code (0C159720) with driving/start.cpp: from random leftovers of the last race, everything it writes.
//   driving_start_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../driving/start.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: driving_start_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kPlayer=0x0c31c99c,kPlaces=0x0d010000,kPointer=0x0c900954,kOperator=0x0c4004d8;
    // All of the driving code's memory, so that something it leaves alone shows as well.
    t.regions={{0x0c900000,0x1cc4,"player and settings"},{0x0c901cc4,0x2cc*8,"rivals"},{0x0caa94b4,0x860,"working values"},{0x0c91fb0c,512,"report"},{0x0c8ff360,0x200,"shared"},{0x0c31fd44,4,"crash sound"}};
    t.scratch.push_back({0x0caa9754,4,"steering wheel"});t.scratch.push_back({kPointer,4,"pointer"});t.prepare();
    t.cpu.stubs.push_back({0x0c15a380,0});              // asks the steering wheel; the answer is not used
    const auto word=[&](u32 a){return &overlay<s32>(m,a);};const auto real=[&](u32 a){return &overlay<float>(m,a);};
    const idas3::RaceFacts facts{word(0x0c9015cc),word(0x0c9015fc),word(0x0c9015c0),word(0x0c9015e0),word(0x0caa9868),word(0x0c901654),word(0x0c9015f8),word(0x0c901644),word(0x0c9015d0),word(0x0c9015f0),word(0x0c901600),word(0x0c9015c4),
        word(0x0c9015e4),word(0x0c9015d4),word(0x0c9015f4),word(0x0c9015ec),word(0x0c9015dc),word(0x0c901648),word(0x0c901604),word(0x0c901640),word(0x0c9015d8)};
    idas3::DrivingKnobs knobs{};const u32 used[]={0x0c900e40,0x0c8ff380,0x0c900ec0,0x0c900e54,0x0c90094c,0x0c900e4c,0x0c900e30,0x0c900ef8,0x0c900eb0},unused[]={0x0c90088c,0x0c900e7c,0x0c900950,0x0c90089c,0x0c90096c,0x0c900e3c,0x0c900ecc,0x0c900898,0x0c900e70,0x0c9008a0,0x0c900e38,0x0c900e78};
    for(int i=0;i<9;++i)knobs.used[i]=real(used[i]);for(int i=0;i<12;++i)knobs.unused[i]=real(unused[i]);knobs.unknown_c900efc=word(0x0c900efc);
    const idas3::StartTables tables{word(0x0c284ef4),word(0x0c285098),word(0x0c283e08),word(0x0c31fe9c),&overlay<idas3::RaceReport>(m,0x0c270b08)};
    idas3::WholeRace w{facts,knobs,tables,overlay<idas3::PlayerCar>(m,0x0c900f00),overlay<idas3::CarSnapshot>(m,0x0c9008a4),overlay<idas3::Drivetrain>(m,0x0c900e84),overlay<idas3::DrivingWork>(m,0x0caa9870),overlay<idas3::ContactWork>(m,0x0caa94b4),
        overlay<idas3::RaceReport>(m,0x0c91fb0c),&overlay<idas3::RivalCar>(m,0x0c901c6c),&overlay<idas3::CarSnapshot>(m,0x0c90172c),&overlay<idas3::RoadProbe>(m,0x0caa9764),&overlay<idas3::CarSnapshot>(m,0x0c8ff388),overlay<idas3::PlayerCar>(m,0x0c9009f0),
        *word(0x0c900ebc),*word(0x0caa986c),*word(0x0c901728),*word(0x0c31fd44),*word(0x0c8ff37c)};
    auto& player=overlay<idas3::PlayerData>(m,kPlayer);auto& setup=overlay<idas3::RaceSetup>(m,kPlayer);
    t.cpu.stubs.push_back({0x0c1f9e60,0});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(const auto& r:t.regions)for(u32 o=0;o<r.size;o+=4)m.w32(r.address+o,u32(t.rng()));m.w32(kPointer,0x0c9008a4);
        for(u32 o=0;o<sizeof(idas3::PlayerData);o+=4)m.w32(kPlayer+o,u32(t.rng()));
        const int course=t.integer(0,8),direction=t.integer(0,1);
        setup={t.integer(0,3),course,t.integer(0,1),direction,t.chance(30)?0:t.integer(0,34),t.integer(0,34),t.integer(0,30),0,t.integer(0,1)};player.manual=t.integer(0,1);player.round=t.integer(0,7);
        player.parts.fitted[8]=u8(t.integer(0,8));player.parts.course=u8(t.integer(0,4));
        idas3::RaceStart s{};s.course_direction=course*2+direction;s.unknown=t.integer(0,9);s.rival=t.chance(60)?t.integer(0,34):t.pick({-1,-2});s.line=s32(0x0d100000);s.line_of_evo5=s32(0x0d200000);
        for(auto* p:{&s.own,&s.rival_place}){p->position={t.real(-900,900),t.real(-9,900),t.real(-900,900)};p->rotation={t.real(-0.2f,0.2f),t.real(-3.2f,3.2f),0};}
        const int power=t.integer(-2,13),off=t.integer(0,1);m.w32(kOperator,u32(off));m.w32(kOperator+4,u32(power));
        const auto put=[&](u32 at,const idas3::Vec3& v){m.wf(at,v.x);m.wf(at+4,v.y);m.wf(at+8,v.z);};put(kPlaces,s.own.position);put(kPlaces+16,s.own.rotation);put(kPlaces+32,s.rival_place.position);put(kPlaces+48,s.rival_place.rotation);
        const u32 random=u32(t.integer(0,32767));t.cpu.stubs.back().second=random;
        if(!t.compare("start",i,[&]{
            auto& r=t.cpu.r;r[4]=u32(s.course_direction);r[5]=u32(s.unknown);r[6]=u32(s.line);r[7]=u32(s.line_of_evo5);
            const u32 stack[]={0,kPlaces,kPlaces+16,u32(s.rival),kPlaces+32,kPlaces+48};for(u32 k=0;k<6;++k)m.w32(kStack-64+4*k,stack[k]);
            t.cpu.call(0x0c159720,kStack-64);return 0u;},[&]{idas3::start_driving(w,s,player,power,off,int(random));return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu starts",(unsigned long long)cases);t.report(0x0c159720,0x0c159920,summary,start);
}
