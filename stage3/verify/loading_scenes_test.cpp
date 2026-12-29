// needs: loading/scenes.cpp
// Compares the three loading screens, the choice of their picture, the building of a recorded scene and the shared models with loading/scenes.cpp.
//   loading_scenes_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../loading/scenes.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kTable=0x0d011000,kSprite=0x0d011200,kSpriteTable=0x0d011300,kRace=0x0d011400,kRaceTable=0x0d011500,kManagerAt=0x0d012000,kManager=0x0d012010,kPair=0x0d012100,kPacket=0x0d013000,kHeap=0x0d014000,kCourse=0x0d015000,kCar=0x0d016000,kReflections=0x0d017000,kStore=0x0d018000,kModel=0x0d019000,
    kLoad=0x0c0ff000,kLeave=0x0c0ff100,kDrawSprite=0x0c0ff200,kSheet=0x0c0c5200,kCourseReady=0x0c0ff300,kPrepare=0x0c0ff400,kCarReady=0x0c0ff500,kReflectionsReady=0x0c0ff600,kUnload=0x0c0ff700,
    kCreateCourse=0x0c042700,kDirection=0x0c03aa00,kCreateCar=0x0c035ac0,kDress=0x0c0e1e00,kEnvironment=0x0c049560,kLoadModel=0x0c1bb480,kUnloadModel=0x0c1bb640,kBuild=0x0c145420;
