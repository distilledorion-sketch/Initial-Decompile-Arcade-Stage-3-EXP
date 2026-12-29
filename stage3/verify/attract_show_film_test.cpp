// needs: attract/film.cpp
// Compares the attract film with attract/film.cpp: whole films with the original's pictures and fades, then parts of films with others.
//   attract_show_film_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/film.h"
using namespace verify;
namespace {
constexpr u32 kFilm=0x0d010000,kTable=0x0d011000,kViewTable=0x0d011200,kPlayer=0x0d011300,kCars=0x0d012000,kCarTable=0x0d019000,kCue=0x0d019100,kParts=0x0d01a000,kLeavesAt=0x0d01b000,kLeafTable=0x0d01b100,kLight=0x0d01b200,kPictures=0x0d01c000,kFades=0x0d01e000,kShades=0x0d01f000,kShade=0x0d01f800,kShadeTable=0x0d01f900,kSprites=0x0d01fa00,kOverlay=0x0d01fb00,kPlatform=0x0d01fc00,
    kSound=0x0c141cc0,kLoudness=0x0c141e40,kLightsOff=0x0c035200,kLightsOn=0x0c035120,kCamera=0x0c0a9da0,kFindCue=0x0c0ad440,kBind=0x0c0ac060,kPlay=0x0c157560,kContact=0x0c035160,kClearLeaves=0x0c0d4960,kScene=0x0c0e3260,kNext=0x0c157640,kView=0x0c1d0940,kFog=0x0c1ceb40,kQuiet=0x0c141d80,kCover=0x0c0c5200,kMove=0x0c1f6ac0,kSize=0x0c1f6a00,kShadeColour=0x0c0d7e60,kPicture=0x0c145c00,
    kPose=0x0c0ff000,kDone=0x0c0ff100,kDelete=0x0c0ff200,kMatrix=0x0c0ff300,kShadeDraw=0x0c0ff400;
constexpr u32 car(int i){return kCars+0x1000*u32(i);}
struct Output final:idas3::FilmOutput{
    CallLog& calls;Memory& m;idas3::Played played{};s32 frame=0;int cast[2]{};explicit Output(CallLog& c,Memory& x):calls(c),m(x){}
    void music()override{calls.made(kSound,11);calls.made(kLoudness,125);}
    void lights(int c,bool on)override{calls.made(on?kLightsOn:kLightsOff,car(cast[c]));}
    void next_camera()override{calls.made(kCamera,77);}
    void show_cars(const idas3::FilmCast& c)override{
        cast[0]=c.first_car;cast[1]=c.second_car;auto& s=overlay<idas3::FilmInMemory>(m,kFilm).scene;s.shown_cars[0]=car(cast[0]);s.shown_cars[1]=car(cast[1]);m.w32(car(cast[0])+2396,kFilm+680);m.w32(car(cast[1])+2396,kFilm+848);calls.made(kBind,77,car(cast[0]),car(cast[1]));}
    void play(s32 first,s32 shot)override{
        calls.made(kPlay,kPlayer,first,shot);calls.made(kPose,kFilm,2,kFilm+680);
        for(int i=0;i<2;++i){m.w32(car(cast[i])+2524,m.r32(kCue+48+12*u32(i)));m.w32(car(cast[i])+2528,0);}           // where on the course the cars are, from the camera's file
        for(int c:cast)if(m.r8(car(c)+81))calls.made(kContact,car(c));}
    void remove_leaves()override{auto& s=overlay<idas3::FilmInMemory>(m,kFilm).scene;if(s.leaves){calls.made(kDelete,kLeavesAt,3);s.leaves=0;}}
    void clear_leaves()override{if(m.r32(kFilm+108))calls.made(kClearLeaves,kLeavesAt);}
    void other_light(bool dark,float b)override{auto& s=overlay<idas3::FilmInMemory>(m,kFilm).scene;s.effects=dark?s.dark_effects:s.usual_effects;m.w32(kLight+28,0);for(u32 k=32;k<44;k+=4)m.wf(kLight+k,b);}
    void move_scene()override{calls.made(kScene,kFilm);}
    idas3::Played next_frame(s32& f)override{calls.made(kNext,kPlayer);f=frame;return played;}
    void clear_view()override{calls.made(kView,kFilm+384);calls.made(kFog);}
    void picture(const idas3::FilmPicture& p,int opacity,const idas3::Vec3& at,float w,float h)override{
        const u32 number=u32(&p-&overlay<idas3::FilmPicture>(m,m.r32(0x0c3129d0+16)));calls.made(kMove,as_bits(at.x),as_bits(at.y),as_bits(at.z));calls.made(kSize,as_bits(w),as_bits(h),as_bits(1.0f));
        if(m.r32(kShades+4*number)){calls.made(kShadeColour,kShade,0xffffffu|u32(opacity)<<24);calls.made(kShadeDraw,kShade);}
        calls.made(kPicture,kSprites,p.picture);}
    void cover_screen(u32 colour,int opacity,float depth)override{calls.made(kCover,kOverlay,colour|u32(opacity)<<24,3333,as_bits(depth));}
    void finish()override{calls.made(kDone,kFilm+1060);calls.made(kQuiet);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_show_film_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kFilm+108,4,"leaves"},{kFilm+672,8,"cars in the picture"},{kFilm+1020,28,"shadows and light"},{kFilm+1160,40,"shot and time"},{kLight+28,16,"brightness"}};for(int i=0;i<6;++i)t.regions.push_back({car(i)+2396,140,"car"});
    t.scratch={{0x0c312a54,4,"counter"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;Output out{calls,m};
    for(u32 r:{kLightsOff,kLightsOn,kCamera,kContact,kClearLeaves,kScene,kNext,kView,kShadeDraw,kSound,kLoudness,kDone})calls.replace(r,1);calls.replace({kBind,kPlay,kPose},3);calls.replace({kFog,kQuiet},0);calls.replace({kShadeColour,kPicture,kDelete},2);calls.replace(kFindCue,-1,kCue);calls.replace(0x0c202140,-1,kPlatform);
    for(u32 r:{0x0c156700u,0x0c1458c0u,kMatrix,0x0c1fcc60u,0x0c1fbd60u,0x0c1f65c0u,kCover,kMove,kSize})calls.replace(r,-1);
    t.cpu.watches.push_back({kCover,[&](Cpu& c){original.push_back({kCover,c.r[4],c.r[5],c.r[6],c.fr[4]});++calls.seen[kCover];}});t.cpu.watches.push_back({kMove,[&](Cpu& c){original.push_back({kMove,c.fr[4],c.fr[5],c.fr[6]});}});
    t.cpu.watches.push_back({kSize,[&](Cpu& c){original.push_back({kSize,m.r32(c.r[4]),m.r32(c.r[4]+4),m.r32(c.r[4]+8)});}});
    // The scene
    auto& film=overlay<idas3::FilmInMemory>(m,kFilm);
    m.w32(kFilm+12,kTable);m.w32(kTable+52,kPose);m.w32(kTable+76,0x0c0e7fc0);m.w32(kTable+84,0x0c0e8000);m.w32(kFilm+1072,kViewTable);m.w32(kViewTable+44,kDone);m.w32(kLeavesAt,kLeafTable);m.w32(kLeafTable+12,kDelete);m.w32(kShade,kShadeTable);m.w32(kShadeTable+28,kShadeDraw);m.w32(kCarTable+20,kMatrix);
    m.w32(kFilm+536,3333);film.scene.cameras=77;film.scene.spotlight=kLight;film.scene.usual_effects=1111;film.scene.dark_effects=2222;film.player=kPlayer;film.parts.at=kParts;film.sheet=kSprites;film.shades=kShades;film.cover=kOverlay;film.film=2;
    for(int i=0;i<6;++i){film.scene.cars[i]=car(i);m.w32(car(i)+2468,kCarTable);}
    const u32 cast=m.r32(0x0c3129c4+8),pictures=m.r32(0x0c3129d0+16),fades=m.r32(0x0c312a00+16);const s32 picture_count=s32(m.r32(0x0c3129d4+16)),fade_count=s32(m.r32(0x0c312a04+16));
    if(m.r32(0x0c3129ec+16)!=0){std::puts("the second list of pictures is not empty");return 1;}film.more_pictures=0;
    for(u32 k=0;k<206;++k)m.w32(kShades+4*k,k%3?kShade:0);
    constexpr u64 kWhole=6000;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const bool whole=i<2*kWhole;const u64 at=whole?i%kWhole:i%50;
        if(at==0){
            const u32 first=u32(whole?0:t.chance(30)?t.integer(0,40):t.pick({480,520,1090,1280,2160,2360,3800,5290,5530,5700,5760,5800,t.integer(0,5900)}));
            film.film_updates=s32(first);film.recording_over=whole?0:t.chance(20);const int shot=whole?0:t.integer(0,33);film.shot=shot;film.scene.leaves=t.chance(80)?kLeavesAt:0;film.scene.effects=1111;
            for(u32 k=0;k<39;++k){m.w32(kParts+24*k,t.rng());m.w32(kParts+24*k+4,t.rng());m.w32(kParts+24*k+8,150*k);m.w32(kParts+24*k+12,150*k+149);}for(u32 k=0;k<6;++k)m.w32(kFilm+1160+4*k,m.r32(kParts+24*u32(shot)+4*k));
            for(int k=0;k<2;++k){out.cast[k]=whole?k:s32(m.r32(cast+8*u32(shot)+4*u32(k)));m.w32(kFilm+672+4*u32(k),car(out.cast[k]));}
            m.w32(kFilm+1200,u32(picture_count));m.w32(0x0c3129d0+16,pictures);m.w32(0x0c312a00+16,fades);m.w32(0x0c312a04+16,u32(fade_count));
            if(!whole&&t.chance(50)){                       // other pictures and fades
                const u32 n=u32(t.integer(0,12)),now=first;film.picture_count=s32(n);m.w32(0x0c3129d0+16,kPictures);m.w32(0x0c312a00+16,kFades);m.w32(0x0c312a04+16,u32(t.integer(0,6)));
                const auto times=[&](u32 a){const bool slow=t.chance(20);s32 x=s32(now)+(slow?t.integer(-900,-200):t.integer(-20,40));for(u32 k=0;k<4;++k){m.w32(a+4*k,u32(x));x+=t.chance(25)?0:slow?t.integer(100,600):t.integer(1,20);}};
                for(u32 k=0;k<12;++k){m.w32(kPictures+68*k,k);times(kPictures+68*k+4);for(u32 j=20;j<68;j+=4)m.wf(kPictures+68*k+j,t.real(-500,500));}
                for(u32 k=0;k<6;++k){m.w32(kFades+24*k,t.rng()&0xffffff);times(kFades+24*k+4);m.wf(kFades+24*k+20,t.real(-1,1));}
            }
        }
        m.w32(kPlatform+4,t.pick({0,1,2}));for(int k=0;k<6;++k)m.w8(car(k)+81,t.chance(50));for(u32 k=48;k<72;k+=4)m.w32(kCue+k,t.rng());
        const int shot=film.shot;out.frame=whole?s32(at):t.chance(10)&&shot<38?s32(m.r32(kFilm+1172))+t.integer(0,1):0;out.played=(whole?at==5500:t.chance(2))?idas3::Played::StartedAgain:t.pick({idas3::Played::SameSegment,idas3::Played::NextSegment});calls.returns(kNext,u32(out.played));m.w32(kPlayer+20,u32(out.frame));
        if(whole&&out.frame>149+150*37)out.frame=0,m.w32(kPlayer+20,0);
        if(!t.compare("film",i,[&]{t.cpu.r[4]=kFilm;t.cpu.call(0x0c0e6fc0,kStack);return 0u;},[&]{
            idas3::Film f{film.film_updates,film.recording_over!=0,shot,film.part,{film.scene.lamps_on[0]!=0,film.scene.lamps_on[1]!=0}};film.scene.no_reflections=0;
            idas3::update_film(f,{&overlay<idas3::FilmPicture>(m,m.r32(0x0c3129d0+16)),film.picture_count,&overlay<idas3::FilmFade>(m,m.r32(0x0c312a00+16)),s32(m.r32(0x0c312a04+16)),&overlay<idas3::FilmCast>(m,cast),&overlay<idas3::ReplaySegment>(m,kParts)},m.r32(kPlatform+4)==1,out);
            film.film_updates=f.updates;film.recording_over=f.recording_over;film.shot=f.shot;film.part=f.part;film.scene.lamps_on[0]=f.lamps_on[0];film.scene.lamps_on[1]=f.lamps_on[1];return 0u;})||!calls.same("film",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu shots, %llu pictures drawn, %llu fades\n",(unsigned long long)calls.seen[kCamera],(unsigned long long)calls.seen[kPicture],(unsigned long long)calls.seen[kCover]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the attract film",(unsigned long long)cases);t.report(0x0c0e6fc0,0x0c0e7d40,summary,start);
}
