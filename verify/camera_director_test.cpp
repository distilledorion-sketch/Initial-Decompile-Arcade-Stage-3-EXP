// needs: camera/camera.cpp camera/director.cpp
// Compares the switching between cameras with camera/director.cpp: lists of fixed cameras stepped by hand and by progress along the
// course, the two race views, and the two shots before the start.
//   camera_director_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../camera/director.h"
using namespace verify;using idas3::Vec3;
namespace {
constexpr u32 kManager=0x0d010000,kLens=0x0d010200,kOutput=0x0d010300,kCameras=0x0d011000,kAreas=0x0d013000,kHeap=0x0d020000,kRace=0x0d030000,kResult=0x0d031000,kCode=0x0d032000,kObject=0x0d033000,kCar=0x0d034000;
constexpr u32 kFlags=0x0c31ce38,kSettings=0x0c31c99c,kAllocate=0x0c021960,kMost=8;
u32 camera(int i){return kCameras+0x200*u32(i);}
u32 area(int i){return kAreas+0x40*u32(i);}
struct Fixed final:idas3::CameraMethods{
    idas3::FixedCamera& c;explicit Fixed(idas3::FixedCamera& x):c(x){}
    void cut_to_wanted()override{idas3::cut_to_wanted(c.camera);}
    void glide_from(const idas3::Camera& p)override{idas3::glide_from(c.camera,p);}
    void update()override{idas3::update(c);}
    idas3::Pose place()override{return idas3::place_of(c.camera);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: camera_director_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kManager,360,"manager"},{kLens,160,"lens"},{kOutput,64,"matrix"},{kCameras,0x200*kMost,"cameras"},{kAreas,0x40*kMost,"stretches"},{kResult,128,"shots"}};
    for(const Region& r:std::initializer_list<Region>{{0x0c380780,0x40,"exception records"},{0x0cb53400,0x200,"exception records"},{kHeap,0x4000,"new objects"},{kRace,0x800,"race"}})t.scratch.push_back(r);t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};calls.replace({0x0c1fa9e0,0x0c1d09e0},-1);calls.replace(kAllocate,-1);u32 heap=kHeap;t.cpu.watches.push_back({kAllocate,[&](Cpu& c){calls.returns(kAllocate,heap);heap+=(c.r[5]+63)&~63u;}});
    const u32 kPlace=kCode,kRoad=kCode+8;calls.replace({kPlace,kRoad},-1);idas3::StartGrid grid{};const auto put=[&](u32 at,const Vec3& v){overlay<Vec3>(m,at)=v;};
    t.cpu.watches.push_back({kPlace,[&](Cpu& c){put(c.r[5],c.r[6]?grid.own:grid.other);}});t.cpu.watches.push_back({kRoad,[&](Cpu& c){put(c.r[5],grid.road);}});
    const auto start=std::chrono::steady_clock::now();u64 steps=0,glides=0,lost=0;
    try{for(u64 i=0;i<cases;++i){
        // A list of cameras along a course.
        const int count=t.integer(1,int(kMost));const auto real=[&](float lo,float hi){return as_bits(t.real(lo,hi));};
        for(u32 o=0;o<360;o+=4)m.w32(kManager+o,t.rng());auto& live_object=overlay<idas3::LiveCamerasInMemory>(m,kManager);live_object.list.methods=0x0c386e6c;
        idas3::Camera* cameras[kMost];idas3::Stretch stretches[kMost];
        const auto ring=[&](u32 list,u32 end,auto node){m.w32(list,end);m.w32(list+4,node(0));m.w32(end,node(count-1));for(int k=0;k<count;++k){m.w32(node(k),k?node(k-1):end);m.w32(node(k)+4,k+1<count?node(k+1):end);}};
        for(int k=0;k<count;++k){
            for(u32 o=0;o<0x200;o+=4)m.w32(camera(k)+o,real(-3,3));m.w32(camera(k),0x0c386c5c);m.w32(camera(k)+240,u32(t.integer(0,15)));m.w32(camera(k)+244,kLens);for(u32 p:{20u,72u,124u}){m.w32(camera(k)+p+40,real(1,20));m.w32(camera(k)+p+44,real(0.4f,1.4f));}
            cameras[k]=&overlay<idas3::Camera>(m,camera(k));for(u32 o=0;o<0x40;o+=4)m.w32(area(k)+o,t.rng());m.w32(area(k)+24,real(0,1));m.w32(area(k)+20,real(0,1));
        }
        ring(kManager+312,kOutput+128,area);ring(kManager+8,kOutput+136,[](int k){return camera(k)+4;});
        s32 current=t.integer(0,count-1),stretch=current;const auto show=[&]{auto& o=overlay<idas3::LiveCamerasInMemory>(m,kManager);o.list.camera.at=camera(current);o.list.current=current;o.stretch.at=area(stretch);};show();
        live_object.list.lens.at=kLens;live_object.list.change=idas3::Change::None;live_object.list.count=count;live_object.follow=1;live_object.lost=0;
        const auto list=[&]{return idas3::CameraList{cameras,count,current,live_object.list.change,live_object.list.left};};
        const auto keep_table=[&](auto f){const u32 table=m.r32(kManager+52);f();if(m.r32(kManager+52)!=table)m.w32(kManager+52,table);};
        if(!t.compare("stretches",i,[&]{t.cpu.r[4]=kManager;t.cpu.call(0x0c0ac3c0,kStack);return 0u;},[&]{overlay<idas3::LiveCamerasInMemory>(m,kManager);for(int k=0;k<count;++k)stretches[k]=overlay<idas3::StretchInMemory>(m,area(k)).stretch;idas3::close_gaps(stretches,count);for(int k=0;k<count;++k)overlay<idas3::StretchInMemory>(m,area(k)).stretch=stretches[k];return 0u;}))return 1;
        {float at=0;for(int k=0;k<count;++k){stretches[k].start=at;at=k+1<count?at+t.real(0,1-at):1;stretches[k].end=at;m.w32(area(k)+20,as_bits(stretches[k].end));m.w32(area(k)+24,as_bits(stretches[k].start));}}
        // Now and then a broken list: one stretch is empty although the next one starts later.
        if(count>1&&t.chance(10)){const int k=t.integer(0,count-2);stretches[k].end=stretches[k].start;m.w32(area(k)+20,as_bits(stretches[k].end));}
        float progress=t.real(0,1);
        for(int n=0;n<40;++n){
            const int what=t.integer(0,20);const u32 old=u32(current);
            if(what<2){
                const u32 at=what?0x0c0a9e40:0x0c0a9da0;
                if(!t.compare(what?"previous":"next",i,[&]{t.cpu.r[4]=kManager;t.cpu.call(at,kStack);return 0u;},[&]{keep_table([&]{auto l=list();if(what)idas3::previous_camera(l);else idas3::next_camera(l);});auto& o=overlay<idas3::CameraListInMemory>(m,kManager);o.camera.at=camera(current);o.current=current;return 0u;}))return 1;
                stretch=current;live_object.stretch.at=area(stretch);
            }else{
                progress=idas3::clamp(t.chance(4)?t.real(0,1):progress+t.real(-0.02f,0.04f),0.0f,1.0f);if(t.chance(3))progress=float(t.integer(0,1));live_object.progress=progress;if(t.chance(20))live_object.follow=1;
                if(!t.compare("along the course",i,[&]{t.cpu.r[4]=kManager;t.cpu.r[2]=kOutput;t.cpu.call(0x0c0aca20,kStack);return 0u;},[&]{
                    keep_table([&]{idas3::LiveCameras live{list(),stretches,stretch,progress,live_object.follow,live_object.lost};idas3::choose_by_progress(live);});
                    show();auto l=list();glides+=l.change==idas3::Change::Glide;Fixed methods(overlay<idas3::FixedCamera>(m,camera(current)));idas3::update_current(l,methods,overlay<idas3::CameraLens>(m,kLens));cameras[current]->lens=kLens;std::memcpy(m.at(kOutput,4),m.at(kLens,4),64);return 0u;}))return 1;
                lost+=live_object.lost;
            }
            steps+=old!=u32(current);
        }
        // The two race views.
        m.w32(kFlags,t.rng());heap=kHeap;
        if(!t.compare("race views",i,[&]{for(u32 o=0;o<360;o+=4)m.w32(kHeap+0x3000+o,0);t.cpu.r[4]=kHeap+0x3000;t.cpu.call(0x0c0a7500,kStack);heap=kHeap;t.cpu.r[4]=kHeap+0x3000;t.cpu.r[5]=kHeap+0x3800;t.cpu.r[6]=kCar;t.cpu.call(0x0c0a9900,kStack);
                const u32 first=m.r32(kHeap+0x300c)-4,second=m.r32(first+8)-4;std::memcpy(m.at(kResult,4),m.at(first+256,4),44);std::memcpy(m.at(kResult+44,4),m.at(second+256,4),44);return m.r32(kHeap+0x3130)|(m.r32(kHeap+0x3004)==second?0x10u:0u);},
            [&]{overlay<idas3::RaceShot>(m,kResult)=idas3::kBumperView;overlay<idas3::RaceShot>(m,kResult+44)=idas3::kChaseView;const u32 v=u32(idas3::first_race_view(m.r32(kFlags)));return v|(v?0x10u:0u);}))return 1;
        // The two shots before the start.
        const auto spot=[&]{return Vec3{t.real(-900,900),t.real(-50,200),t.real(-900,900)};};
        grid.own=spot();grid.other={grid.own.x+t.real(-5,5),grid.own.y+t.real(-0.2f,0.2f),grid.own.z+t.real(-5,5)};grid.road={t.real(-1,1),t.real(-0.1f,0.1f),t.real(-1,1)};grid.course=t.chance(30)?6:t.integer(0,8);grid.direction=t.integer(0,1);
        const int mode=t.integer(0,3);m.w32(kRace+1640,u32(mode));m.w32(kRace+1036,kObject);m.w32(kObject,kObject+0x100);for(u32 s:{128u,136u}){m.w32(kObject+0x100+s,0);m.w32(kObject+0x104+s,s==128?kPlace:kRoad);}m.w32(kSettings+4,u32(grid.course));m.w32(kSettings+12,u32(grid.direction));
        if(!t.compare("start shots",i,[&]{heap=kHeap;t.cpu.r[4]=kRace;t.cpu.call(0x0c064260,kStack);const u32 list_at=m.r32(kRace+1044),first=m.r32(list_at+12)-4,second=m.r32(first+8)-4;for(u32 k=0;k<2;++k)std::memcpy(m.at(kResult+52*k,4),m.at((k?second:first)+248,4),52);return m.r32(list_at+4)==first?1u:0u;},
            [&]{idas3::StartGrid g=grid;if(mode==2||mode==3)g.other=g.own;idas3::aim_start_shots(overlay<idas3::RailShot[2]>(m,kResult),g);return 1u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu changes of camera, %llu glides, lost %llu times\n",(unsigned long long)steps,(unsigned long long)glides,(unsigned long long)lost);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu lists of cameras, 40 steps each, race views and start shots",(unsigned long long)cases);t.report(0x0c0a7500,0x0c0ad200,summary,start);
}
