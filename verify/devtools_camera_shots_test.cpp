// needs: devtools/camera_shots.cpp camera/director.cpp camera/camera.cpp
// The camera tool's shots (which numbers each kind has, writing and reading them), its lists of cameras, and the files it writes.
//   devtools_camera_shots_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../devtools/camera_shots.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kPage=0x0d010000,kRowValues=0x0d010100,kNumbers=0x0d011000,kData=0x0d012000,kHeap=0x0d013000,kOut=0x0d014000,kList=0x0d020000,kCameras=0x0d021000,kNodes=0x0d030000,kTable=0x0d028000,kWrite=0x0c0ff000,kDelete=0x0c0ff100;
constexpr u32 kWhole=0x0c38771c,kReal=0x0c38780c,kAngle=0x0c387794;
Harness t;
struct Writer final:ShotWriter{int write(u32 camera,u32* out)override{const u32 at=kCameras+0x100*(camera-1);const int words=int(t.m.r32(at+0x80));for(int i=0;i<words;++i)out[i]=t.m.r32(at+0x84+4*u32(i));return words;}};
// The original's linked lists, made by the original.
void empty_list(u32 at){t.cpu.r[4]=at;t.cpu.call(0x0c0220a0,kStack);}
template<class F>void walk(u32 at,F&& f){int n=0;for(u32 node=t.m.r32(at+4);node!=t.m.r32(at);node=t.m.r32(node+4)){if(++n>100)throw Fault("endless list");f(node);}}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_camera_shots_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kData,27*12,"numbers"},{kOut,0x800,"file"}};t.scratch={{kHeap,172,"buffer"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    c.stubs={{0x0c021a60,kHeap},{0x0c021aa0,0},{kWrite,0},{kDelete,0},{0x0c021980,0}};
    c.watches.push_back({kWrite,[&](Cpu& r){const u32 at=r.r[4],n=m.r32(at+0x80);for(u32 i=0;i<n;++i)m.w32(r.r[5]+4*i,m.r32(at+0x84+4*i));m.w32(r.r[6],4*n);}});
    u32 next_node=kNodes;c.stubs.push_back({0x0c021960,0});c.watches.push_back({0x0c021960,[&](Cpu& r){for(auto& s:c.stubs)if(s.first==0x0c021960)s.second=next_node;(void)r;next_node+=0x80;}});
    auto& page=overlay<ShotPage>(m,kData);auto* out=&overlay<u32>(m,kOut);Writer writer;
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u32 kind=0;kind<20;++kind){                     // the two tables
            c.r[4]=kPage;c.r[5]=kind;const u32 fields=c.call(0x0c0bbc20,kStack);if(fields!=fields_of(kind)){std::printf("fields of kind %u: %X %X\n",kind,fields,fields_of(kind));return 1;}
            ++t.compared;
        }
        for(u32 i=0;i<27;++i){
            const u32 words=m.r32(0x0c25c614+24*i),type=m.r32(0x0c25c618+24*i);if(int(words)!=kNumbersOf[i]){std::printf("row %u has %u numbers\n",i,words);return 1;}
            m.w32(kRowValues+4*i,kNumbers+24*i);m.w32(kNumbers+24*i,words);m.w32(kNumbers+24*i+4,type==2?kReal:type==3?kAngle:kWhole);m.w32(kNumbers+24*i+8,kData+12*i);
        }
        m.w32(kPage+60,kRowValues);
        for(u32 k=0;k<14;++k){m.w32(kCameras+0x100*k,kTable);m.w32(kCameras+0x100*k+16,kTable);}
        m.w32(kTable+56,0);m.w32(kTable+60,kWrite);m.w32(kTable+8,0);m.w32(kTable+12,kDelete);
        EditedStretches l{};
        for(u64 i=0;i<cases;++i){
            for(u32 o=0;o<27*12;o+=4)m.w32(kData+o,t.rng());const u32 kind=u32(t.integer(0,15)),fields=t.chance(90)?fields_of(kind):t.rng()&0x7ffffff;m.w32(kPage+64,fields);
            if(!t.compare("write",i,[&]{c.r[4]=kPage;c.r[5]=kOut;c.call(0x0c0bbe40,kStack);return 0u;},[&]{const int n=write_shot(page,fields,out);if(kind<14&&fields==fields_of(kind)&&n!=shot_words(kind))throw Fault("length of a shot");return 0u;}))return 1;
            for(u32 o=0;o<172;o+=4)m.w32(kOut+o,t.rng());
            if(!t.compare("read",i,[&]{c.r[4]=kPage;c.r[5]=kOut;c.call(0x0c0bbf80,kStack);return 0u;},[&]{read_shot(page,fields,out);return 0u;}))return 1;
            // Lists. A camera is only its address; it can stand in the list once.
            if(i%12==0){
                l=EditedStretches{};l.on=-1;l.film=t.chance(40);next_node=kNodes;for(u32 o=0;o<0x180;o+=4)m.w32(kList+o,0);empty_list(kList+8);empty_list(kList+312);m.w32(kList,l.film?0x0c386ddc:0x0c386e6c);
                for(u32 k=0;k<14;++k){m.w32(kCameras+0x100*k+4,0);m.w32(kCameras+0x100*k+8,0);const int words=t.integer(1,20);m.w32(kCameras+0x100*k+0x80,u32(words));for(int w=0;w<words;++w)m.w32(kCameras+0x100*k+0x84+4*u32(w),t.rng());}
            }
            const int count=int(l.list.cameras.size());u32 camera=0;for(u32 k=0;k<14;++k){bool used=false;for(u32 x:l.list.cameras)used|=x==k+1;if(!used)camera=k+1;}
            const u32 at=camera?kCameras+0x100*(camera-1):0;int op=t.integer(0,9);if(!count)op=t.pick({0,1,5});if(count>10||(count&&!camera))op=9;
            static constexpr u32 kAdd[2]={0x0c0ac440,0x0c0ad480},kFront[2]={0x0c0ac5e0,0x0c0ad620},kInsert[2]={0x0c0ac780,0x0c0ad7c0},kRemove[2]={0x0c0ac960,0x0c0ad9a0};bool lost=false;
            c.r[4]=kList;
            if(op<=0){c.r[5]=at;c.call(kAdd[l.film],kStack);add_camera(l,camera);}
            else if(op<=1){c.r[5]=at;c.call(kFront[l.film],kStack);add_in_front(l,camera);}
            else if(op<=6){const int place=t.integer(-1,count);c.r[5]=u32(place);c.r[6]=at;c.call(kInsert[l.film],kStack);insert_after(l,place,camera);}
            else if(count){const int place=t.integer(0,count-1);lost=l.on==place&&place!=l.list.current;c.r[5]=u32(place);c.call(kRemove[l.film],kStack);remove_camera(l,place);}
            ++t.compared;
            // The same lists?
            std::vector<u32> cameras,nodes;walk(kList+8,[&](u32 node){cameras.push_back((node-4-kCameras)/0x100+1);});walk(kList+312,[&](u32 node){nodes.push_back(node);});
            const u32 active=m.r32(kList+4),on=m.r32(kList+348);int on_place=-1;for(std::size_t k=0;k<nodes.size();++k)if(nodes[k]==on)on_place=int(k);
            bool same=cameras==l.list.cameras&&nodes.size()==l.stretches.size()&&int(m.r32(kList+300))==int(cameras.size())&&int(m.r32(kList+304))==l.list.current&&active==(l.list.active?kCameras+0x100*(l.list.active-1):0)&&(lost||on_place==l.on);
            if(!l.film)for(std::size_t k=0;same&&k<nodes.size();++k)same=m.r32(nodes[k]+20)==as_bits(l.stretches[k].end)&&m.r32(nodes[k]+24)==as_bits(l.stretches[k].start);
            if(!same){std::printf("lists differ after operation %d in case %llu: %zu cameras, readable %zu; current %d, readable %d; on %d, readable %d\n",op,(unsigned long long)i,cameras.size(),l.list.cameras.size(),int(m.r32(kList+304)),l.list.current,on_place,l.on);return 1;}
            if(lost){l.on=nodes.empty()?-1:0;m.w32(kList+348,nodes.empty()?0:nodes[0]);}
            for(int place=cameras.empty()?0:-1;place<=count+1;++place){c.r[4]=kList;c.r[5]=u32(place);const u32 a=c.call(0x0c0a9220,kStack);const u32 b=camera_at(l.list,place);if(a!=(b?kCameras+0x100*(b-1):0)){std::puts("camera_at");return 1;}}
            // The files. A film's cues have times instead of stretches.
            for(std::size_t k=0;k<nodes.size();++k){
                if(!l.film){const float end=t.real(0,1),begin=t.real(0,1);m.wf(nodes[k]+20,end);m.wf(nodes[k]+24,begin);l.stretches[k]={end,begin};}
                else for(u32 o=20;o<68;o+=4)if(o!=56)m.w32(nodes[k]+o,t.rng());
            }
            if(!t.compare("file",i,[&]{c.r[4]=kList;c.r[5]=kOut;return c.call(l.film?0x0c0adac0:0x0c0acb20,kStack)-kOut;},[&]{
                if(!l.film)return u32(write_camera_file(l,writer,out))*4;
                EditedStretches shots=l;shots.stretches.assign(l.list.cameras.size(),Stretch{0,0});u32 end=kOut+u32(write_camera_file(shots,writer,out))*4-8*u32(cameras.size());for(u32 node:nodes){FilmCue cue;std::memcpy(&cue,m.at(node+20,4),28);std::memcpy(&cue.from,m.at(node+48,4),8);std::memcpy(&cue.to,m.at(node+60,4),8);cue=as_saved(cue);std::memcpy(m.at(end,4),&cue,44);end+=44;}
                return end-kOut;}))return 1;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu shots, changes of a list and files",(unsigned long long)cases);t.report(0x0c0a9000,0x0c0bc000,summary,start);
}
