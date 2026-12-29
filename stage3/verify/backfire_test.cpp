// needs: effects/backfire.cpp
// Flames from the exhaust of the Evo III (0C17C5E0, 0C17CB00, 0C17D600). The matrices are not run: the flame stays in the car's own space.
//   backfire_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/backfire.h"
using namespace verify;
namespace {
constexpr u32 kEffect=0x0d010000,kFlame=0x0d010100,kLight=0x0d010200,kPointer=0x0d010300,kCar=0x0d012000,kSnapshot=0x0d011000,kTable=0x0d011800,kPlace=0x0c0ff000,kSound=0x0c141fc0,kModel=0x0c05a8e0,kDraw=0x0c1d7120,kScale=0x0c1f69d0,kNumber=0x0c1f9e60,kUnit=0x0c1f9ea0;
struct Numbers final:idas3::FlameRandom{std::mt19937 rng;u32 number()override{return rng()%32768u;}float unit()override{return float(rng()%32768u)/32768.0f;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: backfire_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kEffect,64,"effect"},{kFlame,160,"flames"},{kLight,160,"lights"}};t.scratch.push_back({0x0cb53400,0x100,"exception list"});t.scratch.push_back({0x0c380780,0x40,"exception list"});t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;Numbers random,original_random;auto& self=overlay<idas3::BackfireInMemory>(m,kEffect);
    for(u32 a:{0x0c1fa9e0u,0x0c053480u,0x0c1f6610u,0x0c1fc5a0u,0x0c1fd060u,0x0c1f68a0u,0x0c1f67e0u,0x0c1fbd60u,0x0c1f65c0u,0x0c1f6260u,0x0c1f64a0u,kPlace,kDraw})calls.replace(a,-1);calls.replace(kSound,2);
    t.cpu.stubs.push_back({kModel,0});t.cpu.stubs.push_back({kScale,0});u32 frame=0;t.cpu.watches.push_back({kModel,[&](Cpu& c){frame=c.r[5];calls.original.push_back({kDraw,frame});}});
    t.cpu.watches.push_back({kScale,[&](Cpu& c){if(c.fr[4]==0x3f800000)calls.original.push_back({kScale,c.fr[6]});else calls.original.push_back({kScale,c.fr[4],c.fr[5]});}});
    t.cpu.stubs.push_back({kNumber,0});t.cpu.watches.push_back({kNumber,[&](Cpu&){calls.returns(kNumber,original_random.number());}});t.cpu.stubs.push_back({kUnit,0});t.cpu.watches.push_back({kUnit,[&](Cpu& c){c.fr[0]=as_bits(original_random.unit());}});
    const auto& place=*reinterpret_cast<const idas3::Vec3(*)[3]>(m.at(0x0c323bb4,4));m.w32(kTable+24,0);m.w32(kTable+28,kPlace);u64 flames=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<160;k+=4){m.w32(kFlame+k,t.rng());m.w32(kLight+k,t.rng());}for(u32 k=0;k<64;k+=4)m.w32(kEffect+k,0);random.rng.seed(u32(i));original_random.rng=random.rng;
        for(u32 k=0;k<2;++k){
            const u32 car=kCar+0x1000*k,state=kSnapshot+0x100*k,flame=kFlame+64*k;self.has_flames[k]=t.chance(80);self.flame[k].at=flame;self.car[k]=kPointer+4*k;m.w32(kPointer+4*k,car);m.w32(car+2404+64,kTable);{auto& f=overlay<idas3::FlameInMemory>(m,flame);f.flame.burning=t.chance(30);f.flame.frame=t.integer(0,1);f.flame.muffler=t.integer(0,2);f.light=kLight+80*k;}
            const bool second=t.chance(50);m.w32(car+2364+36,second?state:0);m.w32(car+2364+32,second?kSnapshot+0x400:state);m.w32(state+92,t.rng());
            const int model=t.chance(70)?19:t.integer(0,34);const u32 parts=t.rng();m.w32(car+844,u32(model));m.w32(car+724,parts);m.w32(kEffect+0x20000+76+4*k,car);
            r[4]=kEffect+0x20000;const u32 has=t.cpu.call(k?0x0c17d660:0x0c17d600,kStack);if((has!=0)!=idas3::spits_flames(model,parts)){std::puts("another car has flames");return 1;}
        }
        if(!t.compare("flames",i,[&]{r[4]=kEffect;t.cpu.call(0x0c17c5e0,kStack);return 0u;},[&]{
            auto one=[&](u32 k)->idas3::Flame&{return overlay<idas3::FlameInMemory>(m,kFlame+64*k).flame;};++self.updates;
            for(u32 k=0;k<2;++k)if(self.has_flames[k]&&idas3::light_flame(one(k),overlay<idas3::CarSnapshot>(m,kSnapshot+0x100*k),random)&&k==0)calls.made(kSound,7,1);
            for(u32 k=0;k<2;++k)if(self.has_flames[k]){
                idas3::FlameLight light{};int picture=0;const u32 l=kLight+80*k;m.wf(l+60,.001f);m.wf(l+64,7.45f);const bool on=idas3::burn(one(k),light,place,random,picture);m.wf(l+28,0);m.wf(l+32,light.red);m.wf(l+36,light.green);m.wf(l+40,light.blue);
                m.wf(l+44,light.place.x);m.wf(l+48,light.place.y);m.wf(l+52,light.place.z);overlay<idas3::FlameInMemory>(m,kFlame+64*k).unknown_32=0;
                if(on){++flames;if(one(k).muffler==2)calls.made(kScale,as_bits(1.05f),as_bits(1.05f));calls.made(kScale,as_bits(1.0f+one(k).length));calls.made(kDraw,picture);}}
            return 0u;})||!calls.same("flames",i)||random.rng!=original_random.rng)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates, %llu flames",(unsigned long long)cases,(unsigned long long)flames);t.report(0x0c17c5e0,0x0c17d6c0,summary,start);
}
