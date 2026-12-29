// needs: rules/rules.cpp rules/course_path.cpp rules/experience.cpp
// Compares the original race rules with update_rules(), and the versus levels with record_result().
//   rules_test <idas3_main_0C020000.bin> [updates] [seed]
// Only local races. The original's message objects, memory allocator and sound are stubbed; their calls are recorded.
#include "compare.h"
#include "../rules/experience.h"
#include "../rules/rules.h"
#include <cmath>
using namespace verify;
namespace {
constexpr u32 kRace=0x0d000400+0x10000,kProgress=kRace+0x570,kOwner=0x0d020000,kPath=0x0d020100,kLists=0x0d020200,kCentre=0x0d030000,kLeft=0x0d040000,kRight=0x0d050000,kDistance=0x0d060000;
constexpr u32 kCar=0x0d070000,kRival=0x0d071000,kShown=0x0d072000,kLimit=0x0d073000,kElapsed=0x0d073010,kTimes=0x0d073020,kConfig=0x0d074000,kEvent=0x0d075000,kEventTable=0x0d075100,kScratch=0x0d076000,kChain=0x0d077000,kGoalCall=0x0d078000;
constexpr u32 kEnding=0x0c2f4de0,kFlags=0x0c31ce38,kMayGiveUp=0x0c31ce41,kExtension=0x0c2f4bd8,kRecord=0x0c31cb6c;
std::vector<u32> original_events,readable_events;
struct Messages final:idas3::RaceMessages{
    void section_time()override{readable_events.push_back(1);}void time_extended()override{readable_events.push_back(2);}
    void goal()override{readable_events.push_back(3);}void last_seconds_beep()override{readable_events.push_back(4);}
};
struct RulesTest:Harness{
    int points=0,course_marks=0;double x=0,z=0;float along=1,lateral=0,speed=0;u64 goals=0,extensions=0,timeouts=0,wrong=0,gave_up=0;
    idas3::RaceProgress& race(){return overlay<idas3::RaceProgress>(m,kProgress);}
    idas3::CoursePath path(){return {&overlay<idas3::Vec3>(m,kCentre),&overlay<idas3::Vec3>(m,kLeft),&overlay<idas3::Vec3>(m,kRight),&overlay<float>(m,kDistance),points,m.r32(kPath+28)!=0,m.r8(kPath+32)!=0};}
    void setup_original(){
        const u32 lists[3]={kCentre,kLeft,kRight};m.w32(kPath,0x0c386194);
        for(int i=0;i<3;++i){m.w32(kPath+12+4*u32(i),kLists+16*u32(i));m.w32(kLists+16*u32(i)+4,lists[i]);}
        m.w32(kPath+24,kDistance);m.w32(kOwner+24,kPath);m.w32(kRace+0x40c,kOwner);m.w32(kRace+0x418,kCar);m.w32(kRace+0x41c,kRival);m.w32(kCar+0x95c,kShown);
        m.w32(kRace+0x498,kLimit);m.w32(kRace+0x49c,kElapsed);m.w32(kRace+0x628,kTimes);m.w32(0x0c2f4b70,kConfig);
        m.w32(kRace+0x20,0);m.w32(kRace+0x24,1);m.w32(kRace+0x44,kEvent);m.w32(kEvent+12,kEventTable);m.w32(kEventTable+40,0);m.w32(kEventTable+44,kGoalCall);m.w16(kGoalCall,0x000b);m.w16(kGoalCall+2,0x0009);
        m.w32(0x0c31ff1c,0);                    // no link to another cabinet
        // The compiler's cleanup chain: the original pushes and pops records on it all the time.
        const u32 context=cpu.call(0x0c221fc0,kStack);if(m.r32(context+4)==0)m.w32(context+4,kChain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,kChain+16);
        scratch.push_back({context&~15u,64,"cleanup chain"});scratch.push_back({owner&~15u,64,"cleanup chain"});
        cpu.stubs={{0x0c021ee0,kScratch},{0x0c05aee0,kScratch},{0x0c05b140,kScratch},{0x0c0616e0,0},{0x0c1420c0,0},{0x0c16d440,0},{0x0c16d500,0},{0x0c055d60,0}};
        cpu.watches={{0x0c05aee0,[](Cpu&){original_events.push_back(2);}},{0x0c05b140,[](Cpu&){original_events.push_back(1);}},{0x0c1420c0,[](Cpu& c){original_events.push_back(c.r[4]==0&&c.r[5]==1?4:99);}},
            {kGoalCall,[](Cpu&){original_events.push_back(3);}},{0x0c16d440,[](Cpu& c){original_events.push_back(100+c.r[4]);}},{0x0c16d500,[](Cpu& c){original_events.push_back(200+c.r[4]);}}};
    }
    // A closed strip of `points` rows, wide enough to wander in.
    void start_race(){
        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        m.w32(kRace+0x628,kTimes);const int segments=integer(60,400);points=segments+1;float distance=0;const float radius=float(segments)*1.2f;
        for(int i=0;i<points;++i){
            const float a=float(i%segments)*6.2831853f/float(segments),r=radius+8*std::sin(a*3),w=5+std::sin(a*5);
            const idas3::Vec3 c{r*std::sin(a),std::sin(a*2),r*std::cos(a)},l{(r+w)*std::sin(a),c.y,(r+w)*std::cos(a)},q{(r-w)*std::sin(a),c.y,(r-w)*std::cos(a)};
            overlay<idas3::Vec3>(m,kCentre+12*u32(i))=c;overlay<idas3::Vec3>(m,kLeft+12*u32(i))=q;overlay<idas3::Vec3>(m,kRight+12*u32(i))=l;
            if(i){const auto& b=overlay<idas3::Vec3>(m,kCentre+12*u32(i-1));distance+=std::sqrt((c.x-b.x)*(c.x-b.x)+(c.y-b.y)*(c.y-b.y)+(c.z-b.z)*(c.z-b.z));}m.wf(kDistance+4*u32(i),distance);
        }
        // Happogahara's strip has 50 edge points that are there twice. The piece between them has no length and no direction.
        if(chance(50))for(int k=integer(1,12);k--;){const u32 edge=chance(50)?kLeft:kRight;const int i=integer(0,points-3);overlay<idas3::Vec3>(m,edge+12*u32(i+1))=overlay<idas3::Vec3>(m,edge+12*u32(i));}
        for(int i=0;i<3;++i)m.w32(kLists+16*u32(i),u32(points));m.w32(kPath+28,chance(40));m.w8(kPath+32,chance(25));
        auto& p=race();p.course=integer(0,26);p.course_direction=integer(0,17);p.mode=chance(60)?0:integer(2,3);
        for(auto* pair:{&p.player_place,&p.rival_place})for(auto& r:*pair)r.place={0,0};
        m.w32(kLimit+4,u32(-100));m.w32(kElapsed+4,100);m.w32(kLimit+8,u32(chance(50)?integer(1,60)*600:integer(30,100)*6000));m.w32(kConfig+12,u32(chance(65)?0:integer(1,3))<<14);m.w8(kMayGiveUp,chance(50));
        for(int i=0;i<6;++i)m.w32(kExtension+4*u32(i),u32(integer(1,60)));speed=real(0.5f,8);along=chance(90)?1:-1;
        // Skip ahead so that marks and the goal come up often.
        const int goal=s32(m.r32(0x0c29e2c0+4*u32(p.course)));if(chance(60)){p.player.segments=std::max(0,(chance(50)?goal:pick({s32(m.r32(0x0c29e32c+24*u32(p.course))),s32(m.r32(0x0c29e5b4+24*u32(p.course)))}))-integer(0,60));p.rival.segments=p.player.segments+integer(-20,20);}
        for(auto& s:p.player_position)s.position=overlay<idas3::Vec3>(m,kCentre);lateral=0;angle=rival_angle=0;wander=chance(90)?3.5f:7.0f;
        while(p.next_checkpoint<5&&s32(m.r32(0x0c29e32c+24*u32(p.course)+4*u32(p.next_checkpoint)))>0&&s32(m.r32(0x0c29e32c+24*u32(p.course)+4*u32(p.next_checkpoint)))<p.player.segments)++p.next_checkpoint;
        while(p.next_extension<5&&s32(m.r32(0x0c29e5b4+24*u32(p.course)+4*u32(p.next_extension)))>0&&s32(m.r32(0x0c29e5b4+24*u32(p.course)+4*u32(p.next_extension)))<p.player.segments)++p.next_extension;
        while(p.next_section<3&&s32(m.r32(0x0c29e83c+16*u32(p.course)+4*u32(p.next_section)))>0&&s32(m.r32(0x0c29e83c+16*u32(p.course)+4*u32(p.next_section)))<p.player.segments)++p.next_section;
        overlay<idas3::RaceTimes>(m,kTimes).checkpoints=chance(80)?0:integer(2,4);overlay<idas3::RaceTimes>(m,kTimes).sections=chance(80)?0:integer(2,4);
    }
    float angle=0,rival_angle=0,wander=3,nose=1;
    void place(u32 car,float a,float side){
        const int segments=points-1;const float radius=float(segments)*1.2f+8*std::sin(a*3)+side;overlay<idas3::Vec3>(m,car+0x9a8)={radius*std::sin(a),std::sin(a*2),radius*std::cos(a)};
    }
    void drive(){
        const float per_segment=6.2831853f/float(points-1),way=m.r32(kPath+28)?-1.0f:1.0f;
        if(chance(1))along=chance(60)?1:-1;if(chance(2))speed=real(0,9);if(chance(1)&&chance(40))angle+=real(-3,3);      // suddenly somewhere elselateral=std::max(-wander,std::min(wander,lateral+real(-0.5f,0.5f)));
        const idas3::Vec3 before=overlay<idas3::Vec3>(m,kCar+0x9a8);angle+=way*along*speed*per_segment*0.4f;rival_angle+=way*real(0,3)*per_segment;place(kCar,angle,lateral);place(kRival,rival_angle,real(-3,3));
        const auto& now=overlay<idas3::Vec3>(m,kCar+0x9a8);auto& shown=overlay<idas3::CarSnapshot>(m,kShown);shown.movement={now.x-before.x,now.y-before.y,now.z-before.z};
        if(chance(1))nose=chance(80)?1.0f:-1.0f;overlay<idas3::Vec3>(m,kCar+0x984)={nose*shown.movement.x+real(-0.1f,0.1f),real(-0.1f,0.1f),nose*shown.movement.z+real(-0.1f,0.1f)};
        auto& p=race();if((shown.flags&0x2000)&&chance(3))shown.flags|=0x4000;if(p.sign>0)p.sign=(p.sign+1)%4;
        if(chance(1)){p.start_held=integer(0,5);p.view_held=integer(0,5);}else p.start_held=p.view_held=0;
        if(chance(1)&&chance(10))p.finished=!p.finished;
    }
    void run_original(){for(u32 stage:{0x0c0680c0u,0x0c069c40u,0x0c067a80u,0x0c068a60u,0x0c067d00u}){cpu.r[4]=kRace;cpu.call(stage,kStack);}}
    void run_readable(){
        using namespace idas3;const CourseMarks marks{&overlay<s32>(m,0x0c29e254),&overlay<s32>(m,0x0c29e2c0),&overlay<const s32[6]>(m,0x0c29e32c),&overlay<const s32[6]>(m,0x0c29e5b4),&overlay<const s32[4]>(m,0x0c29e83c)};
        const CoursePath course=path();Messages messages;
        RaceRules r{race(),overlay<RaceClock>(m,kLimit+4),overlay<RaceClock>(m,kElapsed+4),overlay<RaceTimes>(m,kTimes),course,marks,&overlay<s32>(m,kExtension),overlay<CarSnapshot>(m,kShown),
            overlay<Vec3>(m,kCar+0x9a8),overlay<Vec3>(m,kCar+0x984),race().mode==0?&overlay<Vec3>(m,kRival+0x9a8):nullptr,*m.at(kEnding,1),overlay<u32>(m,kFlags),m.r8(kMayGiveUp)!=0,int((m.r32(kConfig+12)>>14)&3),messages};
        update_rules(r);
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: rules_test <idas3_main_0C020000.bin> [updates] [seed]");return 2;}
    use_sh4_float_mode();static RulesTest t;Memory& m=t.m;
    if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 updates=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kProgress,sizeof(idas3::RaceProgress),"race progress"},{kLimit,16,"time limit"},{kElapsed,16,"race time"},{kTimes,44,"times"},{kShown,168,"car snapshot"},{kEnding,4,"race ending"},{kFlags,4,"result flags"},{kRecord,32,"versus record"}};
    t.scratch={{kChain,64,"cleanup chain"},{0x0cb53400,0x200,"cleanup chain"}};t.prepare();t.setup_original();
    const auto start=std::chrono::steady_clock::now();
    const auto same_events=[](const char* what,u64 i){const bool same=original_events==readable_events;if(!same){std::printf("MISMATCH in %s %llu, messages: original",what,(unsigned long long)i);for(u32 e:original_events)std::printf(" %u",e);std::printf("  readable");for(u32 e:readable_events)std::printf(" %u",e);std::puts("");}original_events.clear();readable_events.clear();return same;};
    try{
        for(u64 i=0;i<updates;++i){
            if(i%250==0)t.start_race();
            t.drive();const idas3::RaceProgress was=t.race();const u32 flags=m.r32(kFlags);
            if(!t.compare("race update",i,[&]{t.run_original();return 0;},[&]{t.run_readable();return 0;})||!same_events("race update",i))return 1;
            const auto& now=t.race();t.goals+=now.finished&&!was.finished;t.extensions+=now.next_extension>was.next_extension;t.timeouts+=now.time_up&&!was.time_up;t.wrong+=now.sign==1&&was.sign!=1;t.gave_up+=(m.r32(kFlags)&~flags&0x20000)!=0;
            if(i%16==0){                                    // the gap, asked for directly
                t.cpu.r[4]=kRace;t.cpu.call(0x0c06a420,kStack);const u32 original=t.cpu.fr[0];const u32 readable=as_bits(idas3::gap_in_metres(t.path(),now));
                if(now.mode!=1&&original!=readable){std::printf("MISMATCH in gap %llu: original %g readable %g\n",(unsigned long long)i,as_float(original),as_float(readable));return 1;}
            }
            auto& p=overlay<idas3::PlayerRecord>(m,kRecord);                       // and one versus result
            p={t.integer(0,1000),t.integer(0,1000),t.pick({t.integer(0,99),10,11,20,21,30,31,99}),t.integer(0,30),t.integer(0,99),t.integer(0,99),t.integer(0,99),t.integer(0,99)};if(t.chance(60))p.opponent_level=p.level+t.integer(-5,5);
            m.w32(0x0c31c99c,3);const bool won=t.chance(50);const u32 before=m.r32(kFlags);m.w32(kFlags,before&~0xc0000u);
            if(!t.compare("versus result",i,[&]{t.cpu.r[4]=won;t.cpu.call(0x0c16e020,kStack);return m.r32(kFlags)&0xc0000;},[&]{const auto c=idas3::record_result(p,won);const u32 f=(c.up?0x40000u:0)|(c.down?0x80000u:0);m.w32(kFlags,m.r32(kFlags)|f);readable_events.push_back(won?104:204);return f;})||!same_events("versus result",i))return 1;
            m.w32(kFlags,before);
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[240];std::snprintf(summary,sizeof summary,"%llu updates (%llu goals, %llu time extensions, %llu time-outs, %llu wrong-way signs, %llu times given up)",(unsigned long long)updates,(unsigned long long)t.goals,(unsigned long long)t.extensions,(unsigned long long)t.timeouts,(unsigned long long)t.wrong,(unsigned long long)t.gave_up);
    if(std::getenv("TRACE"))std::printf("last race: player %d.%03d segments, rival %d, goal %d\n",t.race().player.segments,int(t.race().player.along*1000),t.race().rival.segments,s32(m.r32(0x0c29e2c0+4*u32(t.race().course))));
    t.report(0x0c067a80,0x0c0683a0,summary,start);
    if(std::getenv("COVERAGE"))for(const auto& r:{std::pair<u32,u32>{0x0c0683a0,0x0c068c00},{0x0c069c40,0x0c069e40},{0x0c061460,0x0c061520},{0x0c061780,0x0c061b00},{0x0c096200,0x0c099440},{0x0c16e020,0x0c16e400}})for(u32 pc=r.first;pc<r.second;pc+=2)if(!t.covered.count(pc))std::printf("%08X\n",pc);
}
