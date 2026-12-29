// needs: rival/rival.cpp road/road.cpp
// Compares the original rival update 0C15B0A0 with update_rival().
//   rival_test <idas3_main_0C020000.bin> [random_cases] [drive_updates] [seed]
#include "rival_view.h"
using namespace verify;
namespace {
constexpr u32 kRival=0x0c15b0a0,kRivalEnd=0x0c15cd80,kPlayer=0x0c900f00,kPlayerShown=0x0c9008a4,kState=0x0c901c6c+716,kShown=0x0c90172c+168,kLine=0x0d800000;
constexpr u32 kProbes=0x0caa9764,kFound=0x0caa9864,kOpponent=0x0caa9868,kUpdates=0x0caa986c,kLength=0x0c271618;
struct RivalTest:Harness{
    u32 call_original(){cpu.r[4]=1;cpu.r[5]=1;cpu.call(kRival,kStack);return 0;}
    u32 call_readable(){RivalView view(m);idas3::update_rival(view.d);return 0;}
    bool check(const char* what,u64 i){return compare(what,i,[&]{return call_original();},[&]{return call_readable();});}

    // A winding line that stays on the made-up course.
    void place_line(){
        const int last=s32(m.r32(kLength+8*m.r32(0x0c9015cc)));m.w32(0x0c901728,kLine);
        float x=real(-100,100),z=real(-100,100),a=real(-3,3),turn=0;
        for(int i=0;i<=last+40;++i){
            overlay<idas3::Vec3>(m,kLine+12*i)={x,hill(x,z)+0.5f+real(-0.1f,0.1f),z};
            if(chance(20))turn=real(-0.35f,0.35f);
            const float home=std::atan2(-x,-z);if(std::hypot(x,z)>115){const float off=std::remainder(home-a,6.2831853f);a+=off>0?0.3f:-0.3f;}else a+=turn;
            x+=6*std::sin(a);z+=6*std::cos(a);
        }
    }
    void settings(){
        const int opponent=chance(30)?pick({13,16,21,22,23,31}):integer(0,31);
        m.w32(kOpponent,opponent);m.w32(0x0c9015f8,integer(0,33));m.w32(0x0c9015cc,integer(0,17));m.w32(0x0c9015d0,integer(0,31));m.w32(0x0c901644,integer(0,255));
        for(int i=0;i<8;++i)m.w32(0x0c901604+4*i,integer(0,31));m.w32(0x0c900954,kPlayerShown);
        auto& player=overlay<idas3::PlayerCar>(m,kPlayer);player.raining=chance(30);player.snow_course=chance(20);player.controls_cut=0;
        m.w32(kPlayerShown+80,integer(0,0x7fffffff)|0x8000);place_line();
    }
    void random_state(u64 i){
        if(i%4000==0)build_course(*this,pick({0,10}));
        if(i%8==0)settings();
        auto& car=overlay<idas3::RivalCar>(m,kState);auto& shown=overlay<idas3::CarSnapshot>(m,kShown);auto& player=overlay<idas3::PlayerCar>(m,kPlayer);
        const int last=s32(m.r32(kLength+8*m.r32(0x0c9015cc))),opponent=s32(m.r32(kOpponent));const float pi=3.14159f;
        car.active=!chance(1);car.reached_end=chance(10);car.line=integer(0,3);car.updates=integer(0,9999);
        int point=integer(0,last);
        if(chance(35)&&opponent==13)point=pick({29,30,40,41,109,110,120,121,259,260,285,286,329,330,340,341,494,495,535,536,719,720,735,736});
        if(chance(35)&&opponent==16)point=pick({314,315,320,321,341,342,360,361});
        if(chance(15)){const u32 row=0x0c271f2c+24*opponent+12*integer(0,1);point=s32(m.r32(row+4*integer(0,1)))+integer(-1,1);}
        if(chance(8))point=pick({0,1,last-1,last});
        point=std::max(0,std::min(point,last));
        car.line_point=((point+(chance(50)?integer(-3,3):pick({-66,-64,-63,0,63,64,65})))%(last+1)+last+1)%(last+1);
        const auto& near=overlay<idas3::Vec3>(m,kLine+12*point);const float off=chance(70)?0.5f:8.0f;
        car.position={near.x+real(-off,off),near.y+(chance(80)?real(-1,1):real(-4,4)),near.z+real(-off,off)};
        const auto& window=overlay<idas3::PaceWindow>(m,0x0c271e2c+8*opponent);
        player.course_point=point-(chance(40)?pick({window.ahead-1,window.ahead,window.ahead+1,window.behind-1,window.behind,window.behind+1}):integer(-20,20));
        player.controls_cut=chance(10);player.speed_ratio=real(0,1.1f);player.top_speed_kmh=real(100,250);
        car.speed=chance(8)?0:chance(15)?real(59,61):real(-2,190);car.travel=real(-pi,pi);car.travel_turn_rate=real(-0.1f,0.1f);
        car.facing=std::remainder(car.travel+pi+(chance(70)?real(-0.5f,0.5f):real(-3,3)),2*pi);car.turn_rate=real(-0.1f,0.1f);car.slide=real(-pi,pi);car.wobble_phase=real(-50,50);
        car.pitch=real(-pi,pi)*(chance(80)?0.1f:1);car.roll=real(-pi,pi)*(chance(80)?0.1f:1);if(chance(4)){car.pitch=real(-7,7);car.roll=real(-7,7);}car.pitch_rate=real(-0.1f,0.1f);car.roll_rate=chance(90)?real(-0.1f,0.1f):real(-4,4);
        car.drive_step={real(-1,1),real(-0.1f,0.1f),real(-1,1)};
        const bool pushed=chance(20);car.wall_push_x=pushed?real(-0.3f,0.3f):0;car.wall_push_z=pushed?real(-0.3f,0.3f):0;car.car_push_x=pushed?real(-0.3f,0.3f):0;car.car_push_z=pushed?real(-0.3f,0.3f):0;
        for(auto& v:car.weight_shift)v=chance(85)?real(-0.11f,0.11f):real(-1.5f,1.5f);
        for(auto& v:car.unknown_540)v={real(-1,1),real(-1,1),real(-1,1)};for(auto& v:car.wheel_turns)v=integer(0,65535);
        for(auto& v:shown.suspension)v=real(-0.07f,0.07f);shown.lights=integer(0,0x7fffffff);
        shown.position={car.position.x+real(-1,1),car.position.y+real(-0.3f,0.3f),car.position.z+real(-1,1)};
        m.w32(kPlayerShown+80,chance(92)?0x8000:0);m.w32(kUpdates,pick({0,777,778,779,780,5000}));m.w32(kFound,!chance(10));
        for(int k=0;k<4;++k){auto& p=overlay<idas3::RoadProbe>(m,kProbes+64*k);p.position=car.position;if(chance(60)){p.section=p.triangle=-1;}}
    }
    void start_drive(){
        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        build_course(*this,2);settings();auto& car=overlay<idas3::RivalCar>(m,kState);auto& shown=overlay<idas3::CarSnapshot>(m,kShown);
        const auto* line=&overlay<idas3::Vec3>(m,kLine);car.active=1;car.position=line[0];car.travel=std::atan2(line[1].x-line[0].x,line[1].z-line[0].z);
        car.facing=std::remainder(car.travel+3.14159f,6.2831853f);shown.position=car.position;
        for(int k=0;k<4;++k){auto& p=overlay<idas3::RoadProbe>(m,kProbes+64*k);p.section=p.triangle=-1;p.position=car.position;}
        overlay<idas3::PlayerCar>(m,kPlayer).course_point=0;
    }
    void drive(u64 i){                          // the player keeps roughly level, sometimes drifting out of the window
        auto& player=overlay<idas3::PlayerCar>(m,kPlayer);const auto& car=overlay<idas3::RivalCar>(m,kState);
        if(i%30==0)player.course_point=std::max(0,car.line_point+integer(-25,25));if(i%5400==5000)player.controls_cut=1;player.speed_ratio=0.4f;player.top_speed_kmh=200;
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: rival_test <idas3_main_0C020000.bin> [random_cases] [drive_updates] [seed]");return 2;}
    use_sh4_float_mode();static RivalTest t;
    if(!t.m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000,drive=argc>3?std::strtoull(argv[3],nullptr,10):100000;t.rng.seed(argc>4?std::strtoul(argv[4],nullptr,10):1);
    t.regions={{0x0c900000,0x4000,"race state"},{0x0caa9500,0x600,"probes and counters"}};t.scratch={kRoadScratch};t.prepare();
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){t.random_state(i);if(!t.check("random case",i))return 1;}
        for(u64 i=0;i<drive;++i){if(i%5400==0)t.start_drive();t.drive(i);if(!t.check("drive update",i))return 1;}
    }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu random states and %llu consecutive rival updates",(unsigned long long)cases,(unsigned long long)drive);
    t.report(kRival,kRivalEnd,summary,start);
}
