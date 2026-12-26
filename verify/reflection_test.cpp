// needs: effects/reflection.cpp
// The reflections on the paint: the table of directions (0C048700), the picture itself (0C048A60) and one update in a race (0C0693C0).
//   reflection_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/reflection.h"
using namespace verify;
namespace {
constexpr u32 kObject=0x0d010000,kPicture=0x0d011000,kSource=0x0d020000,kRegion=0x0d030000,kStrips=0x0d040000,kStripBytes=0x8000,kMatrix=0x0d012000,kVector=0x0d013000,
    kRace=0x0d060000,kCar=0x0d061000,kRules=kRace+1596,kState=0x0d064000,kPath=0x0d065000,kCourse=0x0d066000,kTable=0x0d067000,kWallTable=0x0d068000,kUpdates=0x0c2f4dc8,
    kAllocate=0x0c021960,kPaint=0x0c048a60,kGive=0x0c049240,kCamera=0x0c0a9f80,kPlace=0x0c0ff000,kRoad=0x0c0ff100,kPoints=0x0c0ff200,kText=0x0c1fa9e0,kMark=0x0c156700;
struct Out final:idas3::ReflectionOutput{CallLog& calls;u32 own=0,other=0;idas3::Vec3 view{};float step=0;explicit Out(CallLog& c):calls(c){}
    void paint(const idas3::Vec3&,const idas3::Vec3& v,float s)override{calls.made(kPaint,kObject);view=v;step=s;}void give_to_own_car()override{calls.made(kGive,kObject,own);}void give_to_other_car()override{calls.made(kGive,kObject,other);}};
void put(Memory& m,u32 at,const idas3::Vec3& v){m.wf(at,v.x);m.wf(at+4,v.y);m.wf(at+8,v.z);}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: reflection_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    static_assert(sizeof(idas3::ReflectionPicture)==108,"size");
    t.regions={{kObject,108,"object"},{kPicture,4096,"picture"},{kSource,65536,"table"},{kRegion,8192,"walls"},{kVector,12,"vector"},{kUpdates,4,"updates"}};t.scratch.push_back({0x0cb53400,0x100,"exception list"});t.scratch.push_back({0x0c380780,0x40,"exception list"});t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;Out out{calls};
    auto& p=overlay<idas3::ReflectionPicture>(m,kObject);idas3::ReflectionStore store{&overlay<std::uint16_t>(m,kPicture),{},&overlay<idas3::ReflectionPoint>(m,kSource),&overlay<std::uint8_t>(m,kRegion)};
    for(int k=0;k<4;++k){store.strips[k]=&overlay<std::uint16_t>(m,kStrips+u32(k)*kStripBytes);for(u32 o=0;o<kStripBytes;o+=4)m.w32(kStrips+u32(k)*kStripBytes+o,t.rng());}
    const auto vec=[&](float range){return idas3::Vec3{t.real(-range,range),t.real(-range,range),t.real(-range,range)};};
    const auto start=std::chrono::steady_clock::now();
    try{
        for(auto size:{std::pair<s32,s32>{64,32},{32,32},{16,64}}){         // the game only uses the first
            p.width=size.first;p.height=size.second;p.picture=kPicture;p.source=kSource;p.region=kRegion;for(int k=0;k<4;++k)p.strips[k]=kStrips+u32(k)*kStripBytes;
            int next=0;auto& stubs=t.cpu.stubs;stubs.push_back({kAllocate,0});const std::size_t mine=stubs.size()-1,watch=t.cpu.watches.size();
            t.cpu.watches.push_back({kAllocate,[&](Cpu&){static constexpr u32 give[3]={kPicture,kSource,kRegion};stubs[mine].second=give[next++%3];}});
            if(!t.compare("table",u64(size.first),[&]{r[4]=kObject;return t.cpu.call(0x0c048700,kStack)*0;},[&]{idas3::make_reflection_table(p,store);return 0u;}))return 1;
            stubs.pop_back();t.cpu.watches.resize(watch);
            for(u64 i=0;i<cases/(size.first==64?1:8);++i){
                p.slide=t.real(0,1);for(int k=0;k<4;++k){p.wipe[k]=t.chance(20)?t.pick({0.f,.999f}):t.real(0,1);p.strip[k]={t.integer(0,3),t.integer(0,3),t.integer(-1,1)};}
                const int wall=t.integer(0,3);const float step=t.chance(10)?0:t.real(-.4f,.4f);
                if(!t.compare("another strip",i,[&]{r[4]=kObject;r[5]=u32(i&3);t.cpu.fr[4]=as_bits(step);return t.cpu.call(0x0c049380+u32(wall)*0x40,kStack)*0;},[&]{idas3::change_strip(p,idas3::Wall(wall),s32(i&3),step);return 0u;}))return 1;
                idas3::Pose road(vec(100));const float a=t.real(-3.1f,3.1f),b=t.real(-1,1);road.right={std::cos(a),0,-std::sin(a)};road.up={std::sin(a)*std::sin(b),std::cos(b),std::cos(a)*std::sin(b)};road.ahead={std::sin(a)*std::cos(b),-std::sin(b),std::cos(a)*std::cos(b)};
                const idas3::Vec3* columns[4]={&road.right,&road.up,&road.ahead,&road.origin};for(u32 k=0;k<4;++k){put(m,kMatrix+k*16,*columns[k]);m.wf(kMatrix+k*16+12,k==3);}
                auto& v=overlay<idas3::Vec3>(m,kVector);v=vec(8);if(t.chance(20))v.y*=30;if(t.chance(5))v=road.ahead;
                if(!t.compare("picture",i,[&]{r[4]=kObject;r[5]=kMatrix;r[6]=kVector;t.cpu.fr[4]=as_bits(step);return t.cpu.call(kPaint,kStack)*0;},[&]{idas3::paint_reflection(p,store,road,v,step);return 0u;}))return 1;
            }
        }
        calls.replace(kPaint,1);calls.replace(kGive,2);for(u32 a:{kText,kMark,kCamera,kPlace,kRoad,kPoints})t.cpu.stubs.push_back({a,0});idas3::ReflectionScene s{};idas3::Vec3 view{};float step=0;u32 matrix=0;
        t.cpu.watches.push_back({kCamera,[&](Cpu& c){put(m,c.r[5],s.camera);}});t.cpu.watches.push_back({kPlace,[&](Cpu& c){put(m,c.r[6],{1,2,3});}});t.cpu.watches.push_back({kRoad,[&](Cpu& c){put(m,c.r[6],s.road);}});
        t.cpu.watches.push_back({kPaint,[&](Cpu& c){view={m.rf(c.r[6]),m.rf(c.r[6]+4),m.rf(c.r[6]+8)};step=as_float(c.fr[4]);matrix=c.r[5];}});
        for(u32 k=0;k<0x700;k+=4)m.w32(kRace+k,0);m.w32(kRace+1040,kCamera);m.w32(kRace+1036,kPath);m.w32(kRace+1048,kCar);m.w32(kRace+1052,kCar+0x1000);m.w32(kRules+20,kObject);m.w32(kPath+24,kCourse);m.w32(kPath+40,kWallTable);
        m.w32(kCourse,kTable);for(auto x:{std::pair<u32,u32>{32,kPoints},{40,kPlace},{48,kRoad}}){m.w32(kTable+x.first,0);m.w32(kTable+x.first+4,x.second);}out.own=0x1234;out.other=0x5678;m.w32(kCar+1708,out.own);m.w32(kCar+0x1000+1708,out.other);
        for(u32 k=0;k<400;++k)m.w8(kWallTable+k,u8(t.integer(0,4)));s.walls=&overlay<std::int8_t[4]>(m,kWallTable);s.points=100;t.cpu.stubs.back().second=100;
        for(u64 i=0;i<cases*4;++i){
            s.outside_view=t.chance(50);s.mode=t.integer(0,3);s.course=t.chance(40)?7:t.integer(0,8);s.wet=t.chance(40);s.backwards=t.chance(50);s.point=t.integer(0,99);s.camera=vec(50);s.car=t.chance(5)?s.camera:vec(50);if(t.chance(20))s.car.x=s.camera.x;if(t.chance(20))s.car.y=s.camera.y;if(t.chance(20))s.car.z=s.camera.z;s.velocity=vec(1);s.road=vec(1);idas3::normalize(s.road);
            s.own_surface=u8(t.pick({6,6,7,1,22,0}));const u32 kinds[2]={s.own_surface,u32(t.pick({6,7,1}))};
            for(u32 k=0;k<2;++k){const u32 car=kCar+k*0x1000,state=kState+k*0x100;const bool second=t.chance(50);m.w32(car+2396,second?0:state);m.w32(car+2400,second?state:0);if(second)m.w32(car+2396,kState+0x400);const bool followed=(k==0)==(s.outside_view||s.mode==2||s.mode==3);
                put(m,state,followed?s.car:vec(50));put(m,state+12,followed?s.velocity:vec(1));m.w8(state+116,u8(kinds[k]));m.w32(car+2524,followed?u32(s.point):50);m.wf(car+2528,.5f);}
            m.w8(kRace+1172,s.outside_view);m.w32(kRace+1640,u32(s.mode));m.w32(kRace+1652,u32(s.course));m.w32(kRace+1668,s.wet);m.w32(kRace+1660,s.backwards);m.w32(kUpdates,t.rng());for(int k=0;k<4;++k)p.strip[k]={t.integer(0,4),t.integer(0,4),t.integer(-1,1)};
            bool painted=false;auto& updates=overlay<std::uint32_t>(m,kUpdates);step=out.step=0;view=out.view={};
            if(!t.compare("race",i,[&]{r[4]=kRace;return t.cpu.call(0x0c0693c0,kStack)*0;},[&]{idas3::update_reflection(p,updates,s,out);return 0u;})||!calls.same("race",i))return 1;
            painted=!s.wet||s.course==7;if(painted&&(std::memcmp(&view,&out.view,12)||std::memcmp(&step,&out.step,4))){std::printf("other view in %llu: %g %g %g %g, readable %g %g %g %g\n",(unsigned long long)i,view.x,view.y,view.z,step,out.view.x,out.view.y,out.view.z,out.step);return 1;}
        }
        (void)matrix;
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures and %llu updates in races",(unsigned long long)cases,(unsigned long long)cases*4);t.report(0x0c048700,0x0c049480,summary,start);
}
