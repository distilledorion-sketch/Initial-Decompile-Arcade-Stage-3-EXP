// needs: scenery/leaves.cpp
// Compares the leaves on the road with scenery/leaves.cpp, over runs of consecutive updates.
//   scenery_leaves_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/leaves.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0d010000,kOwnCar=0x0d012000,kOtherCar=0x0d014000,kOwnShown=0x0d016000,kOtherShown=0x0d016100,kCarTable=0x0d017000,kMatrix=0x0d017100,kOwner=0x0d018000,kEmitter=0x0d018100,kStore=0x0d020000,kStoreSize=0x4000,
    kGetMatrix=0x0c0ff000,kWheel=0x0c028940,kSelect=0x0c05a8e0,kSubmit=0x0c1d7120,kText=0x0c1fa9e0,kRandom=0x0c1f9ea0;
struct Numbers final:idas3::RandomNumbers{std::mt19937 rng;float next()override{return static_cast<float>(rng()>>8)*(1.0f/16777216.0f);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_leaves_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{kStore,kStoreSize,"leaves"},{kOwner,0x200,"owner of the leaves"},{kRace+1212,64,"race"},{0x0c2eef44,4,"counter"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};
    Numbers original_random,random;idas3::Vec3 wheel[2][4]{};
    calls.replace({kGetMatrix},-1,kMatrix);calls.replace(kWheel,-1);calls.replace(kSelect,-1);calls.replace(kSubmit,1);calls.replace(kText,-1);calls.replace(kRandom,-1);
    t.cpu.watches.push_back({kSelect,[&](Cpu& c){calls.returns(kSelect,0x100+c.r[5]);}});
    t.cpu.watches.push_back({kRandom,[&](Cpu& c){c.fr[0]=as_bits(original_random.next());}});
    t.cpu.watches.push_back({kWheel,[&](Cpu& c){std::memcpy(m.at(c.r[2],4),&wheel[c.r[4]==kOtherCar][c.r[5]&3],12);calls.returns(kWheel,c.r[2]);}});
    // The original's own store for 80 leaves
    t.cpu.r[4]=88;t.cpu.r[5]=80;const u32 bytes=t.cpu.call(0x0c1d12c0,kStack);if(bytes>kStoreSize){std::puts("store too small");return 1;}
    static idas3::Leaves leaves;u32 store=0;auto& in_memory=overlay<idas3::LeavesInMemory>(m,kEmitter);const auto fresh=[&]{t.cpu.r[4]=88;t.cpu.r[5]=80;t.cpu.r[6]=kStore;store=t.cpu.call(0x0c1d12e0,kStack);leaves.count=0;in_memory.pool=store;};
    auto& manager=overlay<idas3::LeafManagerInMemory>(m,kOwner);in_memory.methods=0x0c3808bc;manager.methods=0x0c3875bc;manager.leaves.at=kEmitter;manager.models=1;
    m.w32(kRace+1048,kOwnCar);m.w32(kRace+1052,kOtherCar);m.w32(kRace+1256,kOwner);
    for(u32 car:{kOwnCar,kOtherCar}){m.w32(car+2400,0);m.w32(car+2396,car==kOwnCar?kOwnShown:kOtherShown);m.w32(car+2404+64,kCarTable);}m.w16(kCarTable+24,0);m.w32(kCarTable+28,kGetMatrix);
    auto& own=overlay<idas3::CarSnapshot>(m,kOwnShown);auto& other=overlay<idas3::CarSnapshot>(m,kOtherShown);
    idas3::Pose pose({0,0,0});int mode=0;u64 most=0;float size=1;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%200==0){fresh();mode=t.integer(0,4);size=t.pick({0.01f,0.3f,0.8f,1.5f});pose=idas3::Pose({t.real(-900,900),t.real(-20,20),t.real(-900,900)});pose.yaw(t.real(-3,3));pose.pitch(t.real(-0.2f,0.2f));pose.roll(t.real(-0.1f,0.1f));}
        for(auto* car:{&own,&other}){
            if(t.chance(10)||i%200==0){car->movement={t.real(-size,size),t.real(-size,size)*0.1f,t.real(-size,size)};if(t.chance(10))car->movement={0,0,0};}      // or it stands
            car->position=car==&own?pose.origin:idas3::Vec3{pose.origin.x+t.real(-10,10),pose.origin.y+t.real(-1,1),pose.origin.z+t.real(-10,10)};
            for(auto& s:car->surface)if(t.chance(20))s=u8(t.pick({0,0,3,5,15,1,2,11,17,34,t.integer(0,255)}));
            if(t.chance(3))for(auto& s:car->surface)s=0;
        }
        pose.origin.x+=own.movement.x;pose.origin.y+=own.movement.y;pose.origin.z+=own.movement.z;
        const idas3::Vec3 rows[4]={pose.right,pose.up,pose.ahead,pose.origin};for(u32 k=0;k<4;++k){for(u32 j=0;j<3;++j)m.wf(kMatrix+16*k+4*j,(&rows[k].x)[j]);m.wf(kMatrix+16*k+12,k==3);}
        for(auto& car:wheel)for(int w=0;w<4;++w)car[w]={(w&1?-0.8f:0.8f)+t.real(-0.1f,0.1f),t.real(-0.4f,-0.2f),w<2?1.2f:-1.2f};
for(u32 k=0;k<3;++k)m.w32(kStack-324+4*k,t.rng());
        original_random.rng.seed(u32(i));random.rng.seed(u32(i));m.w32(kRace+1260,0);m.w32(kRace+1264,u32(leaves.opponent_waits));m.w32(kRace+1640,u32(mode));
        
