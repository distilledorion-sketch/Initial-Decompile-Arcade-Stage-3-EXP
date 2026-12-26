// needs: display/advice_map.cpp
// Compares what is recorded during a time attack, and what is marked on the maps afterwards, with display/advice_map.cpp.
//   display_advice_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/advice_map.h"
#include "../rules/rules.h"
using namespace verify;
namespace {
constexpr u32 kLesson=0x0d100000,kMarks=kLesson+0x1afa0,kLines=kLesson+0x9ac,kLog=0x0c91fb7c,kStore=0x0d200000,kStoreSize=0x40000,kCar=0x0c900f00,kAlong=0x0c92de30,kReportAt=0x0c91fb0c,kLists=0x0d300000,kRecorder=0x0d310000,
    kPlace=0x0d310100,kCourse=0x0c31c9a0,kDirection=0x0c31c9a8,kFlat=0x0c1900a0,kScreen=0x0c190820,kBend=0x0c190240,kMarkerObject=0x0d311000;
struct Maps final:idas3::LessonMaps{
    CallLog& calls;float zoom=1;explicit Maps(CallLog& c):calls(c){}
    idas3::Vec3 course(const idas3::Vec3& p)const{return {p.x*0.5f+1,p.z*0.25f,p.y};}
    idas3::Vec3 bend(u32 n,const idas3::Vec3& p)const{return {(p.x+float(n))*zoom,p.z*zoom,0};}
    idas3::Vec3 on_course_map(const idas3::Vec3& p)override{calls.made(kFlat,as_bits(p.x));return course(p);}
    idas3::Vec3 on_bend_map(int n,const idas3::Vec3& p)override{calls.made(kBend,n,as_bits(p.x));return bend(u32(n),p);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_advice_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    // Lines may run over the end of their list, so one block holds everything. A line of 1,900 points in the third bend reaches into the marks.
    t.regions={{kLesson+0x9ac,0x1afa0-0x9ac+14028,"lesson"},{kLog,36,"log"},{kAlong,4,"place"}};for(u32 k=0;k<3;++k)t.regions.push_back({kStore+kStoreSize*k,1800*32,"samples"});
    t.scratch={{0x0c91fb50,4,"latch"},{kRecorder,16,"recorder"},{kMarkerObject,0xa00,"glyphs"}};t.prepare();CallLog calls{t.cpu};Maps maps{calls};
    auto& marks=overlay<idas3::MistakeMarks>(m,kMarks);auto& lines=overlay<idas3::DrivenLines>(m,kLines);auto& log=overlay<idas3::BendLog>(m,kLog);auto& car=overlay<idas3::PlayerCar>(m,kCar);
    static_assert(sizeof(idas3::MistakeMarks)==14028&&sizeof(idas3::LinePoint)==20&&sizeof(idas3::DrivingSample)==32);
    const auto vector=[&](u32 a){return idas3::Vec3{m.rf(a),m.rf(a+4),m.rf(a+8)};};const auto store=[&](u32 a,const idas3::Vec3& v){m.wf(a,v.x);m.wf(a+4,v.y);m.wf(a+8,v.z);};
    for(u32 r:{kFlat,kScreen,kBend})calls.replace(r,-1);
    t.cpu.watches.push_back({kFlat,[&](Cpu& c){calls.original.push_back({kFlat,m.r32(c.r[15])});store(c.r[2],vector(c.r[15]));}});
    t.cpu.watches.push_back({kScreen,[&](Cpu& c){store(c.r[2],maps.course(vector(c.r[15])));}});
    t.cpu.watches.push_back({kBend,[&](Cpu& c){calls.original.push_back({kBend,c.r[6],m.r32(c.r[15])});store(c.r[2],maps.bend(c.r[6],vector(c.r[15])));}});
    idas3::DrivingSample* samples[3];const idas3::DrivingSample* recorded[3];for(u32 k=0;k<3;++k)recorded[k]=samples[k]=&overlay<idas3::DrivingSample>(m,kStore+kStoreSize*k);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int course=t.integer(0,8);m.w32(kCourse,u32(course));const auto& bends=overlay<idas3::Bends>(m,0x0c3390c4+24*u32(course));const auto& limits=overlay<idas3::LessonLimits>(m,0x0c2909a4+36*u32(course));
        const auto along=[&]{const int b=t.integer(0,2);return t.chance(60)?t.integer(bends.first[b]-3,bends.last[b]+3):t.pick({bends.first[b],bends.last[b],bends.first[b]-1,bends.last[b]+1});};
        for(u32 k=0;k<3;++k){log.store[k]=kStore+kStoreSize*k;}
        const int which=t.integer(0,9);
        if(which<5){                                        // one update of the recording
            for(int k=0;k<3;++k){log.samples[k]=t.chance(30)?t.pick({1798,1799,1800,3599}):t.integer(0,4000);log.next[k]=log.samples[k]%1800;}
            car.position={t.real(-900,900),t.real(-90,90),t.real(-900,900)};for(u32 o=12;o<24;o+=4)m.wf(kCar+o,t.real(-3,3));car.accelerator=t.real(0,1);car.brake=t.chance(50)?0:t.real(0,1);
            const int direction=t.integer(0,1),total=t.integer(3000,4000),place=along(),segment=direction?total-place+(course==1?1400:0):place;m.w32(kDirection,u32(direction));m.w32(kPlace,u32(segment));m.w32(0x0c91fb50,0);
            if(!t.compare("recording",i,[&]{auto& r=t.cpu.r;r[4]=kRecorder;r[5]=kPlace;r[6]=100;r[7]=u32(total);t.cpu.call(0x0c190d00,kStack);return 0u;},[&]{
                const int p=idas3::place_along_course(segment,total,course,direction);m.w32(kAlong,u32(p));idas3::note_sample(log,samples,bends,p,car);return 0u;}))return 1;
        }else if(which<7){                                  // the mistakes
            const int hits=t.chance(5)?t.integer(95,120):t.integer(0,12),gutters=t.integer(0,12);maps.zoom=t.pick({0.05f,0.2f,0.4f});
            m.w32(kReportAt+16,u32(hits));m.w32(kReportAt+20,kLists);m.w32(kReportAt+24,kLists+0x800);m.w32(kReportAt+28,kLists+0xc00);m.w32(kReportAt+32,u32(gutters));m.w32(kReportAt+36,kLists+0x1000);m.w32(kReportAt+40,kLists+0x1800);
            for(u32 k=0;k<120;++k){store(kLists+12*k,{t.real(-3,3),t.real(-1,1),t.real(-3,3)});store(kLists+0x1000+12*k,{t.real(-3,3),t.real(-1,1),t.real(-3,3)});m.wf(kLists+0x800+4*k,t.chance(80)?t.real(0,0.3f):t.pick({limits.light_wall_hit,0.384f,0.386f,0.5f,1.0f}));m.w32(kLists+0xc00+4*k,u32(along()));m.w32(kLists+0x1800+4*k,u32(along()));}
            std::memset(&marks,0,sizeof marks);const idas3::DrivingLog d{hits,&overlay<idas3::Vec3>(m,kLists),&overlay<float>(m,kLists+0x800),&overlay<s32>(m,kLists+0xc00),gutters,&overlay<idas3::Vec3>(m,kLists+0x1000),&overlay<s32>(m,kLists+0x1800)};
            if(!t.compare("mistakes",i,[&]{t.cpu.r[4]=kLesson;t.cpu.call(0x0c18d140,kStack);return 0u;},[&]{idas3::mark_mistakes(marks,d,limits.light_wall_hit,bends,maps);return 0u;}))return 1;
        }else if(which==7&&i%8==0){                         // the lines
            maps.zoom=t.pick({0.05f,0.2f,0.4f});for(int k=0;k<3;++k){log.samples[k]=t.chance(40)?t.integer(0,60):t.chance(50)?t.integer(1700,1800):t.integer(1801,1900);log.next[k]=log.samples[k]%1800;}
            for(int k=0;k<3;++k)for(int n=0;n<1900;++n)if(n<70||n>1700||i<200)samples[k][n]={{t.real(-3,3),t.real(-1,1),t.real(-3,3)},0,0,0,t.chance(80)?t.real(0,1):t.pick({0.75f,0.0f,1.0f}),t.chance(50)?0:t.real(0,1)};
            // Three unused bytes of every point are whatever was on the original's stack.
            if(!t.compare("lines",i,[&]{t.cpu.r[4]=kLesson;t.cpu.call(0x0c18d6a0,kStack);for(int k=0;k<3;++k)for(int n=0;n<log.samples[k];++n)for(u8& u:(lines.point[k]+n)->unused)u=0;return 0u;},[&]{idas3::draw_driven_lines(lines,log,recorded,maps);return 0u;}))return 1;
        }else{                                              // the marks beside the times
            const int sections=s32(m.r32(0x0c339058+4*u32(course)));int now[5],best[5];for(int k=0;k<5;++k){now[k]=t.chance(10)?0:t.integer(30000,60000);best[k]=t.chance(10)?0:now[k]+t.integer(-14,14);m.w32(kReportAt+72+4*u32(k),u32(now[k]));m.w32(kReportAt+92+4*u32(k),u32(best[k]));}
            const auto mark=[&](int k){return m.r32(kMarkerObject+(k==0?2396u:2412u+16*u32(k-1))+12)==43;};bool same=true;
            // The object is only read up to the marks, so it can stand in a small space of its own.
            if(!t.compare("marks",i,[&]{t.cpu.r[4]=kMarkerObject;t.cpu.call(0x0c18c1e0,kStack);for(int k=0;k<=sections;++k)same=same&&mark(k)==idas3::marked_as_faster(now[k],best[k]);return 0u;},[&]{return 0u;}))return 1;
            if(!same){std::printf("DIFFERENT MARKS %llu\n",(unsigned long long)i);return 1;}
        }
        if(!calls.same("the maps",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X (from %08X): %s\n",t.cpu.where,t.cpu.pr,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu recorded updates, lessons and lines",(unsigned long long)cases);t.report(0x0c18c1e0,0x0c190ec0,summary,start);
}
