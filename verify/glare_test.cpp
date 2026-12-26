// needs: effects/glare.cpp
// Compares the glare of headlights with effects/glare.cpp.
//   glare_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/glare.h"
using namespace verify;
namespace {
constexpr u32 kObject=0x0d010000,kNodes=0x0d011000,kMatrix=0x0d012000,kPlaneMatrix=0x0d012100,kPlane=0x0d012200,kCamera=0x0d012300,kBetween=0x0d012400,kFlash=0x0c2fc490,kStore=0x0c1f63c0,kDepth=0x0c156ba0,kRoad=0x0c022d20,kNode=0x100;
struct World final:idas3::GlareWorld{
    CallLog& calls;int lamp=0;idas3::LampPlace places[4];float depths[4];int road[4];explicit World(CallLog& c):calls(c){}
    idas3::LampPlace place(const idas3::Lamp&)override{return places[lamp];}
    float depth(const idas3::Vec3&)override{return depths[lamp++];}
    bool in_view(const idas3::Vec3&,const idas3::Vec3&)override{calls.made(kRoad,kNodes+kNode*u32(lamp-1)+60);return road[lamp-1]==1;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: glare_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    for(u32 k=0;k<4;++k)t.regions.push_back({kNodes+kNode*k+28,32,"lamp"}),t.scratch.push_back({kNodes+kNode*k+60,100,"probe"});
    t.regions.push_back({kFlash,4,"white screen"});t.scratch.push_back({kObject+40,64,"copied matrix"});t.prepare();CallLog calls{t.cpu};World world{calls};int stored=0;
    calls.replace(kRoad,1);for(u32 r:{kStore,kDepth,0x0c222372u,0x0c1fcc60u,0x0c1fc5a0u,0x0c1f6610u,0x0c1fd060u,0x0c1f6ac0u,0x0c1f65c0u})calls.replace(r,-1);
    // Each lamp's place is stored twice, the second time 10 cm further back.
    t.cpu.watches.push_back({kStore,[&](Cpu& c){const auto& p=stored%2?world.places[stored/2].behind:world.places[stored/2].at;m.wf(c.r[4],p.x);m.wf(c.r[4]+4,p.y);m.wf(c.r[4]+8,p.z);++stored;}});
    t.cpu.watches.push_back({kDepth,[&](Cpu& c){c.fr[0]=as_bits(world.depths[(stored-1)/2]);}});
    t.cpu.watches.push_back({kRoad,[&](Cpu& c){const u32 k=(c.r[4]-kNodes)/kNode;m.w32(c.r[4]+28,world.road[k]==2?0x8000:0);calls.returns(kRoad,world.road[k]!=0);}});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int count=t.integer(0,4);m.w32(kObject+4,kObject+0x200);m.w32(kObject+8,count?kNodes+4:kObject+0x200);for(int k=0;k<count;++k)m.w32(kNodes+kNode*u32(k)+4+4,k+1<count?kNodes+kNode*u32(k+1)+4:kObject+0x200);
        const float range=t.pick({5.0f,40.0f,110.0f});const auto random=[&](float r){return idas3::Vec3{t.real(-r,r),t.real(-3,3),t.real(-r,r)};};
        idas3::GlareScene s{random(range),random(1),nullptr};idas3::Vec3 between=random(range);
        for(int k=0;k<4;++k){const auto p=random(range);world.places[k]={p,{p.x+t.real(-0.1f,0.1f),p.y,p.z+t.real(-0.1f,0.1f)}};world.depths[k]=t.chance(15)?-1.0f:t.real(0,100);world.road[k]=t.pick({1,1,1,1,0,2});}
        if(t.chance(60)){const auto& p=world.places[0].at;s.car_direction={s.camera.x-p.x+t.real(-1,1),s.camera.y-p.y,s.camera.z-p.z+t.real(-1,1)};}idas3::normalize(s.car_direction);
        if(t.chance(50)){if(t.chance(50)){const auto& p=world.places[0].at;const float f=t.real(0,1);between={p.x+(s.camera.x-p.x)*f+t.real(-2,2),p.y+(s.camera.y-p.y)*f,p.z+(s.camera.z-p.z)*f+t.real(-2,2)};}s.car_between=&between;}
        const auto store=[&](u32 a,const idas3::Vec3& v){m.wf(a,v.x);m.wf(a+4,v.y);m.wf(a+8,v.z);};store(kMatrix+32,s.car_direction);store(kCamera,s.camera);store(kBetween,between);m.w32(kFlash,u32(t.integer(0,143)));
        stored=0;world.lamp=0;
        if(!t.compare("glare",i,[&]{auto& r=t.cpu.r;r[4]=kObject;r[5]=kMatrix;r[6]=kPlaneMatrix;r[7]=kPlane;m.w32(kStack-8,kCamera);m.w32(kStack-4,s.car_between?kBetween:0);t.cpu.call(0x0c0d36a0,kStack-8);return 0u;},[&]{
            std::vector<idas3::Lamp> lamps;lamps.resize(size_t(count));for(int k=0;k<count;++k)lamps[size_t(k)]=overlay<idas3::Lamp>(m,kNodes+kNode*u32(k)+28);
            idas3::update_glare(lamps.data(),count,s,overlay<s32>(m,kFlash),world);for(int k=0;k<count;++k)overlay<idas3::Lamp>(m,kNodes+kNode*u32(k)+28)=lamps[size_t(k)];return 0u;})||!calls.same("glare",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu views of up to four lamps",(unsigned long long)cases);t.report(0x0c0d36a0,0x0c0d3b00,summary,start);
}
