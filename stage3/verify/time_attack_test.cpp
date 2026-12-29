// needs: time_attack/time_attack.cpp records/ranking.cpp
// Compares the time attack's order of screens, section times, records and points with time_attack/time_attack.cpp.
//   time_attack_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../time_attack/time_attack.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kAttack=0x0d011000,kRun=kAttack+80,kTimes=0x0d012000,kTable=0x0d013000,kChild=0x0d014000,kPoints=0x0d015000,kScreen=0x0d016000,kPanel=0x0d017000,kConfig=0x0d018000,kCabinet=0x0d100000;
constexpr u32 kSetup=0x0c31c99c,kPlayer=0x0c31c9c8,kParts=0x0c31ca34,kFlags=0x0c31ce38,kKey=0x0c31ce24,kPassword=0x0c31ce20,kBest=0x0c31ca4c,kNight=0x0c31cadc,kLines=0x0c31cb90,kOrder=0x0c31cdb0,kSummary=0x0c91fb0c,kState=0x0c31ce43;
constexpr u32 kSelect=0x0c380010,kLeave=0x0c380020,kUpdate=0x0c380030,kDone=0x0c380040,kSay=0x0c380050,kSave=0x0c0317c0;
struct Saves final:idas3::SaveRange{Memory& m;CallLog& calls;Saves(Memory& a,CallLog& c):m(a),calls(c){}void save(const void* first,std::size_t bytes)override{calls.made(kSave,kCabinet,u32(static_cast<const u8*>(first)-m.at(kCabinet,1)),u32(bytes));}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: time_attack_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRun,500,"run"},{kSetup,36,"next race"},{kPassword,4,"password time"},{kBest,756,"personal records"},{kSummary,112,"section comparison"},{kPoints,64,"points"},{kOrder,36,"slots with sections"},{kScreen+380,16,"question"},{kCabinet,0xf000,"rankings"},{kTimes+0x100,48,"kept times"}};
    t.scratch={{kChild,0x40,"screen"},{kScreen+396,4,"question sign"},{kState,1,"mode"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"}};t.prepare();CallLog calls{t.cpu};Saves saves(m,calls);
    calls.replace(kSelect,2);calls.replace(kLeave,1);calls.replace({kUpdate,0x0c16db80,0x0c16d500,0x0c16d440,0x0c16de80,0x0c077900,0x0c077980,0x0c077bc0,0x0c055d60},-1);calls.replace(0x0c04fcc0,-1,kConfig);calls.replace(kDone,-1);
    calls.replace(0x0c031560,-1,kCabinet);calls.replace(kSave,3);calls.replace(kSay,-1);calls.replace({0x0c06fa00,0x0c0709e0},-1);calls.replace({0x0c021960,0x0c145420},-1,kPanel);
    auto& run=overlay<idas3::AttackRun>(m,kRun);auto& setup=overlay<idas3::RaceSetup>(m,kSetup);auto& times=overlay<idas3::RaceTimes>(m,kTimes);auto& player=overlay<idas3::Player>(m,kPlayer);auto& parts=overlay<idas3::Parts>(m,kParts);
    const idas3::PersonalRecords personal{&overlay<s32>(m,kBest),&overlay<s32>(m,kNight),reinterpret_cast<s32(*)[3]>(m.at(kLines,4))};auto& order=overlay<u8[36]>(m,kOrder);
    const idas3::AttackPrizes prizes{reinterpret_cast<const s32(*)[2][2]>(m.at(0x0c2a1194,4)),&overlay<s32>(m,0x0c2a1224)};
    m.w32(kSelf+12,kTable);m.w32(kSelf+80,kAttack);m.w32(kSelf+388,kAttack);for(u32 slot:{40u,48u,56u}){m.w32(kTable+slot,0);m.w32(kTable+slot+4,slot==40?kDone:kUpdate);}
    const u32 table=kTable+0x100;m.w32(kAttack+12,table);for(u32 slot:{40u,48u,56u}){m.w32(table+slot,0);m.w32(table+slot+4,slot==40?kLeave:slot==48?kUpdate:kSelect);}m.w32(kAttack+32,1);m.w32(kAttack+36,2);m.w32(kAttack+68,kChild);
    m.w32(kScreen+388,kAttack);m.w32(kScreen+396,kPanel);m.w32(kPanel,kPanel+16);m.w32(kPanel+16+40,0);m.w32(kPanel+16+44,kSay);
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exceptions"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    const auto start=std::chrono::steady_clock::now();u64 records=0,passwords=0;
    try{for(u64 i=0;i<cases;++i){
        setup={2,t.integer(0,8),t.integer(0,1),t.integer(0,1),t.integer(0,34),0,0,0,t.integer(0,1)};setup.course_model=setup.course*2+setup.direction;const bool card=t.chance(80);m.w32(kFlags,(t.rng()&~3u)|(card?u32(t.integer(1,3)):0));m.w32(kKey,t.rng());
        for(u32 k=0;k<5;++k)player.letter[k]=t.integer(0,255);player.colour=t.integer(0,7);player.manual=t.integer(0,1);player.points=t.integer(0,999999);player.letters=t.integer(0,5);for(u32 k=0;k<15;++k)m.w8(kParts+k,u8(t.integer(0,9)));
        const int goal=t.integer(800000,1500000)&~3;for(u32 k=0;k<4;++k){times.checkpoint[k]=t.integer(0,300000)*4;times.section[k]=t.integer(0,300000)*4;}times.checkpoints=t.integer(0,4);times.sections=t.integer(0,3);times.goal=goal;m.w32(kTimes+44,t.rng());
        for(u32 k=0;k<125;++k)m.w32(kRun+4*k,t.rng());run.times=kTimes;run.outcome=t.pick({0,0,1,2,3});run.leg=t.integer(2,5);run.in_top_ten=run.best_for_car=run.personal_best=0;
        for(u32 k=0;k<36;++k){m.w32(kBest+4*k,t.chance(25)?0:u32(goal+t.integer(-9,9)*(t.chance(50)?1:4000)));m.w32(kNight+4*k,u32(t.integer(0,1)));}for(u32 k=0;k<108;++k)m.w32(kLines+4*k,t.chance(10)?0:u32(t.integer(0,300000)*4));
        for(u32 k=0;k<28;++k)m.w32(kSummary+4*k,t.rng());for(u32 k=0;k<16;++k)m.w32(kPoints+4*k,t.rng());
        const u32 at=kCabinet+u32(setup.course)*0x1720+u32(setup.direction)*0xb90+u32(setup.wet)*0x5c8+0x2ec;auto& table_of=overlay<idas3::CourseRecords>(m,at);int time=goal+t.integer(-12,3)*400;
        for(auto& r:table_of.best){r={time,t.integer(0,3),u32(t.integer(0,34))<<26|u32(t.integer(0,3))<<16,u32(t.integer(0,1))};time+=t.integer(0,8)*100;}for(auto& r:table_of.by_car)r.time=goal+t.integer(-2000,2000)*t.integer(0,1);
        if(t.chance(30)){       // the player is in the list already
            auto& own=table_of.best[t.integer(0,9)];const u32 name=u32(at+u32(reinterpret_cast<u8*>(&own)-reinterpret_cast<u8*>(&table_of))+4);for(u32 k=0;k<6;++k)m.w8(name+k,int(k)<player.letters?u8(player.letter[k]):0xdd);
            own.car=(own.car&0xffff)|(m.r32(kKey)&1023)<<16|u32(setup.player_car)<<26;own.flags=u32(player.manual);
        }
        const idas3::RaceSetup drawn=setup;
        // sections, from the message that a run is over
        m.w32(kRun,kTimes+0x100);for(u32 k=0;k<12;++k)m.w32(kTimes+0x100+4*k,0);
        if(!t.compare("sections",i,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=u32(run.outcome);r[6]=kTimes;t.cpu.call(0x0c07cc60,kStack);return 0u;},[&]{overlay<idas3::RaceTimes>(m,kTimes+0x100)=times;idas3::compare_sections(overlay<idas3::SectionComparison>(m,kSummary),times,run.outcome,setup,personal);return 0u;}))return 1;
        run.times=kTimes;
        if(!t.compare("points",i,[&]{auto& r=t.cpu.r;r[4]=kScreen;r[5]=kPoints;t.cpu.call(0x0c07dd00,kStack);return 0u;},[&]{idas3::attack_points(overlay<idas3::AttackPoints>(m,kPoints),run,times,setup,player,parts,table_of,personal,prizes);return 0u;}))return 1;
        // which section times to keep
        for(u32 k=0;k<36;++k)order[k]=u8(k);std::shuffle(order,order+36,t.rng);if(t.chance(30))std::swap(order[t.integer(0,9)],*std::find(order,order+36,u8(idas3::personal_best_slot(setup.course,setup.direction,setup.wet))));if(t.chance(3))order[t.integer(0,35)]=order[t.integer(0,35)];
        m.w32(kScreen+392,t.rng());m.w32(kScreen+388,kAttack);const u32 answer_at=kScreen+392;
        if(!t.compare("keep sections",i,[&]{t.cpu.r[4]=kScreen;t.cpu.call(0x0c07d5c0,kStack);return 0u;},[&]{m.w32(answer_at,u32(idas3::keep_sections(order,setup,personal,goal,run.outcome,card)));return 0u;}))return 1;
        m.w32(kScreen+388,kAttack);m.w32(0x0c92f0e4,u32(t.integer(0,255))<<8);m.w8(0x0c92ed00,t.chance(50)?0x10:u8(t.rng()));const int phase=t.integer(0,4);m.w32(kScreen+4,u32(phase));m.w32(answer_at,u32(t.integer(0,3)));
        if(!t.compare("answer",i,[&]{t.cpu.r[4]=kScreen;t.cpu.call(0x0c07d960,kStack);return 0u;},[&]{const auto a=idas3::answer_keep_sections(idas3::KeepSections(m.r32(answer_at)),m.r16(0x0c92f0e4)>>8,m.r8(0x0c92ed00));if(phase>2)idas3::finish_keep_sections(order,a,setup);m.w32(answer_at,phase>2?0:u32(a));return 0u;}))return 1;
        calls.original.clear();const bool all_courses=t.chance(3);if(all_courses)setup.course=9;
        if(!t.compare("check",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c07e300,kStack);return 0u;},[&]{idas3::check_records(run,times,setup,player,int(m.r32(kKey)),card,table_of,personal);return 0u;})||!calls.same("check",i))return 1;
        records+=run.in_top_ten||run.best_for_car;
        if(!idas3::ran_out_of_time(run.outcome)&&!all_courses){if(!card)run.entry.time=goal;
            if(!t.compare("register",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c07e7e0,kStack);return 0u;},[&]{idas3::Registration r{run,times,setup,player,card,table_of,personal,reinterpret_cast<const s32(*)[10]>(m.at(0x0c261648,4)),overlay<s32>(m,kPassword),saves};idas3::register_time(r);return 0u;})||!calls.same("register",i))return 1;
        }
        // the next screen
        if(t.chance(50)){run.in_top_ten=u8(t.integer(0,1));run.best_for_car=u8(t.chance(20));run.personal_best=u8(t.chance(20));}if(t.chance(25))setup.course=9;run.again=u8(t.integer(0,1));const bool may=t.chance(50);m.w32(kConfig+12,(t.rng()&~32u)|(may?32u:0));
        const int now=t.integer(0,14);m.w32(kChild+16,u32(now));m.w8(kChild+28,1);
        if(!t.compare("next screen",i,[&]{t.cpu.r[4]=kAttack;t.cpu.call(0x0c07ab60,kStack);return 0u;},[&]{const auto next=idas3::next_attack_screen(idas3::AttackScreen(now),run,setup,times,&overlay<s32>(m,0x0c246cc4),card,may);if(next==idas3::AttackScreen::Leave)calls.made(kLeave,kAttack);else calls.made(kSelect,kAttack,u32(next));return 0u;})||!calls.same("next screen",i))return 1;
        setup=drawn;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu runs, %llu of them entered in the tables",(unsigned long long)cases,(unsigned long long)records);(void)passwords;t.report(0x0c07ab60,0x0c07eb00,summary,start);
}
