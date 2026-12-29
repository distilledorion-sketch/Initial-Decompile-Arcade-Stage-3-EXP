// needs: loading/cameras.cpp
// Compares the kinds of camera, the files they come in and the file of each course with loading/cameras.cpp.
//   loading_cameras_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../loading/cameras.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kTable=0x0d010400,kCamera=0x0d010800,kCameraTable=0x0d010900,kFile=0x0d011000,kHeap=0x0d014000,kView=0x0d015000,kNode=0x0d016000,
    kCreate=0x0c0aa000,kLoad=0x0c0ff000,kInsert=0x0c0ff100,kNew=0x0c021960,kFirst=0x0c0ad0a0,kSecond=0x0c0ad0e0;
// The original's tables of methods, by class: iRaceCamera, iLCFixed, iLCLating, iLCZoom, iLCZoomSize, iLCSizeFix, iLCCarAround, iLCCar2Car, iLCCntChange, iLCHomingCar, iLCOneFrame, iLCFixedShake, iLCRailCam, iLCLoadCar
constexpr u32 kClass[14]={0x0c386cdc,0x0c386c5c,0x0c386acc,0x0c386a44,0x0c3869bc,0x0c38692c,0x0c3868ac,0x0c38682c,0x0c3867ac,0x0c38671c,0x0c38668c,0x0c38660c,0x0c38657c,0x0c3862ec};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: loading_cameras_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kFile,0x1000,"file"}};t.scratch={{kSelf,0x200,"list"},{kHeap,0x1000,"new camera"},{kNode,0x100,"stretch"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;
    const auto start=std::chrono::steady_clock::now();
    struct List final:idas3::CameraFile{
        CallLog& calls;explicit List(CallLog& c):calls(c){}
        void camera(idas3::CameraKind k,const std::int32_t* shot)override{calls.made(kCreate,k);calls.made(kLoad,shot[0],shot[1],shot[2]);calls.made(kInsert);}
        void stretch(const idas3::Stretch& s)override{calls.made(kFirst,as_bits(s.end));calls.made(kSecond,as_bits(s.start));}
    } list{calls};
    try{
    // The kinds: how much memory is asked for, and which class it becomes
    calls.replace(kNew,-1,kHeap);u32 bytes=0;t.cpu.watches.push_back({kNew,[&](Cpu& c){bytes=c.r[5];}});
    for(u32 kind=0;kind<16;++kind)if(!t.compare("kind",kind,[&]{bytes=0;t.cpu.r[4]=kSelf;t.cpu.r[5]=kind;const u32 made=t.cpu.call(kCreate,kStack);return made?m.r32(made)+bytes:0;},[&]{return kind<14?kClass[kind]+u32(idas3::kCameraBytes[kind]):0u;}))return 1;
    // The files
    calls.replace(kCreate,-1,kCamera);t.cpu.watches.push_back({kCreate,[&](Cpu& c){original.push_back({kCreate,c.r[5]});++calls.seen[kCreate];}});
    calls.replace(kLoad,-1);t.cpu.watches.push_back({kLoad,[&](Cpu& c){original.push_back({kLoad,m.r32(c.r[5]),m.r32(c.r[5]+4),m.r32(c.r[5]+8)});}});
    calls.replace(kInsert,-1);t.cpu.watches.push_back({kInsert,[&](Cpu&){original.push_back({kInsert});m.w32(kSelf+300,m.r32(kSelf+300)+1);}});
    calls.replace({0x0c0a7d40,0x0c022440,0x0c09d020,0x0c022380},-1);calls.replace(0x0c0acde0,-1,kNode);
    for(u32 r:{kFirst,kSecond})t.cpu.watches.push_back({r,[&,r](Cpu& c){original.push_back({r,c.fr[4]});}});
    m.w32(kSelf,kTable);m.w32(kTable+52,kInsert);m.w32(kCamera,kCameraTable);m.w32(kCameraTable+76,kLoad);
    for(u64 i=0;i<cases;++i){
        u32 at=kFile;const int count=t.chance(5)?0:t.integer(1,12);m.w32(at,u32(count));at+=4;
        for(int k=0;k<count;++k){const u32 words=u32(t.integer(3,20));m.w32(at,words*4+u32(t.integer(0,3)));at+=4;m.w32(at,u32(t.integer(0,13)));for(u32 w=1;w<words;++w)m.w32(at+4*w,t.rng());at+=4*words;}
        for(int k=0;k<2*count;++k,at+=4)m.wf(at,t.real(0,1));
        if(!t.compare("file",i,[&]{m.w32(kStack-4,t.chance(50)?kView:0);t.cpu.r[4]=kSelf;t.cpu.r[5]=kFile;t.cpu.r[6]=1;t.cpu.r[7]=2;t.cpu.call(0x0c0acba0,kStack-4);return 0u;},[&]{idas3::read_trackside_file(&overlay<s32>(m,kFile),list);return 0u;})||!calls.same("file",i))return 1;
        const int course=t.chance(80)?t.integer(0,9):t.integer(-2,30),direction=t.chance(80)?t.integer(0,1):t.integer(-1,3);
        if(!t.compare("which file",i,[&]{t.cpu.r[4]=u32(course);t.cpu.r[5]=u32(direction);return t.cpu.call(0x0c192280,kStack);},[&]{return m.r32(0x0c33b920+4*u32(idas3::camera_file(course,direction)));}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"14 kinds of camera, %llu files with %llu cameras",(unsigned long long)cases,(unsigned long long)calls.seen[kCreate]);t.report(0x0c0aa000,0x0c0ad100,summary,start);
}
