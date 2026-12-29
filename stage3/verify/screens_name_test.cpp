// needs: story/selection_name.cpp
// Compares typing a name with story/selection_name.cpp. The movement of the cursor is not run: the test decides which key it is on.
//   screens_name_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/selection_name.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d100000,kView=0x0d102000,kSound=0x0c141f80,kMove=0x0c09c140,kPlace=0x0c09c0e0,kFlags=0x0c31ce38,kClock=0x0c31ce34,kBanned=0x0c31bcc8,kLetters=0x0c268d54;
struct Output final:idas3::MenuOutput{CallLog& calls;explicit Output(CallLog& c):calls(c){}void sound(int s)override{calls.made(kSound,s);}};
struct Words final:idas3::NameWords{Memory& m;explicit Words(Memory& a):m(a){}
    const char* text(u32 a){return reinterpret_cast<const char*>(m.at(a,1));}
    const char* letter(int l)override{return text(m.r32(kLetters+4*u32(l)));}const char* banned(int i)override{return text(m.r32(kBanned+8*u32(i)));}const char* instead(int i)override{return text(m.r32(kBanned+4+8*u32(i)));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_name_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen+460,4,"key"},{kScreen+472,4,"done"},{kScreen+480,52,"letters"},{kScreen+588,4,"phase"},{kScreen+600,8,"page, time"},{kFlags,4,"flags"}};t.scratch={{kScreen+452,8,"cursor"},{0x0c2fc494,12,"pedals"}};t.prepare();CallLog calls{t.cpu};
    calls.replace(kSound,1);calls.replace({kMove,kPlace,0x0c09bbe0,0x0c09bc20},-1);u32 cursor=0;t.cpu.watches.push_back({kMove,[&](Cpu& c){m.w32(c.r[2],0);m.w32(c.r[2]+4,0);m.w32(c.r[2]+8,cursor);}});t.cpu.watches.push_back({kPlace,[&](Cpu& c){cursor=c.r[5];}});
    Output out{calls};Words words{m};const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};const auto* keys=reinterpret_cast<const idas3::KeyLetter*>(m.at(0x0c2690c8,4));u64 presses=0,replaced=0,sega=0;int banned=0;while(*words.banned(banned))++banned;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=444;o<608;o+=4)m.w32(kScreen+o,0);auto& screen=overlay<idas3::NameScreenInMemory>(m,kScreen);screen.view=kView;screen.phase=1;screen.page=t.pick({2,2,0,1});m.w32(kFlags,t.rng()&~0x10000u);m.w32(kClock,1000);word(0x0c9015e8)=128;
        idas3::NameEntry n{screen.letters,screen.count,screen.page,screen.key,screen.done,screen.phase,screen.out_of_time};
        // sometimes a name from the list is already there, half of it in hiragana
        if(t.chance(40)){const char* rude=words.banned(t.integer(0,banned-1));for(;*rude&&n.count<5;rude+=2){int letter=0;while(letter<=220&&std::strncmp(words.letter(letter),rude,2))++letter;if(letter>220)break;n.letters[n.count++]={letter+(letter<=80&&t.chance(50)?81:0),t.integer(0,49)};}if(t.chance(10)&&n.count<5)n.letters[n.count++]={220,50};}
        for(int k=0;k<40;++k){
            const u32 key=u32(t.chance(80)?t.integer(0,49):t.pick({50,50,50,51,52,59,60,998,999}));const bool accept=t.chance(70),erase=t.chance(8);if(t.chance(2))m.w32(kClock,0);
            if(n.count>=5&&key<50&&t.chance(80))continue;
            if(n.page==2&&(key==59||key==60))continue;                      // no such keys on the Latin page
            m.w8(0x0c92ed00,u8((accept?0x80:0)|(erase?0x10:0)));m.w8(0x0c92ed40,0);
            overlay<idas3::NameScreenInMemory>(m,kScreen);
            if(!t.compare("name",i*100+u64(k),[&]{cursor=key;t.cpu.r[4]=kScreen;t.cpu.call(0x0c1279c0,kStack);return 0u;},[&]{idas3::update_name_entry(n,{int(key),accept,erase},m.r32(kClock)==0,keys,words,overlay<std::uint32_t>(m,kFlags),out);return 0u;})||!calls.same("name",i*100+u64(k)))return 1;
            ++presses;if(n.done){replaced+=(m.r32(kFlags)&0x10000)!=0;sega+=n.letters[0].key==180;break;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("replaced %llu names, filled in %llu\n",(unsigned long long)replaced,(unsigned long long)sega);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu names, %llu updates",(unsigned long long)cases,(unsigned long long)presses);t.report(0x0c127920,0x0c1281e0,summary,start);
}
