// needs: controls/force_feedback.cpp
// Compares the force feedback with controls/force_feedback.cpp.
//   wheel_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../controls/force_feedback.h"
using namespace verify;
namespace {
constexpr u32 kCar=0x0c900f00,kEngine=0x0c900e84,kWheel=0x0caa974c,kPull=0x0c159d40,kShake=0x0c159d80,kStrength=0x0c159dc0;
struct Motor final:idas3::WheelMotor{
    CallLog& calls;explicit Motor(CallLog& c):calls(c){}
    void pull_towards(int p)override{calls.made(kPull,p);}
    void strength(int v)override{calls.made(kStrength,2,v);}
    void shake(int a,int b)override{calls.made(kShake,a,b);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: wheel_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCar,1088,"car"},{kEngine,44,"engine"},{kWheel,20,"wheel"}};t.prepare();CallLog calls{t.cpu};calls.replace(kPull,1);calls.replace(kStrength,2);calls.replace(kShake,2);
    Motor motor{calls};auto& car=overlay<idas3::PlayerCar>(m,kCar);auto& engine=overlay<idas3::Drivetrain>(m,kEngine);auto& wheel=overlay<idas3::WheelMemory>(m,kWheel);
    const auto ints=[&](u32 a){return reinterpret_cast<const s32*>(m.at(a,4));};const auto floats=[&](u32 a){return reinterpret_cast<const float*>(m.at(a,4));};
    const idas3::WheelTables tables{ints(0x0c31fe04),ints(0x0c31fdd8),ints(0x0c31fd54),floats(0x0c31fd80),floats(0x0c31fdac)};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%50==0)wheel={t.integer(0,257),0,t.integer(0,255),t.integer(0,120),t.integer(0,1)};
        const int number=t.integer(0,34),direction=t.integer(0,17);idas3::WheelSettings settings{t.integer(0,10),t.integer(0,10)};
        const int raw=t.integer(0,65535),center=t.pick({128,120,140,t.integer(0,255)});
        m.w32(0x0c901654,u32(number));m.w32(0x0c9015cc,u32(direction));m.w32(0x0c9015ec,u32(settings.weight));m.w32(0x0c9015d8,u32(settings.power));m.w16(0x0c92f0e0,u16(raw));m.w32(0x0c9015e8,u32(center));
        if(t.chance(20)){
            if(!t.compare("hold",i,[&]{return t.cpu.call(0x0c15a440,kStack)*0;},[&]{idas3::hold_wheel(wheel,raw>>8,center,motor);return 0u;})||!calls.same("hold",i))return 1;
            continue;
        }
        const auto often=[&](int percent){return t.chance(percent)?1:0;};
        car.suspension[0]=t.real(-0.07f,0.07f);car.suspension[1]=t.chance(5)?car.suspension[0]:t.real(-0.07f,0.07f);car.suspension_ratio[0]=t.chance(90)?car.suspension[0]/0.07f:t.real(-2,2);car.suspension_ratio[1]=t.chance(90)?car.suspension[1]/0.07f:t.real(-2,2);
        car.touched_wall=often(20);car.wall_corner=t.integer(-1,4);car.wall_depth=t.chance(30)?t.real(0,0.02f):t.real(0,1);car.steering=t.chance(20)?t.real(-0.05f,0.05f):t.real(-1,1);car.slip=t.chance(40)?t.real(0,0.1f):t.real(0,1);
        car.raining=often(30);car.snow_course=often(20);car.on_oil=often(10);car.controls_cut=often(5);car.acceleration_feel=t.chance(80)?t.real(-1,1):float(t.integer(-1,1));car.speed_ratio=t.chance(10)?t.real(0,0.02f):t.real(0,1.05f);
        for(float* v:{&car.wall_push_x,&car.wall_push_z,&car.car_push_x,&car.car_push_z})*v=t.chance(60)?0:t.real(-0.4f,0.4f);
        for(auto& s:car.surface)s=t.pick({0,1,4,20,24,32,33,36,t.integer(0,255)});car.gutter_countdown=often(30)*t.integer(0,5);
        engine.rpm=t.real(0,10000);engine.gear=t.integer(0,6);engine.previous_gear=t.chance(80)?engine.gear:t.integer(0,6);engine.tachometer_ratio=t.real(0,1);
        if(!t.compare("wheel",i,[&]{return t.cpu.call(0x0c15a5e0,kStack)*0;},[&]{idas3::update_wheel(wheel,{car,engine,number,m.rf(0x0c270eb0+24*u32(number)),direction},settings,tables,motor);return 0u;})||!calls.same("wheel",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the wheel motor",(unsigned long long)cases);t.report(0x0c15a440,0x0c15ab80,summary,start);
}
