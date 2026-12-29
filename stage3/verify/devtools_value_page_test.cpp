// needs: devtools/value_page.cpp
// The page of numbers of the camera tool: input for hundreds of updates, with the original's own rows and numbers behind it, and their limits and steps.
//   devtools_value_page_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../devtools/value_page.h"
using namespace verify;
namespace {
constexpr u32 kPage=0x0d010000,kRows=0x0d011000,kNumbers=0x0d012000,kValues=0x0d013000,kKeys=0x0c92ece0;
constexpr u32 kRowMethods=0x0c38abd4,kMethods[3]={0x0c38780c,0x0c38771c,0x0c387794};              // iMenuNode; iMValueF, iMValueI, iMValueU
constexpr u32 kLimits[3]={0x0c0d9200,0x0c0d98c0,0x0c0d9560},kRaise[3]={0x0c0d92a0,0x0c0d9960,0x0c0d9600},kLower[3]={0x0c0d92e0,0x0c0d99a0,0x0c0d9640};
Harness t;
int kind_of(u32 at){const u32 m=t.m.r32(at+4);return m==kMethods[0]?0:m==kMethods[1]?1:2;}
template<class T>idas3::Numbers<T>& numbers(u32 at){return overlay<idas3::Numbers<T>>(t.m,at);}
template<class F>void with(u32 at,F&& f){const u32 v=t.m.r32(at+8);switch(kind_of(at)){case 0:f(numbers<float>(at),&overlay<float>(t.m,v));break;case 1:f(numbers<s32>(at),&overlay<s32>(t.m,v));break;default:f(numbers<u32>(at),&overlay<u32>(t.m,v));}}
struct Steps final:idas3::ValueSteps{
    void step(const idas3::ValueRow& row,int by)override{if(row.numbers)with(row.numbers,[&](auto& n,auto* v){if(by>0)idas3::raise_number(n,v,row.part);else idas3::lower_number(n,v,row.part);});}
};
u32 some_number(int kind){return kind==0?as_bits(t.chance(20)?0.f:t.real(-3,3)):kind==1?u32(t.integer(-20,20)):t.chance(10)?t.rng():u32(t.integer(0,40));}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_value_page_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kPage,52,"page"},{kRows,12*48,"rows"},{kNumbers,12*24,"limits"},{kValues,12*16,"numbers"}};t.prepare();
    auto& page=overlay<idas3::ValuePage>(m,kPage);idas3::ValueRow* rows[12];for(u32 i=0;i<12;++i)rows[i]=&overlay<idas3::ValueRow>(m,kRows+48*i);Steps steps;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%60==0){                                        // a new page
            const int count=t.integer(1,12);for(u32 o=0;o<52;o+=4)m.w32(kPage+o,t.rng());page.row=t.integer(0,count-1);page.rows=count;page.held=t.integer(0,40);
            m.w32(kPage,kPage+0x100);m.w32(kPage+4,kRows);
            for(int k=0;k<count;++k){
                const u32 row=kRows+48*u32(k),n=kNumbers+24*u32(k),v=kValues+16*u32(k);auto& r=*rows[k];const int kind=t.integer(0,2);
                for(u32 o=0;o<48;o+=4)m.w32(row+o,t.rng());m.w32(row+4,k+1<count?row+48:kPage+0x100);r.methods=kRowMethods;r.parts=t.integer(1,3);r.part=t.integer(0,r.parts-1);r.numbers=t.chance(10)?0:n;r.command=t.integer(0,13);
                m.w32(n,u32(t.chance(90)?r.parts:t.integer(1,3)));m.w32(n+4,kMethods[kind]);m.w32(n+8,v);for(u32 o=0;o<16;o+=4)m.w32(v+o,some_number(kind));
                const u32 step=kind==0?as_bits(t.real(0,1)):u32(t.integer(1,5));u32 upper=some_number(kind),lower=some_number(kind);
                if(!t.compare("limits",i,[&]{auto& c=t.cpu;c.r[4]=n;if(kind==0){c.fr[4]=step;c.fr[5]=upper;c.fr[6]=lower;}else{c.r[5]=step;c.r[6]=upper;c.r[7]=lower;}c.call(kLimits[kind],kStack);return 0u;},[&]{
                    if(kind==0)idas3::set_limits(numbers<float>(n),&overlay<float>(m,v),as_float(step),as_float(upper),as_float(lower));else if(kind==1)idas3::set_limits(numbers<s32>(n),&overlay<s32>(m,v),s32(step),s32(upper),s32(lower));
                    else idas3::set_limits(numbers<u32>(n),&overlay<u32>(m,v),step,upper,lower);return 0u;}))return 1;
                for(int which=0;which<4;++which)for(bool up:{true,false})if(!t.compare("step",i,[&]{t.cpu.r[4]=n;t.cpu.r[5]=u32(which);t.cpu.call((up?kRaise:kLower)[kind],kStack);return 0u;},[&]{
                    with(n,[&](auto& a,auto* b){if(up)idas3::raise_number(a,b,which);else idas3::lower_number(a,b,which);});return 0u;}))return 1;
            }
        }
        // Keys are held for a while, so that they repeat.
        static idas3::Desk d{};if(t.chance(4)||i%60==0){d.first.held=d.second.held=0;for(int n=t.integer(0,2);n>0;--n)(t.chance(75)?d.first:d.second).held|=u16(1<<t.integer(0,7));}
        d.first.pressed=t.chance(8)?u16(1<<t.integer(0,15)):0;d.second.pressed=t.chance(4)?u16(1<<t.integer(0,7)):0;if(t.chance(3))d.first.pressed=u16(t.rng());
        m.w16(kKeys,d.first.held);m.w16(kKeys+32,d.first.pressed);m.w16(kKeys+64,d.second.held);m.w16(kKeys+96,d.second.pressed);
        if(!t.compare("page",i,[&]{t.cpu.r[4]=kPage;t.cpu.call(0x0c14e920,kStack);return 0u;},[&]{idas3::update_value_page(page,rows,d,steps);return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of a page of numbers",(unsigned long long)cases);t.report(0x0c14e080,0x0c14ec00,summary,start);
}
