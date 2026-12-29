// Shows which end of the car the contact points 0 and 1 are at (contact/README.md). Runs only the original routines 0C158200 (contact) and 0C15CEC0
// (driving): sets the AE86 on a flat course facing one way, asks where its four points are, then lets it drive one update.
//   in readable/verify:  g++ -std=c++20 -O1 -I. -I.. ../tools/front_and_rear.cpp ../contact/contact.cpp ../road/road.cpp -o front_and_rear
//   front_and_rear <idas3_main_0C020000.bin> <direction in radians>          one direction per run
#include "game_state.h"
using namespace verify;
struct T:Harness{};
int main(int c,char** v){
    use_sh4_float_mode();static T t;if(c<3||!t.m.load_image(v[1])){std::puts("usage: front_and_rear <idas3_main_0C020000.bin> <direction in radians>");return 2;}
    t.regions={{0x0c900000,0x2000,"race state"},{0x0caa9400,0x600,"contact work"},{kReport,0x44,"report"},{kLogs,kLogSize,"hit lists"}};t.scratch={kRoadScratch};t.prepare();watch_sounds(t.cpu);
    build_course(t,0,0.0f);auto& m=t.m;
    m.w32(0x0c901728,0x0d800000);for(int i=0;i<2000;++i){m.wf(0x0d800000+12*i,0);m.wf(0x0d800004+12*i,0);m.wf(0x0d800008+12*i,10.0f*i);}
    for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
    setvbuf(stdout,nullptr,_IONBF,0);m.w32(0x0c9015e8,128);m.w16(0x0c92f0e0,0x8000);m.w32(kPlayerShown+80,0x8000);
    for(float f:{float(std::atof(v[2]))}){
        auto& car=overlay<idas3::PlayerCar>(m,kPlayer);auto& shown=overlay<idas3::CarSnapshot>(m,kPlayerShown);
        m.w32(0x0c901654,0);m.w32(0x0c900954,kPlayerShown);
        car.position={10,0.5f,10};car.facing=car.facing_total=car.travel=car.travel_total=f;car.speed=30;car.drive_step_x=-std::sin(f)*.5f;car.drive_step_z=-std::cos(f)*.5f;
        car.wall_push_x=car.wall_push_z=0;shown.position=car.position;shown.facing=f;shown.pitch=shown.roll=0;place_logs(m,0,0);
        for(auto& s:car.surface)s=16;car.jump_phase=0;
        auto& work=overlay<idas3::ContactWork>(m,kContactWork);
        for(int k=0;k<4;++k)for(auto* p:{&work.road_probe[k],&work.wall_probe[k]}){p->section=-1;p->triangle=-1;p->position=car.position;}
        t.cpu.call(0x0c158200,kStack);
        const idas3::Vec3 at{10,0,10};std::printf("facing %5.2f  points along the way (ahead +), to the right (+):",f);
        for(int k=0;k<4;++k){const float x=car.wheel_point[k].x-at.x,z=car.wheel_point[k].z-at.z;std::printf("  %d (%.2f, %.2f)",k,-x*std::sin(f)-z*std::cos(f),x*std::cos(f)-z*std::sin(f));}
        const idas3::Vec3 was=car.position;car.speed=30;t.cpu.call(0x0c15cec0,kStack);
        const float dx=car.position.x-was.x,dz=car.position.z-was.z;std::printf("\n     moved ahead by %.3f, point 0 %s\n",-dx*std::sin(f)-dz*std::cos(f),dx*(car.wheel_point[0].x-at.x)+dz*(car.wheel_point[0].z-at.z)<0?"lies BEHIND the centre":"lies in front");
    }
    // Which side the gutter (Akina) and the oil ask for: the inner side of the bend.
    for(int surface:{32,24})for(int side:{1,-1})for(int turn:{1,-1}){
        for(int k=0;k<2*kCells*kCells;++k){auto& tr=overlay<idas3::RoadTriangle>(m,kTriangles+16*k);const int x=(k/2)%kCells;tr.surface=std::int16_t((x>=kCells/2+2?1:-1)*side>0?surface:16);}
        std::memset(m.at(kPlayer,4),0,1088);std::memset(m.at(0x0caa9400,4),0,0x600);std::memset(m.at(0x0c900e84,4),0,60);
        auto& car=overlay<idas3::PlayerCar>(m,kPlayer);auto& shown=overlay<idas3::CarSnapshot>(m,kPlayerShown);
        m.w32(0x0c901654,0);m.w32(0x0c900954,kPlayerShown);m.w32(0x0c9015cc,surface==32?6:10);m.w32(0x0c9015e0,3);place_logs(m,0,0);
        const float y=hill(10.0f,12.0f);car.position=shown.position={10,y+0.3f,12};car.speed=25;for(auto& s:car.surface)s=16;shown.facing=shown.pitch=shown.roll=0;
        auto& work=overlay<idas3::ContactWork>(m,kContactWork);for(int k=0;k<4;++k)for(auto* p:{&work.road_probe[k],&work.wall_probe[k]}){p->section=p->triangle=-1;p->position=car.position;}
        t.cpu.call(0x0c158200,kStack);
        car.travel_turn_rate=-0.01f*turn;                       // facing 0: forward is -z, right is +x; a falling angle turns right
        m.w16(0x0c92f0e0,(128+30*turn)<<8);t.cpu.call(0x0c15cec0,kStack);
        std::printf("original code: %s under the %s wheels, %s bend: codes %d %d %d %d -> gutter %d, oil %d; the car moved to the %s\n",surface==32?"gutter":"oil   ",side>0?"RIGHT":"LEFT ",turn>0?"right":"left ",
            car.surface[0],car.surface[1],car.surface[2],car.surface[3],car.in_gutter,car.on_oil,car.position.x>10?"right":"left");
    }
}
