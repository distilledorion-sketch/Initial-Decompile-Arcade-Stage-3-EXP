// needs: hardware/files.cpp
// Compares finding files and loading them with hardware/files.cpp. The disc is made up: which names exist follows from a number per test case.
//   hardware_files_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/files.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kContext=0x0d010000,kNodes=0x0d010100,kFinder=0x0d011000,kPath=0x0d011800,kFound=0x0d012000,kSize=0x0d012800,kQueue=0x0d013000,kJobs=0x0d014000,kErrors=0x0c2f4b48,kCurrent=0x0c2f4b40;
constexpr u32 kEntries=0x0c04cac0,kName=0x0c04cba0,kFolder=0x0c04c980,kWait=0x0c200b40,kFileSize=0x0c04cda0,kRead=0x0c04ccc0,kAllocate=0x0c021a60,kRelease=0x0c021aa0,kAllocate2=0x0c021e80,kRelease2=0x0c021ec0,kUnpack=0x0c04e220,
    kStop=0x0c030760,kPrepare=0x0c1e8810,kTransfer=0x0c200a60,kCopy=0x0c22688c,kInflate=0x0c21e580,kEnd=0x0c21e3c0,kExists=0x0c04c860,kSource=0x0c04ce00,kInflateBegin=0x0c21e420,kEnqueue=0x0c04e100,kHeader=0x0c8f0000;
