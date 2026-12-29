// needs: attract/scenes.cpp scenery/leaves.cpp
// Compares what surrounds the cars in replays and films with attract/scenes.cpp: smoke, skid marks, leaves, headlights, reflections and the light at night.
//   attract_scenes_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/scenes.h"
using namespace verify;
namespace {
constexpr u32 kScene=0x0d010000,kCars=0x0d012000,kCarSize=0x1000,kShown=0x0d018000,kTable=0x0d017000,kSmokeStore=0x0d019000,kMarkStore=0x0d01a000,kOwner=0x0d01b000,kEmitter=0x0d01b100,kCourse=0x0d01c000,kPair=0x0d01c100,kPath=0x0d01c200,
    kPictures=0x0d01d000,kWallTable=0x0d01e000,kSpot=0x0d01f000,kStore=0x0d020000,kStoreSize=0x4000,kEffects=kScene+124,
    kMatrix=0x0c0ff000,kGetMatrix=0x0c0ff010,kAddLight=0x0c0ff020,kPoints=0x0c0ff030,kNothing=0x0c0ff040,
    kNewSmoke=0x0c140320,kStartSmoke=0x0c140660,kMoveSmoke=0x0c140980,kEndSmoke=0x0c13e940,kNewMark=0x0c1514e0,kExtendMark=0x0c150b80,kWheelPoint=0x0c028940,kUpdateSmoke=0x0c13ef00,kSwitchOn=0x0c035120,kSwitchOff=0x0c035200,
    kSelect=0x0c05a8e0,kSubmit=0x0c1d7120,kText=0x0c1fa9e0,kRandom=0x0c1f9ea0,kTranslate=0x0c1f6ac0;
u32 point[2][4][3],up[2][3];
struct Output final:idas3::EffectOutput{
    CallLog& calls;u32 smoke=0,mark=0;explicit Output(CallLog& c):calls(c){}
    u32 new_smoke()override{calls.made(kNewSmoke,kSmokeStore);return smoke;}
    void start_smoke(u32 s,int w,float size,u32 color)override{const auto& p=point[w/4][w%4];calls.made(kStartSmoke,s,p[0],p[1],p[2],as_bits(size),w%4,as_bits(1.0f),as_bits(0.8f),as_bits(2.1f),color);}
    void move_smoke(u32 s,int w,float o)override{const auto& p=point[w/4][w%4];calls.made(kMoveSmoke,s,p[0],p[1],p[2],as_bits(o));}
    void end_smoke(u32 s)override{calls.made(kEndSmoke,s);}
    u32 new_mark()override{calls.made(kNewMark,kMarkStore);return mark;}
    void extend_mark(u32 k,int w,int d)override{const auto& p=point[w/4][w%4];calls.made(kExtendMark,k,p[0],p[1],p[2],up[w/4][0],up[w/4][1],up[w/4][2],d&255);}
};
struct Lights final:idas3::SceneLights{
    CallLog& calls;explicit Lights(CallLog& c):calls(c){}
    static u32 lamps(int car){return kCars+u32(car)*kCarSize+2544;}static u32 body(int car){return kCars+u32(car)*kCarSize+2392;}
    void switch_lamps_on(int c)override{calls.made(kSwitchOn,kCars+u32(c)*kCarSize);}void lamps_on_road(int c)override{calls.made(kAddLight,kCourse,lamps(c));}
    void lamps_on_car(int of,int c)override{calls.made(kAddLight,body(c),lamps(of));}void spot_on_road()override{calls.made(kAddLight,kCourse,kSpot);}void spot_on_car(int c)override{calls.made(kAddLight,body(c),kSpot);}
};
struct Switch final:idas3::LampSwitch{CallLog& calls;u32 car=0;explicit Switch(CallLog& c):calls(c){}void switch_lamps(bool on)override{calls.made(on?kSwitchOn:kSwitchOff,car);}};
struct Numbers final:idas3::RandomNumbers{std::mt19937 rng;float next()override{return static_cast<float>(rng()>>8)*(1.0f/16777216.0f);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_scenes_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kEffects,sizeof(idas3::TyreEffects),"tyre effects"},{kSmokeStore+40,32,"kinds of smoke"},{kScene+1020,8,"lamps"},{kPictures,256,"reflections"},{kSpot,92,"spotlight"},{kScene+112,4,"pause of the leaves"}};
    t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{kScene+1016,4,"spotlight"},{kPair+12,8,"cars"},{kStore,kStoreSize,"leaves"},{kOwner,0x200,"owner of the leaves"},{0x0c2eef44,4,"counter"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;
    auto& original=calls.original;const auto stack=[&](Cpu& c,u32 k){return m.r32(c.r[15]+4*k);};const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    const std::initializer_list<u32> matrices={0x0c1f6260u,0x0c1f64a0u,0x0c1f65c0u,kTranslate,0x0c1fcc60u};
    calls.replace({kNewSmoke,kNewMark,kEndSmoke,kUpdateSmoke,kSwitchOn,kSwitchOff},1);calls.replace({kStartSmoke,kMoveSmoke,kExtendMark,kWheelPoint,kMatrix,kNothing},-1);calls.replace(matrices,-1);calls.replace(kAddLight,2);calls.replace(kPoints,-1);calls.replace(kGetMatrix,-1,kCourse+0x80);
    calls.replace(0x0c021960,-1,kSpot);calls.replace(0x0c0549e0,-1,kSpot);calls.replace({kSelect,kText,kRandom},-1);calls.replace(kSubmit,1);
    bool real_leaves=false;idas3::Vec3 wheel[4]{};idas3::Pose pose({0,0,0});Numbers original_random,random;
    const auto car_of=[&](u32 a){return (a-kCars)/kCarSize;};
    on(kStartSmoke,[&](Cpu& c){original.push_back({kStartSmoke,c.r[4],c.r[5],c.r[6],c.r[7],c.fr[4],stack(c,0),stack(c,1),stack(c,2),stack(c,3),stack(c,4)});});
    on(kMoveSmoke,[&](Cpu& c){original.push_back({kMoveSmoke,c.r[4],c.r[5],c.r[6],c.r[7],c.fr[4]});});
    on(kExtendMark,[&](Cpu& c){original.push_back({kExtendMark,c.r[4],c.r[5],c.r[6],c.r[7],stack(c,0),stack(c,1),stack(c,2),stack(c,3)});});
    on(kWheelPoint,[&](Cpu& c){if(real_leaves)std::memcpy(m.at(c.r[2],4),&wheel[c.r[5]&3],12);else for(u32 k=0;k<3;++k)m.w32(c.r[2]+4*k,point[car_of(c.r[4])][c.r[5]&3][k]);calls.returns(kWheelPoint,c.r[2]);});
    on(kTranslate,[&](Cpu& c){if(c.fr[4]||c.fr[5]!=as_bits(0.1f)||c.fr[6])throw Fault("the smoke starts somewhere else");});     // 10 cm above the wheel's point
    on(kMatrix,[&](Cpu& c){
        if(!real_leaves){for(u32 k=0;k<3;++k)m.w32(c.r[2]+16+4*k,up[car_of(c.r[4])][k]);return;}
        const idas3::Vec3 rows[4]={pose.right,pose.up,pose.ahead,pose.origin};for(u32 k=0;k<4;++k){for(u32 j=0;j<3;++j)m.wf(c.r[2]+16*k+4*j,(&rows[k].x)[j]);m.wf(c.r[2]+16*k+12,k==3);}
    });
    on(kSelect,[&](Cpu& c){calls.returns(kSelect,0x100+c.r[5]);});on(kRandom,[&](Cpu& c){c.fr[0]=as_bits(original_random.next());});
    int points=0;on(kPoints,[&](Cpu& c){if(c.r[4]!=kPath)throw Fault("wrong path");calls.returns(kPoints,u32(points));});
    // the scene and its objects
    auto& self=overlay<idas3::SceneInMemory>(m,kScene);self.smoke_store=kSmokeStore;self.wheels.mark_store=kMarkStore;self.course=kCourse;self.leaves=kOwner;m.w32(kCourse,kTable);
    m.w16(kTable+16,0);m.w32(kTable+20,kMatrix);m.w16(kTable+80,0);m.w32(kTable+96+16+4,kAddLight);m.w16(kTable+96+16,0);m.w32(kCourse,kTable+96);
    for(u32 i=0;i<8;++i){const u32 car=kCars+i*kCarSize;if(car>=kTable)break;self.cars[i]=car;if(i<2)self.shown_cars[i]=car;m.w32(car+2400,0);m.w32(car+2396,kShown+0x100*i);m.w32(car+2404+64,kTable);m.w32(car+2392,kTable+96);}
    // the leaves' own store, as in scenery_leaves_test
    static idas3::Leaves leaves;u32 store=0;const auto fresh=[&]{r[4]=88;r[5]=80;r[6]=kStore;store=t.cpu.call(0x0c1d12e0,kStack);leaves.count=0;m.w32(kEmitter+4,store);};
    m.w32(kEmitter,0x0c3808bc);m.w32(kOwner,0x0c3875bc);m.w32(kOwner+4,kEmitter);m.w32(kOwner+8,1);fresh();
    m.w32(kPath,kTable+192);m.w16(kTable+192+32,0);m.w32(kTable+192+36,kPoints);m.w16(0x0c38124c+8,0);
    Output out{calls};Lights lights{calls};Switch lamp_switch{calls};auto& e=self.wheels;auto& kind=overlay<s32[8]>(m,kSmokeStore+40);auto& waits=self.leaves_wait;
    idas3::CarSnapshot* shown[2]={&overlay<idas3::CarSnapshot>(m,kShown),&overlay<idas3::CarSnapshot>(m,kShown+0x100)};
    auto* walls=reinterpret_cast<s8(*)[4]>(m.at(kWallTable,4));for(u32 k=0;k<100*4;++k)m.w8(kWallTable+k,t.rng());
    u32 handle=1;int model=0,cars=2;bool wet=false,night=false;float size=1;u64 most=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%100==0){model=t.pick({14,14,17,15,16,t.integer(0,17)});wet=t.chance(35);cars=t.pick({2,2,2,1,0,-1,6});e={};e.mark_store=kMarkStore;for(auto& k:kind)k=0;fresh();waits=t.chance(20)?t.integer(1,20):0;size=t.pick({0.01f,0.3f,0.8f,1.5f});
            pose=idas3::Pose({t.real(-900,900),t.real(-20,20),t.real(-900,900)});pose.yaw(t.real(-3,3));pose.pitch(t.real(-0.2f,0.2f));pose.roll(t.real(-0.1f,0.1f));}
        for(auto* car:shown){
            for(auto* list:{car->brake_effect_a,car->slip_effect_a,car->brake_effect_b,car->slip_effect_b})for(int k=0;k<2;++k)if(t.chance(20))list[k]=u8(t.chance(40)?0:t.integer(0,255));
            for(auto& s:car->surface)if(t.chance(10))s=u8(t.pick({0,0,1,2,11,15,32,33,38,t.integer(0,255)}));
            if(t.chance(20)){const float v=t.pick({0.0f,0.04f,0.1f,0.12f,1.0f})*size;car->movement={t.real(-v,v),t.real(-v,v)*0.1f,t.real(-v,v)};}
            if(t.chance(10))car->flags^=0x10000;
        }
        for(auto& c:point)for(auto& p:c)for(u32& x:p)x=t.rng();for(auto& u:up)for(u32& x:u)x=t.rng();out.smoke=t.chance(15)?0:++handle;out.mark=++handle;calls.returns(kNewSmoke,out.smoke);calls.returns(kNewMark,out.mark);
        auto& self=overlay<idas3::SceneInMemory>(m,kScene);self.title.course_model=model;self.title.night=night;self.title.wet=wet;self.title.cars=cars;
        const idas3::RecordedScene scene{model,night,wet,cars,{shown[0],shown[1]}};
        const auto run=[&](u32 routine){return [&,routine]{r[4]=kScene;t.cpu.call(routine,kStack);return 0u;};};
        real_leaves=false;
        if(!t.compare("smoke",i,run(0x0c0e3900),[&]{idas3::update_scene_smoke(e,kind,scene,out);calls.made(kUpdateSmoke,kSmokeStore);return 0u;})||!calls.same("smoke",i))return 1;
        if(!wet&&(!t.compare("skid marks",i,run(0x0c0e4000),[&]{idas3::update_scene_marks(e,scene,out);return 0u;})||!calls.same("skid marks",i)))return 1;

