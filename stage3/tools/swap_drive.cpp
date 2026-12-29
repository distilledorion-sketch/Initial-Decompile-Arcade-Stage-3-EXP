// The test drive of swap_drive.py: the same inputs with the contact points [0] as in the game, [1] where they belong (turned by half a turn),
// [2] with only front and rear exchanged. The road is made up: flat, with gutter, oil, a step or a jump where wanted.
#include "driving_view.h"
#include "game_state.h"
#include "rival_view.h"
#include "../race/race.h"
#include <functional>
using namespace verify;
int g_variant=0;
using Surf=std::function<std::pair<int,float>(const idas3::Vec3&)>;   // surface code and height
Surf g_road;
namespace idas3{
bool probe_road(const RoadMesh&,RoadProbe& p){auto [s,h]=g_road(p.position);p.normal={0,1,0};p.distance=p.position.y-h;p.surface=u32(s);p.contact={p.position.x,h,p.position.z};return true;}
bool probe_path(const RoadMesh& r,RoadProbe& p){return probe_road(r,p);}
}
struct In{float wheel,gas,brake;int press=0;};          // wheel -1 left .. 1 right
struct State{double x,z,heading,travel,speed,slip,tach;int gutter,oil,air;double rate;};
struct Rig:Harness{
    u64 seed0=12345;
    std::vector<State> run(int variant,int id,int course,bool rain,float kmh,int updates,const std::function<In(int)>& in,const Surf& road){
        using namespace idas3;g_variant=variant;g_road=road;rng.seed(1);
        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        m.w32(0x0c37c778,777);m.w32(0x0c900954,kPlayerShown);m.w32(0x0c901654,id);m.w32(0x0c9015cc,course);m.w32(0x0c9015f0,20);m.w32(0x0c9015c4,0);m.w32(0x0c9015e8,128);
        m.w32(0x0c9015e0,3);m.w32(0x0caa9868,3);m.w32(0x0c9015e4,0);m.w32(0x0c901728,0x0d800000);
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c2f4bc8,0);m.w8(kSoundSwitch,1);place_logs(m,0,0);
        auto& car=overlay<PlayerCar>(m,kPlayer);auto& shown=overlay<CarSnapshot>(m,kPlayerShown);
        car.layout=static_cast<DriveLayout>(m.r32(0x0c284ef4+4*u32(id)));car.accelerator_history=s32(m.r32(0x0c285098+4*u32(id)));car.raining=rain;car.snow_course=course>15;
        car.position=shown.position={0,0,0};car.speed=car.previous_speed=kmh/3.6f;for(auto& s:car.surface)s=16;shown.flags=0x8000u|u32(id);
        overlay<Drivetrain>(m,0x0c900e84).gear=kmh>120?4:kmh>1?3:1;overlay<DrivingWork>(m,0x0caa9870).turn_in_interval_mask=0x3fff;
        for(int k=0;k<4;++k){auto& p=overlay<ContactWork>(m,kContactWork).road_probe[k];p.section=p.triangle=-1;}
        std::vector<State> out;
        for(int i=0;i<updates;++i){
            const In n=in(i);m.w16(0x0c92f0e0,u32(128+std::lround(n.wheel*80))<<8);m.w16(0x0c92f0e2,u32(n.gas*200)<<8);m.w16(0x0c92f0e4,u32(n.brake*200)<<8);m.w8(0x0c92ed40,n.press);
            m.w32(0x0c92de30,u32(i)*17);
            DrivingView driving(m);RivalView rival(m);const HitLog log=logs(m);Sounds sounds(m);
            Contact contact{car,shown,overlay<ContactWork>(m,kContactWork),overlay<ContactEvents>(m,kContactEvents),overlay<DriveReport>(m,kReport),log,overlay<CarShape>(m,0x0c2700f4+44*u32(id)),i*17,rival.road,sounds};
            Race race{driving.d,contact,rival.d,&overlay<CarSnapshot>(m,0x0c8ff388),overlay<CarSnapshot>(m,0x0c8ff580),overlay<PlayerCar>(m,0x0c9009f0),&overlay<CarShape>(m,0x0c2700f4),
                overlay<s32>(m,0x0c31fd44),overlay<u32>(m,0x0c37c778),overlay<s32>(m,0x0c900ebc),false,&overlay<float>(m,0x0caa9718)};
            update_player(race);driving.finish();
            out.push_back({car.position.x,car.position.z,car.facing_total,car.travel_total,car.speed*3.6,car.slip,overlay<Drivetrain>(m,0x0c900e84).tachometer_rpm,car.in_gutter,car.on_oil,car.wheel_in_air[0]&&car.wheel_in_air[1],car.travel_turn_rate});
        }
        return out;
    }
};
static double apart(const std::vector<State>& a,const std::vector<State>& b){double d=0;for(size_t i=0;i<a.size();++i)d=std::max(d,std::hypot(a[i].x-b[i].x,a[i].z-b[i].z));return d;}
int main(int,char** v){
    use_sh4_float_mode();static Rig t;if(!t.m.load_image(v[1]))return 2;
    t.regions={{0x0c900000,0x2800,""},{0x0c8ff000,0x800,""},{0x0caa9400,0xa00,""},{kReport,0x44,""},{kLogs,kLogSize,""}};t.prepare();
    for(int i=0;i<4000;++i)overlay<idas3::Vec3>(t.m,0x0d800000+12*i)={0,0,-3.0f*i};
    build_course(t,0);
    const Surf flat=[](const idas3::Vec3&){return std::pair{16,0.0f};};
    const auto L=[&](auto f){return std::function<In(int)>(f);};
    const std::function<In(int)> scripts[]={
        L([](int i){return In{i<120?0:0.35f,1,0};}),
        L([](int i){return In{std::sin(i*0.05f)*0.8f,0.8f,0};}),
        L([](int i){return In{i<200?0:i<260?0.6f:i<330?-0.8f:0.3f,i>=200&&i<240?0.f:1.f,i>=200&&i<235?0.7f:0.f,i==205?0x20:0};}),
        L([](int i){std::mt19937 r(i/25);return In{(r()%200)/100.0f-1,(r()%100)/100.0f,r()%4?0.0f:(r()%100)/100.0f,int(i%25==0?r()%3*16:0)};})};
    const char* names[]={"long bend","slalom","braking and drifting","random inputs"};
    std::puts("PLAIN ROAD: greatest distance between the two cars over 20 s, all 35 cars, dry/rain/snow course");
    for(int s=0;s<4;++s){double worst=0,slip=0,top=0,tach=0;for(int id=0;id<35;++id)for(int w=0;w<3;++w){const int course=w==2?16:6;
        const auto a=t.run(0,id,course,w==1,140,1200,scripts[s],flat);
        for(int k=1;k<3;++k){const auto b=t.run(k,id,course,w==1,140,1200,scripts[s],flat);worst=std::max(worst,apart(a,b));for(size_t i=0;i<a.size();++i)tach=std::max(tach,std::fabs(a[i].tach-b[i].tach));}
        for(auto& p:a){slip=std::max(slip,p.slip);top=std::max(top,p.speed);}}
        std::printf("  %-22s %g m   (needle %.0f rpm; top %.0f km/h, slip up to %.2f)\n",names[s],worst,tach,top,slip);}
    std::puts("GUTTER on Akina (course 6), right or left bend, wheels of one side in the gutter, 100 km/h, 3 s. Degrees turned by the way of travel, km/h at the end:");
    for(int id:{0,8,24,18,30})for(float bend:{0.4f,-0.4f}){
        std::printf("  car %2d %s bend:",id,bend>0?"right":"left ");
        for(int side:{0,1,-1}){                                     // 0 none, 1 gutter under the right side
            std::printf("  %s",side==0?"no gutter":side>0?"RIGHT wheels in":"LEFT wheels in");
            for(int k=0;k<(side?3:1);++k){
                auto& car=overlay<idas3::PlayerCar>(t.m,kPlayer);
                const Surf r=[&car,side](const idas3::Vec3& p){const double f=car.facing,x=(p.x-car.position.x)*std::cos(f)-(p.z-car.position.z)*std::sin(f);return std::pair{side&&x*side>0?32:16,0.0f};};
                const auto a=t.run(k,id,6,false,100,180,[bend](int){return In{bend,0.6f,0};},r);int n=0;for(auto& p:a)n+=p.gutter;
                std::printf(" [%d] %5.1f/%3.0f%s",k,-a.back().travel*57.29578,a.back().speed,n?"*":" ");
            }
        }
        std::puts("");
    }
    for(float kmh:{80.f,140.f})for(int k=0;k<2;++k)for(int inner=0;inner<2;++inner){double lo=1e9,hi=0,ml=1e9,mh=0;for(int id=0;id<35;++id){auto& car=overlay<idas3::PlayerCar>(t.m,kPlayer);
        const Surf r=[&car,inner](const idas3::Vec3& p){const double f=car.facing,x=(p.x-car.position.x)*std::cos(f)-(p.z-car.position.z)*std::sin(f);return std::pair{(inner?x>0:x<0)?32:16,0.0f};};
        const auto in=L([](int){return In{0.4f,0.6f,0};});const auto a=t.run(k,id,6,false,kmh,180,in,r),b=t.run(k,id,6,false,kmh,180,in,flat);
        const double d=(b.back().travel-a.back().travel)*57.29578,e=apart(a,b);lo=std::min(lo,d);hi=std::max(hi,d);ml=std::min(ml,e);mh=std::max(mh,e);}
        std::printf("  all cars %3.0f km/h variant %d, %s wheels in the gutter: turns %.1f to %.1f degrees more in 3 s, ends %.2f to %.2f m elsewhere\n",kmh,k,inner?"INNER":"OUTER",lo,hi,ml,mh);}
    std::puts("OIL: 100 km/h, right or left bend, oil across the way for 10 m, or under one side only. Degrees after 3 s, updates on oil, metres from [0]:");
    for(int id:{0,8,24})for(float bend:{0.4f,-0.4f})for(int side:{0,1,-1}){
        std::printf("  car %2d %s, oil %-11s",id,bend>0?"right":"left ",side==0?"everywhere":side>0?"right side":"left side");std::vector<State> first;
        for(int k=0;k<3;++k){auto& car=overlay<idas3::PlayerCar>(t.m,kPlayer);
            const Surf r=[&car,side](const idas3::Vec3& p){const double f=car.facing,x=(p.x-car.position.x)*std::cos(f)-(p.z-car.position.z)*std::sin(f);return std::pair{p.z<-20&&p.z>-30&&(!side||x*side>0)?24:16,0.0f};};
            const auto a=t.run(k,id,16-6,false,100,180,[bend](int){return In{bend,0.6f,0};},r);if(!k)first=a;int n=0;for(auto& p:a)n+=p.oil;
            std::printf("  [%d] %6.1f deg %2d upd %5.2f m",k,-a.back().travel*57.29578,n,apart(first,a));}
        std::puts("");}
    std::puts("DROP and JUMP: 100 km/h braking, straight; the road drops 3 m at 30 m, or jump surface at 30-34 m. Speed at the end, updates with 0 and 1 in the air:");
    for(int id:{0,8,24})for(int kind=0;kind<3;++kind){std::printf("  car %2d %-18s",id,kind==0?"drop":kind==1?"jump, flat road":"jump and drop");
        for(int k=0;k<3;++k){const Surf r=[kind](const idas3::Vec3& p){return std::pair{kind&&p.z<-30&&p.z>-34?28:16,kind!=1&&p.z<-33?-3.0f:0.0f};};
            const auto a=t.run(k,id,6,false,100,180,[](int){return In{0,0.3f,0.6f};},r);int n=0;for(auto& p:a)n+=p.air;std::printf("  [%d] %.3f km/h %2d upd at %.2f m",k,a.back().speed,n,-a.back().z);}
        std::puts("");}
}
