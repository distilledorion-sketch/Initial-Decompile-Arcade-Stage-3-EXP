// needs: scenery/course_light.cpp
// Compares how the light and the fog of a course are set up with scenery/course_light.cpp.
//   scenery_light_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/course_light.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kHeap=0x0d011000,kLooks=0x0c33c864,kLight=0x0c053fc0,kSpot=0x0c054c60,kDistance=0x0c1facc0,kTable=0x0c1faca0,kColour=0x0c1fabc0,kUnknown=0x0c1dbe80,kAllocate=0x0c021960;
void add(std::vector<u32>& c,const idas3::Vec3& v){for(float x:{v.x,v.y,v.z})c.push_back(as_bits(x));}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_light_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{kSelf,0x200,"course"},{kHeap,0x1000,"lights"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;
    calls.replace({kDistance,kTable,kLight,kSpot,kAllocate},-1);calls.replace(kColour,1);calls.replace(kUnknown,1);u32 heap=kHeap;
    const auto vec=[&](std::vector<u32>& c,u32 a){for(u32 k=0;k<3;++k)c.push_back(m.r32(a+4*k));};
    t.cpu.watches.push_back({kAllocate,[&](Cpu&){calls.returns(kAllocate,heap);heap+=128;}});
    t.cpu.watches.push_back({kLight,[&](Cpu& c){std::vector<u32> call{kLight};vec(call,c.r[5]);for(u32 k=4;k<7;++k)call.push_back(c.fr[k]);original.push_back(call);calls.returns(kLight,c.r[4]);}});
    t.cpu.watches.push_back({kSpot,[&](Cpu& c){std::vector<u32> call{kSpot};vec(call,c.r[5]);vec(call,c.r[6]);call.push_back(c.r[7]);call.push_back(m.r32(c.r[15]));for(u32 k=4;k<7;++k)call.push_back(c.fr[k]);original.push_back(call);calls.returns(kSpot,c.r[4]);}});
    t.cpu.watches.push_back({kDistance,[&](Cpu& c){original.push_back({kDistance,c.fr[4]});}});t.cpu.watches.push_back({kTable,[&](Cpu& c){std::vector<u32> call{kTable};for(u32 k=0;k<128;++k)call.push_back(m.r32(c.r[4]+4*k));original.push_back(call);}});
    struct Out final:idas3::LookOutput{CallLog& calls;Memory& m;std::vector<std::pair<u32,u32>> expected;Out(CallLog& c,Memory& x):calls(c),m(x){}
        void light(int place,const idas3::CourseLook::Light& l)override{std::vector<u32> c{kLight};add(c,l.direction);add(c,l.colour);calls.readable.push_back(c);expected.push_back({kSelf+32+4*u32(place),0});}
        void spotlight(int place,const idas3::CourseLook::Spotlight& s,int inner,int outer)override{std::vector<u32> c{kSpot};add(c,s.position);add(c,s.direction);c.push_back(u32(inner));c.push_back(u32(outer));add(c,s.colour);calls.readable.push_back(c);expected.push_back({kSelf+68+4*u32(place),1});near_far.push_back({s.near_end,s.far_end});}
        void fog(float d,const float (&s)[128],u32 colour)override{calls.made(kDistance,as_bits(d));std::vector<u32> c{kTable};for(float x:s)c.push_back(as_bits(x));calls.readable.push_back(c);calls.made(kColour,colour);}
        void unknown_0c1dbe80(s32 v)override{calls.made(kUnknown,v);}
        std::vector<std::pair<float,float>> near_far;
    }out{calls,m};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const u32 which=u32(i%36);auto& look=overlay<idas3::CourseLook>(m,kLooks+368*which);
        if(i>=36){                                          // first the original's own 36 looks, then others in their place
            for(u32 k=0;k<92;++k)reinterpret_cast<float*>(&look)[k]=t.real(-1,1);look.light_count=t.integer(-1,5);look.camera_light_count=t.integer(-1,4);look.spotlight_count=t.integer(-1,6);look.fog_distance=t.real(100,60000);look.thickest_fog=t.real(0,1.1f);look.fog_colour=t.rng();
            for(auto& s:look.spotlight){s.inner_degrees=t.real(-10,370);s.outer_degrees=t.real(0,180);}
        }
        m.w32(0x0c92ea7c,which/4);m.w32(0x0c92ea78,which/2%2);m.w32(0x0c92ea74,which%2);for(u32 k=0;k<0x200;k+=4)m.w32(kSelf+k,0);heap=kHeap;out.expected.clear();out.near_far.clear();
        if(!t.compare("look",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c1acc40,kStack);return 0u;},[&]{idas3::set_course_look(look,out);return 0u;})||!calls.same("look",i))return 1;
        u32 at=kHeap;std::size_t spot=0;                                      // where the original keeps the lights
        for(const auto& e:out.expected){bool ok=m.r32(e.first)==at;if(e.second){ok=ok&&m.rf(at+60)==out.near_far[spot].first&&m.rf(at+64)==out.near_far[spot].second;++spot;}if(!ok){std::printf("DIFFERENT PLACE for a light in %llu\n",(unsigned long long)i);return 1;}at+=128;}
        if(std::memcmp(m.at(kSelf+16,4),&look.light_everywhere,12)){std::puts("DIFFERENT light everywhere");return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu looks of a course",(unsigned long long)cases);t.report(0x0c1acc40,0x0c1ad3a0,summary,start);
}
