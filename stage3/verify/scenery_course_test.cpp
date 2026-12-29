// needs: scenery/course_view.cpp
// Compares which pieces of a course are drawn, in the picture and in the mirror, with scenery/course_view.cpp.
//   scenery_course_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/course_view.h"
using namespace verify;
namespace {
constexpr u32 kCourse=0x0d010000,kTable=0x0d011000,kPieces=0x0d011100,kPath=0x0d011200,kPathTable=0x0d011300,kTreeTable=0x0d011400,kTreeSets=0x0d012000,kFiles=0x0d014000,kLampFile=0x0d01e000,kCuts=0x0d01f000,kLamps=0x0d020000,kWork=0x0d021000,kSky=0x0d022000,kCrowOwner=0x0d022100,
    kPrepare=0x0c0ff000,kDraw=0x0c0ff100,kVisible=0x0c0ff200,kLength=0x0c0ff300,kTrees=0x0c0ff400,kPosition=0x0c0ff500,kTo=0x0c1fd060,kBy=0x0c1f6ac0,kTurnZ=0x0c1f6950,kTurnY=0x0c1f68a0,kScale=0x0c1f69d0,kSelect=0x0c05a8e0,kCrows=0x0c042520;
struct Class{u32 constructor,main,mirror,start,spectators,lamps,sky;};
constexpr Class kClass[15]={
    {0x0c19ea40,0x0c19eec0,0x0c19f180,0x0c19f2e0,1244,0,336},{0x0c19f4c0,0x0c19f7a0,0x0c19fac0,0x0c19fc60,1244,0,336},{0x0c1a18c0,0x0c1a1bc0,0x0c1a1e40,0x0c1a1fc0,1244,0,336},{0x0c1a2160,0x0c1a2480,0x0c1a2820,0x0c1a2a00,1244,1276,336},
    {0x0c19fde0,0x0c1a0480,0x0c1a08a0,0x0c1a09a0,1268,0,344},{0x0c1a0a80,0x0c1a1200,0x0c1a1660,0x0c1a17c0,1268,0,344},{0x0c19d1a0,0x0c19d860,0x0c19db20,0x0c19dc80,1268,0,344},{0x0c19ddc0,0x0c19e480,0x0c19e780,0x0c19e8e0,1268,0,344},
    {0x0c040ae0,0x0c041700,0x0c041980,0x0c041ae0,1072,1192,120},{0x0c1a4480,0x0c1a4b20,0x0c1a4e40,0x0c1a4f60,1268,0,344},{0x0c1a50a0,0x0c1a5aa0,0x0c1a5ec0,0x0c1a6020,1268,1384,344},
    {0x0c1a2b80,0x0c1a3240,0x0c1a3480,0x0c1a35a0,1276,0,344},{0x0c1a36e0,0x0c1a3e00,0x0c1a4100,0x0c1a4260,1276,0,344},{0x0c1a6180,0x0c1a6880,0x0c1a6ba0,0x0c1a6d20,1260,0,344},{0x0c1a6e40,0x0c1a75e0,0x0c1a7960,0x0c1a7b20,1260,0,344}};
constexpr int kSections[15]={9,9,8,8,30,30,30,30,29,29,29,30,30,30,30};
struct Output final:idas3::CourseOutput{
    CallLog& calls;std::function<bool(int)> visible;explicit Output(CallLog& c):calls(c){}
    void by(float x,float y,float z){calls.made(kBy,as_bits(x),as_bits(y),as_bits(z));}
    void piece(int n)override{calls.made(kDraw,n);}
    bool can_see(int n)override{calls.made(kVisible,n);return visible(n);}
    void stand_at(const idas3::Vec3& p,bool sunk)override{calls.made(kTo,as_bits(p.x),as_bits(p.y),as_bits(p.z));if(sunk)by(0,-0.03f,0);}
    void trees(int kind,const idas3::TreeRange* r,int first)override{calls.made(kTrees,kind,r?r->from:7,r?r->from_again:7,r?r->to:7,r?r->to_again:7,first<0?5:first);}
    void turning_piece(int n,int angle)override{by(1916.06006f,474.161987f,-1793.31006f);calls.made(kTurnZ,angle);calls.made(kTurnY,-618);piece(n);}
    void lone_tree(int n)override{by(354.23999f,481.459991f,828.400024f);calls.made(kTurnY,0xe16d);calls.made(kScale,as_bits(0.5f));piece(n);}
    void raised_piece(int n)override{by(0,0.05f,0);piece(n);}
    void crows()override{calls.made(kCrows,kCrowOwner);}
    void sky(int n)override{calls.made(kSelect,kSky,n);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_course_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCourse+76,4,"share of the section"},{kCourse+1388,4,"turning piece"},{kLamps,0xa00,"lamps"}};
    t.scratch={{kTreeSets,0x2000,"trees"},{kWork,0x1000,"factory"},{0x0c92ea74,12,"last course"},{0x0c31c8a0,0x1000,"settings"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;
    // Moving and turning things in the picture is replaced; what stands where is noted.
    for(u32 r:{kPrepare,0x0c1f6610u,0x0c1f65c0u,0x0c1fb360u,0x0c1fbd60u,0x0c1fc0a0u,0x0c1fc5a0u,0x0c1fbf80u,0x0c1f6af0u,0x0c1d7120u,kLength,kDraw,kVisible,kTo,kBy,kTurnZ,kTurnY,kScale,kSelect,kTrees,kPosition,0x0c055d60u,0x0c03aa00u,0x0c03cc20u})calls.replace(r,-1);
    calls.replace(kCrows,1);calls.returns(0x0c03aa00,0);calls.replace(0x0c021ee0,-1,kWork+0x800);for(const Class& c:kClass)calls.replace(c.constructor,0,kWork+0x900);calls.replace(0x0c03f440,0,kWork+0x900);
    const auto note=[&](u32 routine,std::function<std::vector<u32>(Cpu&)> what){t.cpu.watches.push_back({routine,[&original,&calls,routine,what](Cpu& c){std::vector<u32> call{routine};for(u32 v:what(c))call.push_back(v);original.push_back(call);++calls.seen[routine];}});};
    u32 blind=0;const auto visible=[&](int n){return (u32(n)*2654435761u^blind)>>16&1;};
    note(kDraw,[&](Cpu& c){return std::vector<u32>{c.r[5]};});note(kVisible,[&](Cpu& c){calls.returns(kVisible,visible(s32(c.r[5])));return std::vector<u32>{c.r[5]};});
    note(kTo,[&](Cpu& c){return std::vector<u32>{m.r32(c.r[4]),m.r32(c.r[4]+4),m.r32(c.r[4]+8)};});note(kBy,[&](Cpu& c){return std::vector<u32>{c.fr[4],c.fr[5],c.fr[6]};});
    note(kTurnZ,[&](Cpu& c){return std::vector<u32>{c.r[4]};});note(kTurnY,[&](Cpu& c){return std::vector<u32>{c.r[4]};});note(kScale,[&](Cpu& c){return std::vector<u32>{c.fr[4]};});note(kSelect,[&](Cpu& c){return std::vector<u32>{c.r[4],c.r[5]};});
    note(kTrees,[&](Cpu& c){const u32 a=c.r[4];return std::vector<u32>{(a-kTreeSets)/0x200,m.r32(a+144),m.r32(a+148),m.r32(a+152),m.r32(a+156),m.r32(a+164)};});
    idas3::Vec3 car{};t.cpu.watches.push_back({kPosition,[&](Cpu& c){for(u32 k=0;k<3;++k)m.wf(c.r[6]+4*k,(&car.x)[k]);}});
    m.w16(kTable+104,0);m.w32(kTable+108,kPrepare);m.w16(kPieces+8,0);m.w32(kPieces+12,kDraw);m.w16(kPieces+24,0);m.w32(kPieces+28,kVisible);m.w32(kPath,kPathTable);m.w16(kPathTable+32,0);m.w32(kPathTable+36,kLength);m.w16(kPathTable+40,0);m.w32(kPathTable+44,kPosition);
    m.w16(kTreeTable+32,0);m.w32(kTreeTable+36,kTrees);for(u32 i=0;i<6;++i)m.w32(kTreeSets+0x200*i,kTreeTable);
    Output out{calls};out.visible=visible;
    // Which class is created for which course
    try{for(int k=0;k<36;++k){const int course=k/4;const bool night=k&1,rain=k&2;
        if(!t.compare("models",u64(k),[&]{m.w32(kStack-8,rain);m.w32(kStack-4,0);m.w32(0x0c31ce38,0);t.cpu.r[4]=kWork;t.cpu.r[5]=u32(course*2+night);t.cpu.r[6]=0;t.cpu.r[7]=night;t.cpu.call(0x0c042700,kStack-8);return m.r32(0x0c31ce38);},[&]{
            const auto c=idas3::course_models(course,night,rain);calls.made(kClass[c.model].constructor);return c.snow_falls?0x04000000u:0u;})||!calls.same("models",u64(k)))return 1;}
    const auto start=std::chrono::steady_clock::now();std::vector<const idas3::Places*> spectators(40);
    for(u64 i=0;i<cases;++i){
        const int model=int(i%15),sections=kSections[model];const Class& c=kClass[model];
        idas3::CourseState s{static_cast<idas3::CourseModel>(model),t.chance(50),t.chance(50),t.chance(50),t.integer(0,sections-1)};blind=t.rng();
        std::memset(m.at(kCourse,4),0,0x600);auto& base=overlay<idas3::CourseInMemory>(m,kCourse);base.methods=kTable;base.model_methods=kPieces;base.line=kPath;base.other_direction=s.other_direction;base.night=s.night;base.rain=s.rain;base.section=s.section;m.w32(kCourse+c.sky,kSky);
        const auto fill=[&](u32 at,int most){m.w32(at,u32(t.integer(0,most)));for(u32 k=0;k<3u*u32(most);++k)m.wf(at+8+4*k,t.real(-900,900));};
        for(int k=0;k<sections;++k){const u32 at=kFiles+0x200*u32(k);const bool there=t.chance(80);if(there&&std::abs(k-s.section)%(sections-1)<2)fill(at,14);m.w32(kCourse+c.spectators+4*u32(k),there?at:0);spectators[u32(k)]=there?&overlay<idas3::Places>(m,at):nullptr;}
        const bool lamps=t.chance(80);if(lamps)fill(kLampFile,12);if(c.lamps)m.w32(kCourse+c.lamps,lamps?kLampFile:0);
        const bool has_trees=model>=4&&model!=8;if(has_trees)for(u32 k=0;k<6;++k)if(k<(model<11?4u:model<13?6u:2u))m.w32(kCourse+1252+4*k,kTreeSets+0x200*k);for(u32 k=0;k<6;++k){for(u32 o=144;o<160;o+=4)m.w32(kTreeSets+0x200*k+o,7);m.w32(kTreeSets+0x200*k+164,5);}
        const bool extra=t.chance(50);if(model>=13)m.w32(kCourse+1384,extra);if(model==0)m.w32(kCourse+1280,kCrowOwner);
        if(model==4||model==5)m.w32(kCourse+1388,u32(t.chance(50)?t.integer(0,65535):65535-t.pick({0,1,272,273})));
        const int length=t.integer(200,9000),line=model/2*3*(model<4)+s.other_direction;const idas3::CourseFiles f{spectators.data(),lamps?&overlay<idas3::Places>(m,kLampFile):nullptr,extra,s32(m.r32(0x0c29e254+4*u32(line))),s32(m.r32(0x0c29e2c0+4*u32(line))),length,t.chance(50)?t.integer(0,length):t.integer(-3,3)+(t.chance(50)?s32(m.r32(0x0c29e254+4*u32(line)))+length/4:s32(m.r32(0x0c29e2c0+4*u32(line)))-length/4)};
        base.view_point=f.point;calls.returns(kLength,u32(length));
        const auto run=[&](u32 routine){return [&,routine]{t.cpu.r[4]=kCourse;t.cpu.call(routine,kStack);return 0u;};};
        if(!t.compare("course",i,run(c.main),[&]{idas3::draw_course(s,f,overlay<s32>(m,kCourse+1388),out);return 0u;})||!calls.same("course",i))return 1;
        if(!t.compare("mirror",i,run(c.mirror),[&]{idas3::draw_course_in_mirror(s,f,out);return 0u;})||!calls.same("mirror",i))return 1;
        if(!t.compare("start and goal",i,run(c.start),[&]{idas3::draw_start_and_goal(s,f,out);return 0u;})||!calls.same("start and goal",i))return 1;
        // Where the car is
        const int cuts=t.integer(1,20);s32 at=0;for(int k=0;k<cuts;++k){at+=t.integer(k==0?0:1,length/cuts/2+1);m.w32(kCuts+4*u32(k),u32(at));}m.w32(kCuts+4*u32(cuts),t.chance(50)?0xffffffffu:0xfffffffeu);
        const bool no_cuts=t.chance(2);overlay<idas3::CourseInMemory>(m,kCourse).section_ends=no_cuts?0:kCuts;const int point=t.chance(50)?t.integer(-2,length):s32(m.r32(kCuts+4*u32(t.integer(0,cuts-1))))+t.integer(-1,1);base.point=point;
        idas3::SectionOfCourse where{};
        if(!t.compare("section",i,[&]{t.cpu.r[4]=kCourse;base.share_of_section=0;return t.cpu.call(0x0c03aa80,kStack);},[&]{where=idas3::section_at(point,no_cuts?nullptr:&overlay<s32>(m,kCuts),s.other_direction,length);base.share_of_section=where.percent;return u32(where.section);}))return 1;
        // Happogahara's lamps
        car={t.real(-300,300),t.real(-20,20),t.real(-300,300)};idas3::CourseLamp* lamp[10];for(u32 k=0;k<10;++k){lamp[k]=&overlay<idas3::CourseLamp>(m,kLamps+0x100*k);lamp[k]->on=t.chance(50);lamp[k]->position={t.real(-300,300),t.real(-20,20),t.real(-300,300)};m.w32(kCourse+0x404+4*k,kLamps+0x100*k);}
        if(!t.compare("two nearest lamps",i,run(0x0c041320),[&]{if(s.night)idas3::light_two_nearest(reinterpret_cast<idas3::CourseLamp* const(&)[10]>(lamp),car);return 0u;}))return 1;
    }
    for(const auto& c:calls.seen)if(c.second>200)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of 15 course models",(unsigned long long)cases);t.report(0x0c19ce00,0x0c1a7c00,summary,start);
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
}
