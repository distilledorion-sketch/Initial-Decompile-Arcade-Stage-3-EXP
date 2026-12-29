// needs: display/race_picture.cpp
// Compares the order in which a race's picture, the mirror and the flat display are drawn with display/race_picture.cpp.
//   display_race_picture_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/race_picture.h"
using namespace verify;
namespace {
constexpr u32 kRace=0x0d010000,kOwn=0x0d014000,kOther=0x0d016000,kCourse=0x0d018000,kCamera=0x0d019000,kSpot=0x0d01a000,kDisplay=0x0d01b000,kEffects=0x0d01c000,kData=0x0d01d000,kShown=0x0d01e000,kTable=0x0d01f000,
    kGetMatrix=0x0d0f0000,kDrawCar=0x0d0f0010,kDrawCourse=0x0d0f0020,kLightWay=0x0d0f0030,kDrawFar=0x0d0f0040,kMirrorCourse=0x0d0f0050,kDrawDisplay=0x0d0f0060,kCarPlace=0x0d0f0070,
    kLook=0x0c1d0880,kRain=0x0c17dfe0,kShadow=0x0c034e60,kLeaves=0x0c06a540,kSmoke=0x0c13efc0,kMarks=0x0c151700,kGlare=0x0c0d36a0,kDrawGlare=0x0c0d3b00,kFlash=0x0c0d3b80,kPlaceMap=0x0c0c3240,kMap=0x0c0c2ec0,kCupMoves=0x0c17d2a0,kCup=0x0c17d020;
struct Screen final:idas3::RacePictureScreen,idas3::RaceDisplayScreen{
    CallLog& calls;Memory& m;u32 way[3]{},spot[6]{};bool mirror=false;Screen(CallLog& c,Memory& mm):calls(c),m(mm){}
    static u32 body(bool own){return own?kOwn:kOther;}
    void look()override{calls.made(kLook,kRace+76+52);}void rain_and_effects(bool changed)override{m.w32(kEffects+8,changed);calls.made(kRain,kEffects);}
    void spotlight_ahead(bool on)override{for(u32 k=0;k<3;++k){m.w32(kSpot+44+4*k,spot[k]);m.w32(kSpot+68+4*k,spot[3+k]);}m.w8(kSpot+24,on);}
    void light_from_course(bool own)override{for(u32 k=0;k<3;++k)m.w32(body(own)+800+4*k,way[k]);}
    void car(bool own)override{calls.made(kDrawCar,body(own)+76);}void shadow(bool own)override{calls.made(kShadow,body(own));}void course()override{calls.made(kDrawCourse,kCourse);}void start_and_goal()override{calls.made(kDrawFar,kCourse);}
    void leaves()override{calls.made(kLeaves,kRace);}void smoke()override{calls.made(kSmoke,0x5001);}void skid_marks()override{calls.made(kMarks,0x5002,kRace+76+52);}
    void glare(bool own,bool other)override{const u32 view=kRace+(mirror?396:76)+52;calls.made(kGlare,own?0x5003:0x5004,view+64,m.r32(view+192),m.r32(view+196),m.r32(view+200),m.r32(view+48),m.r32(view+52),m.r32(view+56),own?1:2,other?(own?2:1):0);calls.made(kDrawGlare,own?0x5003:0x5004);}
    void flash()override{calls.made(kFlash);}void mirror_course()override{calls.made(kMirrorCourse,kCourse);}
    void display()override{calls.made(kDrawDisplay,kDisplay,kData);}void map()override{calls.made(kPlaceMap,0x5005,m.r32(kData+92),m.r32(kData+96));calls.made(kMap,0x5005);}
    void cup()override{calls.made(kCupMoves,0x5006,m.r32(kShown+12),m.r32(kShown+16),m.r32(kShown+20));calls.made(kCup,0x5006);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_race_picture_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCamera,320,"camera"},{kSpot,96,"spotlight"},{kOwn+800,12,"own car"},{kOther+800,12,"other car"},{kEffects,16,"effects"},{kRace+1704,1,"glare"}};
    t.scratch={{kRace+76+52,64,"view"},{0x0c8ff36c,4,"in a race"},{0x0c2f4dcc,4,"counter"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};auto& r=t.cpu.r;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};auto& log=calls.original;Screen screen{calls,m};
    for(u32 a:{kLook,kRain,kShadow,kLeaves,kSmoke,kDrawGlare,kDrawCar,kDrawCourse,kDrawFar,kMirrorCourse,kMap,kCup})calls.replace(a,1);calls.replace(kFlash,0);calls.replace(kMarks,2);calls.replace(kDrawDisplay,2);
    calls.replace({kGetMatrix,kLightWay,kCarPlace,kGlare,kPlaceMap,kCupMoves,0x0c1fa9e0,0x0c1f6280},-1);std::array<u32,16> camera{};
    on(kGetMatrix,[&](Cpu& c){for(u32 k=0;k<16;++k)m.w32(c.r[2]+4*k,camera[k]);});on(kLightWay,[&](Cpu& c){for(u32 k=0;k<3;++k)m.w32(c.r[5]+4*k,screen.way[k]);});
    on(kCarPlace,[&](Cpu& c){for(u32 k=0;k<16;++k)m.w32(c.r[2]+4*k,k%5==0?0x3f800000:0);m.w32(c.r[2]+48,c.r[4]==kOwn+2404?1u:2u);});
    on(kGlare,[&](Cpu& c){const auto arg=[&](u32 k){return m.r32(c.r[15]+4*k);};log.push_back({kGlare,c.r[4],c.r[6],m.r32(c.r[7]),m.r32(c.r[7]+4),m.r32(c.r[7]+8),m.r32(arg(0)),m.r32(arg(0)+4),m.r32(arg(0)+8),m.r32(c.r[5]+48),arg(1)?m.r32(arg(1)):0});});
    on(kPlaceMap,[&](Cpu& c){log.push_back({kPlaceMap,c.r[4],c.fr[4],c.fr[5]});});on(kCupMoves,[&](Cpu& c){log.push_back({kCupMoves,c.r[4],m.r32(c.r[5]),m.r32(c.r[5]+4),m.r32(c.r[5]+8)});});
    const auto entry=[&](u32 table,u32 slot,u32 routine){m.w16(table+slot,0);m.w32(table+slot+4,routine);};
    entry(kTable,8,kDrawCar);entry(kTable,16,kCarPlace);entry(kTable+0x100,48,kDrawCourse);entry(kTable+0x100,56,kMirrorCourse);entry(kTable+0x100,64,kDrawFar);entry(kTable+0x100,96,kLightWay);entry(kTable+0x200,80,kGetMatrix);entry(kTable+0x300,16,kDrawDisplay);
    for(u32 car:{kOwn,kOther}){m.w32(car+76,kTable);m.w32(car+2404+64,kTable);m.w32(car+2400,0);m.w32(car+2396,kShown);}m.w32(kCourse,kTable+0x100);m.w32(kCamera,kTable+0x200);m.w32(kDisplay,kTable+0x300);
    const u32 g=kRace;m.w32(g+1036,kCourse);m.w32(g+1040,kCamera);m.w32(g+1048,kOwn);m.w32(g+1052,kOther);m.w32(g+1056,kSpot);m.w32(g+1060,kDisplay);m.w32(g+1068,0x5005);m.w32(g+1072,0x5006);m.w32(g+1268,0x5001);m.w32(g+1304,0x5002);m.w32(g+1404,kData);
    m.w32(g+1696,0x5003);m.w32(g+1700,0x5004);m.w32(g+1736,kEffects);for(u32 slot:{76u,396u,716u})m.w32(g+slot+316,kRace);
    // The spotlight's place, from the original's own matrices: 5 up, 15 ahead, tilted by 45 degrees. The car stands nearly at 0 and looks straight on.
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        idas3::RacePicture p{t.integer(0,4),t.chance(60),t.chance(40),t.chance(60),t.chance(80),t.chance(60),t.chance(30),t.integer(-1,4),t.chance(50)};
        m.w32(g+1640,u32(p.mode));m.w32(g+1664,p.night);m.w32(g+1668,p.wet);m.w8(g+1172,p.outside_view);m.w8(kOther+81,p.opponent_there);m.w8(g+1704,p.glare);m.w32(g+1740,p.no_flash);m.w32(g+1584,u32(p.unknown_1584));m.w32(g+1728,p.spot);
        for(u32& c:camera)c=t.rng();for(u32& w:screen.way)w=t.rng();for(u32 slot:{76u,396u})for(u32 k=0;k<256;k+=4)m.w32(g+slot+52+k,t.rng());for(u32 k=0;k<3;++k)m.w32(kShown+12+4*k,t.rng());
        const char* what="";bool same=true;screen.mirror=i%4==1;
        if(i%4==0){
            auto& cam=overlay<idas3::RaceCamera>(m,kCamera+304);cam={t.integer(0,3),t.integer(0,3)};
            same=t.compare(what="main view",i,[&]{r[4]=g+76;t.cpu.call(0x0c05b3e0,kStack);if(p.night)for(u32 k=0;k<3;++k){screen.spot[k]=m.r32(kSpot+44+4*k);screen.spot[3+k]=m.r32(kSpot+68+4*k);}return 0u;},[&]{for(u32 k=0;k<16;++k)m.w32(g+128+4*k,camera[k]);idas3::draw_main_view(p,cam,screen);return 0u;});
            if(p.night){const float y=m.rf(kSpot+72),z=m.rf(kSpot+76);if(m.rf(kSpot+48)!=5||m.rf(kSpot+52)!=15||m.rf(kSpot+68)!=0||std::fabs(y-0.7071f)>1e-3f||std::fabs(z-0.7071f)>1e-3f){std::printf("the spotlight hangs somewhere else: %g %g, %g %g %g\n",m.rf(kSpot+48),m.rf(kSpot+52),m.rf(kSpot+68),y,z);return 1;}}
        }else if(i%4==1)same=t.compare(what="mirror",i,[&]{r[4]=g+396;t.cpu.call(0x0c05b4c0,kStack);return 0u;},[&]{idas3::draw_mirror(p,screen);m.w8(g+1704,0);return 0u;});
        else{
            const bool shown=t.chance(80);const int beside=t.integer(0,2);m.w32(g+1064,u32(beside));m.w32(kData+104,(t.rng()&~4u)|(shown?4:0));m.w32(kData+92,t.rng());m.w32(kData+96,t.rng());
            same=t.compare(what="flat view",i,[&]{r[4]=g+716;t.cpu.call(0x0c05b580,kStack);return 0u;},[&]{idas3::draw_flat_view(shown,static_cast<idas3::BesideTheRace>(beside),screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu views of a race",(unsigned long long)cases);t.report(0x0c05b3e0,0x0c06a400,summary,start);
}
