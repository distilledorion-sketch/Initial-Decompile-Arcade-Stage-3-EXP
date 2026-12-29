// needs: contact/contact.cpp road/road.cpp
// Compares the original contact update 0C158200 with update_contact().
//   contact_test <idas3_main_0C020000.bin> [cases] [seed]
#include "game_state.h"
using namespace verify;
namespace {
constexpr u32 kContact=0x0c158200,kContactEnd=0x0c159480;
struct ContactTest:Harness{
    void random_state(u64 i){
        if(i%4000==0)build_course(*this,pick({0,4,15}),pick({0.0f,1.5f,1.5f}));      // no jitter: walls exactly along x or z
        auto& car=overlay<idas3::PlayerCar>(m,kPlayer);auto& shown=overlay<idas3::CarSnapshot>(m,kPlayerShown);auto& work=overlay<idas3::ContactWork>(m,kContactWork);
        m.w32(0x0c901654,integer(0,34));m.w32(0x0c900954,kPlayerShown);m.w32(0x0c92de30,integer(0,100000));m.w8(kSoundSwitch,chance(10));
        const float x=real(-140,140),z=real(-140,140),pi=3.14159f;car.position={x,hill(x,z)+(chance(75)?real(0,0.9f):real(-1,8)),z};shown.position=car.position;
        shown.facing=car.facing=real(-pi,pi);shown.pitch=chance(80)?real(-0.3f,0.3f):real(0,6.3f);shown.roll=chance(80)?real(-0.08f,0.08f):real(0,6.3f);
        for(auto& s:car.surface)s=chance(6)?28:16;car.jump_phase=chance(60)?0:chance(50)?integer(52,56):integer(1,60);car.landing_bounce=chance(60)?0:chance(30)?real(0,0.02f):real(-0.01f,0.3f);car.bounce_phase=real(-pi,pi);
        car.jumps=integer(0,3);car.wall_hits=chance(80)?integer(0,5):integer(96,101);car.wall_hits_in_gutter=integer(0,3);car.in_gutter=chance(30);
        const bool parked=chance(15);
        for(int k=0;k<4;++k){
            car.wheel_point[k]={x+real(-3,3),car.position.y+real(-1,1),z+real(-3,3)};car.contact_facing[k]={real(-1,1),0,real(-1,1)};
            car.weight_shift[k]=real(-0.07f,0.07f);car.weight_shift_rate[k]=real(-0.01f,0.01f);car.road_height[k]=chance(90)?car.position.y+real(-1,1):real(-9000,9000);
            work.wall_depth[k]=chance(60)?0:real(0,1);work.wall_normal[k]={real(-1,1),0,real(-1,1)};
            for(auto* p:{&work.road_probe[k],&work.wall_probe[k]}){p->section=chance(30)?-1:128+2*(int((z+kHalf)/40)*8+int((x+kHalf)/40));p->triangle=-1;p->position=car.position;}
        }
        car.drive_step={real(-1.2f,1.2f),0,real(-1.2f,1.2f)};car.previous_drive_step={car.drive_step.x+real(-0.05f,0.05f),0,car.drive_step.z+real(-0.05f,0.05f)};
        if(chance(5))car.previous_drive_step={real(-2,2),0,real(-2,2)};
        car.wall_push_x=real(-1,1);car.wall_push_z=real(-1,1);place_logs(m,car.wall_hits,car.gutter_runs=0);
        if(parked){                                         // wheels looking from exactly where they looked last time
            car.jump_phase=0;for(auto& s:car.surface)s=16;
            const idas3::PlayerCar before=car;const idas3::CarSnapshot shown_before=shown;run_contact(m);readable_sounds.clear();
            const idas3::PlayerCar after=car;car=before;shown=shown_before;std::memcpy(car.wheel_point,after.wheel_point,sizeof after.wheel_point);
            for(auto& p:car.wheel_point)if(chance(30))(&p.x)[integer(0,2)]+=0.5f;place_logs(m,car.wall_hits,0);
        }
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: contact_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static ContactTest t;
    if(!t.m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{0x0c900000,0x2000,"race state"},{0x0caa9400,0x600,"contact work"},{kReport,0x44,"report"},{kLogs,kLogSize,"hit lists"}};t.scratch={kRoadScratch};t.prepare();watch_sounds(t.cpu);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){t.random_state(i);if(!t.compare("contact",i,[&]{t.cpu.call(kContact,kStack);return 0;},[&]{run_contact(t.m);return 0;})||!same_sounds("contact",i))return 1;}}
    catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu contact updates",(unsigned long long)cases);t.report(kContact,kContactEnd,summary,start);
}
