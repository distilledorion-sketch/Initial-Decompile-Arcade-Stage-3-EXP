// needs: driving/driving.cpp
// Runs the original driving routine (0C15CEC0) and the readable update_driving() on identical memory and requires every
// byte they leave behind to be the same.
//
//   driving_test <idas3_main_0C020000.bin> [random_cases] [drive_updates] [seed]
#include "driving_view.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace sh4;
namespace {
constexpr u32 kDriving=0x0c15cec0,kDrivingEnd=0x0c15ec98,kStack=0x0dff0000,kLine=0x0d800000,kPublishedCar=0x0c9008a4;
constexpr u32 kCar=0x0c900f00,kEngine=0x0c900e84,kWork=0x0caa9870,kReport=0x0c91fb0c;
struct Region{u32 address,size;const char* name;};
constexpr Region kRegions[]={{0x0c900000,0x2000,"race state"},{0x0caa9800,0x600,"driving work"},{0x0c91fb00,0x80,"report"},{0x0c31de00,0x80,"sound"},{0x0c8ff000,0x800,"sound request"},{0x0c92ec00,0x600,"inputs"}};

using verify::overlay;
void run_readable(Memory& m){verify::DrivingView view(m);idas3::update_driving(view.d);view.finish();}

struct Test{
    Memory m;Cpu cpu{m};std::mt19937 rng;std::unordered_set<u32> covered;u64 compared=0;
    std::vector<u8> before[std::size(kRegions)],original[std::size(kRegions)];
    float real(float lo,float hi){return std::uniform_real_distribution<float>(lo,hi)(rng);}
    int integer(int lo,int hi){return std::uniform_int_distribution<int>(lo,hi)(rng);}
    bool chance(int percent){return integer(1,100)<=percent;}
    template<class T>T pick(std::initializer_list<T> v){return *(v.begin()+integer(0,int(v.size())-1));}

    bool compare(const char* what,u64 index){
        for(std::size_t i=0;i<std::size(kRegions);++i)before[i].assign(m.at(kRegions[i].address,4),m.at(kRegions[i].address,4)+kRegions[i].size);
        m.journal.clear();m.journalling=true;cpu.call(kDriving,kStack);m.journalling=false;
        for(const auto& w:m.journal){
            bool known=w.address<kStack&&w.address>=kStack-512;
            for(const Region& r:kRegions)known|=w.address>=r.address&&w.address<r.address+r.size;
            if(!known){std::printf("original wrote outside the compared memory: %08X\n",w.address);return false;}
        }
        for(std::size_t i=0;i<std::size(kRegions);++i){u8* p=m.at(kRegions[i].address,4);original[i].assign(p,p+kRegions[i].size);std::memcpy(p,before[i].data(),kRegions[i].size);}
        run_readable(m);++compared;
        for(std::size_t i=0;i<std::size(kRegions);++i){
            const u8* p=m.at(kRegions[i].address,4);if(!std::memcmp(p,original[i].data(),kRegions[i].size))continue;
            std::printf("MISMATCH in %s %llu (seed state), %s:\n",what,(unsigned long long)index,kRegions[i].name);int shown=0;
            for(u32 o=0;o<kRegions[i].size&&shown<14;o+=4){u32 a,b,c;std::memcpy(&a,original[i].data()+o,4);std::memcpy(&b,p+o,4);std::memcpy(&c,before[i].data()+o,4);
                if(a!=b){++shown;const u32 at=kRegions[i].address+o;
                    std::printf("  %08X%s: before %08X (%g)  original %08X (%g)  readable %08X (%g)\n",at,at>=kCar&&at<kCar+1088?(" car+"+std::to_string(at-kCar)).c_str():"",c,as_float(c),a,as_float(a),b,as_float(b));}}
            return false;
        }
        return true;
    }

