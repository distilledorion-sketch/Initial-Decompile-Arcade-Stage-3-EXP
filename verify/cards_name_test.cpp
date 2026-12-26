// needs: cards/name_entry.cpp
// Compares entering the driver's name with cards/name_entry.cpp.
//   cards_name_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/name_entry.h"
using namespace verify;
namespace {
constexpr u32 kEntry=0x0d010000,kPlayer=0x0c31c99c,kWheel=0x0d011000,kPart=0x0d012000,kButtons=0x0c92ed00;
constexpr u32 kAxis=0x0c0d4340,kLatch=0x0c0d4300,kTurn=0x0c09c140,kSound=0x0c141f80,kLimit=0x0c09bbe0,kJump=0x0c09c0e0,kTime=0x0c134680,kEndless=0x0c09bc20;
struct Wheel final:idas3::LetterWheel,idas3::NameHelp{
    CallLog& calls;idas3::LetterPlace places[2]{};int turns=0,time=0;explicit Wheel(CallLog& c):calls(c){}
    idas3::LetterPlace turn()override{calls.made(kTurn,kWheel);return places[turns++&1];}
    void limit(int a,int b)override{calls.made(kLimit,kPart,a,b);}
    void endless(bool on)override{calls.made(kEndless,kPart,on);}
    void jump(int cell)override{calls.made(kJump,kWheel,cell);}
    int time_left()override{return time;}
    void sound(int n)override{calls.made(kSound,n,1);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_name_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kEntry,608,"name entry"},{kPlayer,1228,"player"}};t.prepare();CallLog calls{t.cpu};Wheel wheel(calls);
    calls.replace(kAxis,-1);calls.replace(kLatch,-1);calls.replace(kTurn,1);calls.replace(kSound,2);calls.replace(kLimit,3);calls.replace(kEndless,2);calls.replace(kJump,2);calls.replace(kTime,-1);
    int turns=0,latches[3]{};t.cpu.watches.push_back({kTurn,[&](Cpu& c){std::memcpy(m.at(c.r[2],4),&wheel.places[turns++&1],12);}});t.cpu.watches.push_back({kLatch,[&](Cpu& c){calls.returns(kLatch,u32(latches[c.r[5]&3]));}});
    auto& e=overlay<idas3::NameEntry>(m,kEntry);auto& p=overlay<idas3::PlayerData>(m,kPlayer);
    const auto text=[&](u32 a){return reinterpret_cast<const char*>(m.at(m.r32(a),1));};
    std::vector<const char*> letters;for(u32 i=0;i<=220;++i)letters.push_back(text(0x0c268d54+4*i));
    std::vector<idas3::ForbiddenName> forbidden;do forbidden.push_back({text(0x0c31bcc8+8*u32(forbidden.size())),""});while(*forbidden.back().name);for(u32 i=0;i+1<forbidden.size();++i)forbidden[i].instead=text(0x0c31bccc+8*i);
    const idas3::NameTables tables{reinterpret_cast<const idas3::NameKey*>(m.at(0x0c2690c8,4)),letters.data(),forbidden.data()};
    const auto code_of=[&](const char* two){int c=0;while(std::strncmp(letters[u32(c)],two,2))++c;return c;};
    u64 refused=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<608;++k)m.w8(kEntry+k,u8(t.rng()));p.flags=t.rng()&~idas3::kEro;m.w32(kEntry+464,kWheel);m.w32(kWheel+4,kPart);
        const auto cell=[&]{return t.chance(45)?t.pick({50,51,52,52,52,59,60,998,999}):t.integer(0,60);};
        e.keyboard=t.integer(0,2);e.count=t.integer(0,5);e.phase=t.integer(0,9);e.time_up=u8(t.chance(10));for(auto& l:e.letters){l.key=t.integer(0,182);if(l.key%61==59||l.key%61==60)l.key=3;l.code=t.chance(25)?220:t.integer(0,219);}
        if(t.chance(30)){const auto& f=forbidden[u32(t.integer(0,int(forbidden.size())-2))];e.count=0;for(const char* c=f.name;*c&&e.count<5;c+=2){const int code=code_of(c);e.letters[e.count++].code=code<=80&&t.chance(40)?code+81:code;}if(t.chance(20))e.letters[t.integer(0,4)].code=t.integer(0,219);}
        for(auto& q:wheel.places)q={t.real(-1,1),t.real(-1,1),cell()};e.place.cell=t.chance(50)?wheel.places[0].cell:cell();wheel.time=t.pick({0,1,500,900});calls.returns(kTime,u32(wheel.time));
        const idas3::NameButtons b{t.chance(60),t.chance(12),t.chance(20),t.chance(20)};const bool by_button=t.chance(50);latches[1]=b.accept&&!by_button;latches[2]=b.erase&&!by_button;m.w8(kButtons,u8((b.accept&&by_button?0x80:0)|(b.erase&&by_button?0x10:0)));m.w8(kButtons+64,u8((b.down?0x20:0)|(b.up?0x10:0)));
        turns=wheel.turns=0;const u32 flags=p.flags;
        if(!t.compare("name",i,[&]{t.cpu.r[4]=kEntry;return t.cpu.call(0x0c1279c0,kStack)*0;},[&]{idas3::enter_name(e,p,b,wheel,wheel,tables);return 0u;})||!calls.same("name",i))return 1;
        refused+=p.flags!=flags;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the name entry, %llu names refused",(unsigned long long)cases,(unsigned long long)refused);t.report(0x0c127900,0x0c1281e0,summary,start);
}
