// needs: camera/camera.cpp camera/trackside.cpp
// Compares every kind of camera with camera/: setting up a shot, runs of updates while cars drive past, cuts and glides.
//   camera_kinds_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../camera/camera.h"
#include "../camera/trackside.h"
using namespace verify;using idas3::Vec3;
namespace {
constexpr u32 kSelf=0x0d010000,kPrevious=0x0d010400,kLens=0x0d010800,kOutput=0x0d010900,kCode=0x0d010a00,kTables=0x0d010b00,kMatrices=0x0d010c00,kSnapshots=0x0d010e00,kCars=0x0d020000,kStride=0x2000;
constexpr u32 kFlags=0x0c31ce38,kSeed=0x0c37c778;
enum Kind {Fixed,FixedShake,Race,Around,Rail2,CountChange,Garage,Rotate,Nod,Track,SizeFix,Homing,OneFrame,Rail,LoadCar,CarToCar,Zoom,ZoomSize,kKinds};
struct KindInfo {const char* name;u32 table,apply,shot,cars;};
constexpr KindInfo kKind[kKinds]={{"fixed",0x0c386c5c,0x0c09dce0,40,0},{"fixed, shaking",0x0c38660c,0x0c0a1b20,80,2},{"race",0x0c386cdc,0x0c09d640,44,1},{"around",0x0c3868ac,0x0c0a04e0,60,1},
    {"rail 2",0x0c3864fc,0x0c0a2220,52,0},{"count change",0x0c3867ac,0x0c0a0f20,68,0},{"garage",0x0c38647c,0x0c0a26c0,56,0},{"rotating",0x0c3863fc,0x0c0a2c60,40,0},{"nodding",0x0c38637c,0x0c0a2fe0,40,0},
    {"track",0x0c386acc,0x0c09e8e0,68,1},{"size fix",0x0c38692c,0x0c0a01c0,72,1},{"homing",0x0c38671c,0x0c0a1240,72,2},{"one frame",0x0c38668c,0x0c0a14e0,76,2},{"rail",0x0c38657c,0x0c0a1fa0,84,1},
    {"load car",0x0c3862ec,0x0c0a3380,80,1},{"car to car",0x0c38682c,0x0c0a0840,40,2},{"zoom",0x0c386a44,0x0c09f8e0,48,1},{"zoom size",0x0c3869bc,0x0c09ffa0,52,1}};

struct World {
    Harness& t;Memory& m;Kind kind=Fixed;
    struct Draw final:idas3::Random{Cpu& c;explicit Draw(Cpu& cpu):c(cpu){}float next()override{c.call(0x0c1f9ea0,kStack-0x400);return as_float(c.fr[0]);}} random;
    explicit World(Harness& h):t(h),m(h.m),random(h.cpu){}
    u32 car(int i)const{return kCars+kStride*u32(i);}
    Vec3& vec(u32 a){return overlay<Vec3>(m,a);}
    idas3::Pose place(int i){return pose(kMatrices+64*u32(i));}
    idas3::Pose pose(u32 a){idas3::Pose p(vec(a+48));p.right=vec(a);p.up=vec(a+16);p.ahead=vec(a+32);return p;}
    int index(u32 address)const{return address==car(1);}
    template<class T>T& self(){return overlay<T>(m,kSelf);}
    bool attract(){return m.r32(kFlags)&0x800000;}
    template<class F>void with_cars(int first,F&& f){const idas3::Pose a=place(first),b=place(1-first);f(idas3::FollowedCar{a,vec(car(first)+0x9b8),vec(kSnapshots+168*u32(first)+12)},idas3::FollowedCar{b,vec(car(1-first)+0x9b8),vec(kSnapshots+168*u32(1-first)+12)});}
    void link_cars(idas3::CarLink (&cars)[2],u32& followed,u32 at){cars[0].previous=cars[0].next=at+24;cars[1].previous=cars[1].next=at;for(int i=0;i<2;++i){cars[i].car[0]=car(i);cars[i].car[1]=car(i)+0x964;}followed=at;}
    void change_car(u32& followed,idas3::TrackCamera& c){followed=m.r32(followed+4);c.car[0]=m.r32(followed+16);c.car[1]=c.car[0]+0x964;}
    Vec3 target(){                                          // the virtual "point to look at"
        auto& c=self<idas3::TrackCamera>();int first=index(c.car[0]);Vec3 v{};
        if(kind==OneFrame){
            auto& o=self<idas3::OneFrameCamera>();idas3::Framing f{};first=index(m.r32(o.followed+16));
            with_cars(first,[&](const auto& a,const auto& b){f=idas3::frame_two_cars(o,a,b,pose(kLens+64));});
            if(f.other_car)change_car(o.followed,c);o.fix.size=f.size;return f.target;
        }
        with_cars(first,[&](const auto& a,const auto&){v=idas3::looked_at(c,a);});return v;
    }
    void bind(u32* car_words,int i){car_words[0]=car(i);car_words[1]=car(i)+0x964;}
    template<class S>const S& shot(u32 at){return overlay<S>(m,at);}
    void set_up(u32 at){
        with_cars(0,[&](const auto& a,const auto& b){switch(kind){
        case Fixed:idas3::set_up(self<idas3::FixedCamera>(),shot<idas3::FixedShot>(at));break;
        case FixedShake:{auto& c=self<idas3::FixedShakeCamera>();idas3::set_up(c,shot<idas3::FixedShakeShot>(at));bind(c.cars,0);if(m.r32(at+84))bind(c.cars+2,1);break;}
        case Race:{auto& c=self<idas3::RaceCamera>();bind(c.car,0);idas3::set_up(c,shot<idas3::RaceShot>(at),a);break;}
        case Around:{auto& c=self<idas3::CarAroundCamera>();bind(c.race.car,0);idas3::set_up(c,shot<idas3::CarAroundShot>(at),a,attract());break;}
        case Rail2:idas3::set_up(self<idas3::RailCamera2>(),shot<idas3::RailShot>(at));break;
        case CountChange:idas3::set_up(self<idas3::CountChangeCamera>(),shot<idas3::CountChangeShot>(at));break;
        case Garage:idas3::set_up(self<idas3::GarageCamera>(),shot<idas3::GarageShot>(at));break;
        case Rotate:idas3::set_up_rotating(self<idas3::TurntableCamera>(),shot<idas3::TurntableShot>(at));break;
        case Nod:idas3::set_up_nodding(self<idas3::TurntableCamera>(),shot<idas3::TurntableShot>(at));break;
        case CarToCar:{auto& c=self<idas3::CarToCarCamera>();bind(c.cars,0);bind(c.cars+2,1);idas3::set_up(c,shot<idas3::CarToCarShot>(at),a,b);break;}
        case Zoom:{auto& c=self<idas3::ZoomCamera>();bind(c.car,0);idas3::set_up(c,shot<idas3::ZoomShot>(at),a);break;}
        case ZoomSize:{auto& c=self<idas3::ZoomSizeCamera>();bind(c.zoom.car,0);idas3::set_up(c,shot<idas3::ZoomSizeShot>(at),a);break;}
        default:{
            auto& c=self<idas3::TrackCamera>();bind(c.car,0);c.offset=shot<idas3::TrackShot>(at).offset;
            if(kind==Homing){auto& h=self<idas3::HomingCamera>();h.shot=shot<idas3::SizeFixShot>(at);link_cars(h.cars,h.followed,kSelf+504);}
            if(kind==OneFrame){auto& o=self<idas3::OneFrameCamera>();o.shot=shot<idas3::OneFrameShot>(at);link_cars(o.cars,o.followed,kSelf+508);o.fix.track.camera.wanted.position=shot<idas3::TrackShot>(at).position;}
            const Vec3 v=target();
            if(kind==Track)idas3::set_up(c,shot<idas3::TrackShot>(at),v);
            else if(kind==Rail)idas3::set_up(self<idas3::RailCamera>(),shot<idas3::RailTrackShot>(at),v);
            else if(kind==LoadCar)idas3::set_up(self<idas3::LoadCarCamera>(),shot<idas3::LoadCarShot>(at),v);
            else idas3::set_up(self<idas3::SizeFixCamera>(),shot<idas3::SizeFixShot>(at),v);
        }}});
    }
    void run(){
        auto& c=self<idas3::Camera>();auto& lens=overlay<idas3::CameraLens>(m,kLens);
        idas3::begin_update(c,lens);
        const int first=kind>=Track&&kind<=LoadCar?index(self<idas3::TrackCamera>().car[0]):0;idas3::Pose p({0,0,0});bool own_place=true;
        with_cars(first,[&](const auto& a,const auto& b){switch(kind){
        case Fixed:idas3::update(self<idas3::FixedCamera>());own_place=false;break;
        case FixedShake:{const idas3::FollowedCar* cars[2]={&a,self<idas3::FixedShakeCamera>().cars[2]?&b:nullptr};idas3::update(self<idas3::FixedShakeCamera>(),cars,random);own_place=false;break;}
        case Race:idas3::update(self<idas3::RaceCamera>(),a);p=idas3::place_of(self<idas3::RaceCamera>());break;
        case Around:idas3::update(self<idas3::CarAroundCamera>(),a,attract());p=idas3::place_of(self<idas3::CarAroundCamera>(),attract());break;
        case Rail2:idas3::update(self<idas3::RailCamera2>(),attract());own_place=false;break;
        case CountChange:idas3::update(self<idas3::CountChangeCamera>(),attract());own_place=false;break;
        case Garage:idas3::update(self<idas3::GarageCamera>());p=idas3::place_of(self<idas3::GarageCamera>());break;
        case Rotate:idas3::update_rotating(self<idas3::TurntableCamera>());p=idas3::place_of_rotating(self<idas3::TurntableCamera>());break;
        case Nod:idas3::update_nodding(self<idas3::TurntableCamera>());p=idas3::place_of_nodding(self<idas3::TurntableCamera>());break;
        case CarToCar:idas3::update(self<idas3::CarToCarCamera>(),a,b);own_place=false;break;
        case Zoom:idas3::update(self<idas3::ZoomCamera>(),a);own_place=false;break;
        case ZoomSize:idas3::update(self<idas3::ZoomSizeCamera>(),a);own_place=false;break;
        case Homing:{auto& h=self<idas3::HomingCamera>();if(idas3::other_car_is_nearer(h,b))change_car(h.followed,h.fix.track);idas3::update(h.fix,target(),random);own_place=false;break;}
        case SizeFix:idas3::update(self<idas3::SizeFixCamera>(),target(),random);own_place=false;break;
        case OneFrame:{                                     // the size is read before the target is worked out: a new size counts from the next update on
            auto& f=self<idas3::SizeFixCamera>();const float size=f.size;const Vec3 v=target();const float next=f.size;f.size=size;idas3::update(f,v,random);f.size=next;own_place=false;break;}
        case Rail:idas3::update(self<idas3::RailCamera>(),target(),random,attract());own_place=false;break;
        case LoadCar:idas3::update(self<idas3::LoadCarCamera>(),a,random);own_place=false;break;
        case Track:idas3::update(self<idas3::TrackCamera>(),target(),random);own_place=false;break;
        case kKinds:break;
        }});
        if(!own_place)p=idas3::place_of(c);
        idas3::end_update(c,p,lens);std::memcpy(m.at(kOutput,4),lens.matrix,64);
    }
    void cut(){
        auto& c=self<idas3::Camera>();
        with_cars(0,[&](const auto& a,const auto&){switch(kind){
        case Race:idas3::cut_to_wanted(self<idas3::RaceCamera>(),a);break;case Around:idas3::cut_to_wanted(self<idas3::CarAroundCamera>(),a,attract());break;
        case CountChange:idas3::restart(self<idas3::CountChangeCamera>());break;case Rail2:case Garage:case Rotate:case Nod:case CarToCar:break;
        case Zoom:idas3::cut_to_wanted(self<idas3::ZoomCamera>(),a);break;case ZoomSize:idas3::cut_to_wanted(self<idas3::ZoomSizeCamera>().zoom,a);break;
        case SizeFix:case Homing:case OneFrame:{auto& f=self<idas3::SizeFixCamera>();want_first(f.track);idas3::cut_to_wanted(f,target());break;}
        case Rail:{auto& r=self<idas3::RailCamera>();want_first(r.track);idas3::cut_to_wanted(r,target());break;}
        case Track:case LoadCar:{auto& k=self<idas3::TrackCamera>();want_first(k);idas3::cut_to_wanted(k,target());break;}
        default:idas3::cut_to_wanted(c);
        }});
    }
    static void want_first(idas3::TrackCamera& c){c.camera.wanted.position=c.shot.position;c.offset=c.shot.offset;}
    void glide(){
        switch(kind){
        case Rail2:case Garage:case Rotate:case Nod:case CarToCar:break;case CountChange:idas3::restart(self<idas3::CountChangeCamera>());break;
        case Zoom:case ZoomSize:idas3::glide_from(self<idas3::ZoomCamera>());break;case Rail:idas3::glide_from(self<idas3::RailCamera>());break;
        default:idas3::glide_from(self<idas3::Camera>(),overlay<idas3::Camera>(m,kPrevious));
        }
    }
};
}   // namespace
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: camera_kinds_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,560,"camera"},{kLens,160,"lens"},{kOutput,64,"matrix"},{kSeed,4,"random numbers"}};
    t.scratch.push_back({0x0c380780,0x40,"exception records"});t.scratch.push_back({0x0cb53400,0x200,"exception records"});t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    // The routines called below for every kind belong to CCamera or are reached through the table of methods. For the layout log they count with the common part only: the struct of a kind is tied to
    // its class by the routine that sets up its shot, which only that class has.
    const auto common=[&]{sh4::layouts.laid_here.clear();overlay<idas3::Camera>(m,kSelf);return 0u;};
    World w(t);const auto real=[&](float lo,float hi){return as_bits(t.real(lo,hi));};
    for(int i=0;i<2;++i){t.cpu.stubs.push_back({kCode+8*u32(i),kMatrices+64*u32(i)});const u32 table=kTables+0x40*u32(i);m.w32(w.car(i)+0x964+64,table);m.w32(table+24,0);m.w32(table+28,kCode+8*u32(i));}
    const auto start=std::chrono::steady_clock::now();u64 updates=0,cuts=0,glides=0;
    try{for(u64 i=0;i<cases;++i){
        w.kind=Kind(i%kKinds);const KindInfo& k=kKind[w.kind];sh4::layouts.recent.clear();          // what was laid for the kind before does not belong to this one (layout log only)
       m.w32(kFlags,t.chance(30)?0x800000:0);
        // Two cars on curved paths, near the camera.
        struct Path{float x,y,z,heading,speed,turn,pitch,roll;}path[2];for(auto& p:path)p={t.real(-30,30),t.real(-2,2),t.real(-30,30),t.real(-3,3),t.real(0,1.2f),t.real(-0.03f,0.03f),t.real(-0.1f,0.1f),t.real(-0.1f,0.1f)};
        const auto place_cars=[&](bool jump){for(int n=0;n<2;++n){Path& p=path[n];const float x=p.x,y=p.y,z=p.z;p.heading=idas3::wrap_angle(p.heading+p.turn);if(jump){p.x+=t.real(-20,20);p.z+=t.real(-20,20);}p.x+=std::sin(p.heading)*p.speed;p.z+=std::cos(p.heading)*p.speed;p.y+=t.real(-0.01f,0.01f);
            idas3::Pose q({p.x,p.y,p.z});q.yaw(p.heading);q.pitch(p.pitch);q.roll(p.roll);const u32 at=kMatrices+64*u32(n);w.vec(at)=q.right;w.vec(at+16)=q.up;w.vec(at+32)=q.ahead;w.vec(at+48)=q.origin;m.w32(at+60,0x3f800000);
            w.vec(w.car(n)+0x9b8)={p.pitch,p.heading,p.roll};w.vec(kSnapshots+168*u32(n)+12)={p.x-x,p.y-y,p.z-z};m.w32(w.car(n)+0x93c+32,kSnapshots+168*u32(n));m.w32(w.car(n)+0x93c+36,t.chance(50)?0:kSnapshots+168*u32(n));}};
        place_cars(false);
        // The shot: plausible numbers in the places the kind expects them.
        const u32 stack=kStack-96;for(u32 o=0;o<96;o+=4)m.w32(stack+o,real(-1,1));
        const auto vec=[&](u32 at,float r){for(u32 o=0;o<12;o+=4)m.w32(stack+at+o,real(-r,r));};const auto flag=[&](u32 at){m.w32(stack+at,u32(t.integer(0,1)));};
        m.w32(stack,u32(t.integer(0,16)));flag(4);flag(8);
        switch(w.kind){
        case Fixed:case FixedShake:case CountChange:vec(12,30);m.w32(stack+24,real(0.3f,1.5f));vec(28,3);if(w.kind==FixedShake){m.w32(stack+40,real(0,0.3f));m.w32(stack+44,real(0.7f,1));m.w32(stack+48,real(0,0.1f));vec(52,1);m.w32(stack+64,real(5,50));m.w32(stack+68,real(0,0.8f));m.w32(stack+72,real(-0.004f,0.02f));m.w32(stack+76,real(0.001f,0.2f));}
            if(w.kind==CountChange){vec(40,0.2f);vec(52,0.01f);m.w32(stack+64,u32(t.integer(0,40)));}break;
        case Race:case Around:m.w32(stack+12,real(0.5f,1.5f));m.w32(stack+16,t.chance(30)?0x3f800000:real(1,40));vec(20,6);vec(32,20);for(u32 o=44;o<60;o+=4)m.w32(stack+o,u32(t.integer(-600,600)));break;
        case Rail2:vec(8,20);vec(20,20);m.w32(stack+32,real(0.5f,1.5f));vec(36,0.2f);m.w32(stack+48,u32(t.integer(0,40)));break;
        case Garage:m.w32(stack+12,real(0.5f,1.5f));m.w32(stack+16,real(1,20));vec(20,6);vec(32,6);vec(44,3);break;
        case Rotate:case Nod:m.w32(stack+4,real(0.5f,1.5f));vec(8,10);vec(20,10);m.w32(stack+32,u32(t.integer(30,900)));m.w32(stack+36,u32(t.integer(-9000,9000)));break;
        case CarToCar:m.w32(stack+12,real(0.5f,1.5f));vec(16,3);vec(28,3);break;
        case Zoom:case ZoomSize:vec(12,30);m.w32(stack+24,real(0.5f,1.5f));vec(28,2);m.w32(stack+40,real(1,5));m.w32(stack+44,real(1,20));m.w32(stack+48,real(2,8));break;
        default:vec(12,30);m.w32(stack+24,real(0.3f,1.5f));m.w32(stack+28,real(1,20));vec(32,3);m.w32(stack+44,real(0,0.3f));m.w32(stack+48,real(0.7f,1));m.w32(stack+52,real(0,0.3f));vec(56,2);
            m.w32(stack+68,real(1,6));if(w.kind==OneFrame)m.w32(stack+72,real(2,40));if(w.kind==Rail){vec(68,0.2f);m.w32(stack+80,u32(t.integer(0,40)));}if(w.kind==LoadCar)vec(68,3);
        }
        for(u32 n=0;n<k.cars;++n)m.w32(stack+k.shot+4*n,w.car(int(n)));
        for(u32 o=0;o<560;o+=4)m.w32(kSelf+o,real(-3,3));for(u32 o=0;o<248;o+=4)m.w32(kPrevious+o,real(-3,3));m.w32(kSelf+240,u32(t.integer(0,15))&~4u);m.w32(kSelf+244,kLens);m.w32(kSelf,k.table);if(w.kind>=Track&&w.kind<=LoadCar)m.w32(kSelf+324,728);
        for(u32 pose:{kPrevious+20,kPrevious+72,kSelf+20,kSelf+72}){m.w32(pose+40,real(1,40));m.w32(pose+44,real(0.3f,1.5f));}
        if(w.kind==Zoom||w.kind==ZoomSize)m.w32(kSelf+164,real(1,20));
        if(w.kind==FixedShake){for(u32 o=412;o<428;o+=4)m.w32(kSelf+o,0);if(t.chance(20))m.w32(stack+84,0);}
        {idas3::Pose q({t.real(-20,20),t.real(-20,20),t.real(-20,20)});q.yaw(t.real(-3,3));q.pitch(t.real(-3,3));w.vec(kLens+64)=q.right;w.vec(kLens+80)=q.up;w.vec(kLens+96)=q.ahead;w.vec(kLens+112)=q.origin;for(u32 o:{76u,92u,108u})m.w32(kLens+o,0);m.w32(kLens+124,0x3f800000);}
        if(!t.compare(k.name,i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(k.apply,stack);return 0u;},[&]{w.set_up(stack);return 0u;}))return 1;
        for(int n=0;n<24;++n){
            place_cars(t.chance(4));++updates;
            if(t.chance(5)){++cuts;if(!t.compare(k.name,i*100+u64(n),[&]{t.cpu.r[4]=kSelf;t.cpu.call(m.r32(k.table+52),kStack);return 0u;},[&]{w.cut();return common();}))return 1;}
            if(t.chance(5)){++glides;if(!t.compare(k.name,i*100+u64(n),[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kPrevious;t.cpu.call(m.r32(k.table+44),kStack);return 0u;},[&]{w.glide();return common();}))return 1;}
            if(t.chance(5)&&!t.compare("stop shaking",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=kLens;t.cpu.call(0x0c09d020,kStack);return 0u;},[&]{idas3::stop_shaking(w.self<idas3::Camera>());return common();}))return 1;
            if(!t.compare(k.name,i*100+u64(n),[&]{t.cpu.r[4]=kSelf;t.cpu.r[2]=kOutput;t.cpu.call(0x0c09d100,kStack);return 0u;},[&]{w.run();return common();}))return 1;
        }
    }}catch(const Fault& f){std::printf("%s: original code stopped at %08X: %s\n",kKind[w.kind].name,t.cpu.where,f.what());return 1;}
    std::printf("%llu updates, %llu cuts, %llu glides\n",(unsigned long long)updates,(unsigned long long)cuts,(unsigned long long)glides);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu shots of %d kinds of camera, 24 updates each",(unsigned long long)cases,int(kKinds));t.report(0x0c09c960,0x0c0a3700,summary,start);
}
