// needs: cars/car_drawn.cpp cars/assembly.cpp models/model_file.cpp
// Compares how a car is placed and which parts are drawn where, for all 35 cars and every combination of fitted parts, with cars/.
//   cars_drawn_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cars/assembly.h"
using namespace verify;using idas3::Vec3;
namespace {
constexpr u32 kCar=0x0d010000,kState=0x0d011000,kMounts=0x0d012000,kCode=0x0d013000,kTables=0x0d013100,kPath=0x0d013200;
constexpr u32 kPart=0x0c025fe0,kLoosePart=0x0c026040,kPlate=0x0c026160,kGlow=0x0c029ee0,kDraw=0x0c026d80;
struct Screen final:idas3::Canvas{
    CallLog& calls;explicit Screen(CallLog& c):calls(c){}
    void add(u32 routine,u32 value,const idas3::Pose& p){
        CallLog::Call c{routine,value};for(const Vec3* v:{&p.right,&p.up,&p.ahead,&p.origin})for(float f:{v->x,v->y,v->z})c.push_back(as_bits(f+0.0f));calls.readable.push_back(c);
    }
    void part(int n,const idas3::Pose& p)override{add(kPart,u32(n),p);}
    void loose_part(int n,const idas3::Pose& p)override{add(kLoosePart,u32(n),p);}
    void number_plate(const idas3::Pose& p)override{add(kPlate,0,p);}
    void disc_glow(float s,const idas3::Pose& p)override{add(kGlow,as_bits(s),p);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_drawn_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCar,0xb40,"car"}};for(const Region& r:std::initializer_list<Region>{{0x0c380780,0x40,"exception records"},{0x0cb53400,0x200,"exception records"}})t.scratch.push_back(r);t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};calls.replace({kPart,kLoosePart,kPlate,kGlow,0x0c1d77e0,0x0c1d8380,0x0c1d78a0,0x0c1db280},-1);
    for(u32 routine:{kPart,kLoosePart,kPlate,kGlow,kDraw})t.cpu.watches.push_back({routine,[&,routine](Cpu& c){CallLog::Call call{routine,routine==kGlow?c.fr[4]:routine==kPlate||routine==kDraw?0u:c.r[5]};for(int k:{0,1,2,4,5,6,8,9,10,12,13,14})call.push_back(as_bits(as_float(c.xf[k])+0.0f));calls.original.push_back(call);++calls.seen[routine];}});
    calls.replace(kDraw,-1);calls.replace(0x0c022ce0,-1,1);calls.replace(0x0c0538a0,-1);
    const u32 kMatrix=kCode,kNothing=kCode+8;calls.replace(kMatrix,-1,kCar+0x964);calls.replace(kNothing,-1);
    calls.allow(kDraw,true);Screen screen(calls);auto& car=overlay<idas3::CarSnapshot>(m,kState);auto& body=overlay<idas3::CarInMemory>(m,kCar);auto& standing=overlay<idas3::SceneCarInMemory>(m,kCar+2396);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto real=[&](float lo,float hi){return as_bits(t.real(lo,hi));};
        for(u32 o=0;o<0xb40;o+=4)m.w32(kCar+o,real(-3,3));
        // Placing it.
        for(u32 o=0;o<168;o+=4)m.w32(kState+o,real(-4,4));car.position={t.real(-900,900),t.real(-20,300),t.real(-900,900)};car.lights=u32(t.integer(0,3));for(u32 k=0;k<4;++k)m.w8(kState+156+k,u8(t.rng()));
        standing.physics=kState;standing.shown_instead=t.chance(50)?0:kState;standing.matrix_methods=kTables;m.w32(kTables+24,0);m.w32(kTables+28,kMatrix);standing.course_line=kPath;m.w32(kPath,kTables+0x40);for(u32 s:{16u,48u}){m.w32(kTables+0x40+s,0);m.w32(kTables+0x44+s,kNothing);}
        standing.glow.once=t.integer(0,2);standing.glow.strength=t.real(0,1);m.w32(kCar+0x50,t.rng());standing.pool_of_light=0;
        if(!t.compare("place",i,[&]{t.cpu.r[4]=kCar;t.cpu.call(0x0c034840,kStack);return 0u;},[&]{
            const idas3::DrawnCar d=idas3::place_car(car,standing.glow);u32 at=kCar+0x964;
            for(const Vec3* v:{&d.place.right,&d.place.up,&d.place.ahead,&d.place.origin}){for(float f:{v->x,v->y,v->z}){m.w32(at,as_bits(f+0.0f));at+=4;}m.w32(at,v==&d.place.origin?0x3f800000:0);at+=4;}
            standing.position=d.position;standing.angles=d.angles;overlay<Vec3>(m,kCar+0xa1c)=d.lamps;overlay<Vec3>(m,kCar+0xa34)=d.lamps_direction;
            for(int k=0;k<4;++k){body.wheel_height[k]=d.wheels.height[k];body.wheel_rolling[k]=d.wheels.rolling[k];body.brake_glow[k]=d.wheels.brake_glow[k];}body.steering=d.wheels.steering;body.braking=d.braking;return 0u;}))return 1;
        // Drawing it.
        const u32 fitted=t.rng();u32 word=fitted&0xf8000000u;for(int bit:{0,3,7,10,13,16,19,22,25})word|=u32(t.integer(0,5))<<bit;m.w32(kCar+0x2d4,word);
        const int model=t.chance(30)?t.pick({6,25,30,33}):t.integer(0,34);body.model=model;body.mounts.at=t.chance(95)?kMounts:0;
        for(s32 k=0;k<212;++k)body.places[k]=t.chance(2)?1000:t.chance(10)?-1:k;
        for(u32 k=0;k<23;++k)for(u32 o=0;o<36;o+=4)m.w32(kMounts+36*k+o,o<12?real(0.5f,1.5f):o<24?real(-180,180):real(-2,2));
        body.braking=u8(t.integer(0,1));body.lights_on=u8(t.integer(0,1));body.layers=body.mounts.at?u32(t.integer(0,3)):0;body.shadows=0;body.reflections_in_place=body.tunnel_in_place=1;
        const int updates=t.integer(1,60);body.lights.fitted=t.integer(0,1);body.lights.open=t.integer(-1,updates);body.lights.updates=updates;
        const u32 shut_angle=t.cpu.call(0x0c191440,(t.cpu.r[4]=u32(model),kStack));
        for(int n=0;n<3;++n){
            if(t.chance(20))body.lights_on=u8(t.integer(0,1));
            if(!t.compare("draw",i,[&]{std::memcpy(t.cpu.xf,m.at(kCar+0x964,4),64);t.cpu.r[4]=kCar;t.cpu.call(0x0c026d80,kStack);return 0u;},[&]{
                auto lights=body.lights;const bool on=body.lights_on;
                idas3::move_lights(lights,on,int(shut_angle));body.lights=lights;
                idas3::CarLook look{model,idas3::unpack(word),body.places,body.wider.front,body.wider.rear,body.mounts.at?overlay<idas3::CarMounts>(m,body.mounts.at).at:nullptr,on,body.braking!=0,lights,int(body.layers)};
                idas3::DrawnWheels w;std::memcpy(w.height,body.wheel_height,36);std::memcpy(w.brake_glow,body.brake_glow,16);const auto& f=body.fitted;const idas3::Fitted names=idas3::unpack(word);
                if(int(f.front_spoiler)!=names.front_spoiler||int(f.mirrors)!=names.mirrors||int(f.bonnet)!=names.bonnet||int(f.side_skirts)!=names.side_skirts||int(f.rear_bumper)!=names.rear_bumper||int(f.rear_wing)!=names.rear_wing||int(f.muffler)!=names.muffler||int(f.wheels)!=names.wheels||int(f.colour)!=names.colour||int(f.stickers)!=names.stickers)return 1u;
                idas3::Pose p(overlay<Vec3>(m,kCar+0x964+48));p.right=overlay<Vec3>(m,kCar+0x964);p.up=overlay<Vec3>(m,kCar+0x974);p.ahead=overlay<Vec3>(m,kCar+0x984);
                idas3::draw_car(look,w,p,screen);return 0u;})||!calls.same("draw",i))return 1;
        }
        // The whole car on the road, seen from somewhere.
        {
            idas3::Pose view({t.real(-9,9),t.real(-9,9),t.real(-9,9)});view.yaw(t.real(-3,3));view.pitch(t.real(-1,1));const Vec3 normal{t.real(-0.3f,0.3f),t.real(0.8f,1),t.real(-0.3f,0.3f)};standing.road.normal=normal;
            const auto load=[&]{u32 at=0;for(const Vec3* v:{&view.right,&view.up,&view.ahead,&view.origin}){for(float f:{v->x,v->y,v->z})t.cpu.xf[at++]=as_bits(f);t.cpu.xf[at++]=v==&view.origin?0x3f800000:0;}};
            calls.allow(kDraw,false);
            if(!t.compare("on the road",i,[&]{load();t.cpu.r[4]=kCar;t.cpu.call(0x0c034c20,kStack);return 0u;},[&]{
                standing.road.position=standing.position;
                idas3::Pose p(overlay<Vec3>(m,kCar+0x964+48));p.right=overlay<Vec3>(m,kCar+0x964);p.up=overlay<Vec3>(m,kCar+0x974);p.ahead=overlay<Vec3>(m,kCar+0x984);
                screen.add(kDraw,0,idas3::stand_on_road(view,p,normal,m.rf(0x0c2f4ed8+4*u32(model))));return 0u;})||!calls.same("on the road",i))return 1;
            calls.allow(kDraw,true);
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu parts, %llu moving parts drawn\n",(unsigned long long)calls.seen[kPart],(unsigned long long)calls.seen[kLoosePart]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu cars placed, each drawn three times",(unsigned long long)cases);t.report(0x0c026d80,0x0c028400,summary,start);
}