    void place_line(){
        m.w32(0x0c901728,kLine);const int last=int(m.r32(0x0c283e88+8*m.r32(0x0c9015cc)));
        float x=0,z=0,a=0;for(int i=0;i<=last;++i){m.wf(kLine+12*i,x);m.wf(kLine+12*i+4,0);m.wf(kLine+12*i+8,z);a+=real(-0.2f,0.2f);x+=10*std::sin(a);z+=10*std::cos(a);}
    }
    static constexpr u32 kScales[]={0x0c900e40,0x0c8ff380,0x0c900ec0,0x0c900e54,0x0c90094c,0x0c900e4c,0x0c900e30,0x0c900ef8,0x0c900eb0};
    void settings(){
        m.w32(0x0c901654,integer(0,34));m.w32(0x0c9015cc,integer(0,17));m.w32(0x0c9015f0,integer(0,63));m.w32(0x0c9015c4,integer(0,1));m.w32(0x0c9015f4,chance(10));
        m.w32(0x0c9015e0,pick({0,1,13,24,25,26,31}));m.w32(0x0c9015e4,integer(0,1));m.w32(0x0c9015d4,chance(25));m.wf(0x0c901650,chance(20)?0:real(-150,150));
        m.w32(0x0c9015e8,integer(120,136));m.w32(0x0c9015c8,integer(-4,4));m.w32(0x0c90164c,integer(-4,4));m.w32(0x0c900954,kPublishedCar);
        m.w32(kPublishedCar+80,chance(90)?0x8000:0);
        auto& car=overlay<idas3::PlayerCar>(m,kCar);const u32 id=m.r32(0x0c901654);
        car.layout=static_cast<idas3::DriveLayout>(m.r32(0x0c284ef4+4*id));car.accelerator_history=int(m.r32(0x0c285098+4*id));
        car.raining=chance(30);car.snow_course=m.r32(0x0c9015cc)>15;
        for(u32 a:kScales)m.wf(a,chance(50)?1.0f:real(0.5f,1.5f));
        place_line();
    }
    void inputs(){
        m.w16(0x0c92f0e0,integer(0,0xffff));m.w16(0x0c92f0e2,integer(0,0xffff));m.w16(0x0c92f0e4,chance(40)?0:integer(0,0xffff));
        m.w8(0x0c92ed40,pick({0,0,0x10,0x20,0x30,0xcf}));m.w32(0x0c2f4bc8,chance(5));
    }
    void surroundings(){           // what the contact step would normally supply
        auto& car=overlay<idas3::PlayerCar>(m,kCar);
        for(auto& s:car.surface)s=pick({16,16,24,32,40,18,0});
        for(auto& p:car.wheel_in_air)p=chance(15);
        for(auto& s:car.suspension)s=real(-0.105f,0.105f);
        for(auto& v:car.contact_movement)v={real(-1,1),real(-1,1),real(-1,1)};
        const bool wall=chance(25),other=chance(20);
        car.wall_push_x=wall?real(-0.5f,0.5f):0;car.wall_push_z=wall?real(-0.5f,0.5f):0;car.car_push_x=other?real(-0.3f,0.3f):0;car.car_push_z=other?real(-0.3f,0.3f):0;
        if(chance(8)){car.wall_push_x=real(0.0040f,0.0060f);car.wall_push_z=-0.0050f;}     // around the 0.01 threshold
        car.touched_wall=wall;car.touching_car=other;car.jump_phase=chance(10)?integer(1,54):0;
    }
    void random_state(){
        settings();inputs();surroundings();
        auto& car=overlay<idas3::PlayerCar>(m,kCar);auto& e=overlay<idas3::Drivetrain>(m,kEngine);auto& w=overlay<idas3::DrivingWork>(m,kWork);
        const float pi=3.14159f;const int last=int(m.r32(0x0c283e88+8*m.r32(0x0c9015cc)));
        car.course_point=chance(30)?pick({0,3,63,64,65,last-64,last-3,last}):integer(0,last);
        // Usually near the last known point, sometimes right at the edge of the 128-point search window.
        const int aim=chance(40)?car.course_point+pick({-66,-65,-64,-63,62,63,64,65}):car.course_point;
        const float spread=aim==car.course_point?30.0f:2.0f;
        const auto& near=overlay<idas3::Vec3>(m,kLine+12*((aim+last+1)%(last+1)));
        car.position={near.x+real(-spread,spread),real(-5,5),near.z+real(-spread,spread)};
        car.facing_total=real(-20,20);car.facing=std::remainder(car.facing_total,2*pi);car.travel_total=car.facing_total+real(-1.5f,1.5f);car.travel=std::remainder(car.travel_total,2*pi);
        car.turn_rate=chance(10)?0:real(-1,1);car.travel_turn_rate=chance(10)?0:real(-0.1f,0.1f);car.turn_step=real(-0.1f,0.1f);
        car.speed=chance(8)?0:real(0,70);car.previous_speed=car.speed+real(-1,1);car.speed_ratio=chance(8)?0:real(0,1.2f);car.top_speed_kmh=200;
        if(chance(15))car.speed=real(0,3.2f);                   // around the 10 km/h squeal threshold
        car.drive_step_x=real(-1,1);car.drive_step_z=real(-1,1);car.slip_angle=real(-1.6f,1.6f);car.previous_slip_angle=real(-1.6f,1.6f);car.slip=real(0,1);
        car.extra_turn_in=chance(10)?0:real(-75,75);car.pending_turn_in=chance(10)?0:real(-300,300);
        car.accelerator_average=real(0,1);car.previous_steering=real(-1,1);car.on_oil=chance(15);car.updates_since_oil=pick({0,0,1,1,2,60,118,119,120});
        car.controls_cut=chance(15);car.stopped_after_cut=0;for(auto& g:car.brake_glow)g=pick({0,1,2,100,254,255});
        car.previous_steering_sample=real(-1,1);car.largest_steering_change=real(0,1);car.peak_speed_kmh=real(0,250);car.pedal_samples=integer(0,5000);
        car.accelerator_sum=real(0,2000);car.brake_sum=real(0,2000);car.wall_hits_in_gutter=integer(0,5);car.gutter_runs=integer(0,5);car.wall_hits=integer(0,9);car.jumps=integer(0,3);car.reached_top_gear=chance(50);
        e.race_updates=pick({0,360,361,5000});e.gear=integer(0,6);e.rpm=chance(25)?pick({3500.0f,5000.0f,m.rf(0x0c288318+24*m.r32(0x0c901654)),m.rf(0x0c28831c+24*m.r32(0x0c901654))}):real(-100,11000);e.tachometer_rpm=real(700,12500);
        // A five-speed never holds sixth: that slot of its gear curve is zero.
        if(m.r32(0x0c9015f4)||m.r32(0x0c28830c+24*m.r32(0x0c901654))==0)e.gear=std::min(e.gear,5);
        w.drag=chance(30)?0:real(0,2);w.wall_drag=real(0,18);w.extra_top_speed_kmh=chance(80)?0:real(-5,5);w.last_gear=chance(60)?e.gear:integer(0,6);w.limiter_phase=integer(0,100000);w.previous_speed=car.speed;
        for(float& v:w.rev_change_history)v=real(-0.05f,0.05f);for(float& v:w.accelerator_history)v=real(0,1);for(float& v:w.steering_history)v=real(-1,1);
        w.rev_change_cursor=integer(0,100000);w.accelerator_cursor=integer(0,100000);w.steering_cursor=integer(0,100000);
        w.turn_in_interval_mask=pick({0,0x1fff,0x3fff,0xffff});m.w32(0x0c900ebc,chance(30)?0:integer(0,200000));w.kickdown_updates=chance(70)?0:integer(1,60);
        m.w8(0x0c31de55,chance(20));
        if(chance(4))e.rpm=real(0,1);
        if(chance(6)){                      // a stopped car whose needle lands right at the rev limiter
            const float limit=m.r32(0x0c9015f4)?12000.0f:m.rf(0x0c288314+24*m.r32(0x0c901654))-500.0f;
            car.speed=car.previous_speed=0;e.rpm=0;car.suspension[2]=car.suspension[3]=0;e.tachometer_rpm=(limit+real(49,52)-40.0f)/0.95f;
        }
        std::memset(m.at(kReport,4),0,sizeof(idas3::DriveReport));
    }
    // A continuous drive: the readable code's own output is the next update's input.
    void start_drive(){
        for(const Region& r:kRegions)std::memset(m.at(r.address,4),0,r.size);
        settings();for(u32 a:kScales)m.wf(a,1.0f);          // race setup always writes 1.0
        auto& car=overlay<idas3::PlayerCar>(m,kCar);auto& e=overlay<idas3::Drivetrain>(m,kEngine);auto& w=overlay<idas3::DrivingWork>(m,kWork);
        m.w32(kPublishedCar+80,0x8000);for(auto& s:car.surface)s=16;e.gear=1;w.turn_in_interval_mask=0xffff;
        for(auto& v:car.contact_movement)v={0,0,1};m.w16(0x0c92f0e0,0x8000);
    }
    void steer_drive(){
        static int wheel=128,gas=200,brake=0;auto& car=overlay<idas3::PlayerCar>(m,kCar);
        if(chance(4))wheel=integer(48,208);if(chance(3))gas=pick({20,255,255,255});if(chance(3))brake=pick({0,0,0,120,255});
        const int now=int(m.r16(0x0c92f0e0)>>8);m.w16(0x0c92f0e0,(now+(wheel>now?3:wheel<now?-3:0))<<8);
        m.w16(0x0c92f0e2,gas<<8);m.w16(0x0c92f0e4,brake<<8);m.w8(0x0c92ed40,chance(2)?pick({0x10,0x20}):0);
        for(int i=0;i<4;++i){auto& v=car.contact_movement[i];v={car.position.x-m.rf(kPublishedCar),0,car.position.z-m.rf(kPublishedCar+8)};if(v.x==0&&v.z==0)v=car.contact_facing[i];}
        m.wf(kPublishedCar,car.position.x);m.wf(kPublishedCar+8,car.position.z);
        const bool wall=chance(1);car.touched_wall=wall;car.wall_push_x=wall?real(-0.3f,0.3f):0;car.wall_push_z=wall?real(-0.3f,0.3f):0;
        for(auto& s:car.suspension)s=clamp_to(s+real(-0.01f,0.01f));m.w32(0x0c900ebc,m.r32(0x0c900ebc)+integer(0,3));++overlay<idas3::Drivetrain>(m,kEngine).race_updates;
    }
    static float clamp_to(float v){return v<-0.1f?-0.1f:v>0.1f?0.1f:v;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: driving_test <idas3_main_0C020000.bin> [random_cases] [drive_updates] [seed]");return 2;}
    use_sh4_float_mode();static Test t;
    if(!t.m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000,drive=argc>3?std::strtoull(argv[3],nullptr,10):200000;
    t.rng.seed(argc>4?std::strtoul(argv[4],nullptr,10):1);t.cpu.coverage=&t.covered;
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){if(i==5000)t.cpu.coverage=&t.covered;t.random_state();if(!t.compare("random case",i))return 1;}
        for(u64 i=0;i<drive;++i){if(i%5400==0)t.start_drive();t.steer_drive();if(!t.compare("drive update",i))return 1;}
    }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    const double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    list_covered(t.covered);
    u64 inside=0;for(u32 pc:t.covered)inside+=pc>=kDriving&&pc<kDrivingEnd;
    std::printf("PASS: %llu random states and %llu consecutive driving updates are byte-identical (%.1f s, %.0f per second)\n",(unsigned long long)cases,(unsigned long long)drive,seconds,t.compared/seconds);
    std::printf("original instructions executed: %llu in the driving routine, %zu including helpers\n",(unsigned long long)inside,t.covered.size());
    if(std::getenv("COVERAGE"))for(u32 pc=kDriving;pc<kDrivingEnd;pc+=2)if(!t.covered.count(pc))std::printf("%08X\n",pc);
}