        if(!t.compare("leaves",i,[&]{t.cpu.r[4]=kRace;t.cpu.call(0x0c06a540,kStack);return m.r32(kRace+1260)*16+m.r32(kRace+1264);},[&]{
            const bool two=mode!=2&&mode!=3;
            idas3::update_leaves(leaves,{pose,&own,two?&other:nullptr,&wheel[0],&wheel[1],{0x104,0x105,0x106}},random);
            for(int k=leaves.count-1;k>=0;--k)calls.made(kSubmit,leaves.leaf[k].model);return u32(leaves.opponent_waits);})||!calls.same("leaves drawn",i))return 1;
        {idas3::Slipstream air=idas3::slipstream_of(pose,own.movement);air.speed*=0.98f;if(std::memcmp(&air,&in_memory.air,sizeof air)){std::printf("DIFFERENT AIR in update %llu: %g %g %g  %g %g %g  %g | %g %g %g  %g %g %g  %g\n",(unsigned long long)i,air.origin.x,air.origin.y,air.origin.z,air.direction.x,air.direction.y,air.direction.z,air.speed,in_memory.air.origin.x,in_memory.air.origin.y,in_memory.air.origin.z,in_memory.air.direction.x,in_memory.air.direction.y,in_memory.air.direction.z,in_memory.air.speed);return 1;}}
        // Both lists, the newest leaf first
        u32 node=m.r32(store+8);int k=leaves.count-1;
        for(;!(m.r32(node+12)&1);node=m.r32(node+4),--k)if(k<0||std::memcmp(m.at(node+20,4),&leaves.leaf[k],sizeof(idas3::Leaf))){
            std::printf("DIFFERENT LEAF %d of %d in update %llu\n",k,leaves.count,(unsigned long long)i);if(k>=0)for(u32 w=0;w<17;++w)std::printf("  +%u %08X %08X\n",20+4*w,m.r32(node+20+4*w),reinterpret_cast<const u32*>(&leaves.leaf[k])[w]);return 1;}
        if(k!=-1||random.rng!=original_random.rng){std::printf("DIFFERENT NUMBER of leaves or random numbers in update %llu: %d\n",(unsigned long long)i,k);return 1;}
        most=std::max(most,u64(leaves.count));
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu leaves drawn, at most %llu at once\n",(unsigned long long)calls.seen[kSubmit],(unsigned long long)most);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the leaves on the road",(unsigned long long)cases);t.report(0x0c06a540,0x0c06af00,summary,start);
}
