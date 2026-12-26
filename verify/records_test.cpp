// needs: records/ranking.cpp records/password.cpp
// Compares entering times into the cabinet's rankings, and the record passwords, with records/.
//   records_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../records/password.h"
#include "../records/ranking.h"
#include <iterator>
using namespace verify;
namespace {
constexpr u32 kCabinet=0x0d100000,kEntry=0x0d010000,kSections=0x0d011000,kLetters=0x0d012000,kOutput=0x0d013000,kName=0x0d014000,kSave=0x0c0317c0;
struct Saves final:idas3::SaveRange{Memory& m;CallLog& calls;Saves(Memory& a,CallLog& c):m(a),calls(c){}void save(const void* first,std::size_t bytes)override{calls.made(kSave,kCabinet,u32(static_cast<const u8*>(first)-m.at(kCabinet,1)),u32(bytes));}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: records_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCabinet,0xf000,"rankings"},{kEntry,32,"new time"},{kLetters,64,"password"},{kOutput,44,"read password"}};t.prepare();CallLog calls{t.cpu};calls.replace(kSave,3);Saves saves(m,calls);
    const auto words=[&](u32 a){return reinterpret_cast<const std::uint32_t*>(m.at(a,4));};
    const idas3::PasswordTables tables{reinterpret_cast<const s32(*)[10]>(m.at(0x0c261648,4)),words(0x0c261698),words(0x0c261718),words(0x0c2618e8),words(0x0c261ce8),words(0x0c261818),words(0x0c261850),words(0x0c261798),words(0x0c2617d8),words(0x0c261888),words(0x0c2618b8)};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int course=t.integer(0,8),direction=t.integer(0,1),wet=t.integer(0,1),drivers=t.pick({3,12,100});
        const auto someone=[&](u32 at,int time){m.w32(at,u32(time));m.w32(at+4,u32(t.integer(0,drivers)));m.w32(at+8,u32(t.integer(0,34))<<26|u32(t.integer(0,1))<<16|u32(t.integer(0,255))<<8|1);m.w32(at+12,u32(t.integer(0,3)));for(u32 o=16;o<32;o+=4)m.w32(at+o,t.rng());};
        {   // a normal course time
            const u32 at=kCabinet+u32(course)*0x1720+u32(direction)*0xb90+u32(wet)*0x5c8+0x2ec;int time=t.integer(100,200);for(u32 k=0;k<10;++k){for(u32 o=0;o<16;o+=4)m.w32(kEntry+o,0);someone(kEntry,time);for(u32 o=0;o<16;o+=4)m.w32(at+16*k+o,m.r32(kEntry+o));time+=t.integer(0,9);}
            for(u32 k=0;k<35;++k)m.w32(at+160+16*k,u32(t.integer(90,300)));someone(kEntry,t.integer(80,time+20));for(u32 o=0;o<64;o+=4)m.w32(kSections+o,t.rng());
            if(t.chance(40)){const u32 k=u32(t.integer(0,9));for(u32 o=4;o<16;o+=4)m.w32(kEntry+o,m.r32(at+16*k+o)^(o==8?u32(t.integer(0,1))<<9:o==12?2u:0));}
            if(!t.compare("course time",i,[&]{auto& r=t.cpu.r;r[4]=kCabinet;r[5]=u32(course);r[6]=u32(direction);r[7]=u32(wet);m.w32(kStack-12,1);m.w32(kStack-8,kEntry);m.w32(kStack-4,kSections);t.cpu.call(0x0c032160,kStack-12);return 0u;},
                [&]{idas3::enter_time(overlay<idas3::CourseRecords>(m,at),overlay<idas3::TimeRecord>(m,kEntry),*reinterpret_cast<const s32(*)[4]>(m.at(kSections,4)),saves);return 0u;})||!calls.same("course time",i))return 1;
        }
        {   // an all-course attack
            const int card=t.integer(0,1);const u32 at=kCabinet+0xd028+u32(wet)*0xbc8+u32(card)*0x5e4;int time=t.integer(100,200);for(u32 k=0;k<10;++k){someone(at+32*k,time);time+=t.integer(0,9);}
            for(u32 k=0;k<35;++k)m.w32(at+320+32*k,u32(t.integer(90,300)));someone(kEntry,t.integer(80,time+20));if(t.chance(40)){const u32 k=u32(t.integer(0,9));for(u32 o=4;o<16;o+=4)m.w32(kEntry+o,m.r32(at+32*k+o));}
            if(!t.compare("attack",i,[&]{auto& r=t.cpu.r;r[4]=kCabinet;r[5]=u32(wet);r[6]=u32(card);r[7]=kEntry;m.w32(kStack-4,kSections);t.cpu.call(0x0c032400,kStack-4);return 0u;},
                [&]{idas3::enter_attack(overlay<idas3::AttackRecords>(m,at),overlay<idas3::AttackRecord>(m,kEntry),*reinterpret_cast<const s32(*)[16]>(m.at(kSections,4)),card!=0,saves);return 0u;})||!calls.same("attack",i))return 1;
        }
        const u32 driver=u32(t.chance(70)?u32(t.integer(0,1023)):t.rng());const bool damage=t.chance(30);
        {   // the 14 letters of a course time, made and read back
            idas3::TimePassword p{u32(course),u32(direction),u32(wet),tables.slowest[wet][course]-t.integer(0,900000),u32(t.integer(0,34)),u32(t.integer(0,1)),u32(t.integer(0,1)),{},driver};for(auto& n:p.name)n=u8(t.pick({0xca,55,0xdd,t.integer(0,255),t.integer(0,255)}));
            const u32 stack=kStack-48;const u32 f[8]={p.course,p.direction,p.wet,p.at_night,u32(p.time),p.car,p.manual,1};
            if(!t.compare("make password",i,[&]{for(u32 k=0;k<8;++k)m.w32(stack+4*k,f[k]);for(u32 k=0;k<5;++k)m.w8(stack+32+k,p.name[k]);m.w32(stack+40,p.driver);m.w32(stack+44,kLetters);t.cpu.call(0x0c0de100,stack);return 0u;},
                [&]{idas3::make_password(overlay<std::uint32_t[14]>(m,kLetters),p,tables);return 0u;}))return 1;
            if(damage)m.w32(kLetters+4*u32(t.integer(0,13)),u32(t.integer(0,11)));for(u32 k=0;k<5;++k)m.w8(kName+k,p.name[k]);
            if(!t.compare("read password",i,[&]{auto& r=t.cpu.r;r[4]=kOutput;r[5]=kLetters;r[6]=kName;r[7]=driver;return t.cpu.call(0x0c0de2c0,kStack);},
                [&]{idas3::TimePassword q{};std::copy(std::begin(p.name),std::end(p.name),q.name);q.driver=driver;const auto check=idas3::read_password(q,overlay<std::uint32_t[14]>(m,kLetters),tables);
                    const u32 g[7]={q.course,q.direction,q.wet,q.at_night,u32(q.time),q.car,q.manual};for(u32 k=0;k<7;++k)m.w32(kOutput+4*k,g[k]);m.w32(kOutput+40,q.driver);return u32(check);}))return 1;
        }
        {   // the 16 letters
            idas3::ScorePassword p{u32(t.integer(0,31)),u32(t.integer(0,31)),u32(t.chance(90)?u32(t.integer(0,0xffffff)):t.rng()),{},driver};for(auto& n:p.name)n=u8(t.pick({0xca,55,0xdd,t.integer(0,255),t.integer(0,255)}));
            const u32 stack=kStack-28;
            if(!t.compare("make long password",i,[&]{m.w32(stack,p.first);m.w32(stack+4,p.second);m.w32(stack+8,p.value);for(u32 k=0;k<5;++k)m.w8(stack+12+k,p.name[k]);m.w32(stack+20,p.driver);m.w32(stack+24,kLetters);t.cpu.call(0x0c0de6e0,stack);return 0u;},
                [&]{idas3::make_password(overlay<std::uint32_t[16]>(m,kLetters),p,tables);return 0u;}))return 1;
            if(damage)m.w32(kLetters+4*u32(t.integer(0,15)),u32(t.integer(0,11)));for(u32 k=0;k<5;++k)m.w8(kName+k,p.name[k]);
            if(!t.compare("read long password",i,[&]{auto& r=t.cpu.r;r[4]=kOutput;r[5]=kLetters;r[6]=kName;r[7]=driver;return t.cpu.call(0x0c0de860,kStack);},
                [&]{idas3::ScorePassword q{};std::copy(std::begin(p.name),std::end(p.name),q.name);q.driver=driver;const auto check=idas3::read_password(q,overlay<std::uint32_t[16]>(m,kLetters),tables);
                    m.w32(kOutput,q.first);m.w32(kOutput+4,q.second);m.w32(kOutput+8,q.value);m.w32(kOutput+20,q.driver);return u32(check);}))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu times entered and passwords made and read",(unsigned long long)cases);t.report(0x0c0ddce0,0x0c0de9a0,summary,start);
}
