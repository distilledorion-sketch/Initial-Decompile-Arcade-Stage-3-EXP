// needs: race/race.cpp race/collision.cpp driving/driving.cpp rival/rival.cpp contact/contact.cpp road/road.cpp
// Runs whole race updates, original 0C159920 against update_race(): both cars, their collision, road, walls, falling off,
// and the sounds. The original runs with all its own helpers.
//   race_test <idas3_main_0C020000.bin> [updates] [seed]
#include "driving_view.h"
#include "game_state.h"
#include "rival_view.h"
#include "../race/race.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0c159920,kShared=0x0c8ff388,kSafeSnapshot=0x0c8ff580,kSafeCar=0x0c9009f0,kSeed=0x0c37c778,kCrashReady=0x0c31fd44,kGap=0x0c901650,kLine=0x0d800000;
constexpr u32 kRival=0x0c901c6c+716,kRivalShown=0x0c90172c+168,kLength=0x0c271618,kRaceUpdates=1800;
struct RaceTest:Harness{
    float gap=0;double off_line=0;u64 crashes=0,wall_hits=0,returns=0,jumps=0,gutters=0;
    void call_readable(){
        using namespace idas3;m.wf(kGap,gap);m.w32(0x0c9015d4,m.r32(0x0c4004d8));
        DrivingView driving(m);RivalView rival(m);const HitLog log=logs(m);Sounds sounds(m);
        Contact contact{overlay<PlayerCar>(m,kPlayer),overlay<CarSnapshot>(m,m.r32(0x0c900954)),overlay<ContactWork>(m,kContactWork),overlay<ContactEvents>(m,kContactEvents),
            overlay<DriveReport>(m,kReport),log,overlay<CarShape>(m,0x0c2700f4+44*m.r32(0x0c901654)),s32(m.r32(0x0c92de30)),rival.road,sounds};
        Race race{driving.d,contact,rival.d,&overlay<CarSnapshot>(m,kShared),overlay<CarSnapshot>(m,kSafeSnapshot),overlay<PlayerCar>(m,kSafeCar),&overlay<CarShape>(m,0x0c2700f4),
            overlay<s32>(m,kCrashReady),overlay<u32>(m,kSeed),overlay<s32>(m,0x0c900ebc),(m.r8(0x0c92ed00)&0x80)!=0,&overlay<float>(m,0x0caa9718)};
        update_race(race);driving.finish();
    }
    void place_line(){
        const int last=s32(m.r32(kLength+8*m.r32(0x0c9015cc)));m.w32(0x0c901728,kLine);float x=real(-60,60),z=real(-60,60),a=real(-3,3),turn=0;
        for(int i=0;i<=last+40;++i){
            overlay<idas3::Vec3>(m,kLine+12*i)={x,hill(x,z)+0.5f,z};if(chance(15))turn=real(-0.12f,0.12f);
            const float home=std::remainder(std::atan2(-x,-z)-a,6.2831853f);a+=std::hypot(x,z)>85?(home>0?0.14f:-0.14f):turn;x+=6*std::sin(a);z+=6*std::cos(a);
        }
    }
    void start_race(){
        for(const Region& r:regions)if(r.address!=kSeed)std::memset(m.at(r.address,4),0,r.size);
        build_course(*this,pick({0,1,3}),1.5f,pick({2,10,60}));m.w32(kSeed,integer(0,0x7fffffff));m.w32(0x0c900954,kPlayerShown);m.w8(0x0c92ed00,chance(20)?0x80:0);
        const int id=integer(0,34);m.w32(0x0c901654,id);m.w32(0x0c9015cc,chance(40)?integer(6,7):integer(0,17));m.w32(0x0c9015f0,integer(0,63));m.w32(0x0c9015c4,integer(0,1));m.w32(0x0c9015e8,128);
        const int opponent=integer(0,31);m.w32(0x0c9015e0,opponent);m.w32(0x0caa9868,opponent);m.w32(0x0c9015f8,integer(0,33));m.w32(0x0c9015d0,integer(0,15));m.w32(0x0c901644,integer(0,15));
        for(int i=0;i<8;++i)m.w32(0x0c901604+4*i,integer(0,15));m.w32(0x0c9015e4,chance(25));m.w32(0x0c4004d8,chance(30));
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c2f4bc8,0);                    // the start sequence is over: the accelerator works
        m.w8(kSoundSwitch,chance(10));place_line();place_logs(m,0,0);
        const auto* line=&overlay<idas3::Vec3>(m,kLine);auto& car=overlay<idas3::PlayerCar>(m,kPlayer);auto& shown=overlay<idas3::CarSnapshot>(m,kPlayerShown);
        car.position=shown.position={line[1].x+3,line[1].y,line[1].z};car.facing=car.facing_total=car.travel=car.travel_total=std::remainder(std::atan2(line[2].x-line[1].x,line[2].z-line[1].z)+3.14159f,6.2831853f);
        car.layout=static_cast<idas3::DriveLayout>(m.r32(0x0c284ef4+4*u32(id)));car.accelerator_history=s32(m.r32(0x0c285098+4*u32(id)));car.raining=chance(25);car.snow_course=m.r32(0x0c9015cc)>15;for(auto& s:car.surface)s=16;
        shown.flags=0x8000u|u32(id);overlay<idas3::Drivetrain>(m,0x0c900e84).gear=1;overlay<idas3::DrivingWork>(m,0x0caa9870).turn_in_interval_mask=0xf;
        if(chance(15))overlay<idas3::Drivetrain>(m,0x0c900e84).tachometer_rpm=-500;
        auto& rival=overlay<idas3::RivalCar>(m,kRival);auto& other=overlay<idas3::CarSnapshot>(m,kRivalShown);rival.active=!m.r32(0x0c9015e4);rival.position=other.position=line[0];
        rival.travel=std::atan2(line[1].x-line[0].x,line[1].z-line[0].z);rival.facing=std::remainder(rival.travel+3.14159f,6.2831853f);other.flags=m.r32(0x0c9015f8);
        for(int k=0;k<4;++k)for(auto* p:{&overlay<idas3::RoadProbe>(m,0x0caa9764+64*k),&overlay<idas3::ContactWork>(m,kContactWork).road_probe[k],&overlay<idas3::ContactWork>(m,kContactWork).wall_probe[k]}){p->section=p->triangle=-1;p->position=car.position;}
        overlay<idas3::CarSnapshot>(m,kShared)=shown;overlay<idas3::CarSnapshot>(m,kShared+168)=other;
        overlay<idas3::PlayerCar>(m,kSafeCar)=car;overlay<idas3::CarSnapshot>(m,kSafeSnapshot)=shown;
    }
    // A simple driver: aim for a point a little further along the line, with some carelessness.
    void drive(u64 i){
        auto& car=overlay<idas3::PlayerCar>(m,kPlayer);const auto* line=&overlay<idas3::Vec3>(m,kLine);const auto& aim=line[car.course_point+2+int(car.speed/12)];
        static float careless=0,gas=1,brake=0;if(chance(2))careless=chance(70)?0:real(-60,60);if(chance(2)){gas=pick({1.0f,1.0f,0.6f,0.0f});brake=pick({0.0f,0.0f,0.0f,0.5f,1.0f});}
        const float wanted=std::remainder(std::atan2(aim.x-car.position.x,aim.z-car.position.z)+3.14159f-car.facing,6.2831853f);
        const float wheel=128-std::max(-100.0f,std::min(100.0f,wanted*160))+careless;m.w16(0x0c92f0e0,u32(std::max(0.0f,std::min(255.0f,wheel)))<<8);
        m.w16(0x0c92f0e2,u32(gas*200)<<8);m.w16(0x0c92f0e4,u32(brake*200)<<8);m.w8(0x0c92ed40,chance(3)?pick({0x10,0x20,0x20}):0);
        gap=real(-150,150);m.w32(0x0c92de30,u32(i%kRaceUpdates)*17);
        auto& other=overlay<idas3::CarSnapshot>(m,kShared+168);auto& rival=overlay<idas3::RivalCar>(m,kRival);
        if(chance(2)){                          // bring the other car alongside
            const bool behind=chance(30);const float a=behind?car.facing:real(-3.2f,3.2f),d=chance(25)?real(0.01f,0.6f):real(0.5f,6);const idas3::Vec3 p{car.position.x+d*std::sin(a),car.position.y+real(-0.5f,0.5f),car.position.z+d*std::cos(a)};
            other.position=p;other.facing=behind?car.facing:real(-3.2f,3.2f);other.pitch=real(-0.2f,0.2f);other.roll=real(-0.1f,0.1f);if(rival.active){rival.position=p;rival.facing=other.facing;}
        }
        if(chance(1)&&chance(40))car.speed=real(0,4);
        if(chance(1)&&chance(5))car.gutter_runs=integer(94,98);
        if(chance(1)&&chance(30)){car.surface[integer(0,3)]=28;}
        if(chance(1)&&chance(20)){const auto& p=line[integer(0,500)];car.position={p.x,p.y+real(0,0.8f),p.z};car.speed=real(0,60);}      // somewhere else on the course
        if(chance(1)&&chance(20))car.position.x=chance(50)?kHalf+real(-1.5f,3):-kHalf-real(-1.5f,3);                                            // over the edge
        // Lost, or stuck against a wall? Start again from the line, already rolling.
        static idas3::Vec3 was{0,0,0};bool stuck=false;if(i%120==0){stuck=std::hypot(was.x-car.position.x,was.z-car.position.z)<3;was=car.position;}
        if(stuck||(chance(2)&&std::hypot(line[car.course_point].x-car.position.x,line[car.course_point].z-car.position.z)>12)){
            const int at=integer(0,500);car.position=line[at];car.speed=car.previous_speed=real(0,40);overlay<idas3::Drivetrain>(m,0x0c900e84).gear=integer(1,4);
            car.facing=car.facing_total=car.travel=car.travel_total=std::remainder(std::atan2(line[at+1].x-line[at].x,line[at+1].z-line[at].z)+3.14159f,6.2831853f);car.turn_rate=car.travel_turn_rate=0;car.course_point=at;
        }
        auto& shown=overlay<idas3::CarSnapshot>(m,kPlayerShown);if(i%kRaceUpdates>1700)shown.flags|=0x2000;
        off_line+=std::hypot(line[car.course_point].x-car.position.x,line[car.course_point].z-car.position.z);
    }
    void tally(const idas3::PlayerCar& before){
        const auto& car=overlay<idas3::PlayerCar>(m,kPlayer);crashes+=car.touching_car&&!before.touching_car;wall_hits+=car.wall_hits>before.wall_hits;jumps+=car.jumps>before.jumps;gutters+=car.gutter_runs>before.gutter_runs;
        int off=0;for(auto s:before.surface)off+=(s&0xf0)==0;returns+=std::memcmp(&car,&overlay<idas3::PlayerCar>(m,kSafeCar),sizeof car)==0&&car.unknown_120==0&&off==0&&car.position.x==before.position.x&&car.speed==before.speed&&car.speed>0;
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: race_test <idas3_main_0C020000.bin> [updates] [seed]");return 2;}
    use_sh4_float_mode();static RaceTest t;Memory& m=t.m;
    if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 updates=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{0x0c900000,0x2800,"race state"},{0x0c8ff000,0x800,"shared snapshots"},{0x0caa9400,0xa00,"contact and driving work"},{kReport,0x44,"report"},{kLogs,kLogSize,"hit lists"},
        {0x0c31de40,0x40,"sound"},{kCrashReady,4,"crash sound"},{kSeed,4,"random seed"}};
    t.scratch={kRoadScratch,{0x0c401b04,1248,"collision records"},{0x0ca9b360,392,"collision points"}};t.prepare();watch_sounds(t.cpu);
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<updates;++i){
            if(i%kRaceUpdates==0)t.start_race();
            t.drive(i);const idas3::PlayerCar before=overlay<idas3::PlayerCar>(m,kPlayer);
            if(!t.compare("race update",i,[&]{t.cpu.fr[4]=as_bits(t.gap);t.cpu.call(kRace,kStack);return 0;},[&]{t.call_readable();return 0;})||!same_sounds("race update",i))return 1;
            t.tally(before);
        }
    }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    char summary[200];std::snprintf(summary,sizeof summary,"%llu race updates (%llu car contacts, %llu wall hits, %llu jumps, %llu gutter runs; average %.1f m from the line)",(unsigned long long)updates,
        (unsigned long long)t.crashes,(unsigned long long)t.wall_hits,(unsigned long long)t.jumps,(unsigned long long)t.gutters,t.off_line/double(updates));
    t.report(0x0c157880,0x0c158000,summary,start);
    if(std::getenv("COVERAGE"))for(const auto& r:{std::pair<u32,u32>{0x0c0bf9e0,0x0c0c0760},{0x0c159920,0x0c159a40}})for(u32 pc=r.first;pc<r.second;pc+=2)if(!t.covered.count(pc))std::printf("%08X\n",pc);
}
