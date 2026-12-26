// needs: sequence/starts.cpp
// Opens every screen in the table of sequence/starts.cpp with the original's routine and compares clock, sounds, tune, cursor and what it tells the other cabinet.
//   sequence_starts_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../sequence/starts.h"
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kClock=0x0c31ce34,kSetup=0x0c31c99c,kPair=0x0d300000,kPacket=0x0d301000,kMenuSettings=0x0d302000;
constexpr u32 kSounds=0x0c1416a0,kTune=0x0c141ec0,kList=0x0c1b3800,kDial=0x0c09c200;
struct Seen {int clock,sounds,tune,choices,first;idas3::Cursor cursor;u32 tells;};
bool letters(u32 v){for(int k=0;k<4;++k,v>>=8){const u32 c=v&255;if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')))return false;}return true;}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_starts_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};
    // where each routine ends: the next one in the program begins there
    static constexpr u32 kEnds[]={0x0c12cb80,0x0c12e4a0,0x0c1249a0,0x0c12a820,0x0c170c40,0x0c127920,0x0c102b80,0x0c104e40,0x0c107a60,0x0c109fa0,0x0c10e760,0x0c10ec60,0x0c125e20,0x0c114ee0,0x0c1320c0,0x0c090040,0x0c0f04e0,0x0c095780,
        0x0c07bd60,0x0c137c40,0x0c07c2e0,0x0c18b760,0x0c059ba0,0x0c07f340,0x0c1307e0,0x0c080ce0,0x0c081f40,0x0c184240,0x0c186c00,0x0c182e20,0x0c182840,0x0c182c00,0x0c18a480,0x0c188ee0,0x0c189cc0,
        0x0c16f640,0x0c172880,0x0c1767a0,0x0c030e80,0x0c089bc0,0x0c08a040,0x0c08a580,0x0c13a880,0x0c08ad00,0x0c08b500,0x0c08c420,0x0c17a500,0x0c1791c0,0x0c08cb20};
    if(sizeof kEnds/sizeof *kEnds!=std::size_t(idas3::kScreenStartCount)){std::puts("one end for every screen, please");return 2;}
    for(u32 r:{0x0c134760u,0x0c1347a0u,0x0c133aa0u,0x0c22b2e0u,0x0c0ddaa0u,0x0c0dda80u,0x0c134580u,0x0c133b40u,0x0c133ae0u,0x0c1f69d0u})stage.real.push_back({r,r+32});
    for(int k=0;k<idas3::kScreenStartCount;++k)stage.replace_calls(idas3::kScreenStarts[k].original,kEnds[k]);
    Seen seen{};
    std::vector<u32> stubs;for(const auto& s:t.cpu.stubs)stubs.push_back(s.first);
    for(u32 s:stubs)t.cpu.watches.push_back({s,[&,s](Cpu& c){
        if(s==kSounds)seen.sounds=s32(c.r[4]);if(s==kTune)seen.tune=s32(c.r[4]);if(s==kList){seen.cursor=idas3::Cursor::List;seen.choices=s32(c.r[5]);seen.first=s32(c.r[6]);}
        if(s==kDial){seen.cursor=idas3::Cursor::Dial;seen.choices=s32(c.r[5]);seen.first=s32(c.r[6]);}if(letters(c.r[5]))seen.tells=c.r[5];}});
    const auto returns=[&](u32 routine,u32 value){for(auto& s:t.cpu.stubs)if(s.first==routine)s.second=value;};
    returns(0x0c161b00,kPair);returns(0x0c161b20,kPair);returns(0x0c04fcc0,kMenuSettings);m.w32(kPair,kPacket);m.w32(kPair+4,0);
    {const u32 second=t.cpu.call(0x0c1926a0,kStack);for(int k=0;k<idas3::kScreenStartCount;++k)if(idas3::kScreenStarts[k].second!=60&&u32(idas3::kScreenStarts[k].second)!=second){std::printf("a second in a menu is %u updates\n",second);return 1;}}
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int k=int(i%u64(idas3::kScreenStartCount));const idas3::ScreenStart& s=idas3::kScreenStarts[k];
        for(u32 o=0;o<8000;o+=4)m.w32(kSelf+o,kObject);
        if(s.original==0x0c178360)m.w8(kSelf+516,1);          // this one opens only if it has been closed
        // what the player has chosen so far, and the test menu
        m.w32(kSetup,u32(t.integer(0,3)));m.w32(kSetup+4,u32(t.integer(0,8)));m.w32(kSetup+8,u32(t.integer(0,1)));m.w32(kSetup+12,u32(t.integer(0,1)));m.w32(kSetup+16,u32(t.integer(0,34)));m.w32(kSetup+20,u32(t.integer(0,7)));m.w32(kSetup+24,u32(t.integer(0,30)));
        m.w32(kSetup+40,u32(t.integer(0,6)));for(u32 k2=0;k2<8;++k2)m.w32(0x0c31cdd4+4*k2,u32(t.integer(0,15)));m.w32(0x0c31ce18+16,u32(t.integer(2,9)));m.w8(0x0c31ca34,0);for(u32 k2=0;k2<4;++k2)m.w32(0x0c31ce50+4*k2,u32(t.integer(0,1)));
        m.w32(kMenuSettings+12,t.chance(20)?0x40u:0u);m.w32(0x0c31ce38,0);
        const int before=t.integer(5000,9000);m.w32(kClock,u32(before));seen={before,-1,-1,0,0,idas3::Cursor::None,0};
        m.journal.clear();m.journalling=true;stage.calls.allow(s.original,true);t.cpu.r[4]=kSelf;for(int r=5;r<8;++r)t.cpu.r[r]=kObject;t.cpu.call(s.original,kStack);stage.calls.allow(s.original,false);m.journalling=false;seen.clock=s32(m.r32(kClock));m.undo();
        ++t.compared;const auto differs=[&](const char* what,int original,int readable){if(original==readable)return false;std::printf("MISMATCH in %s, %s: original %d, readable %d\n",s.name,what,original,readable);return true;};
        const auto depends=[](int v,int from,int to){return v>=from&&v<=to;};
        bool bad=s.clock==idas3::kDepends?!depends(seen.clock,239,1679):differs("clock",seen.clock,s.clock?s.clock:before);
        bad|=differs("sounds",seen.sounds,s.sounds)|differs("tune",seen.tune,s.tune)|differs("cursor",int(seen.cursor),int(s.cursor));
        bad|=s.choices==idas3::kDepends?!depends(seen.choices,1,10):differs("choices",seen.choices,s.choices);bad|=s.first==idas3::kDepends?!depends(seen.first,0,8):differs("first",seen.first,s.first);
        bad|=differs("letters",int(seen.tells),s.tells?int(idas3::step_name({s.tells[0],s.tells[1],s.tells[2],s.tells[3],0})):0);
        if(bad){std::printf("%s: clock %d sounds %d tune %d cursor %d of %d, %08X\n",s.name,seen.clock,seen.sounds,seen.tune,seen.first,seen.choices,seen.tells);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu screens opened, %d kinds",(unsigned long long)cases,idas3::kScreenStartCount);t.report(0x0c020000,0x0c1c0000,summary,start);
}