        const int car=t.integer(0,1);if(t.chance(10))m.w32(kScene+1020+4*u32(car),t.chance(50));lamp_switch.car=kCars+u32(car)*kCarSize;
        if(!t.compare("lamps",i,[&]{r[4]=kScene;r[5]=u32(car);t.cpu.call(0x0c0e31a0,kStack);return 0u;},[&]{idas3::follow_lamps(self.lamps_on[car],shown[car]->flags,lamp_switch);return 0u;})||!calls.same("lamps",i))return 1;

        if(i%7==0){                                         // the light at night
            const bool film=t.chance(50),second=t.chance(70);const int n=t.integer(0,5);for(u32 k=0;k<92;k+=4)m.w32(kSpot+k,t.rng());auto& spot=overlay<idas3::SpotLight>(m,kSpot);
            m.w32(kScene+280,u32(n));if(!film)m.w32(kScene+676,second?kCars+kCarSize:0);
            if(!t.compare("light",i,run(film?0x0c0e8040:0x0c0e4fc0),[&]{if(film)idas3::light_film(spot,wet,n,lights);else idas3::light_scene(spot,wet,second,lights);return 0u;})||!calls.same("light",i))return 1;
            m.w32(kScene+676,kCars+kCarSize);
        }
        if(i%7==1){                                         // reflections
            points=t.integer(2,100);const bool backwards=t.chance(50);idas3::ReflectionPicture* pictures[2];idas3::ReflectedCar which[2];
            auto& pair=overlay<idas3::ReflectionsInMemory>(m,kPair);pair.course=kPair+0x40;m.w32(kPair+0x40+24,kPath);m.w32(kPair+0x40+40,kWallTable);pair.backwards=backwards;
            for(u32 k=0;k<2;++k){const bool picture=t.chance(85);which[k]={t.chance(85),t.integer(0,points-1)};pictures[k]=picture?&overlay<idas3::ReflectionPicture>(m,kPictures+128*k):nullptr;pair.pictures[k].at=picture?kPictures+128*k:0;
                m.w32(kCars+k*kCarSize+0x9dc,u32(which[k].point));m.w32(kCars+k*kCarSize+0x9e0,as_bits(t.real(0,1)));}
            if(!t.compare("reflections",i,[&]{r[4]=kPair;r[5]=which[0].there?kCars:0;r[6]=which[1].there?kCars+kCarSize:0;t.cpu.call(0x0c04a100,kStack);return 0u;},[&]{idas3::start_scene_reflections(pictures,which,backwards,points,walls);return 0u;}))return 1;
        }
        // leaves, with the original's own matrices
        for(u32 a:matrices)calls.allow(a,true);
        real_leaves=true;pose.origin.x+=shown[0]->movement.x;pose.origin.z+=shown[0]->movement.z;for(int w=0;w<4;++w)wheel[w]={(w&1?-0.8f:0.8f)+t.real(-0.1f,0.1f),t.real(-0.4f,-0.2f),w<2?1.2f:-1.2f};
        original_random.rng.seed(u32(i));random.rng.seed(u32(i));
        const bool same=t.compare("leaves",i,run(0x0c0e4320),[&]{idas3::update_scene_leaves(leaves,waits,{pose,shown[0],nullptr,&wheel,nullptr,{0x104,0x105,0x106}},random);
            for(int k=leaves.count-1;k>=0;--k)calls.made(kSubmit,leaves.leaf[k].model);return 0u;})&&calls.same("leaves drawn",i);
        for(u32 a:matrices)calls.allow(a,false);
        if(!same)return 1;
        u32 node=m.r32(store+8);int k=leaves.count-1;
        for(;!(m.r32(node+12)&1);node=m.r32(node+4),--k)if(k<0||std::memcmp(m.at(node+20,4),&leaves.leaf[k],sizeof(idas3::Leaf))){std::printf("DIFFERENT LEAF %d of %d in update %llu\n",k,leaves.count,(unsigned long long)i);return 1;}
        if(k!=-1||random.rng!=original_random.rng){std::printf("DIFFERENT NUMBER of leaves or random numbers in update %llu: %d\n",(unsigned long long)i,k);return 1;}
        most=std::max(most,u64(leaves.count));
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    std::printf("at most %llu leaves\n",(unsigned long long)most);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of recorded scenes",(unsigned long long)cases);t.report(0x0c0e3900,0x0c0e81a0,summary,start);
}
