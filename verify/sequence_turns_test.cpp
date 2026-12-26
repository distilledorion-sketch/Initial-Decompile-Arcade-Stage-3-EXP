// needs: sequence/turns.cpp
// How the parts of a list take turns: random lists, parts that finish by themselves, and changes from outside.
//   sequence_turns_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sequence/turns.h"
using namespace verify;
using namespace idas3;
namespace {constexpr u32 kMode=0x0d010000,kList=kMode+32,kParts=0x0d011000,kTable=0x0d012000,kOpen=0x0c0ff000,kStep=0x0c0ff100,kClose=0x0c0ff200;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_turns_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);t.prepare();
    CallLog calls{c};calls.replace({kOpen,kStep,kClose},1);bool finishes=false;c.watches.push_back({kStep,[&](Cpu& r){if(finishes)m.w32(r.r[4]+20,m.r32(r.r[4]+20)|1);}});
    for(auto e:{std::pair<u32,u32>{16,kOpen},{24,kStep},{32,kClose}}){m.w32(kTable+e.first,0);m.w32(kTable+e.first+4,e.second);}
    struct Part final:SequencePart{CallLog* calls;bool* finishes;u32 at;void open()override{calls->made(kOpen,at);}void step()override{calls->made(kStep,at);if(*finishes)state|=kFinished;}void close()override{calls->made(kClose,at);}};
    Part parts[8];PartList l{};for(u32 k=0;k<8;++k){parts[k].calls=&calls;parts[k].finishes=&finishes;parts[k].at=kParts+0x40*k;}
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%50==0){
            const int count=t.integer(1,8);l.parts.clear();for(u32 k=0;k<u32(count);++k){Part& p=parts[k];p.number=t.integer(0,9);p.state=0;l.parts.push_back(&p);m.w32(p.at+4,int(k)+1<count?p.at+0x40:kList);m.w32(p.at+12,kTable);m.w32(p.at+16,u32(p.number));m.w32(p.at+20,0);}
            l.on=t.chance(5)?-1:t.integer(0,count-1);m.w32(kList,kList);m.w32(kList+4,kParts);m.w32(kList+36,l.on<0?kList:parts[l.on].at);
        }
        finishes=t.chance(15);const int what=t.integer(0,9),number=t.integer(-2,11);
        if(what<7){c.r[4]=what<4?kList:kMode;c.call(what<4?0x0c023480:0x0c075d60,kStack);take_turn(l);}
        else if(what==7){c.r[4]=kList;c.r[5]=u32(number);c.call(0x0c023500,kStack);change_part(l,number);}
        else if(l.on>=0){c.r[4]=kMode;c.r[5]=u32(number);c.call(0x0c0759c0,kStack);change_part_or_go_on(l,number);}
        ++t.compared;bool same=calls.same("turn",i)&&m.r32(kList+36)==(l.on<0?kList:parts[l.on].at);for(SequencePart* p:l.parts)same=same&&m.r32(static_cast<Part*>(p)->at+20)==p->state;
        if(!same){std::printf("the lists differ in case %llu\n",(unsigned long long)i);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu turns and changes",(unsigned long long)cases);t.report(0x0c023480,0x0c075e00,summary,start);
}
