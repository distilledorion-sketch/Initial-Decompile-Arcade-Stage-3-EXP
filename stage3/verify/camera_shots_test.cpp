// needs: camera/shots.cpp camera/by_hand.cpp
// Compares how every class of camera takes a shot, gives it back and copies itself with camera/shots.cpp, and the cameras steered by hand with camera/by_hand.cpp.
// The routines are found through the original's tables of methods.
//   camera_shots_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../camera/by_hand.h"
#include "../camera/shots.h"
using namespace verify;using idas3::Vec3;
namespace {
constexpr u32 kSelf=0x0d010000,kShotIn=0x0d010400,kOut=0x0d010800,kNew=0x0d010c00,kLength=0x0d011000,kResult=0x0d011010,kSample=0x0d011100,kDirection=0x0d011200;
constexpr u32 kDesk=0x0c92ece0,kFlags=0x0c31ce38,kAllocate=0x0c021960;
// The routines that set a camera up, in the order of the list
constexpr u32 kSetUp[idas3::kCameraTypes]={0,0x0c09d640,0x0c09dce0,0x0c09e8e0,0x0c09f8e0,0x0c09ffa0,0x0c0a01c0,0x0c0a04e0,0x0c0a0840,0x0c0a0f20,0x0c0a1240,0x0c0a14e0,0x0c0a1b20,0x0c0a1fa0,0x0c0a3380,0x0c09dce0,0x0c09dce0,0x0c0a26c0,0x0c0a2c60,0x0c0a2fe0};
constexpr int kControl=15,kControl2=16;
struct SetUp final:idas3::CameraSetUp{
    CallLog& calls;u32 routine=0;explicit SetUp(CallLog& c):calls(c){}
    void set_up(const std::int32_t* shot,int bytes,const std::uint32_t* cars,int count)override{
        CallLog::Call call{routine,kSelf};for(int i=0;i<bytes/4;++i)call.push_back(u32(shot[i]));for(int i=0;i<count;++i)call.push_back(cars[i]);calls.readable.push_back(call);
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: camera_shots_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,0x300,"camera"},{kOut,0x80,"shot"},{kNew,0x300,"copy"},{kLength,4,"length"},{kResult,4,"result"},{kSample,96,"sample camera"}};
    t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    CallLog calls{t.cpu};SetUp out{calls};calls.replace(kAllocate,-1,kNew);calls.replace({0x0c1fa9e0,0x0c156260},-1);
    int words=0,cars=0;u32 allocated=0;t.cpu.watches.push_back({kAllocate,[&](Cpu& c){allocated=c.r[5];}});
    {std::vector<u32> done;for(u32 r:kSetUp){if(!r||std::find(done.begin(),done.end(),r)!=done.end())continue;done.push_back(r);t.cpu.stubs.push_back({r,0});
        t.cpu.watches.push_back({r,[&,r](Cpu& c){CallLog::Call call{r,c.r[4]};for(int i=0;i<words+cars;++i)call.push_back(m.r32(c.r[15]+4*u32(i)));calls.original.push_back(call);}});}}
    const auto method=[&](const idas3::CameraType& k,u32 at){return m.r32(k.methods+at);};
    const auto vec=[&](u32 a)->Vec3&{return overlay<Vec3>(m,a);};const auto point=[&](float r){return Vec3{t.real(-r,r),t.real(-r,r),t.real(-r,r)};};
    const auto start=std::chrono::steady_clock::now();u64 steps=0;
    try{for(u64 i=0;i<cases;++i){
        const int n=t.integer(0,idas3::kCameraTypes-1);const auto& k=idas3::kCameraTypeList[n];words=k.shot_bytes/4;cars=k.cars;out.routine=kSetUp[n];
        for(u32 o=0;o<0x300;o+=4){m.w32(kSelf+o,t.rng());m.w32(kNew+o,t.rng());}for(u32 o=0;o<0x80;o+=4){m.w32(kShotIn+o,t.rng());m.w32(kOut+o,t.rng());}
        if(i<u64(idas3::kCameraTypes)){const auto& a=idas3::kCameraTypeList[i];t.cpu.r[4]=kSelf;if(std::strcmp(reinterpret_cast<const char*>(m.at(t.cpu.call(method(a,92),kStack),1)),a.title)){std::printf("%s calls itself differently\n",a.name);return 1;}}
        const u32 first=0x0d020000+4*t.rng()%0x10000,second=t.chance(20)?0:0x0d040000+4*t.rng()%0x10000;
        if(!t.compare("take a shot",i,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=kShotIn;r[6]=first;r[7]=second;t.cpu.call(method(k,76),kStack);return 0u;},[&]{idas3::take_shot(k,&overlay<s32>(m,kShotIn),first,second,out);return 0u;})||!calls.same(k.name,i))return 1;
        const bool tell=t.chance(80);
        if(!t.compare("give a shot",i,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=kOut;r[6]=tell?kLength:0;t.cpu.call(method(k,60),kStack);return 0u;},[&]{
            if(n==kControl2)idas3::write_place_into_shot(overlay<idas3::HandCamera>(m,kSelf));
            const int bytes=idas3::give_shot(k,m.at(kSelf,4),m.at(kOut,4));if(tell&&n)m.w32(kLength,u32(bytes));return 0u;}))return 1;
        // the copy: its two tables of methods are written in any case, so let the old camera have the right ones
        m.w32(kSelf,k.methods);m.w32(kSelf+16,k.methods-24);allocated=0;
        const bool two=n==10||n==11;const u32 ring=n==10?504:508;if(two)for(u32 o:{ring+12,ring+36})m.w32(kSelf+o,0x0c386dc4);if(n==12)m.w32(kSelf+396,0x0c380f44);
        const u32 tail=n==12?0xffffff00&m.r32(kNew+428):0;          // only one byte of that word is copied
        if(!t.compare("copy",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kResult;t.cpu.call(method(k,68),kStack);return allocated;},[&]{
            idas3::copy_camera(k,m.at(kSelf,4),m.at(kNew,4));if(n==12)m.w32(kNew+428,tail|(m.r32(kNew+428)&0xff));m.w32(kResult,kNew);return u32(k.bytes);}))return 1;
        if(!t.compare("other cars",i,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=first;r[6]=second;t.cpu.call(method(k,84),kStack);return 0u;},[&]{
            switch(n){
            case 1:case 7:idas3::follow_cars(overlay<idas3::RaceCamera>(m,kSelf),first);break;
            case 3:case 6:case 10:case 11:case 13:case 14:idas3::follow_cars(overlay<idas3::TrackCamera>(m,kSelf),first);break;
            case 4:case 5:idas3::follow_cars(overlay<idas3::ZoomCamera>(m,kSelf),first);break;
            case 8:idas3::follow_cars(overlay<idas3::CarToCarCamera>(m,kSelf),first,second);break;
            default:break;
            }return 0u;}))return 1;
        // steered by hand: a run of updates
        auto& hand=overlay<idas3::HandCamera>(m,kSelf);auto& c=hand.fixed.camera;const bool hanging=t.chance(50);
        c.wanted.position=point(500);c.wanted.angles=point(3.2f);hand.away=point(20);const Vec3 at=point(500);
        if(!t.compare("hang at",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=as_bits(at.x);t.cpu.r[6]=as_bits(at.y);t.cpu.r[7]=as_bits(at.z);t.cpu.call(0x0c09e380,kStack);return 0u;},[&]{idas3::hang_at(hand,at);return 0u;}))return 1;
        const int desk=t.integer(0,1);
        idas3::SampleCamera s{idas3::Pose({0,0,0}),0,{},0,0,0};s.updates_home=t.integer(0,3);m.w32(kSample+84,u32(s.updates_home));
        t.cpu.r[4]=kSample;t.cpu.r[5]=u32(desk);t.cpu.call(0x0c033160,kStack);idas3::set_up(s,desk);
        if(t.chance(50)){s.rolls=1;m.w32(kSample+88,1);}
        const auto same=[&](const char* what){
            float f[16];int j=0;for(const Vec3* v:{&s.place.right,&s.place.up,&s.place.ahead,&s.place.origin}){for(float x:{v->x,v->y,v->z})f[j++]=x;f[j++]=v==&s.place.origin?1.0f:0.0f;}
            bool ok=true;for(j=0;j<16;++j)if(m.r32(kSample+4*u32(j))!=as_bits(f[j])&&(as_float(m.r32(kSample+4*u32(j)))!=0||f[j]!=0)){ok=false;std::printf("%s %llu: matrix %d: original %.9g, readable %.9g\n",what,(unsigned long long)i,j,as_float(m.r32(kSample+4*u32(j))),f[j]);}
            const u32 rest[]={u32(s.turn),as_bits(s.speed.x),as_bits(s.speed.y),as_bits(s.speed.z),u32(s.desk),u32(s.updates_home),u32(s.rolls)};
            for(j=0;j<7;++j)if(m.r32(kSample+64+4*u32(j))!=rest[j]){ok=false;std::printf("%s %llu: +%d: original %X, readable %X\n",what,(unsigned long long)i,64+4*j,m.r32(kSample+64+4*u32(j)),rest[j]);}
            ++t.compared;return ok;};
        if(!same("set up"))return 1;
        u32 keys=0;
        for(int u=t.integer(1,20);u>0;--u,++steps){
            const u32 old=keys;for(u32 b:{1u,2u,4u,8u,16u,32u,0x8000u,0x1000u})if(t.chance(b==0x1000?4:12))keys^=b;
            const idas3::DeskPanel panel{std::uint16_t(keys),std::uint16_t(keys&~old)};
            for(u32 d:{0u,64u}){const bool mine=hanging?d==0:d==64;m.w16(kDesk+d,mine?u16(keys):u16(t.rng()));}
            if(!t.compare(hanging?"iLCControl2":"iLCControl",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(hanging?0x0c09e3c0:0x0c09e160,kStack);return 0u;},[&]{if(hanging)idas3::update_by_hand(hand,panel);else idas3::update_by_hand(hand.fixed,panel);return 0u;}))return 1;
            for(u32 d:{0u,64u}){m.w16(kDesk+d,d==u32(desk)*64?panel.held:u16(t.rng()));m.w16(kDesk+d+32,d==u32(desk)*64?panel.pressed:u16(t.rng()));}
            const bool slow=t.chance(20);m.w32(kFlags,slow?0x800000:0);t.cpu.r[4]=kSample;t.cpu.call(0x0c033220,kStack);idas3::update(s,panel,slow);if(!same("CSampleCamera"))return 1;
        }
        // looking away from any direction, also straight up and down
        Vec3 d=point(1);if(t.chance(30)){const float r=t.chance(50)?0.0f:3e-4f;d.x*=r;d.z*=r;}vec(kDirection)=d;for(u32 o=0;o<64;o+=4)m.w32(kSample+o,0);
        t.cpu.r[4]=kSample;t.cpu.r[5]=kDirection;t.cpu.call(0x0c033760,kStack);const idas3::Pose p=idas3::upright(d,{0,0,0});++t.compared;
        for(u32 j=0;j<3;++j){const Vec3& row=j==0?p.right:j==1?p.up:p.ahead;const Vec3 o=vec(kSample+16*j);if(!(row.x==o.x&&row.y==o.y&&row.z==o.z)){std::printf("upright %llu, row %u: %g %g %g / %g %g %g\n",(unsigned long long)i,j,o.x,o.y,o.z,row.x,row.y,row.z);return 1;}}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu shots taken, given back and copied, %llu updates by hand",(unsigned long long)cases,(unsigned long long)steps);t.report(0x0c033160,0x0c0a7500,summary,start);
}
