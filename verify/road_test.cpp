// needs: road/road.cpp
// Compares the original road queries 0C022CE0 and 0C022D20 with probe_road() and probe_path().
//   road_test <idas3_main_0C020000.bin> [cases] [seed]
#include "test_course.h"
#include <cmath>
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: road_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness h;Memory& m=h.m;
    if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):1000000;h.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kProbe=0x0d300000;h.regions={{kProbe,64,"probe"}};h.scratch={kRoadScratch};h.prepare();
    const auto start=std::chrono::steady_clock::now();u64 walls=0,found=0;
    try{
        auto& p=overlay<idas3::RoadProbe>(m,kProbe);
        for(u64 i=0;i<cases;++i){
            if(i%20000==0)build_course(h,h.pick({0,1,1,5,20}));
            if(i%50==0||h.chance(3)){
                const float reach=h.chance(5)?kHalf+20:kHalf-1;
                p.position={h.real(-reach,reach),h.real(-20,30),h.real(-reach,reach)};p.section=h.chance(60)?-1:h.chance(20)?0:h.integer(0,255);p.triangle=h.chance(70)?-1:h.integer(0,2*kCells*kCells-1);
                p.surface=0;p.contact={0,0,0};
                if(h.chance(15)){p.position.x=h.real(-kHalf,-kHalf+12);p.position.z=h.real(-kHalf,-kHalf+12);}      // the first triangle of the mesh
            }
            p.previous_position=p.position;const float far=h.pick({0.0f,1e-20f,0.5f,2.0f,30.0f,200.0f,300.0f});
            p.position.x+=h.real(-far,far);p.position.z+=h.real(-far,far);p.position.y+=h.real(-1,1);
            if(h.chance(2)){                                    // straight through a corner
                const auto& v=overlay<idas3::RoadVertex>(m,kVertices+32*h.integer(0,(kCells+1)*(kCells+1)-1)).position;p.position.x=v.x;p.position.z=v.z;
            }
            // Put a wall where a long path has crossed about 100 triangles, which is as far as the original looks.
            std::vector<std::pair<u32,u32>> put_back;
            if(h.chance(4)){
                p.previous_position={h.real(-155,155),0,h.real(-155,155)};p.position={h.real(-155,155),20,h.real(-155,155)};p.section=p.triangle=-1;
                const float dx=p.position.x-p.previous_position.x,dz=p.position.z-p.previous_position.z,crossings=(std::fabs(dx)+std::fabs(dz)+std::fabs(dx+dz))/kCell;
                if(crossings>103){
                    const float t=(100+h.real(-3,3))/crossings;const int x=int((p.previous_position.x+t*dx+kHalf)/kCell),z=int((p.previous_position.z+t*dz+kHalf)/kCell);
                    for(int half=0;half<2;++half){const u32 a=kTriangles+16*(2*(z*kCells+x)+half)+14;put_back.push_back({a,m.r16(a)});m.w16(a,m.r16(a)|0x8000);}
                }
            }
            const bool path=i&1;const u32 entry=path?0x0c022d20:0x0c022ce0;
            const auto original=[&]{h.cpu.r[4]=kProbe;return h.cpu.call(entry,kStack);};
            const auto readable=[&]{const auto road=course(m);return u32(path?probe_path(road,p):probe_road(road,p));};
            if(!h.compare(path?"path":"road",i,original,readable))return 1;
            for(const auto& old:put_back)m.w16(old.first,old.second);
            walls+=(p.surface&0x80008000u)==0x8000;found+=!(p.surface&0x80000000u);
        }
    }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu road queries (%llu found, %llu hit a wall)",(unsigned long long)cases,(unsigned long long)found,(unsigned long long)walls);
    h.report(0x0c022580,0x0c024000,summary,start);
}
