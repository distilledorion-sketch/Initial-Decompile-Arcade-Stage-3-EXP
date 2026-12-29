// needs: time_attack/course_choice.cpp
// Compares the questions on the course screen with time_attack/course_choice.cpp.
//   time_attack_course_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../time_attack/course_choice.h"
using namespace verify;
namespace {constexpr u32 kScreen=0x0d010000,kTable=0x0d011000,kObject=0x0d012000,kSetup=0x0c31c99c,kRest=0x0c380010;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: time_attack_course_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSetup,36,"next race"}};t.scratch={{kScreen,0x300,"screen"},{kObject,0x1000,"object"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    calls.replace({0x0c114020,0x0c114040,0x0c1140a0,0x0c1341a0,0x0c134680,0x0c1346a0,0x0c141f80,0x0c16db80,0x0c194ac0,0x0c197de0,0x0c198860,0x0c1992c0,0x0c1b39c0,0x0c1bbc60,0x0c0d42c0,0x0c0d4300,0x0c0d43a0,0x0c055d60,kRest},-1);
    for(u32 at=0;at<96;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);}auto& setup=overlay<idas3::RaceSetup>(m,kSetup);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 at=0;at<0x300;at+=4)m.w32(kScreen+at,0);m.w32(kScreen,kTable);m.w32(kScreen+4+336,kTable);for(u32 at:{488u,660u,676u,680u,684u,688u,692u,696u})m.w32(kScreen+at,kObject);m.w32(kScreen+700,kObject+0x800);m.w32(kObject+412,kObject);m.w32(kObject+420,kObject);
        for(u32 at=0;at<36;at+=4)m.w32(kSetup+at,u32(t.integer(0,1)));setup.game_mode=t.integer(1,3);setup.course=t.integer(0,9);
        const int item=t.integer(0,8);m.w32(kScreen+464,u32(item));
        if(!t.compare("choose course",i,[&]{cpu.r[4]=kScreen;cpu.r[5]=1;cpu.call(0x0c137c40,kStack);return 0u;},[&]{idas3::choose_course(setup,idas3::kCourseMenu[item]);return 0u;}))return 1;
        setup.course=t.integer(0,9);const int question=t.integer(0,3);m.w32(kScreen+452,2);m.w32(kScreen+468,u32(question));m.w32(kScreen+472,u32(question));m.w32(kScreen+436,31);m.w32(kScreen+460,30);
        // The original keeps the question it has just asked, and whether there is another one
        if(!t.compare("next question",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c138540,kStack);return m.r32(kScreen+452)==3?4u:m.r32(kScreen+468);},[&]{return u32(idas3::next_question(idas3::CourseQuestion(question),setup));}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu choices",(unsigned long long)cases);t.report(0x0c137c40,0x0c138a00,summary,start);
}
