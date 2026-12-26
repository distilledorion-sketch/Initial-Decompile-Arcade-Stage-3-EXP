// needs: display/course_map.cpp
// Compares the course map beside the race with display/course_map.cpp, on random roads: measuring the road once, then a drive along it.
//   display_map_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/course_map.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_map_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kMap=0x0d010000,kPoints=0x0d011000,kParts=0x0d015000,kRoute=0x0d016000,kPicture=0x0d017000,kX=0x0d017100,kY=0x0d017200,kView=0x0d018000,kOther=0x0d019000,kDotModel=0x0d01a000;
    constexpr u32 kAllocate=0x0c021960,kSubmit=0x0c1d7120,kMove=0x0c1fd060;constexpr int kMost=300;
    t.regions={{kMap,80,"map"},{kPoints,20*kMost,"road"},{kParts,4*kMost+4,"distances"},{kX,16,"corners x"},{kY,16,"corners y"}};
    t.scratch={{0x0c380780,0x200,"exceptions"},{0x0cb53400,0x100,"exceptions"},{kOther,0x1000,"other objects"}};t.prepare();CallLog calls{t.cpu};
    auto& map=overlay<idas3::CourseMap>(m,kMap);auto* points=&overlay<idas3::RoutePoint>(m,kPoints);auto* parts=&overlay<float>(m,kParts);int count=2;float at=0,other=0;
    const auto start=std::chrono::steady_clock::now();
    u32 submitted=0;int allocated=0;idas3::MapPoint moved{};bool dot=false;
    try{for(u64 i=0;i<cases;++i){
        if(i%100==0){                                       // a new road
            count=t.chance(20)?t.integer(2,4):t.integer(5,kMost);float x=t.real(0,1),y=t.real(-0.5f,1),direction=t.real(0,6);
            for(int k=0;k<count;++k){points[k]={{x,y},{0,0,0}};const float step=t.real(0.001f,0.02f);direction+=t.real(-0.6f,0.6f);x+=step*std::sin(direction);y+=step*std::cos(direction);}
            for(int k=0;k<=kMost;++k)parts[k]=0;
            m.w32(kRoute+4,u32(count));m.w32(kRoute+12,kPoints);map={};map.window=0.1f;
            const auto routine=[&](u32 r,u32 result){t.cpu.stubs.push_back({r,result});};const auto stubs=t.cpu.stubs.size(),watches=t.cpu.watches.size();
            for(u32 r:{0x0c057dc0u,0x0c0d1e60u,0x0c0d1640u,0x0c0de9a0u,0x0c06bf20u})routine(r,r==0x0c0de9a0?kRoute:kOther);
            routine(kAllocate,kOther);t.cpu.watches.push_back({kAllocate,[&](Cpu&){t.cpu.stubs.back().second=++allocated==6?kParts:kOther;}});
            allocated=0;const u32 backwards=u32(t.integer(0,1));m.w32(kOther+12,kOther+0x100);
            if(!t.compare("measuring",i,[&]{auto& r=t.cpu.r;r[4]=kMap;r[5]=r[6]=r[7]=kOther;m.w32(kStack-16,backwards);m.w32(kStack-12,0);m.w32(kStack-8,kView);m.w32(kStack-4,0);t.cpu.call(0x0c0c24c0,kStack-16);return 0u;},[&]{
                idas3::measure_route(points,parts,count);std::memcpy(&map,t.original[0].data(),32);map.view=kView;map.backwards=s32(backwards);return 0u;}))return 1;
            t.cpu.stubs.resize(stubs);t.cpu.watches.resize(watches);at=t.real(0,1);other=t.real(0,1);
        }
        map.window=t.pick({0.22f,0.08f,0.07f,0.055f});map.picture=kPicture;map.route=kRoute;map.share_of_way=kParts;m.w32(kPicture+24,kX);m.w32(kPicture+28,kY);map.map_model=kOther;map.view=kView;map.unknown_34=0;map.rival_dot=kDotModel;map.unknown_3c=kOther;
        const auto drive=[&](float& p){if(t.chance(2))p=t.pick({0.0f,1.0f,t.real(0,1)});else p=std::min(p+t.real(-0.001f,0.004f),1.0f);if(p<0)p=0;if(t.chance(2))p=parts[t.integer(0,count-1)];};drive(at);if(t.chance(50))other=std::min(std::max(at+t.real(-0.05f,0.05f),0.0f),1.0f);else drive(other);
        const float rival=t.chance(10)?-1.0f:other;const auto routine=[&](u32 r,u32 result){t.cpu.stubs.push_back({r,result});};const auto stubs=t.cpu.stubs.size(),watches=t.cpu.watches.size();
        routine(0x0c0d19a0,0);
        if(!t.compare("map",i,[&]{auto& r=t.cpu.r;r[4]=kMap;t.cpu.fr[4]=as_bits(at);t.cpu.fr[5]=as_bits(rival);t.cpu.call(0x0c0c3240,kStack);return 0u;},[&]{
            const auto w=idas3::place_on_map(map,{points,parts,count},at,rival);for(u32 k=0;k<4;++k){m.wf(kX+4*k,w.corner[k].x);m.wf(kY+4*k,w.corner[k].y);}return 0u;}))return 1;
        for(u32 r:{0x0c1fa9e0u,0x0c1d5400u,kSubmit,0x0c1f69d0u,0x0c1f6ac0u,kMove})routine(r,kOther);
        submitted=0;dot=false;t.cpu.watches.push_back({kMove,[&](Cpu& c){moved={m.rf(c.r[4]),m.rf(c.r[4]+4)};}});t.cpu.watches.push_back({kSubmit,[&](Cpu& c){++submitted;if(c.r[4]==kDotModel)dot=true;}});m.w32(kView+152,0x2000);
        idas3::RivalDot d{};if(!t.compare("dot",i,[&]{t.cpu.r[4]=kMap;t.cpu.call(0x0c0c2ec0,kStack);return 0u;},[&]{d=idas3::rival_dot(map);return 0u;}))return 1;
        const float x=m.rf(0x0c0c3208)+d.at.x,y=m.rf(0x0c0c320c)+d.at.y;if(dot!=d.shown||(dot&&(as_bits(x)!=as_bits(moved.x)||as_bits(y)!=as_bits(moved.y)))){std::printf("DIFFERENT DOT %llu: %d %g %g, readable %d %g %g\n",(unsigned long long)i,dot,moved.x,moved.y,d.shown,x,y);return 1;}
        t.cpu.stubs.resize(stubs);t.cpu.watches.resize(watches);
    }}catch(const Fault& f){std::printf("original code stopped at %08X (from %08X): %s\n",t.cpu.where,t.cpu.pr,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the course map",(unsigned long long)cases);t.report(0x0c0c24c0,0x0c0c3800,summary,start);
}