u32 hash(u32 seed,const char* s){u32 h=seed;for(;*s;++s)h=(h^u8(*s))*16777619u;return h^h>>15;}
struct NewFile final:NewFileHelp{
    Memory& m;CallLog& calls;bool there=false,begun=false;u32 source=0,bytes=0,header=0,unpacked=0,buffer=0;NewFile(Memory& a,CallLog& c):m(a),calls(c){}
    bool exists(const char* p)override{calls.made(kExists,hash(1,p));return there;}u32 address(const char* p)override{calls.made(kSource,hash(1,p));return source;}u32 size(const char* p)override{calls.made(kFileSize,hash(1,p));return bytes;}
    u32 allocate(u32 n)override{calls.made(kAllocate,n,0);return buffer;}void release(u32 b)override{calls.made(kRelease,b);}
    bool packed_size(u32 from,u32& n)override{calls.made(kAllocate2,32,0);if(!header)return false;calls.made(kPrepare,header,32);calls.made(kTransfer,from,header,32,0);calls.made(kRelease2,header);n=unpacked;return true;}
    bool begin_unpacker(QueuedFile& f)override{calls.made(kInflateBegin);f.unpacker.rest[3]=0x0c04d5c0;f.unpacker.rest[4]=0x0c04d5e0;return begun;}void breakpoint()override{calls.made(kStop);}void enqueue(QueuedFile&)override{calls.made(kEnqueue);}
};
struct World final:Disc,LoadHelp,QueueHelp{
    Harness& t;Memory& m;CallLog& calls;u32 seed=0,steps=0,unpacks=0;bool second=false;explicit World(Harness& h,CallLog& c):t(h),m(h.m),calls(c){}
    char* text(u32 at){return reinterpret_cast<char*>(m.at(at,1));}
    // the disc
    bool find(const char*,FileEntry&)override{return false;}
    bool is_folder(const char* p)const{return hash(seed,p)%3!=0;}int count(const char* p)const{return int(hash(seed+1,p)%5);}
    const char* name(const char* p,int i)const{constexpr const char* names[10]={".","..","a","ab","abc","b","model","binary","x.bin","x.tbl"};return names[(hash(seed+2,p)+u32(i)*7)%10];}
    bool folder_exists(const char* p)override{calls.made(kFolder,hash(1,p));return is_folder(p);}int entries(const char* p)override{calls.made(kEntries,hash(1,p));return count(p);}
    void entry_name(char* out,const char* p,int i)override{calls.made(kName,hash(1,p),i);std::strcpy(out,name(p,i));}
    // loading at once
    u32 bytes(const char* p)const{const u32 h=hash(seed+3,p);return h%5==0?0:h%100000;}bool readable(const char* p)const{return hash(seed+4,p)%4!=0;}
    u32 room(u32 size)const{return (seed^size)%6==0?0:0x0c900000+((seed>>4)&0xffe0);}u32 opened(const char* p){return hash(seed+5+unpacks,p)%3==0?0:0x0c800000+unpacks*32;}u32 opened_size(const char* p)const{return hash(seed+6,p)%1000000;}
    void wait_for_board()override{calls.made(kWait);}
    static std::string absolute(const char* p){return p[0]=='/'?p:std::string("/")+p;}
    u32 size(const char* p)override{calls.made(kFileSize,hash(1,absolute(p).c_str()));return bytes(absolute(p).c_str());}bool read(u32 to,const char* p)override{calls.made(kRead,to,hash(1,absolute(p).c_str()));return readable(absolute(p).c_str());}
    u32 allocate(u32 size)override{calls.made(second?kAllocate2:kAllocate,size,0);return room(size);}void release(u32 b)override{calls.made(second?kRelease2:kRelease,b);}
    u32 unpack(const char* p,u32& size)override{++unpacks;calls.made(kUnpack,hash(1,p));size=opened_size(p);return opened(p);}
    void breakpoint()override{calls.made(kStop);}
    // loading in parts
    void read(u32 from,u32 to,u32 bytes_,u32 space)override{calls.made(kPrepare,to,space);calls.made(kTransfer,from,to,bytes_,0);}void copy(u32 from,u32 to,u32 bytes_)override{calls.made(kCopy,to,from,bytes_);}
    int inflate(QueuedFile& j){                        // takes some of what is there and says how it went
        const u32 h=hash(seed+7+steps++,"");auto& z=j.unpacker;const u32 taken=h%3==0?std::min<u32>(z.input_bytes,h%700+1):z.input_bytes;z.input+=taken;z.input_bytes-=taken;z.input_total+=taken;
        const u32 made=std::min<u32>(z.output_room,h>>8&2047);z.output+=made;z.output_room-=made;return h%23==0?1:h%29==0?-3:0;
    }
    bool ended()const{return hash(seed+8,"")%4!=0;}
    Unpacked unpack(QueuedFile& j)override{calls.made(kInflate);const int r=inflate(j);return r==1?Unpacked::End:r?Unpacked::Error:Unpacked::More;}
    bool end_unpacker(QueuedFile&)override{calls.made(kEnd);return ended();}
    QueuedFile* first()override{const u32 at=m.r32(kQueue+12);return at==m.r32(kQueue+8)?nullptr:&overlay<QueuedFile>(m,at);}
    QueuedFile* after(QueuedFile& j)override{const u32 at=j.next;return at==m.r32(kQueue+8)?nullptr:&overlay<QueuedFile>(m,at);}
    void remove(QueuedFile& j)override{if(j.previous&&j.next){m.w32(j.previous+4,j.next);m.w32(j.next,j.previous);}j.previous=j.next=0;m.w32(kQueue+4,m.r32(kQueue+4)-1);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_files_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kFinder,520,"finder"},{kFound,256,"found"},{kSize,4,"size"},{kErrors,4,"errors"},{kQueue,48,"queue"},{kJobs,8*104,"jobs"}};t.scratch={{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"},{kHeader,32,"header"},{0x0c99aaf4,2200,"the real queue"},{0x0c2f4b44,4,"queue is there"}};t.prepare();
    CallLog calls{t.cpu};World w(t,calls);auto& cpu=t.cpu;m.w32(kCurrent,kContext);
    // a replaced routine whose answer depends on its arguments
    NewFile fresh(m,calls);bool beginning=false;const auto answer=[&](u32 routine,std::function<void(Cpu&)> run){cpu.stubs.push_back({routine,0});cpu.watches.push_back({routine,std::move(run)});};
    const auto note=[&](u32 routine,std::vector<u32> arguments,u32 result){arguments.insert(arguments.begin(),routine);calls.original.push_back(arguments);calls.returns(routine,result);};
    answer(kFolder,[&](Cpu& c){const char* p=w.text(c.r[5]);note(kFolder,{hash(1,p)},w.is_folder(p));});answer(kEntries,[&](Cpu& c){const char* p=w.text(c.r[5]);note(kEntries,{hash(1,p)},u32(w.count(p)));});
    answer(kName,[&](Cpu& c){const char* p=w.text(c.r[6]);note(kName,{hash(1,p),c.r[7]},1);std::strcpy(w.text(c.r[5]),w.name(p,int(c.r[7])));});
    answer(kFileSize,[&](Cpu& c){const char* p=w.text(c.r[5]);note(kFileSize,{hash(1,p)},beginning?fresh.bytes:w.bytes(p));});answer(kRead,[&](Cpu& c){const char* p=w.text(c.r[6]);note(kRead,{c.r[5],hash(1,p)},w.readable(p));});
    for(u32 a:{kAllocate,kAllocate2})answer(a,[&,a](Cpu& c){note(a,{c.r[4],c.r[5]},beginning?(a==kAllocate?fresh.buffer:fresh.header):w.room(c.r[4]));});
    for(u32 a:{kExists,kSource})answer(a,[&,a](Cpu& c){note(a,{hash(1,w.text(c.r[5]))},a==kExists?fresh.there:fresh.source);});calls.replace({kInflateBegin,kEnqueue},0);cpu.watches.push_back({kTransfer,[&](Cpu& c){if(beginning)m.w32(c.r[5]+28,fresh.unpacked);}});
    answer(kUnpack,[&](Cpu& c){const char* p=w.text(c.r[4]);++w.unpacks;m.w32(c.r[5],w.opened_size(p));note(kUnpack,{hash(1,p)},w.opened(p));});
    answer(kInflate,[&](Cpu& c){note(kInflate,{},u32(w.inflate(overlay<QueuedFile>(m,c.r[4]-44))));});answer(kEnd,[&](Cpu&){note(kEnd,{},w.ended()?0:u32(-3));});
    calls.replace({kRelease,kRelease2},1);calls.replace(kWait,0,1);calls.replace(kStop,0);calls.replace(kPrepare,2);calls.replace(kTransfer,4);calls.replace(kCopy,3);calls.replace({0x0c055d60,0x0c1f82e0,0x0c226760},-1);
    // four drives, although the game has one
    const char* drive_names[4]={"driveA","drive","a","driveAB"};Mounted drives[4];int mounted=0;
    const auto mount=[&](int n){mounted=n;m.w32(kContext+8,kNodes+0x400);u32 before=kContext+8;for(int i=0;i<n;++i){const u32 node=kNodes+0x40*u32(i);m.w32(before+4,node);m.w8(node+16,u8('a'+i));std::strcpy(w.text(node+17),drive_names[i]);drives[i]={char('a'+i),drive_names[i]};before=node;}m.w32(before+4,kNodes+0x400);};
    auto& finder=overlay<FileFinder>(m,kFinder);auto& errors=overlay<u32>(m,kErrors);auto& queue=overlay<FileQueue>(m,kQueue);u32 buffer=0;u64 broken=0;
    const auto start=std::chrono::steady_clock::now();
    try{
        calls.allow(kCopy,true);cpu.r[4]=kQueue;cpu.call(0x0c04db20,kStack);calls.allow(kCopy,false);buffer=m.r32(kQueue+2092);
        for(u64 i=0;i<cases;++i){
            w.seed=t.rng();mount(t.integer(0,4));m.w32(kSize,t.rng());errors=t.rng()&0xfc;
            const auto word=[&]{constexpr const char* words[16]={"driveA","drive","a","model","*","?","b*","a?","*b*","binary","x.bin","x.*","*.nz","y.nz","driveAB",""};return std::string(words[t.integer(0,15)]);};
            std::string path=t.chance(85)?"/":"";for(int n=t.integer(0,4),k=0;k<n;++k)path+=(k?"/":"")+word();if(t.chance(10))path+="/";if(t.chance(20))path+=".nz";
            std::memset(m.at(kPath,1),0,256);std::strcpy(w.text(kPath),path.c_str());for(u32 at=0;at<520;at+=4)m.w32(kFinder+at,t.rng());std::strcpy(finder.folder,t.chance(50)?"/":("/"+word()).c_str());std::strcpy(finder.first_folder,"/first");
            const char* name=w.text(kPath);const bool none=t.chance(10);for(u32 at=0;at<256;at+=4)m.w32(kFound+at,0);
            const auto call=[&](u32 routine,u32 a,u32 b,u32 c=0){cpu.r[4]=a;cpu.r[5]=b;cpu.r[6]=c;w.steps=w.unpacks=0;return cpu.call(routine,kStack);};
            if(!path.empty()&&!t.compare("find drive",i,[&]{return call(0x0c04c500,kContext,kFound,kPath);},[&]{return u32(find_drive(drives,mounted,name,w.text(kFound)));}))return 1;
            if(!t.compare("full path",i,[&]{return call(0x0c04cf00,kFinder,kFound,none?0:kPath)*0;},[&]{full_path(finder,w.text(kFound),none?nullptr:name);return 0u;}))return 1;
            if(!t.compare("change folder",i,[&]{return call(0x0c04d040,kFinder,none?0:kPath);},[&]{return u32(change_folder(finder,none?nullptr:name,w));})||!calls.same("change folder",i))return 1;
            std::strcpy(w.text(kPath+256),word().c_str());
            if(!t.compare("name matches",i,[&]{return call(0x0c087ca0,kPath,kPath+256);},[&]{return u32(name_matches(name,w.text(kPath+256)));}))return 1;
            // Where the original writes in front of its buffer (see match_parts) it damages its own stack, and there is nothing to compare.
            char room[32+256];std::memset(room,1,32);room[32]=0;{FileFinder copy=finder;char all[256]="";full_path(copy,all,name);std::size_t n=std::strlen(all);copy.wants_folder=n&&all[n-1]=='/';if(copy.wants_folder)all[n-1]=0;match_parts(copy,all+1,room+32,w);calls.readable.clear();}
            if(std::memchr(room,0,32)){++broken;continue;}
            if(!t.compare("find matching",i,[&]{return call(0x0c04d340,kFinder,kFound,kPath);},[&]{return u32(find_matching(finder,w.text(kFound),name,w));})||!calls.same("find matching",i))return 1;
            if(path.size()>=3&&!t.compare("is packed",i,[&]{return call(0x0c04d960,0,kPath);},[&]{return u32(is_packed(name));}))return 1;
            if(path.size()>=3)for(int which=0;which<2;++which){
                w.second=which==1;auto* size=t.chance(80)?&overlay<u32>(m,kSize):nullptr;
                if(!t.compare(which?"second heap":"load file",i,[&]{return call(which?0x0c04e760:0x0c04e480,kPath,size?kSize:0);},[&]{w.unpacks=0;return which?load_to_second_heap(name,size,errors,w):load_file(name,size,errors,w);})||!calls.same("load file",i))return 1;
            }
            // a new file for the queue
            if(path.size()>=3){
                beginning=true;fresh.there=t.chance(85);fresh.begun=t.chance(85);fresh.source=t.rng();fresh.bytes=u32(t.pick({0,1,2,33,t.integer(0,1000000)}));fresh.header=t.chance(90)?kHeader:0;fresh.unpacked=u32(t.integer(0,3000000));fresh.buffer=t.chance(85)?0x0c900000+(t.rng()&0xfffe0):0;calls.returns(kInflateBegin,fresh.begun?0:u32(-4));
                for(u32 o=0;o<104;o+=4)m.w32(kJobs+o,t.rng());const bool ok=t.compare("begin file",i,[&]{return call(0x0c04d600,kJobs,kPath)*0;},[&]{begin_file(overlay<QueuedFile>(m,kJobs),name,fresh);return 0u;})&&calls.same("begin file",i);beginning=false;if(!ok)return 1;
            }
            // the queue
            w.second=false;const int jobs=t.chance(10)?0:t.integer(1,8);queue.kilobytes=t.pick({64,64,64,5,1,0});queue.jobs=0;m.w32(kQueue+12,m.r32(kQueue+8));m.w32(m.r32(kQueue+8),kQueue+8);
            for(int k=0;k<jobs;++k){
                const u32 at=kJobs+104*u32(k);auto& j=overlay<QueuedFile>(m,at);for(u32 o=0;o<104;o+=4)m.w32(at+o,t.rng());j.state=JobState::Loading;j.packed=t.chance(40);j.on_board=j.packed||t.chance(70);
                j.bytes=u32(t.pick({2,1024,8192,65536,65537,t.integer(2,300000)}));j.done=u32(t.integer(0,int(j.bytes)-1));j.buffer=j.packed&&t.chance(10)?0:0x0c900000+0x10000*u32(k)+u32(t.integer(0,99));
                j.unpacker.input_bytes=0;j.unpacker.output_room=u32(t.pick({0,1000,5000,1000000}));cpu.r[4]=kQueue;cpu.r[5]=at;calls.allow(kEnqueue,true);cpu.call(kEnqueue,kStack);calls.allow(kEnqueue,false);
            }
            if(!t.compare("queue",i,[&]{return call(0x0c04df80,kQueue,0)*0;},[&]{w.steps=0;update_files(queue,buffer,w);return 0u;})||!calls.same("queue",i))return 1;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu paths, files and updates of the queue, %llu searches that break the original",(unsigned long long)cases,(unsigned long long)broken);t.report(0x0c04c500,0x0c04e940,summary,start);
}
