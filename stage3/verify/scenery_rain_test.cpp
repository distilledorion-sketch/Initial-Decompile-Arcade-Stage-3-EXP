// needs: scenery/rain_and_snow.cpp
// Compares rain, spray, lamps on the wet road and snow with scenery/rain_and_snow.cpp, over runs of consecutive updates.
//   scenery_rain_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/rain_and_snow.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kStreaks=0x0d011000,kVertices=0x0d012000,kSplashes=0x0d013000,kSprays=0x0d014000,kLinks=0x0d015000,kCars=0x0d016000,kShown=0x0d018000,kCarTable=0x0d019000,kMatrices=0x0d01a000,kFlakes=0x0d020000,kFlakeVertices=0x0d024000,kSnowSelf=0x0d02f000,
    kGetMatrix=0x0c0ff000,kCopyMatrix=0x0c0ff100,kWheel=0x0c028940,kSelect=0x0c05a8e0,kSubmit=0x0c1d7120,kRandom=0x0c1f9ea0,kDrawStreaks=0x0c17ebe0,kLamp=0x0c17f260,kTranslate=0x0c1fd060,kScale=0x0c1f69d0,kSnowDraw=0x0c1adf80,kCorners=0x0c92ea94,kLampTable=0x0c32437c;
using idas3::Vec3;using idas3::Pose;
struct Numbers final:idas3::RandomNumbers{std::mt19937 rng;float next()override{return static_cast<float>(rng()>>8)*(1.0f/16777216.0f);}};
struct Output final:idas3::RainOutput{
    CallLog& calls;explicit Output(CallLog& c):calls(c){}
    void drawn(int model,const Vec3& p,float size){calls.made(kSubmit,0x100+model,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(size));}
    void streaks()override{calls.made(kDrawStreaks,kSelf);}
    void splash(const Vec3& p)override{drawn(4,p,0.1f);}
    void spray(const Vec3& p,float size)override{drawn(6,p,size);}
    void lamp_on_wet_road(int car,const Vec3& p,int brightness)override{calls.made(kLamp,kMatrices+64*car,as_bits(p.x),as_bits(p.y),as_bits(p.z),0x107+car,brightness);}
};
Vec3 vec(Memory& m,u32 a){return {m.rf(a),m.rf(a+4),m.rf(a+8)};}
void put(Memory& m,u32 a,const Pose& p){const Vec3 rows[4]={p.right,p.up,p.ahead,p.origin};for(u32 k=0;k<4;++k){for(u32 j=0;j<3;++j)m.wf(a+16*k+4*j,(&rows[k].x)[j]);m.wf(a+16*k+12,k==3);}}
Pose get(Memory& m,u32 a){Pose p(vec(m,a+48));p.right=vec(m,a);p.up=vec(m,a+16);p.ahead=vec(m,a+32);return p;}
bool same(Memory& m,u32 a,const Vec3& v){
    if(!std::memcmp(m.at(a,4),&v,12))return true;
    std::printf("%08X: original %.9g %.9g %.9g, readable %.9g %.9g %.9g\n",a,m.rf(a),m.rf(a+4),m.rf(a+8),v.x,v.y,v.z);return false;
}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_rain_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{kSelf,0x5000,"rain"},{kFlakes,0x10000,"snow"},{kCorners,48,"corners"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;
    Numbers original_random,random;Vec3 wheel[2][2]{},last{};u32 size=0;
    calls.replace(kDrawStreaks,1);calls.replace(kSnowDraw,1);for(u32 r:{kGetMatrix,kCopyMatrix,kWheel,kSelect,kSubmit,kRandom,kLamp})calls.replace(r,-1);
    t.cpu.watches.push_back({kSelect,[&](Cpu& c){calls.returns(kSelect,0x100+c.r[5]);}});
    t.cpu.watches.push_back({kRandom,[&](Cpu& c){c.fr[0]=as_bits(original_random.next());}});
    const auto matrix_of=[&](Cpu& c){return kMatrices+(c.r[4]==kCars+2404?0u:64u);};
    t.cpu.watches.push_back({kGetMatrix,[&](Cpu& c){calls.returns(kGetMatrix,matrix_of(c));}});
    t.cpu.watches.push_back({kCopyMatrix,[&](Cpu& c){const u32 from=matrix_of(c);for(u32 k=0;k<64;k+=4)m.w32(c.r[2]+k,m.r32(from+k));calls.returns(kCopyMatrix,c.r[2]);}});
    t.cpu.watches.push_back({kWheel,[&](Cpu& c){const Vec3& w=wheel[c.r[4]!=kCars][c.r[5]==2];for(u32 k=0;k<3;++k)m.wf(c.r[2]+4*k,(&w.x)[k]);calls.returns(kWheel,c.r[2]);}});
    t.cpu.watches.push_back({kTranslate,[&](Cpu& c){last=vec(m,c.r[4]);}});t.cpu.watches.push_back({kScale,[&](Cpu& c){size=c.fr[4];}});
    t.cpu.watches.push_back({kSubmit,[&](Cpu& c){original.push_back({kSubmit,c.r[4],as_bits(last.x),as_bits(last.y),as_bits(last.z),size});++calls.seen[kSubmit];}});
    t.cpu.watches.push_back({kLamp,[&](Cpu& c){original.push_back({kLamp,c.r[5],m.r32(c.r[6]),m.r32(c.r[6]+4),m.r32(c.r[6]+8),m.r32(c.r[15]),m.r32(c.r[15]+4)});++calls.seen[kLamp];}});
    auto& self=overlay<idas3::RainInMemory>(m,kSelf);auto& snow_self=overlay<idas3::SnowInMemory>(m,kSnowSelf);self.models=1;self.streaks=kStreaks;self.streak_corners=kVertices;self.splashes=kSplashes;self.sprays=kSprays;self.car[0]=kLinks;self.car[1]=kLinks+4;
    snow_self.flakes=kFlakes;snow_self.flake_corners=kFlakeVertices;
    for(u32 i=0;i<2;++i){const u32 car=kCars+0x1000*i;m.w32(car+2400,0);m.w32(car+2396,kShown+168*i);m.w32(car+2404+64,kCarTable);}
    m.w16(kCarTable+16,0);m.w32(kCarTable+20,kCopyMatrix);m.w16(kCarTable+24,0);m.w32(kCarTable+28,kGetMatrix);
    static idas3::Rain rain;static idas3::Snow snow;Output out{calls};
    const idas3::SnowDrift drift{&overlay<float>(m,0x0c33fc74),&overlay<float>(m,0x0c33fc88),&overlay<float>(m,0x0c33fc98)};
    bool snowing=false,night=false,two=false,behind=false;float speed=1;Pose car[2]{Pose({0,0,0}),Pose({0,0,0})},view({0,0,0});u64 snowed=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%250==0){
            snowing=i%1000==750;night=t.chance(50);two=t.chance(60);behind=t.chance(50);speed=t.pick({0.05f,0.3f,1.0f,1.5f});rain={};snow={};
            for(u32 k=0;k<25;++k)m.w32(kStreaks+92*k+88,0);for(u32 k=0;k<9;++k)m.w32(kSplashes+24*k+16,0);for(u32 k=0;k<72;++k)m.w32(kSprays+36*k+28,0);for(u32 k=0;k<320;++k)m.w32(kFlakes+44*k+40,0);
            self.next_streak=self.next_splash=self.next_spray=0;self.place_before[0]=self.place_before[1]=self.place_drawn_before={};for(u32 k=260;k<280;k+=4)m.w32(kSelf+k,0);snow_self.next=0;
            for(auto& p:car){p=Pose({t.real(-900,900),t.real(-20,20),t.real(-900,900)});p.yaw(t.real(-3,3));}
            for(u32 k=0;k<2;++k){const auto place=car[k].origin;m.w32(kCars+0x1000*k+844,u32(t.integer(0,30)));if(t.chance(70)){(k?rain.place_before[1]:rain.place_before[0])=place;self.place_before[k]=place;}}
        }
        Vec3 position[2];
        for(u32 k=0;k<2;++k){
            Pose& p=car[k];p.yaw(t.real(-0.1f,0.1f));if(t.chance(3))speed=t.pick({0.0f,0.06f,0.07f,0.09f,0.5f,1.5f});
            p.origin.x+=p.ahead.x*speed;p.origin.y+=t.real(-0.02f,0.02f);p.origin.z+=p.ahead.z*speed;position[k]={p.origin.x+t.real(-0.005f,0.005f),p.origin.y,p.origin.z};
            put(m,kMatrices+64*k,p);for(u32 j=0;j<3;++j)m.wf(kCars+0x1000*k+2472+4*j,(&position[k].x)[j]);
            auto& s=overlay<idas3::CarSnapshot>(m,kShown+168*k);if(t.chance(5))for(auto& c:s.surface)c=u8(t.chance(80)?t.integer(0,5):t.pick({6,7,22,39,t.integer(0,255)}));if(t.chance(5))s.flags=t.rng();
            if(t.chance(10))m.w8(kCars+0x1000*k+80,u32(t.pick({0,1,1})));
            for(auto& w:wheel[k])w={t.real(-0.9f,0.9f),t.real(-0.5f,0),t.real(-1.6f,-1.0f)};
        }
        if(t.chance(20)||i%250==0){view=Pose({car[0].origin.x+t.real(-9,9),car[0].origin.y+t.real(1,5),car[0].origin.z+t.real(-9,9)});view.yaw(t.real(-3,3));view.pitch(t.real(-0.4f,0.4f));view=view.inverse();}
        put(m,kMatrices+256,view);t.cpu.r[4]=kMatrices+256;t.cpu.call(0x0c1fc0a0,kStack);const Pose camera=get(m,kMatrices+256);
        put(m,kMatrices+256,view);t.cpu.r[4]=kMatrices+256;t.cpu.call(0x0c1fc5a0,kStack);          // the current matrix: from the world to the camera
        original_random.rng.seed(u32(i));random.rng.seed(u32(i));
        bool good;
        if(snowing){
            ++snowed;snow_self.also_behind=behind;
            good=t.compare("snow",i,[&]{t.cpu.r[4]=kSnowSelf;t.cpu.call(0x0c1adfe0,kStack);return u32(snow_self.next);},[&]{idas3::update_snow(snow,camera,behind,drift,random);calls.made(kSnowDraw,kSnowSelf);return u32(snow.next);})&&calls.same("snow",i);
            for(u32 k=0;good&&k<4;++k)good=same(m,kCorners+12*k,snow.corner[k]);
            for(u32 k=0;good&&k<320;++k){const u32 a=kFlakes+44*k;const auto& f=snow.flake[k];if(m.r32(a+40)!=u32(f.falling)){good=false;break;}if(!f.falling)continue;
                good=same(m,a,f.position)&&same(m,a+12,f.movement)&&m.r32(a+36)==u32(f.updates_left);
                for(u32 c=0;good&&c<4;++c)good=same(m,kFlakeVertices+48*k+12*c,{f.position.x+snow.corner[c].x,f.position.y+snow.corner[c].y,f.position.z+snow.corner[c].z});}
        }else{
            self.night=night;m.w32(kLinks,kCars);m.w32(kLinks+4,two?kCars+0x1000:0);idas3::RainyCar shown[2]{{car[0],{},nullptr,{},{},nullptr,0,false},{car[1],{},nullptr,{},{},nullptr,0,false}};
            for(u32 k=0;k<2;++k){const u32 row=kLampTable+16*m.r32(kCars+0x1000*k+844),at=m.r32(row);const int n=s32(m.r32(row+8));shown[k]={car[k],position[k],&overlay<idas3::CarSnapshot>(m,kShown+168*k),wheel[k][0],wheel[k][1],n>0?&overlay<Vec3>(m,at):nullptr,n,m.r8(kCars+0x1000*k+80)!=0};}
            good=t.compare("rain",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c17f7e0,kStack);return u32(self.next_streak)<<16|u32(self.next_splash)<<8|u32(self.next_spray);},[&]{
                idas3::update_rain(rain,camera,shown[0],two?&shown[1]:nullptr,night,random,out);return u32(rain.next_streak<<16|rain.next_splash<<8|rain.next_spray);})&&calls.same("rain drawn",i);
            for(u32 k=0;good&&k<25;++k){const u32 a=kStreaks+92*k;const auto& s=rain.streak[k];if(m.r32(a+88)!=u32(s.falling)){good=false;break;}if(!s.falling)continue;
                good=same(m,a,s.position)&&m.r32(a+84)==u32(s.updates_left);
                for(u32 c=0;good&&c<4;++c)good=same(m,a+36+12*c,s.corner[c])&&same(m,kVertices+48*k+12*c,{s.position.x+s.corner[c].x,s.position.y+s.corner[c].y,s.position.z+s.corner[c].z});}
            for(u32 k=0;good&&k<9;++k){const u32 a=kSplashes+24*k;const auto& s=rain.splash[k];good=m.r32(a+16)==u32(s.shown)&&(!s.shown||(same(m,a,s.position)&&m.r32(a+12)==u32(s.updates_left)));}
            for(u32 k=0;good&&k<72;++k){const u32 a=kSprays+36*k;const auto& s=rain.spray[k];good=m.r32(a+28)==u32(s.shown)&&(!s.shown||(same(m,a,s.position)&&m.r32(a+24)==u32(s.updates_left)&&m.r32(a+12)==as_bits(s.sideways)&&m.r32(a+16)==as_bits(s.slowing)&&m.r32(a+20)==as_bits(s.ahead)));}
        }
        if(!good||random.rng!=original_random.rng){std::printf("DIFFERENT %s after update %llu\n",snowing?"snow":"rain",(unsigned long long)i);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu updates of snow, %llu lamps on the wet road, %llu splashes and spray\n",(unsigned long long)snowed,(unsigned long long)calls.seen[kLamp],(unsigned long long)calls.seen[kSubmit]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of rain and snow",(unsigned long long)cases);t.report(0x0c17f500,0x0c17ff00,summary,start);
}