struct Screen{u32 update,updates_at,loaded_at,race_at,first,second,sheet;int stay;};
constexpr Screen kScreen[3]={{0x0c090040,336,340,80,84,88,92,idas3::kStoryStay},{0x0c07c2e0,340,344,84,88,92,96,idas3::kOtherStay},{0x0c186c00,340,344,84,88,92,96,idas3::kOtherStay}};
struct Output final:idas3::LoadingScreenOutput{
    CallLog& calls;explicit Output(CallLog& c):calls(c){}
    void load_race()override{calls.made(kLoad,1);}
    void leave()override{calls.made(kLeave,kSelf);}
    void draw(int d)override{calls.made(kSheet,3333,u32(d)<<24,0);}
};
struct Loader final:idas3::SceneLoader{
    CallLog& calls;Memory& m;u32 status=0;Loader(CallLog& c,Memory& x):calls(c),m(x){}
    u32 at(u32 o){return m.r32(kSelf+o);}
    void start_course()override{calls.made(kCreateCourse,at(236),at(248),at(240),at(244),1);m.w32(kSelf+228,kCourse);calls.made(kPrepare,kCourse);}
    idas3::FileStatus course()override{calls.made(kCourseReady,kCourse+8);return idas3::FileStatus(status);}
    void choose_direction()override{calls.made(kDirection,kCourse,at(248));}
    void start_car(int i)override{calls.made(kCreateCar,at(284+4*u32(i)),1);m.w32(kSelf+648+4*u32(i),kCar+0x100*u32(i));}
    idas3::FileStatus car(int i)override{calls.made(kCarReady,kCar+0x100*u32(i)+32);return idas3::FileStatus(status);}
    void keep_as_main_car(int i)override{m.w32(kSelf+672+4*u32(i),kCar+0x100*u32(i));}
    void dress_cars()override{calls.made(kDress,kSelf);}
    void start_reflections()override{calls.made(kEnvironment,kHeap,at(236),kCourse);m.w32(kSelf+1028,kReflections);}
    bool reflections()override{calls.made(kReflectionsReady,kReflections);return status==1;}
};
struct Store final:idas3::ModelStore{
    CallLog& calls;u32 number=0;explicit Store(CallLog& c):calls(c){}
    u32 load(int i)override{calls.made(kLoadModel,kStore,i);return kModel+0x20*u32(i);}
    void unload(int i)override{calls.made(kUnloadModel,kStore,i);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: loading_scenes_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf+48,4,"step"},{kSelf+228,4,"course"},{kSelf+336,12,"loading screen"},{kSelf+640,60,"cars"},{kSelf+1028,4,"reflections"},{kStore+4,264,"shared models"}};
    t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{kPacket,0x400,"message"},{0x0c320034,4,"picture"},{kHeap,0x100,"new objects"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;Output out{calls};Loader loader{calls,m};Store store{calls};
    calls.replace({0x0c055d60,0x0c1d0880,0x0c1f7e40,0x0c05a600,0x0c1fcc60,0x0c1fbd60,0x0c033700,0x0c1f65c0,0x0c0338c0,0x0c1cf0a0,0x0c1458c0,kDrawSprite,0x0c1919a0,0x0c191a40},-1);calls.replace(0x0c05a300,-1,kManagerAt);calls.replace(0x0c161b00,-1,kPair);calls.replace({0x0c021960,0x0c021ee0},-1,kHeap);
    calls.replace(kLoad,-1);t.cpu.watches.push_back({kLoad,[&](Cpu&){original.push_back({kLoad,1});}});calls.replace(kLeave,1);calls.replace(kSheet,3);
    calls.replace(kCreateCourse,-1,kCourse);t.cpu.watches.push_back({kCreateCourse,[&](Cpu& c){original.push_back({kCreateCourse,c.r[5],c.r[6],c.r[7],m.r32(c.r[15]),m.r32(c.r[15]+4)});}});calls.replace({kPrepare,kCourseReady,kCarReady,kReflectionsReady,kDress},1);calls.replace(kDirection,2);calls.replace(kEnvironment,3,kReflections);
    calls.replace(kCreateCar,-1);t.cpu.watches.push_back({kCreateCar,[&](Cpu& c){original.push_back({kCreateCar,c.r[4],c.r[5]});calls.returns(kCreateCar,kCar+0x100*m.r32(kSelf+640));}});calls.replace({0x0c020460,0x0c020480},-1);
    calls.replace(kLoadModel,-1);t.cpu.watches.push_back({kLoadModel,[&](Cpu& c){original.push_back({kLoadModel,c.r[4],c.r[5]});++calls.seen[kLoadModel];m.w32(kStore+136+4*c.r[5],kModel+0x20*c.r[5]);}});
    calls.replace(kUnloadModel,-1);t.cpu.watches.push_back({kUnloadModel,[&](Cpu& c){original.push_back({kUnloadModel,c.r[4],c.r[5]});m.w32(kStore+136+4*c.r[5],0);}});
    m.w32(kManagerAt,kManager);m.w32(kPair,kPacket);m.w32(kSelf,kTable);m.w32(kSelf+12,kTable);m.w32(kTable+44,kLeave);m.w32(kSprite,kSpriteTable);m.w32(kSpriteTable+44,kDrawSprite);m.w32(kRace,kRaceTable);m.w32(kRace+80,kRaceTable);m.w32(kRaceTable+12,kLoad);m.w32(0x0c31c99c+76,3);
    m.w32(kCourse,kCourse+0x100);m.w32(kCourse+8,kCourse+0x200);m.w32(kCourse+0x100+76,kPrepare);m.w32(kCourse+0x200+12,kCourseReady);for(u32 k=0;k<8;++k)m.w32(kCar+0x100*k+32,kCar+0x900);m.w32(kCar+0x900+12,kCarReady);m.w32(kReflections,kReflections+0x100);m.w32(kReflections+0x100+12,kReflectionsReady);
    // Which picture: the original loads it, so its file name tells the number
    int shown=-1;calls.replace(kBuild,-1,kSprite);t.cpu.watches.push_back({kBuild,[&](Cpu& c){u32 a=c.r[5];while(m.r8(a)!='_')++a;shown=s32(m.r8(a-2)-'0')*10+s32(m.r8(a-1)-'0');}});calls.replace(0x0c1f9e60,-1);m.w32(kSprite+60,kModel);
    const auto same=[&](const char* what,u64 i,const std::function<u32()>& o,const std::function<u32()>& r){return t.compare(what,i,o,r)&&calls.same(what,i);};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // The three loading screens
        const Screen& s=kScreen[i%3];auto* story=i%3==0?&overlay<idas3::StoryLoadingInMemory>(m,kSelf):nullptr;auto* other=i%3?&overlay<idas3::OtherLoadingInMemory>(m,kSelf):nullptr;
        if(story){story->pictures[0]=story->pictures[1]=kSprite;story->cover=3333;story->race=kRace;}else{other->pictures[0]=other->pictures[1]=kSprite;other->cover=3333;other->race=kRace;}const int updates=t.chance(90)?t.integer(0,36):t.integer(0,200);const bool loaded=t.chance(50);m.w32(kSelf+336,0);m.w32(kSelf+340,0);m.w32(kSelf+344,0);if(story){story->updates=updates;story->loaded=loaded;}else{other->updates=updates;other->loaded=loaded;}
        if(!same("loading screen",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(s.update,kStack);return 0u;},[&]{idas3::LoadingScreen l{updates,loaded};idas3::update_loading_screen(l,s.stay,out);if(story){story->updates=l.updates;story->loaded=l.loaded;}else{other->updates=l.updates;other->loaded=l.loaded;}return 0u;}))return 1;
        const int wanted=t.integer(-3,16),random=t.integer(0,32767);calls.returns(0x0c1f9e60,u32(random));
        if(!same("picture",i,[&]{shown=-1;t.cpu.r[4]=u32(wanted);t.cpu.call(0x0c16cd80,kStack);return u32(shown);},[&]{return u32(idas3::loading_picture(wanted));}))return 1;
        if(!same("random picture",i,[&]{shown=-1;t.cpu.call(0x0c16cd20,kStack);return u32(shown);},[&]{return u32(idas3::loading_picture(idas3::random_loading_picture(random)));}))return 1;
        // A recorded scene
        const int cars=t.integer(1,6);m.w32(kSelf+48,u32(t.chance(98)?t.integer(0,6):t.integer(7,20)));m.w32(kSelf+640,u32(t.integer(0,cars-1)));m.w32(kSelf+280,u32(cars));for(u32 o=232;o<256;o+=4)m.w32(kSelf+o,u32(t.integer(0,20)));for(u32 k=0;k<6;++k){m.w32(kSelf+284+4*k,u32(t.integer(0,34)));m.w32(kSelf+648+4*k,kCar+0x100*k);}
        m.w32(kSelf+672,0);m.w32(kSelf+676,0);m.w32(kSelf+228,kCourse);m.w32(kSelf+1028,kReflections);loader.status=u32(t.pick({0,1,1,2,3}));for(u32 r:{kCourseReady,kCarReady,kReflectionsReady})calls.returns(r,loader.status);
        if(!same("scene",i,[&]{t.cpu.r[4]=kSelf;return t.cpu.call(0x0c0e49a0,kStack);},[&]{idas3::SceneLoading l{s32(m.r32(kSelf+48)),s32(m.r32(kSelf+640))};const bool ready=idas3::continue_scene(l,cars,loader);m.w32(kSelf+48,u32(l.step));m.w32(kSelf+640,u32(l.car));return u32(ready);}))return 1;
        // Shared models
        const u32 which=u32(t.integer(0,32));if(i%100==0)for(u32 k=0;k<33;++k){m.w32(kStore+4+4*k,u32(t.integer(0,3)));m.w32(kStore+136+4*k,t.chance(50)?kModel+0x20*k:0);}
        auto& shared=overlay<idas3::SharedModels>(m,kStore+4);const int what=t.chance(3)?3:t.integer(0,2);const bool later=t.chance(30);constexpr u32 kRoutine[4]={0x0c1bb720,0x0c1bb6e0,0x0c1bb780,0x0c1bb860};
        if(what==2&&shared.users[which]<=0)continue;
        if(!same("shared models",i,[&]{t.cpu.r[4]=kStore;t.cpu.r[5]=which;t.cpu.r[6]=later;const u32 r=t.cpu.call(kRoutine[what],kStack);return what==1?r:0;},[&]{
            switch(what){case 0:shared.acquire(int(which),later,store);return 0u;case 1:return shared.get(int(which),store);case 2:shared.release(int(which),store);return 0u;default:shared.delay_all(store);return 0u;}}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of loading screens, scenes and shared models",(unsigned long long)cases);t.report(0x0c0e49a0,0x0c0e4de0,summary,start);
}
