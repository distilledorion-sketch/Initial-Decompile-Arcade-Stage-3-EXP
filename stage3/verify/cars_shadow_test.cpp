// needs: cars/shadow.cpp models/model_file.cpp
// The shadow of a car: made-up shapes in all three forms are stretched along the light (0C1DB280) or away from a lamp (0C1DB380) by the original and the readable version. Compared: every piece of shadow.
//   cars_shadow_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../camera/turns.h"
#include "../cars/shadow.h"
using namespace verify;
namespace {
constexpr u32 kShape=0x0d010000,kPiece=0x0c379920,kFinish=0x0c1d5500,kSubmit=0x0c1d79a0,kPrelude=0x0c1d77e0;
u32 make_shape(Harness& t,int form){                         // 0: every corner in full, 1: with references, 2: compiled
    Memory& m=t.m;u32 at=kShape;const auto put=[&](u32 v){m.w32(at,v);at+=4;};const auto real=[&](float a,float b){put(as_bits(t.real(a,b)));};
    if(form==2){
        for(u32 o=0;o<96;o+=4)m.w32(kShape+o,0);m.w32(kShape,0x100);for(u32 o=8;o<24;o+=4)m.wf(kShape+o,t.real(-3,3));at+=96;
        for(u32 s=0;s<3;++s){
            if(t.chance(40))continue;
            const u32 start=at;put(0x08000500);for(int i=0;i<15;++i)put(t.rng());
            for(int k=t.integer(1,3);k>0;--k){const int count=t.integer(1,24);put(0x08000700);for(int i=0;i<5;++i)put(t.rng());put(10);put(u32(count));
                for(int i=0;i<count;++i){put((t.rng()&0x60ffffff)|(i==count-1?0x80000000:0));for(int n=0;n<5;++n)real(-2,2);}}
            for(int k=t.integer(0,2);k>0;--k){put(0x08000000);put(0);}
            m.w32(kShape+64+s*8,start-(kShape+64+s*8));m.w32(kShape+68+s*8,at-start);
        }
        return at;
    }
    put(form==1?1:0);put(0);for(int i=0;i<4;++i)real(-3,3);
    for(int k=t.integer(0,3);k>0;--k){
        const u32 start=at;std::vector<u32> corners;put(0x82000000);for(int i=0;i<3;++i)put(t.rng());for(int i=0;i<4;++i)real(-3,3);for(int i=0;i<11;++i)put(t.rng());put(0);
        for(int s=t.integer(1,3);s>0;--s){
            const int count=t.integer(2,24);put(t.rng());put(u32(count));
            for(int i=0;i<count;++i){
                if(form==1&&!corners.empty()&&t.chance(30)){const u32 to=corners[std::size_t(t.integer(0,int(corners.size())-1))];put(t.rng()&~1u);put(to-(at+4));continue;}
                corners.push_back(at);put(form==1?as_bits(t.real(-2,2))|1:as_bits(t.real(-2,2)));real(-2,2);real(-2,2);const float up=t.chance(70)?-1:1;real(-.5f,.5f);put(as_bits(up*t.real(0,1)));real(-.5f,.5f);real(0,1);real(0,1);
            }
        }
        m.w32(start+76,at-start-80);
    }
    put(0);return at;
}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_shadow_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);t.prepare();auto& r=t.cpu.r;auto& now=t.cpu.xf;
    std::vector<idas3::ShadowPiece> original;u64 pieces=0,bad=0;
    for(u32 a:{kFinish,kSubmit,kPrelude})t.cpu.stubs.push_back({a,kPiece});
    t.cpu.watches.push_back({kFinish,[&](Cpu&){                // the original hands over a compiled model with one strip; check its sizes and note its corners
        idas3::ShadowPiece p;const u32 bytes=m.r32(kPiece+24),count=m.r32(kPiece+124);if(bytes!=128+count*16||m.r32(kPiece+68)!=bytes-96||m.r32(kPiece)!=0x100||m.r32(kPiece+120)!=2)++bad;
        p.centre={m.rf(kPiece+8),m.rf(kPiece+12),m.rf(kPiece+16)};p.radius=m.rf(kPiece+20);
        for(u32 k=0;k<count;++k){const u32 at=kPiece+128+k*16;p.corners.push_back({m.rf(at+4),m.rf(at+8),m.rf(at+12)});if(k>=4&&m.r32(at)!=(k==count-1?0xa0000000:0x20000000))++bad;}
        original.push_back(p);}});
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){
            make_shape(t,int(i%3));idas3::Pose pose({t.real(-9,9),t.real(-9,9),t.real(-9,9)});idas3::yaw_turns(pose,t.integer(0,65535));idas3::pitch_turns(pose,t.integer(-9000,9000));idas3::roll_turns(pose,t.integer(-3000,3000));
            const float a[16]={pose.right.x,pose.right.y,pose.right.z,0,pose.up.x,pose.up.y,pose.up.z,0,pose.ahead.x,pose.ahead.y,pose.ahead.z,0,pose.origin.x,pose.origin.y,pose.origin.z,1};std::memcpy(now,a,64);
            const bool lamp=i%2;if(lamp)for(int k=0;k<16;++k)now[k]=k%5?0:as_bits(1);                        // the original takes the lamp into the shape's own coordinates first
            const idas3::Vec3 light=lamp?idas3::Vec3{t.real(-5,5),t.real(-5,5),t.real(-5,5)}:t.chance(20)?idas3::Vec3{0,-1,0}:idas3::Vec3{t.real(-1,1),t.real(-1,-.1f),t.real(-1,1)};const float length=t.chance(50)?idas3::kBodyShadowLength:t.real(.1f,4);
            original.clear();r[4]=kShape;t.cpu.fr[4]=as_bits(length);t.cpu.fr[5]=as_bits(light.x);t.cpu.fr[6]=as_bits(light.y);t.cpu.fr[7]=as_bits(light.z);t.cpu.call(lamp?0x0c1db380:0x0c1db280,kStack);
            const auto& shape=overlay<idas3::ShapeHead>(m,kShape);const auto mine=lamp?idas3::cast_shadow_of_lamp(shape,light,length):idas3::cast_shadow(shape,idas3::shadow_offset(pose,light,length),length);
            bool same=mine.size()==original.size()&&bad==0;
            for(std::size_t k=0;same&&k<mine.size();++k){const auto &x=original[k],&y=mine[k];same=!std::memcmp(&x.centre,&y.centre,16)&&x.corners.size()==y.corners.size()&&!std::memcmp(x.corners.data(),y.corners.data(),x.corners.size()*12);
                if(!same){std::printf("piece %zu: %zu corners, readable %zu\n",k,x.corners.size(),y.corners.size());for(std::size_t c=0;c<x.corners.size()&&c<y.corners.size();++c)std::printf("  %g %g %g  readable %g %g %g\n",x.corners[c].x,x.corners[c].y,x.corners[c].z,y.corners[c].x,y.corners[c].y,y.corners[c].z);}}
            if(!same){std::printf("MISMATCH in shadow %llu (form %d): %zu pieces, readable %zu, %llu odd ones\n",(unsigned long long)i,int(i%3),original.size(),mine.size(),(unsigned long long)bad);return 1;}
            pieces+=mine.size();++t.compared;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu shadows of %llu pieces",(unsigned long long)cases,(unsigned long long)pieces);t.report(0x0c1d9940,0x0c1db400,summary,start);
}
