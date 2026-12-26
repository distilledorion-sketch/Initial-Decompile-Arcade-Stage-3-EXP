// needs: versus/versus.cpp
// Compares the order of the versus screens, the switches two cabinets show each other, and the rematch with versus/versus.cpp.
//   versus_screens_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../versus/versus.h"
#include "../story/rivals.h"
using namespace verify;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kCoordinator=0x0d020200,kPackets=0x0d021000,kPacketSize=0x400,kGame=0x0d022000,kChild=0x0d022100,kConfig=0x0d022200,kScreen=0x0d023000,kObject=0x0d024000,kTable=0x0d024400,kWaiting=0x0d025000,kParent=0x0d026000;
constexpr u32 kBits=0x0c320038,kRecord=0x0c31cb6c,kFlags=0x0c31ce38,kMode=0x0c31ce43;
constexpr u32 kSelect=0x0c380010,kLeave=0x0c380020,kRest=0x0c380030;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_screens_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPackets,2*kPacketSize,"messages"},{kBits,4,"switches"},{kRecord,32,"versus record"},{kFlags,4,"result flags"},{0x0c31c99c,36,"next race"},{0x0c31ce0c,4,"music"}};
    t.scratch={{kMode,1,"mode"},{kParent,0x100,"parent"},{kCoordinator,64,"session"},{0x0d080000,64,"exceptions"},{kScreen,0x400,"continue screen"},{kChild,64,"screen"},{kWaiting,0x200,"waiting screen"},{kObject,64,"object"},{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+12,2);m.w32(kManager+20,kPairs);m.w32(kManager+28,kCoordinator);m.w32(kCoordinator,kManager);
    for(u32 k=0;k<2;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}m.w32(0x0c2f4b70,kConfig);
    calls.replace(0x0c160160,-1,1);calls.replace({0x0c077900,0x0c16db80,0x0c055d60,0x0c1346c0,0x0c077c20,0x0c077bc0,0x0c142fc0,0x0c077980,kRest},-1);calls.replace(0x0c141ec0,-1,0);calls.replace(0x0c16d740,-1);
    calls.replace({0x0c04be00,0x0c04bf00,0x0c04bfe0,0x0c05a8e0,0x0c078680,0x0c078720,0x0c0d42c0,0x0c0d4300,0x0c0d43a0,0x0c111000,0x0c113ee0,0x0c1341a0,0x0c1341c0,0x0c134680,0x0c1346a0,0x0c141f80,0x0c156b00,0x0c156c40,0x0c164320,0x0c1791c0,0x0c179240,0x0c192920,0x0c1b39c0,0x0c1baf40,0x0c1bb460,0x0c1bb6e0,0x0c1d0880,0x0c1d7120,0x0c1f65c0,0x0c1f6610,0x0c1f69d0,0x0c1f6ac0,0x0c1fbd60,0x0c1fc2a0,0x0c1fc5a0,0x0c1fcc60,0x0c202b60,0x0c202b20,0x0c2029e0,0x0c0c5200,0x0c1458c0,0x0c17a5e0},-1);
    calls.replace(0x0c1f9e60,-1);calls.replace({0x0c059f80,0x0c15ff80,0x0c021960,0x0c138d80,0x0c05a0a0},-1,kObject);
    {const u32 context=cpu.call(0x0c221fc0,kStack),chain=0x0d080000;if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+16);}
    calls.replace(kSelect,2);calls.replace(kLeave,1);calls.replace(0x0c179f40,0);calls.replace(0x0c164040,0);
    const u32 table=kTable+0x100;m.w32(kGame+12,table);for(u32 at:{40u,48u,56u}){m.w32(table+at,0);m.w32(table+at+4,at==40?kLeave:at==48?kRest:kSelect);}m.w32(kGame+32,1);m.w32(kGame+36,2);m.w32(kGame+68,kChild);
    for(u32 at=0;at<96;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);}m.w32(kObject,kTable);m.w32(kObject+12,kTable);for(u32 at=92;at<124;at+=4)m.w32(kScreen+at,kObject);m.w32(kScreen+12,kTable);m.w32(kScreen+496,kObject);
    auto& bits=overlay<u32>(m,kBits);auto& record=overlay<idas3::PlayerRecord>(m,kRecord);
    const auto run=[&](u32 routine,u32 self){return [&cpu,routine,self]{cpu.r[4]=self;return cpu.call(routine,kStack);};};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int local=t.integer(0,1);m.w32(kManager+16,u32(local));m.w32(kManager+24,kPairs+8*u32(local));m.w32(kCoordinator+20,u32(local));for(u32 k=0;k<2;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+k*kPacketSize+at,t.rng());
        const auto block=[&](int k)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPackets+u32(k)*kPacketSize+24);};auto& theirs=block(1-local);auto& mine=block(local);theirs.absent=0;for(auto* v:{&theirs.open_to_challenge,&theirs.wants_race,&theirs.unknown_103,&theirs.taking_part})*v=u8(t.integer(0,1));theirs.mode=std::int16_t(t.integer(3,15));
        bits=t.rng();m.w32(kFlags,t.rng());record.second_run=t.integer(0,31);const bool linked=t.chance(80);calls.returns(0x0c160160,linked);idas3::ModeFlags flags{bits,mine,theirs,linked};
        const int flag=t.integer(0,17);
        if(!t.compare("switch",i,run(0x0c16d1e0,u32(flag)),[&]{return u32(flags.on(flag));}))return 1;
        if(!t.compare("switch on",i,[&]{run(0x0c16d440,u32(flag))();return 0u;},[&]{flags.set(flag);return 0u;}))return 1;
        const int second=t.integer(0,17);if(!t.compare("switch off",i,[&]{run(0x0c16d500,u32(second))();return 0u;},[&]{flags.clear(second);return 0u;}))return 1;
        if(!t.compare("challenge",i,run(0x0c16de80,0),[&]{return u32(idas3::challenge_accepted(flags,overlay<u32>(m,kFlags)));}))return 1;
        // the next screen
        const int setting=t.integer(0,7),now=t.pick({0,1,2,3,4,5,6,7,7,7,9,10,10,10,11,12});const bool may=t.chance(50);m.w32(kConfig+12,(t.rng()&~0xf20u)|u32(setting)<<8|(may?0x20u:0));const bool paid=t.chance(60);m.w8(kGame+92,paid);m.w32(kChild+16,u32(now));m.w8(kChild+28,1);calls.original.clear();
        if(!t.compare("limit",i,run(0x0c050160,kConfig),[&]{return u32(idas3::kStreakLimits[setting]);}))return 1;
        if(!t.compare("next screen",i,[&]{run(0x0c089140,kGame)();return 0u;},[&]{idas3::VersusGame g{flags,record,idas3::kStreakLimits[setting],may,paid};const auto next=idas3::next_versus_screen(idas3::VersusScreen(now),g);
            const bool in_order=(int(next)==now+1&&now!=7)||(now==10&&!paid);       // the original asks for "the one after this"
            if(next==idas3::VersusScreen::Leave)calls.made(kLeave,kGame);else calls.made(kSelect,kGame,in_order?-1:int(next));return 0u;})||!calls.same("next screen",i))return 1;
        // the loser waits for the winner
        m.w32(kScreen+128,5);m.w32(kScreen+500,0);calls.original.clear();
        if(!t.compare("rematch",i,[&]{run(0x0c179500,kScreen)();return m.r32(kScreen+128)==6?2u:u32(calls.original.size()/2);},[&]{const auto r=idas3::rematch(theirs,flags);if(r==idas3::Rematch::Race){calls.made(0x0c179f40);calls.made(0x0c164040);}return r==idas3::Rematch::OpponentGone?2u:u32(r);})||!calls.same("rematch",i))return 1;
        m.w32(kWaiting+120,0);m.w32(kWaiting+104,5);for(u32 at:{84u,88u,92u,116u})m.w32(kWaiting+at,kObject);if(!t.compare("loser waits",i,[&]{run(0x0c17a500,kWaiting)();return u32(m.r32(kWaiting+120)==3);},[&]{return u32(idas3::loser_may_leave(theirs));}))return 1;
        // the guest looks at the opponent
        const int updates=t.pick({0,178,179,180,181,1000});if(t.chance(50))theirs.step=idas3::step_name("CNFM");m.w32(kGame+104,kWaiting);m.w32(kWaiting+12,kTable);m.w32(kWaiting+40,1);m.w32(kGame+88,0);const u32 keep=m.r32(kGame+92);m.w32(kGame+92,u32(updates));t.scratch.push_back({kGame+88,8,"screen"});for(u32 at:{32u,264u,256u})m.w32(kWaiting+at,kObject);
        if(!t.compare("opponent ready",i,[&]{run(0x0c08a580,kGame)();return u32(m.r32(kWaiting+40)==3);},[&]{return u32(idas3::opponent_ready(theirs,updates));}))return 1;
        t.scratch.pop_back();m.w32(kGame+92,keep);
        {   // the race both agree on
            const bool host=t.chance(50);m.w32(kCoordinator+20,u32(host?local:1-local));for(u32 at=0;at<36;at+=4)m.w32(0x0c31c99c+at,u32(t.integer(0,8)));m.w32(0x0c31ce0c,u32(t.integer(0,14)));const u32 number=u32(t.integer(0,32767));calls.returns(0x0c1f9e60,number);
            idas3::Cabinets c{host,mine,theirs,host?mine:theirs};if(!t.compare("agree",i,[&]{run(0x0c08a8a0,kParent)();return 0u;},[&]{idas3::agree_on_race(c,overlay<idas3::RaceSetup>(m,0x0c31c99c),overlay<s32>(m,0x0c31ce0c),int(number%12));mine.step=idas3::step_name("CNFM");return 0u;}))return 1;
        }
        {   // waiting for someone to join
            const int players=t.integer(1,2),left=t.pick({0,0,1,300,599});const bool pressed=t.chance(20);m.w8(0x0c92ed00,pressed?0x80:0x10);m.w32(kCoordinator+36,u32(left));m.w32(kCoordinator+20,u32(local));m.w32(kCoordinator+24,players==2?3u:1u<<local);m.w32(kPackets+u32(local)*kPacketSize+12,u32(left));
            if(!t.compare("stop waiting",i,run(0x0c031320,kGame),[&]{return u32(idas3::stop_waiting(left,pressed,theirs,players));}))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu decisions of each kind",(unsigned long long)cases);t.report(0x0c089140,0x0c089500,summary,start);
}
