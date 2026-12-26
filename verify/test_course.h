// A made-up course for the tests: hills, walls and mixed surfaces, 320 by 320 metres. No game data.
#pragma once
#include "compare.h"
#include "../road/road.h"

namespace verify {
constexpr u32 kMeshPointer=0x0c2eef6c,kMeshHeader=0x0d100000,kVertices=0x0d110000,kTriangles=0x0d180000,kSections=0x0d200000;
constexpr int kCells=64;constexpr float kCell=5.0f,kHalf=kCells*kCell/2;
// Private workspace of the original road code: the list of visited triangles and the current height patch.
constexpr Region kRoadScratch{0x0c99a900,0x200,"road workspace"};

inline float hill(float x,float z){return 4*std::sin(x*0.03f)+3*std::cos(z*0.04f)+0.05f*x;}

inline void build_course(Harness& h,int closed_percent,float jitter=1.5f,int odd_surfaces=100){
    Memory& m=h.m;const int side=kCells+1;
    for(int i=0;i<side*side;++i){
        auto& v=overlay<idas3::RoadVertex>(m,kVertices+32*i);const bool rim=i%side==0||i%side==kCells||i/side==0||i/side==kCells;
        const float x=(i%side)*kCell-kHalf+(rim?0:h.real(-jitter,jitter)),z=(i/side)*kCell-kHalf+(rim?0:h.real(-jitter,jitter));
        v.position={x,hill(x,z)+h.real(-0.2f,0.2f),z};v.normal={h.real(-0.3f,0.3f),1,h.real(-0.3f,0.3f)};v.u=v.v=0;
    }
    const auto vertex=[&](int x,int z){return std::int16_t(z*side+x);};
    const auto triangle=[&](int x,int z,int half){return x<0||z<0||x>=kCells||z>=kCells?std::int16_t(-1):std::int16_t(2*(z*kCells+x)+half);};
    for(int z=0;z<kCells;++z)for(int x=0;x<kCells;++x)for(int half=0;half<2;++half){
        auto& t=overlay<idas3::RoadTriangle>(m,kTriangles+16*triangle(x,z,half));
        // Corners run (0,0) (0,1) (1,0) and (1,1) (1,0) (0,1); neighbour[i] is across the edge ending at corner i.
        if(half==0){t={{vertex(x,z),vertex(x,z+1),vertex(x+1,z)},{triangle(x,z-1,1),triangle(x-1,z,1),triangle(x,z,1)},0,0};}
        else{t={{vertex(x+1,z+1),vertex(x+1,z),vertex(x,z+1)},{triangle(x,z+1,0),triangle(x+1,z,0),triangle(x,z,0)},0,0};}
        t.surface=std::int16_t(h.chance(odd_surfaces)?h.pick({16,16,16,16,24,32,33,40,18,28,4,0}):16);if(h.chance(closed_percent))t.surface=std::int16_t(t.surface|0x8000);
    }
    // Two stacked layers of sections, like a road and a bridge above it. Both lead to the same fine mesh.
    const int blocks=8,cells=kCells/blocks;int count=0;
    for(int layer=0;layer<2;++layer)for(int z=0;z<blocks;++z)for(int x=0;x<blocks;++x)for(int half=0;half<2;++half){
        auto& s=overlay<idas3::RoadSection>(m,kSections+56*count++);
        const float x0=x*cells*kCell-kHalf,z0=z*cells*kCell-kHalf,w=cells*kCell;
        s.plane[0]=h.real(-0.01f,0.01f);s.plane[1]=1;s.plane[2]=h.real(-0.01f,0.01f);s.plane[3]=layer?h.real(15,30):h.real(-5,10);
        if(half==0){s.corner[0]={x0,0,z0};s.corner[1]={x0,0,z0+w};s.corner[2]={x0+w,0,z0};}
        else{s.corner[0]={x0+w,0,z0+w};s.corner[1]={x0+w,0,z0};s.corner[2]={x0,0,z0+w};}
        s.first_triangle=h.chance(2)?std::int16_t(-1):triangle(x*cells+cells/2,z*cells+cells/2,half);s.unknown_54=0;
    }
    m.w32(kMeshPointer,kMeshHeader);m.w32(kMeshHeader+20,kVertices);m.w32(kMeshHeader+24,2*kCells*kCells);m.w32(kMeshHeader+28,kTriangles);
    m.w32(kMeshHeader+40,count);m.w32(kMeshHeader+44,kSections);
}
inline idas3::RoadMesh course(Memory& m){
    return {&overlay<idas3::RoadVertex>(m,kVertices),&overlay<idas3::RoadTriangle>(m,kTriangles),&overlay<idas3::RoadSection>(m,kSections),
        std::int32_t(m.r32(kMeshHeader+24)),std::int32_t(m.r32(kMeshHeader+40))};
}
}   // namespace verify
