// needs: loading/course.cpp scenery/course_view.cpp
// Compares the files of a course and the steps of loading them with loading/course.cpp, for all four classes of course.
//   loading_course_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../loading/course.h"
#include "../scenery/course_view.h"
using namespace verify;
namespace {
constexpr u32 kCourse=0x0d010000,kModel=0x0d011000,kTable=0x0d012000,kHeap=0x0d013000,kText=0x0d014000,kFrame=0x0d018000,kJob=0x0d01c000,kLinesAt=0x0d01d000,kPathAt=0x0d01d100,kRow=0x0d01d200,kPathTable=0x0d01d300,kRoot=0x0d01e000,
    kMake=0x0c057920,kShare=0x0c1f6f80,kGround=0x0c03a380,kGroundReady=0x0c03a860,kReady=0x0c0ff000,kFile=0x0c04e480,kInBackground=0x0c04d600,kDistances=0x0c099da0;
struct Kind{u32 step,step_at,done_at,models_at,name_at;bool three,early;};      // names: shapes, textures, path, road, line, line shapes, line textures, 128 bytes each
constexpr Kind kKind[4]={{0x0c03b120,116,120,108,124,false,true},{0x0c19b8c0,340,344,332,348,false,false},{0x0c03be80,124,128,108,129,true,true},{0x0c19c660,348,352,332,353,true,false}};
struct Loader final:idas3::CourseLoader{
    CallLog& calls;Memory& m;const Kind* kind=nullptr;bool background=true;std::function<bool(int)> ready;bool ground=false;Loader(CallLog& c,Memory& x):calls(c),m(x){}
    void text(CallLog::Call& c,const char* p){while(*p)c.push_back(u8(*p++));c.push_back(0);}
    void start_models(int n,const char* a,const char* b)override{CallLog::Call c{kMake,u32(background)};text(c,a);text(c,b);calls.readable.push_back(c);m.w32(kCourse+kind->models_at+4*u32(n),kModel+0x100*u32(n));}
    bool models_ready(int n)override{calls.made(kReady,kModel+0x100*u32(n)+32);return ready(n);}
    void share_textures_of(int n)override{calls.made(kShare,5000+n);m.w32(0x0c2f4b94,u32(5000+n));}
    void start_ground(const char* a,const char* b,const char* d)override{CallLog::Call c{kGround,kCourse,u32(background)};for(const char* s:{a,b,d})text(c,s);calls.readable.push_back(c);}
    bool ground_ready()override{calls.made(kGroundReady,kCourse);return ground;}
};
struct Files final:idas3::FileList{
    CallLog& calls;u32 how=kFile;explicit Files(CallLog& c):calls(c){}
    void file(const char* p)override{CallLog::Call c{how};while(*p)c.push_back(u8(*p++));c.push_back(0);calls.readable.push_back(c);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: loading_course_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCourse,0x500,"course"},{kRoot+96,4,"ground"},{0x0c2f4b94,4,"textures"}};
    t.scratch={{kHeap,0x1000,"new objects"},{kFrame,0x4000,"own workspace"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{0x0c92ea74,12,"last course"},{0x0c31ce38,4,"flags"},{kJob,0x100,"jobs"},{kLinesAt,0x100,"lines"},{kPathAt,0x100,"path"},{kRoot,0x60,"ground"},{kRoot+100,0x100,"ground"},{0x0c2eef6c,4,"current road"},{0x0c99a8d4,16,"current road"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;Loader loader{calls,m};Files files{calls};
    const auto text=[&](CallLog::Call& c,u32 a){while(m.r8(a))c.push_back(m.r8(a++));c.push_back(0);};
    // Models: note the names; the number of the new model follows from how many there are
    int next_model=0;u32 ready_bits=0;loader.ready=[&](int n){return ready_bits>>n&1;};
    calls.replace(kMake,-1);t.cpu.watches.push_back({kMake,[&](Cpu& c){CallLog::Call call{kMake,c.r[7]};text(call,c.r[5]);text(call,c.r[6]);original.push_back(call);++calls.seen[kMake];calls.returns(kMake,kModel+0x100*u32(next_model++));}});
    calls.replace(kReady,-1);t.cpu.watches.push_back({kReady,[&](Cpu& c){original.push_back({kReady,c.r[4]});calls.returns(kReady,ready_bits>>((c.r[4]-kModel)/0x100)&1);}});
    calls.replace(kShare,1);calls.replace(kGround,-1);t.cpu.watches.push_back({kGround,[&](Cpu& c){CallLog::Call call{kGround,c.r[4],m.r32(c.r[15])};for(int k=5;k<8;++k)text(call,c.r[k]);original.push_back(call);}});calls.replace(kGroundReady,1);
    calls.replace({0x0c021960,0x0c021ee0},-1,kHeap);calls.replace({0x0c055d60,0x0c03aa00,0x0c0224e0},-1);
    for(u32 k=0;k<8;++k){m.w32(kModel+0x100*k+32,kTable);m.w32(kModel+0x100*k+44,5000+k);}m.w32(kTable+8,0);m.w32(kTable+12,kReady);
    // Files by name
    for(u32 r:{kFile,kInBackground,0x0c09b0e0u}){calls.replace(r,-1,kHeap);t.cpu.watches.push_back({r,[&,r](Cpu& c){CallLog::Call call{r==0x0c09b0e0?kRow:r};text(call,c.r[r==kFile?4:5]);original.push_back(call);++calls.seen[r];}});}
    calls.replace(kDistances,1);calls.replace({0x0c046d60,0x0c095e80},-1,kHeap);
    const auto* race=reinterpret_cast<const idas3::CourseFileNames(*)[2]>(m.at(0x0c2eff40,4));const auto* film=reinterpret_cast<const idas3::CourseFileNames*>(m.at(0x0c23e6e3,1));
    const auto same=[&](const char* what,u64 i,const std::function<u32()>& o,const std::function<u32()>& r){return t.compare(what,i,o,r)&&calls.same(what,i);};
    // Which files a course gets: every constructor is stopped and its arguments are read
    constexpr u32 kClasses[]={0x0c19ea40,0x0c19f4c0,0x0c1a18c0,0x0c1a2160,0x0c19fde0,0x0c1a0a80,0x0c19d1a0,0x0c19ddc0,0x0c040ae0,0x0c1a4480,0x0c1a50a0,0x0c1a2b80,0x0c1a36e0,0x0c1a6180,0x0c1a6e40};
    for(u32 r:kClasses){calls.replace(r,-1,kHeap);t.cpu.watches.push_back({r,[&,r](Cpu& c){CallLog::Call call{1};for(int k=5;k<8;++k)text(call,c.r[k]);for(u32 k=0;k<4;++k)text(call,m.r32(c.r[15]+4*k));call.push_back(m.r32(c.r[15]+(r==0x0c040ae0?20:16)));original.push_back(call);}});}
    const auto start=std::chrono::steady_clock::now();
    try{
    for(u32 k=0;k<72;++k){const u32 model=k/4,wet=k>>1&1,direction=k&1;
        if(!same("files",k,[&]{m.w32(kStack-8,wet);m.w32(kStack-4,k%3==0);t.cpu.r[4]=kHeap;t.cpu.r[5]=model;t.cpu.r[6]=direction;t.cpu.r[7]=model&1;t.cpu.call(0x0c042700,kStack-8);return 0u;},[&]{
            const auto& n=idas3::files_of_course(race,film,int(model),wet);CallLog::Call c{1};for(const char* s:{n.shapes,n.textures,n.sky_shapes,n.sky_textures,n.path,n.road[direction],n.driving_line})loader.text(c,s);c.push_back(k%3==0);calls.readable.push_back(c);return 0u;}))return 1;}
    for(u64 i=0;i<cases;++i){
        const Kind& kind=kKind[t.integer(0,3)];loader.kind=&kind;const int course_model=t.integer(0,20),direction=t.integer(0,1);const auto& n=idas3::files_of_course(race,film,course_model,t.chance(50));
        // One update of loading in the background
        std::memset(m.at(kCourse,4),0,0x500);const u32 last=kind.three?8:6;const u32 step=u32(t.chance(3)?t.integer(int(last),20):t.integer(0,int(last)-1));m.w32(kCourse+kind.step_at,step);const bool done=t.chance(5);if(kind.three)m.w8(kCourse+kind.done_at,done);else m.w32(kCourse+kind.done_at,done);
        const char* names[7]={n.shapes,n.textures,n.path,n.road[direction],n.driving_line,n.sky_shapes,n.sky_textures};for(u32 k=0;k<7;++k)std::strcpy(reinterpret_cast<char*>(m.at(kCourse+kind.name_at+128*k,1)),names[k]);
        for(u32 k=0;k<step&&k<(kind.three?4u:2u);++k)m.w32(kCourse+kind.models_at+4*k,kModel+0x100*k);
        next_model=int(step);ready_bits=t.rng();loader.background=true;loader.ground=t.chance(50);calls.returns(kGroundReady,loader.ground);
        if(!same("step",i,[&]{t.cpu.r[4]=kCourse;return t.cpu.call(kind.step,kStack);},[&]{
            idas3::CourseLoading l{s32(step),done};const bool ready=idas3::continue_loading(l,n,direction,kind.three,loader);m.w32(kCourse+kind.step_at,u32(l.step));if(kind.three)m.w8(kCourse+kind.done_at,l.done);else m.w32(kCourse+kind.done_at,l.done);return u32(ready);}))return 1;
        // All at once, for a race
        next_model=0;loader.background=false;
        const auto put=[&](u32 at,const char* s){std::strcpy(reinterpret_cast<char*>(m.at(at,1)),s);return at;};
        const u32 a[4]={put(kText,n.shapes),put(kText+0x100,n.textures),put(kText+0x200,n.sky_shapes),put(kText+0x300,n.sky_textures)};
        if(!same("at once",i,[&]{m.w32(kStack-4,a[3]);t.cpu.r[4]=kCourse;t.cpu.r[5]=a[0];t.cpu.r[6]=a[1];t.cpu.r[7]=a[2];t.cpu.call(kind.early?kind.three?0x0c03b840:0x0c03ae60:kind.three?0x0c19c020:0x0c19b600,kStack-4);return 0u;},[&]{idas3::load_models_now(n,kind.three,loader);return 0u;}))return 1;
        // The files of the ground
        const bool background=t.chance(50);const u32 name=put(kText+0x400,n.path);files.how=background?kInBackground:kFile;
        const auto one=[&](u32 routine,u32 self){return [&,routine,self]{t.cpu.r[4]=self;t.cpu.r[5]=name;t.cpu.r[6]=background;t.cpu.call(routine,kStack);return 0u;};};
        if(!same("driving lines",i,one(0x0c046f40,kLinesAt),[&]{idas3::driving_line_files(n.path,files);return 0u;}))return 1;
        files.how=kRow;if(!same("path",i,one(0x0c0998e0,kPathAt),[&]{idas3::path_files(n.path,files);if(!background)calls.made(kDistances,kPathAt);return 0u;}))return 1;
        files.how=background?kInBackground:kFile;calls.allow(kGround,true);put(kText+0x500,n.road[direction]);
        if(!same("ground",i,[&]{m.w32(kStack-4,background);t.cpu.r[4]=kRoot;t.cpu.r[5]=name;t.cpu.r[6]=kText+0x500;t.cpu.r[7]=kText+0x100;t.cpu.call(kGround,kStack-4);return 0u;},[&]{idas3::ground_file(n,direction,files);if(!background)m.w8(kRoot+96,1);return 0u;}))return 1;
        calls.allow(kGround,false);
        // Is it all there?
        idas3::GroundFiles g{};const int missing=t.chance(50)?-1:t.integer(0,7);const auto there=[&](int k,u32 at){const bool yes=k!=missing&&t.chance(95);m.w32(kJob+32*u32(k)+16,yes?1:u32(t.pick({0,2,3})));m.w32(at,kJob+32*u32(k));return yes;};
        g.done=t.chance(10);g.lines_done=t.chance(20);g.path_done=t.chance(20);m.w32(kRoot+96,t.rng());m.w8(kRoot+96,g.done);m.w8(kLinesAt+28,g.lines_done);m.w8(kPathAt+33,g.path_done);
        g.mesh=there(0,kRoot+100);for(u32 k=0;k<4;++k)g.line[k]=there(1+int(k),kLinesAt+32+4*k);for(u32 k=0;k<3;++k)g.row[k]=there(5+int(k),kRow+0x40*k+28);
        for(u32 k=0;k<3;++k){m.w32(kPathAt+12+4*k,kRow+0x40*k);m.w32(kRow+0x40*k+20,kPathTable);}m.w32(kLinesAt+4,kPathTable+0x20);m.w32(kPathAt+8,kPathTable+0x40);m.w32(kRoot+28,kLinesAt);m.w32(kRoot+24,kPathAt);
        m.w16(kPathTable+8,u32(-20)&0xffff);m.w32(kPathTable+12,0x0c09b580);m.w16(kPathTable+0x28,u32(-4)&0xffff);m.w32(kPathTable+0x2c,0x0c047520);m.w16(kPathTable+0x48,u32(-8)&0xffff);m.w32(kPathTable+0x4c,0x0c09a300);
        calls.allow(kGroundReady,true);const bool measure=!g.done&&g.mesh&&(g.lines_done||(g.line[0]&&g.line[1]&&g.line[2]&&g.line[3]))&&!g.path_done&&g.row[0]&&g.row[1]&&g.row[2];
        if(!same("ready",i,[&]{t.cpu.r[4]=kRoot;return t.cpu.call(kGroundReady,kStack);},[&]{const bool ready=idas3::ground_is_ready(g);if(measure)calls.made(kDistances,kPathAt);m.w8(kRoot+96,g.done);return u32(ready);}))return 1;
        calls.allow(kGroundReady,false);
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"72 sets of files, %llu steps of loading",(unsigned long long)cases);t.report(0x0c03b120,0x0c03c5c0,summary,start);
}
