// needs: story/screens_lesson.cpp
// Compares the choice of the advice after a time attack with story/screens_lesson.cpp.
//   screens_lesson_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/screens_lesson.h"
using namespace verify;
namespace {
constexpr u32 kPage=0x0d100000,kRace=0x0d130000,kReport=0x0c91fb0c,kSetup=0x0c31c99c,kAllocate=0x0c021960,kRandom=0x0c1f9e60;
struct Random final:idas3::RandomNumber{u32 value=0;std::uint32_t next()override{return value;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_lesson_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPage+108,12,"three lines"},{kPage+120,4,"kind"},{kPage+0x1af9c,4,"number of the lesson"}};t.scratch={{kPage+104,4,"font"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"}};t.prepare();CallLog calls{t.cpu};
    calls.replace(kAllocate,-1,kRace);calls.replace({0x0c1cadc0,0x0c1cb4c0},-1,kRace);calls.replace(kRandom,-1);
    Random random;const auto start=std::chrono::steady_clock::now();u64 heard[3][8]={};
    try{for(u64 i=0;i<cases;++i){
        const u32 course=u32(t.integer(0,8)),car=u32(t.integer(0,34));auto& report=overlay<idas3::DriveReport>(m,kReport);const auto& limits=overlay<idas3::LessonLimits>(m,0x0c2909a4+36*course);
        const auto near=[&](float x){return t.pick({x,x*1.0001f,x*0.9999f,t.real(0,2)*x});};
        report.average_brake=near(t.chance(50)?limits.least_braking:limits.most_braking)/100;report.average_accelerator=t.pick({0.95f-report.average_brake,0.9501f-report.average_brake,0.9499f-report.average_brake,t.real(0.8f,1)-report.average_brake,1-report.average_brake});
        report.largest_steering_change=t.pick({limits.steering,limits.steering*1.1f,1.0f,1.0f,limits.steering*0.9999f});report.wall_hits=t.pick({limits.wall_hits,limits.wall_hits_finished,limits.wall_hits_finished-1,limits.wall_hits+1,t.integer(0,60)});report.gutter_runs=t.integer(0,1);report.reached_top_gear=t.integer(0,1);
        m.w32(kSetup+4,course);m.w32(kSetup+16,car);m.w32(kSetup+68,u32(t.integer(0,1)));
        const int total=t.integer(100000,1500000);for(u32 k=0;k<5;++k){m.w32(kReport+72+4*k,u32(t.integer(50000,60000)));m.w32(kReport+92+4*k,u32(t.integer(50000,60000)));}m.w32(kReport+72,u32(total));m.w32(kReport+92,u32(total+t.pick({0,-1,1,-3000,-2999,-3001,t.integer(-10000,10000)})));
        const bool best=t.chance(70);m.w32(kPage+400,best?t.rng()<<8|1u:t.rng()<<8);m.w8(kPage+0x1af98,u8(course<2));const int outcome=t.integer(0,3);m.w32(kPage+80,kRace);m.w32(kRace+92,u32(outcome));
        const int mistakes=limits.mistakes+t.integer(-1,1);random.value=u32(t.integer(0,32767));calls.returns(kRandom,random.value);for(u32 o:{104u,108u,112u,116u})m.w32(kPage+o,0);
        idas3::Run run{};run.course=int(course);run.car=int(car);run.manual=m.r32(kSetup+68)!=0;run.six_speeds=m.r32(0x0c26ba9c+8*car)==1;run.out_of_time=outcome>1;run.has_best=best;run.now=overlay<idas3::SectionTimes>(m,kReport+72);run.best=overlay<idas3::SectionTimes>(m,kReport+92);run.sections=int(m.r32(0x0c339058+4*course));run.mistakes=mistakes;
        if(!t.compare("kind",i,[&]{t.cpu.r[4]=kPage;t.cpu.r[5]=u32(mistakes);t.cpu.call(0x0c18bb80,kStack);return 0u;},[&]{m.w32(kPage+120,u32(idas3::lesson_kind(run,limits)));return 0u;}))return 1;
        if(!t.compare("lesson",i,[&]{t.cpu.r[4]=kPage;t.cpu.call(0x0c18ca60,kStack);return 0u;},[&]{
            const idas3::Advice a=idas3::choose_lesson(run,report,limits,random);const u32 kind=u32(a.lesson)/100,number=u32(a.lesson)%100;static constexpr u32 kText[3]={0x0c338aec,0x0c338cb0,0x0c338f08};
            m.w32(kPage+0x1af9c,number);++heard[kind][number];const u32 row=kText[kind]+16*number;for(u32 k=0;k<3;++k)m.w32(kPage+108+4*k,m.r32(row+4+4*k));
            if(a.lesson==idas3::Lesson::OneBadSection||a.lesson==idas3::Lesson::OneBadSectionClean)m.w32(kPage+108,m.r32((course<2?0x0c338fbc:0x0c339048)+4*u32(a.section)));return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(int k=0;k<3;++k){std::printf("kind %d:",k);for(u64 n:heard[k])std::printf(" %llu",(unsigned long long)n);std::puts("");}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu lessons",(unsigned long long)cases);t.report(0x0c18ca60,0x0c190100,summary,start);
}
