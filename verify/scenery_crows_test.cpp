// needs: scenery/crows.cpp
// Compares the crows over Myogi with scenery/crows.cpp.
//   scenery_crows_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/crows.h"
using namespace verify;
namespace {
constexpr u32 kCrows=0x0d010000,kWay=0x0d011000,kFlock=0x0d012000,kWings=0x0d013000,kLook=0x0c1fc2a0,kTo=0x0c1fd060,kSelect=0x0c05a8e0,kRandom=0x0c1f9e60;
struct Output final:idas3::CrowOutput{
    CallLog& calls;explicit Output(CallLog& c):calls(c){}
    static void add(std::vector<u32>& c,const idas3::Vec3& v){for(float x:{v.x,v.y,v.z})c.push_back(as_bits(x));}
    void flock(const idas3::Vec3& a,const idas3::Vec3& b)override{std::vector<u32> c{kLook};add(c,a);add(c,b);c.push_back(0);calls.readable.push_back(c);}
    void crow(const idas3::Vec3& p,int model)override{std::vector<u32> c{kTo};add(c,p);calls.readable.push_back(c);calls.made(kSelect,99,model);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_crows_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCrows,64,"crows"},{kWings,128,"wings"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;std::vector<s32> numbers;std::size_t used=0;
    for(u32 r:{kLook,kTo,kRandom,0x0c1fcc60u,0x0c1f66a0u,0x0c1f68a0u,0x0c1fbd60u,0x0c1f65c0u,0x0c1f6610u,0x0c1f64a0u,0x0c1d7120u})calls.replace(r,-1);calls.replace(kSelect,2);
    const auto point=[&](std::vector<u32>& c,u32 a){for(u32 k=0;k<3;++k)c.push_back(m.r32(a+4*k));};
    t.cpu.watches.push_back({kLook,[&](Cpu& c){std::vector<u32> call{kLook};point(call,c.r[4]);point(call,c.r[5]);call.push_back(c.r[6]&0xffff);original.push_back(call);}});
    t.cpu.watches.push_back({kTo,[&](Cpu& c){std::vector<u32> call{kTo};point(call,c.r[4]);original.push_back(call);}});
    t.cpu.watches.push_back({kRandom,[&](Cpu&){calls.returns(kRandom,u32(numbers.at(used++)));}});
    auto& self=overlay<idas3::CrowsInMemory>(m,kCrows);self.models=99;self.way.at=kWay;self.flock.at=kFlock;self.wings.at=kWings;Output out{calls};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto crows=[&]{return idas3::CrowFlock{&overlay<idas3::PointList>(m,self.way.at),&overlay<idas3::PointList>(m,self.flock.at),self.at,&overlay<s32>(m,self.wings.at)};};
        const auto run=[&](u32 routine){return [&,routine]{used=0;t.cpu.r[4]=kCrows;t.cpu.call(routine,kStack);return 0u;};};
        if(i%100==0){
            const int way=t.integer(1,60),flock=t.integer(0,12);m.w32(kWay,u32(way));m.w32(kFlock,u32(flock));for(u32 k=0;k<180;++k)m.wf(kWay+8+4*k,t.real(-900,900));for(u32 k=0;k<36;++k)m.wf(kFlock+8+4*k,t.real(-9,9));
            numbers.assign(12,0);for(auto& n:numbers)n=s32(t.rng()>>1);
            if(!t.compare("start",i,run(0x0c042440),[&]{auto c=crows();idas3::start_crows(c,numbers.data());self.at=c.at;return 0u;}))return 1;
        }
        if(!t.compare("fly",i,run(0x0c0424c0),[&]{auto c=crows();idas3::move_crows(c);self.at=c.at;return 0u;}))return 1;
        if(!t.compare("draw",i,run(0x0c042520),[&]{idas3::draw_crows(crows(),out);return 0u;})||!calls.same("draw",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the crows",(unsigned long long)cases);t.report(0x0c042440,0x0c042620,summary,start);
}
