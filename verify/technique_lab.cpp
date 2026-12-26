// Tries driving techniques on the verified driving code and prints what each one gives and costs. Flat road, no walls, no
// other car, and no luck: the random turn-in counter is held still.
//   technique_lab <idas3_main_0C020000.bin> [car] [course_direction] [start_kmh]
#include "driving_view.h"
#include <cmath>
#include <cstdlib>
#include <functional>
using namespace verify;
namespace {
struct Input{float wheel=0,gas=1,brake=0;bool down=false,up=false,air=false;};
using Plan=std::function<Input(int)>;
struct Result{float nose,travel,kmh,best_slip,metres;int gear;};
struct Lab{
    Memory m;int car_id=0,row=6;
    void reset(float kmh,int gear){
        for(const auto& r:{std::pair<u32,u32>{0x0c900000,0x2000},{0x0caa9800,0x600},{0x0c91fb00,0x80},{0x0c8ff000,0x800}})std::memset(m.at(r.first,4),0,r.second);
        m.w32(0x0c901654,u32(car_id));m.w32(0x0c9015cc,u32(row));m.w32(0x0c9015e8,128);m.w32(0x0c2f4bc8,0);m.w32(0x0c900954,0x0c9008a4);m.w32(0x0c9008a4+80,0x8000);
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c901728,0x0d800000);for(int i=0;i<1000;++i){m.wf(0x0d800000+12*u32(i),0);m.wf(0x0d800008+12*u32(i),float(-10*i));}
        auto& c=overlay<idas3::PlayerCar>(m,0x0c900f00);auto& e=overlay<idas3::Drivetrain>(m,0x0c900e84);auto& w=overlay<idas3::DrivingWork>(m,0x0caa9870);
        c.layout=idas3::DriveLayout(m.r32(0x0c284ef4+4*u32(car_id)));c.accelerator_history=s32(m.r32(0x0c285098+4*u32(car_id)));
        c.speed=c.previous_speed=w.previous_speed=kmh/3.6f;for(auto& s:c.surface)s=16;e.gear=w.last_gear=gear;w.turn_in_interval_mask=0xffff;m.w32(0x0c900ebc,1);
        for(float& v:w.accelerator_history)v=1;c.accelerator_average=1;
    }
    void step(const Input& in,bool hold_speed=false){
        auto& c=overlay<idas3::PlayerCar>(m,0x0c900f00);const float speed=c.speed;
        m.w16(0x0c92f0e0,u32(128-in.wheel*80)<<8);m.w16(0x0c92f0e2,u32(std::ceil(in.gas*107)+32)<<8);m.w16(0x0c92f0e4,u32(std::ceil(in.brake*107)+32)<<8);
        m.w8(0x0c92ed40,(in.down?0x10:0)|(in.up?0x20:0));for(auto& a:c.wheel_in_air)a=in.air;
        const idas3::Vec3 before=c.position;DrivingView v(m);idas3::update_driving(v.d);v.finish();
        for(auto& p:c.contact_movement){p={before.x-c.position.x,0,before.z-c.position.z};if(p.x==0&&p.z==0)p=c.contact_facing[0];}
        if(hold_speed)c.speed=speed;
    }
    Result run(float kmh,int gear,int updates,const Plan& plan){
        reset(kmh,gear);auto& c=overlay<idas3::PlayerCar>(m,0x0c900f00);auto& e=overlay<idas3::Drivetrain>(m,0x0c900e84);for(int i=0;i<30;++i)step({},true);
        const float nose=c.facing_total,travel=c.travel_total;float slip=0,metres=0;
        for(int i=0;i<updates;++i){step(plan(i));slip=std::max(slip,c.slip*90);metres+=c.speed/60;}
        const float deg=57.29578f;return {std::fabs(c.facing_total-nose)*deg,std::fabs(c.travel_total-travel)*deg,c.speed*3.6f,slip,metres,e.gear};
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: technique_lab <idas3_main_0C020000.bin> [car] [course_direction] [start_kmh] [gear] [wheel]");return 2;}
    use_sh4_float_mode();static Lab lab;if(!lab.m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    lab.car_id=argc>2?std::atoi(argv[2]):0;lab.row=argc>3?std::atoi(argv[3]):6;const float kmh=argc>4?float(std::atof(argv[4])):110;const int gear=argc>5?std::atoi(argv[5]):4;const float wheel=argc>6?float(std::atof(argv[6])):0.5f;
    const auto turn=[wheel](int){Input in;in.wheel=wheel;return in;};const int n=75;
    const auto press=[](int i,std::initializer_list<int> at){for(int a:at)if(i==a)return true;return false;};
    struct Row{const char* name;Plan plan;};
    const Row rows[]={
        {"straight, full throttle",[](int){return Input{};}},
        {"steer only, full throttle",turn},
        {"lift off 20 updates",[&](int i){auto in=turn(i);if(i>=10&&i<30)in.gas=0;return in;}},
        {"brake 20 updates, off throttle",[&](int i){auto in=turn(i);if(i>=10&&i<30){in.gas=0;in.brake=1;}return in;}},
        {"brake 20 updates, throttle held",[&](int i){auto in=turn(i);if(i>=10&&i<30)in.brake=1;return in;}},
        {"upshift only",[&](int i){auto in=turn(i);in.up=press(i,{10});return in;}},
        {"downshift only",[&](int i){auto in=turn(i);in.down=press(i,{15});return in;}},
        {"eraser (up, then down)",[&](int i){auto in=turn(i);in.up=press(i,{10});in.down=press(i,{15});return in;}},
        {"double eraser",[&](int i){auto in=turn(i);in.up=press(i,{10,22});in.down=press(i,{15,27});return in;}},
        {"triple eraser",[&](int i){auto in=turn(i);in.up=press(i,{10,22,34});in.down=press(i,{15,27,39});return in;}},
        {"down+up in the same update",[&](int i){auto in=turn(i);in.up=in.down=press(i,{15});return in;}},
        {"down+up together, twice",[&](int i){auto in=turn(i);in.up=in.down=press(i,{15,27});return in;}},
        {"3 quick downshifts",[&](int i){auto in=turn(i);in.down=press(i,{10,14,18});return in;}},
        {"feint: 12 updates the other way",[&](int i){auto in=turn(i);if(i<12)in.wheel=-in.wheel;return in;}},
        {"feint + eraser",[&](int i){auto in=turn(i);if(i<12)in.wheel=-in.wheel;in.up=press(i,{17});in.down=press(i,{22});return in;}},
        {"brake 20 updates in the air",[&](int i){auto in=turn(i);if(i>=10&&i<30){in.brake=1;in.air=true;}return in;}},
    };
    std::printf("car %d, course %d, from %.0f km/h in gear %d, wheel %.2f, after %d updates (%.2f s)\n%-34s %8s %8s %8s %8s %5s\n",lab.car_id,lab.row,kmh,gear,wheel,n,n/60.0,"","travel","nose","km/h","slip","gear");
    for(const Row& r:rows){const Result x=lab.run(kmh,gear,n,r.plan);std::printf("%-34s %7.1f° %7.1f° %8.1f %7.1f° %5d\n",r.name,x.travel,x.nose,x.kmh,x.best_slip,x.gear);}
    const auto show=[&](const char* name,const Plan& plan){const Result x=lab.run(kmh,gear,n,plan);std::printf("  %-32s %5.1f° %6.1f km/h\n",name,x.travel,x.kmh);};
    std::puts("second eraser, this many updates after the first:");
    for(int gap:{8,16,24,32,40}){char t[16];std::snprintf(t,sizeof t,"%d",gap);show(t,[&](int i){auto in=turn(i);in.up=press(i,{1,1+gap});in.down=press(i,{5,5+gap});return in;});}
    std::puts("brake taps with the throttle held, starting 5 updates in, this many updates long:");
    for(int length:{2,5,10,20}){char t[16];std::snprintf(t,sizeof t,"%d",length);show(t,[&](int i){auto in=turn(i);if(i>=5&&i<5+length)in.brake=1;return in;});}
    std::puts("lift for 30 updates while going straight, in different gears:");
    for(int g=std::max(1,gear-1);g<=(lab.m.r32(0x0c28830c+24*u32(lab.car_id))?6:5);++g){const Result x=lab.run(kmh,g,40,[&](int i){Input in;if(i>=5&&i<35)in.gas=0;return in;});std::printf("  gear %d: %6.1f km/h\n",g,x.kmh);}
    std::puts("left-right: eraser in the first bend, wheel swapped after 30 updates. Net turn after 90 updates (0 = stuck in the first bend's direction):");
    const auto bends=[&](int second,bool first){return [=](int i){Input in;in.wheel=i<30?wheel:-wheel;if(first&&i==5)in.down=true;if(first&&i==1)in.up=true;if(second&&i==second)in.down=true;if(second&&i==second-4)in.up=true;return in;};};
    const auto net=[&](const char* name,const Plan& plan){lab.run(kmh,gear,30,plan);auto& c=overlay<idas3::PlayerCar>(lab.m,0x0c900f00);const float turned=c.travel_total;for(int i=30;i<90;++i)lab.step(plan(i));std::printf("  %-44s second bend turned %5.1f°, %6.1f km/h, leftover %+.0f\n",name,(turned-c.travel_total)*(wheel>0?1:-1)*(turned<0?-1:1)*57.29578f,c.speed*3.6f,c.extra_turn_in);};
    net("no eraser",bends(0,false));net("eraser in the first only",bends(0,true));
    for(int at:{34,38,42,46,50,60}){char t[64];std::snprintf(t,sizeof t,"and another %d updates into the second",at-30);net(t,bends(at,true));}
    net("eraser in the second only, 12 updates in",bends(42,false));
    std::puts("wheel straightened after 25 updates:");
    show("no eraser",[&](int i){auto in=turn(i);if(i>=25)in.wheel=0;return in;});
    show("one eraser",[&](int i){auto in=turn(i);if(i>=25)in.wheel=0;in.up=press(i,{1});in.down=press(i,{5});return in;});
    show("two erasers",[&](int i){auto in=turn(i);if(i>=25)in.wheel=0;in.up=press(i,{1,13});in.down=press(i,{5,17});return in;});
    std::puts("eraser: downshift pressed this many updates after turning in -> travel, km/h");
    for(int at:{0,3,6,10,15,20,30,40}){const Result x=lab.run(kmh,gear,n,[&](int i){auto in=turn(i);in.up=press(i,{std::max(0,at-4)});in.down=press(i,{at});return in;});std::printf("  %2d: %5.1f° %6.1f\n",at,x.travel,x.kmh);}
}
