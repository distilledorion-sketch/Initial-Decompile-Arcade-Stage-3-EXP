// needs: models/matrices.cpp
// The camera's matrices: tangent (0C1FA280), looking at a point (0C1FC2A0), and the picture's perspective (0C1FD540).
//   models_matrices_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../models/matrices.h"
using namespace verify;
namespace {constexpr u32 kEye=0x0d010000,kTarget=0x0d010020,kSizeX=0x0c98af18,kSizeY=0x0c98afa0,kEdges=0x0c98af60,kSize=0x0c37c8b0;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: models_matrices_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);t.prepare();auto& r=t.cpu.r;auto& now=t.cpu.xf;t.cpu.stubs.push_back({0x0c1fe6a0,0});
    u64 done=0;const auto same=[&](const char* what,u64 i,const float* a,const u32* b,int n){++done;for(int k=0;k<n;++k)if(as_bits(a[k])!=b[k]&&!(a[k]==0&&as_float(b[k])==0)){std::printf("%s %llu, number %d: original %g, readable %g\n",what,(unsigned long long)i,k,as_float(b[k]),a[k]);return false;}return true;};
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){
            const int turns=i<65536?int(i):t.integer(-70000,140000);r[4]=u32(turns);t.cpu.call(0x0c1fa280,kStack);const float tangent=idas3::tangent_of_turns(turns);if(!same("tangent",i,&tangent,&t.cpu.fr[0],1))return 1;
            idas3::Vec3 eye{t.real(-500,500),t.real(-50,50),t.real(-500,500)},target{t.real(-500,500),t.real(-50,50),t.real(-500,500)};if(t.chance(5))target.x=eye.x;if(t.chance(5))target.z=eye.z;if(t.chance(5))target.y=eye.y;
            std::memcpy(m.at(kEye,4),&eye,12);std::memcpy(m.at(kTarget,4),&target,12);idas3::Pose pose({t.real(-9,9),t.real(-9,9),t.real(-9,9)});idas3::yaw_turns(pose,t.integer(0,65535));idas3::pitch_turns(pose,t.integer(0,65535));
            const auto matrix=[&](const idas3::Pose& p){std::array<float,16> a{p.right.x,p.right.y,p.right.z,0,p.up.x,p.up.y,p.up.z,0,p.ahead.x,p.ahead.y,p.ahead.z,0,p.origin.x,p.origin.y,p.origin.z,1};return a;};
            auto a=matrix(pose);std::memcpy(now,a.data(),64);const int roll=t.chance(50)?0:t.integer(0,65535);
            r[4]=kEye;r[5]=kTarget;r[6]=u32(roll);t.cpu.call(0x0c1fc2a0,kStack);idas3::look_at(pose,eye,target,roll);a=matrix(pose);if(!same("look at",i,a.data(),now,16))return 1;
            const int angle=t.integer(200,30000);const float aspect=t.real(.3f,3),nearest=t.real(.01f,2),farthest=t.real(3,20000);for(int k=0;k<16;++k)now[k]=k%5?0:as_bits(1);
            m.w32(0x0c37c8b4,0);m.w32(0x0c37c8b8,0);r[4]=u32(angle);t.cpu.fr[4]=as_bits(aspect);t.cpu.fr[5]=as_bits(nearest);t.cpu.fr[6]=as_bits(farthest);t.cpu.call(0x0c1fd540,kStack);
            const auto p=idas3::make_perspective(angle,aspect,nearest,farthest);if(!same("perspective",i,&p.matrix[0][0],now,16))return 1;
            const u32 sizes[3]={m.r32(kSizeX),m.r32(kSizeY),m.r32(kSize)};if(!same("size",i,&p.width,sizes,3))return 1;
            for(u32 e=0;e<4;++e){const u32 v[3]={m.r32(kEdges+e*16),m.r32(kEdges+e*16+4),m.r32(kEdges+e*16+8)};if(!same("edge",i,&p.edge[e].x,v,3))return 1;}
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    t.compared=done;char summary[120];std::snprintf(summary,sizeof summary,"%llu views",(unsigned long long)cases);t.report(0x0c1fa280,0x0c1fd8c0,summary,start);
}
