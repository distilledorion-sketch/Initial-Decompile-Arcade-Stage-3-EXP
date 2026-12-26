// needs: sequence/lists.cpp
// The lists of parts as they lie in memory: parts are put in, taken out and closed at random, and every byte of the list and its parts is compared.
//   sequence_lists_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sequence/lists.h"
using namespace verify;
using namespace idas3;
namespace {constexpr u32 kOwner=0x0d010000,kList=kOwner+32,kParts=0x0d011000,kTable=0x0d012000,kClose=0x0c0ff200,kCellTable=0x0c380994;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_lists_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kOwner,0x60,"owner"},{kParts,0x200,"parts"}};t.prepare();
    CallLog calls{c};calls.replace(kClose,1);m.w32(kTable+32,0);m.w32(kTable+36,kClose);
    const ObjectMemory memory{m.ram.data(),kRamBase};
    struct Methods final:PartMethods{CallLog& calls;explicit Methods(CallLog& l):calls(l){}void close(Address<Part> p)override{calls.made(kClose,p.at);}} methods{calls};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%40==0){                                        // an empty list, and eight parts that are in none
            for(u32 a=0;a<0x60;a+=4)m.w32(kOwner+a,t.rng());for(u32 a=0;a<0x200;a+=4)m.w32(kParts+a,t.rng());
            m.w32(kList,kList+16);m.w32(kList+4,kList+16);m.w32(kList+16,kList);m.w32(kList+20,kList);m.w32(kList+36,kList+16);
            for(u32 k=0;k<8;++k){const u32 p=kParts+0x40*k;m.w32(p,0);m.w32(p+4,0);m.w32(p+8,t.chance(90)?kPartMark:0x43454c4c);m.w32(p+12,kTable);}
        }
        const u32 p=kParts+0x40*u32(t.integer(0,7));const bool in=m.r32(p+4)!=0;int what=t.integer(0,7);if(in&&what<2)what=2;if(!in&&what==2)what=1;
        if(t.chance(10))m.w32(kList+36,m.r32(kList+4));     // sometimes the first one is on
        if(!in&&t.chance(10)){                              // half in a list: only one neighbour. Taking it out must touch neither
            m.w32(p+(t.chance(50)?0:4),kList);
            if(!t.compare("take out half",i,[&]{c.r[4]=kList;c.r[5]=p;c.call(0x0c023440,kStack);return 0u;},[&]{(void)overlay<Part>(m,p);take_out(overlay<PartsInMemory>(m,kList),{p},memory);return 0u;}))return 1;
        }
        bool same;
        if(what==0)same=t.compare("put in first",i,[&]{c.r[4]=kList;c.r[5]=p;c.call(0x0c023380,kStack);return u32(c.r[0]!=0);},[&]{(void)overlay<Part>(m,p);return u32(add_first(overlay<PartsInMemory>(m,kList),{p},memory));});
        else if(what==1)same=t.compare("put in last",i,[&]{c.r[4]=kList;c.r[5]=p;c.call(0x0c0233e0,kStack);return 0u;},[&]{(void)overlay<Part>(m,p);add_last(overlay<PartsInMemory>(m,kList),{p},memory);return 0u;});
        else if(what==2)same=t.compare("take out",i,[&]{c.r[4]=kList;c.r[5]=p;c.call(0x0c023440,kStack);return 0u;},[&]{(void)overlay<Part>(m,p);take_out(overlay<PartsInMemory>(m,kList),{p},memory);return 0u;});
        else if(what==3){
            same=t.compare("ask to end",i,[&]{c.r[4]=kOwner;c.call(0x0c075ca0,kStack);return 0u;},[&]{ask_to_end(overlay<PartWithParts>(m,kOwner));return 0u;});
            same=same&&t.compare("nothing behind",i,[&]{c.r[4]=kOwner;c.r[5]=p;c.call(0x0c075dc0,kStack);return c.r[0]&0xff;},[&]{return u32(nothing_behind(overlay<PartWithParts>(m,kOwner),overlay<Part>(m,p)));});
        }
        else if(what==6||what==7){                          // the same for lists of anything, on the same memory
            const Address<Member> at{p};const u32 before=m.r32(kList+4);u32 routine;bool any=in;
            if(in)routine=0x0c0223c0;else routine=what==6?0x0c022360:before!=kList+16&&t.chance(50)?0x0c0223a0:0x0c022380;
            same=t.compare("any list",i,[&]{c.r[4]=kList;c.r[5]=routine==0x0c0223a0?before:p;c.r[6]=p;c.call(routine,kStack);return c.r[0];},[&]{
                Member& x=overlay<Member>(m,p);
                if(any)detach(x,memory);
                else if(routine==0x0c022360)put_first(overlay<ListInMemory>(m,kList),at,memory);
                else if(routine==0x0c0223a0)put_behind({before},at,memory);
                else put_last(overlay<ListInMemory>(m,kList),at,memory);
                return p;});
            if(any&&m.r32(kList+36)==p)m.w32(kList+36,m.r32(kList+4));                  // nobody's turn may be that of a part that is gone
        }
        else if(what==4)same=t.compare("close all",i,[&]{c.r[4]=kOwner;c.call(0x0c075a60,kStack);return 0u;},[&]{close_all(overlay<PartWithParts>(m,kOwner),memory,methods);return 0u;})&&calls.same("close all",i);
        else same=t.compare("take apart",i,[&]{c.r[4]=p;c.r[5]=0;c.call(0x0c0236e0,kStack);return 0u;},[&]{reset_part(overlay<Part>(m,p),kCellTable);return 0u;});
        m.w32(p+12,kTable);
        if(!same)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu changes to lists",(unsigned long long)cases);t.report(0x0c022360,0x0c075e00,summary,start);
}
