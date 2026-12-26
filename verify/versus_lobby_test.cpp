// needs: versus/lobby.cpp versus/versus.cpp
// Compares the start of a game on a linked cabinet with versus/lobby.cpp.
//   versus_lobby_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../versus/lobby.h"
#include "../story/selection.h"
using namespace verify;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kPackets=0x0d021000,kPacketSize=0x400,kConfig=0x0d022200,kScreen=0x0d023000,kObject=0x0d024000,kTable=0x0d024400,kWait=0x0d025000;
constexpr u32 kBits=0x0c320038,kRest=0x0c380030,kJoin=0x0c164040,kMode=0x0c16db80;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_lobby_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPackets,3*kPacketSize,"messages"},{kBits,4,"switches"},{kScreen+452,16,"screen"},{kScreen+1660,4,"screen"},{kScreen+1732,8,"screen"},{kWait+436,4,"wait"}};
    t.scratch={{kScreen+64,4,"next screen"},{kScreen+448,4,"screen"},{kScreen+1740,4,"detail page"},{kWait+64,4,"next screen"},{kObject,64,"object"},{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+12,2);m.w32(kManager+20,kPairs);m.w32(kManager+24,kPairs+16);for(u32 k=0;k<3;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}m.w32(0x0c2f4b70,kConfig);m.w32(kConfig+12,0);
    calls.replace(0x0c160160,-1,1);calls.replace({0x0c169620,0x0c1341a0,0x0c0d43a0,0x0c1346a0,0x0c141f80,0x0c164320,kRest},-1);for(u32 r:{0x0c0d4300u,0x0c134680u,0x0c09c580u})calls.replace(r,-1);calls.replace(kJoin,0);
    // Changing the mode is one write here; the rest of what it tells the other cabinet is in versus_link_test
    calls.replace(kMode,-1);cpu.watches.push_back({kMode,[&](Cpu& c){m.w16(kPackets+2*kPacketSize+24+96,u16(c.r[4]));}});
    for(u32 at=0;at<96;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);}overlay<idas3::MenuScreenInMemory>(m,kScreen).common_methods=kTable;overlay<idas3::MenuScreenInMemory>(m,kWait).common_methods=kTable;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int own=t.integer(0,1);m.w32(kManager+16,u32(own));for(u32 k=0;k<3;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+k*kPacketSize+at,t.rng());
        auto& mine=overlay<idas3::CabinetState>(m,kPackets+2*kPacketSize+24);auto& theirs=overlay<idas3::CabinetState>(m,kPackets+u32(1-own)*kPacketSize+24);theirs.absent=0;for(auto* v:{&theirs.open_to_challenge,&theirs.wants_race})*v=u8(t.integer(0,1));theirs.mode=std::int16_t(t.pick({0,1,1,2,3,4,5,12,13,13,13,14,15}));theirs.cabinet=1-own;m.w32(kBits,t.rng());
        idas3::ModeFlags flags{overlay<u32>(m,kBits),mine,theirs,true};idas3::Cabinets c{own==0,mine,theirs,theirs};const bool time_up=t.chance(15);calls.returns(0x0c134680,time_up?0:u32(t.integer(1,900)));
        // both have just started
        mine.mode=std::int16_t(t.pick({1,1,1,2,3,4}));mine.drifted=t.chance(20);m.w32(kWait+436,u32(t.pick({0,3,9,10,11})));{auto& front=overlay<idas3::MenuScreenInMemory>(m,kWait);front.route=0;front.done_menu=7;front.other_menu=9;}
        if(!t.compare("lobby",i,[&]{cpu.r[4]=kWait;cpu.call(0x0c175ba0,kStack);const u32 to=m.r32(kWait+64);return to==0?0u:to==1?1u:to==(7u<<16|4)?2u:to==(9u<<16|4)?3u:99u;},[&]{return u32(idas3::update_lobby(overlay<idas3::LobbyWait>(m,kWait+436),c,flags,time_up));}))return 1;
        // the question whether to challenge
        const int step=t.integer(0,6),choice=t.integer(0,1);const bool confirmed=t.chance(30);m.w32(kScreen+452,u32(step));m.w32(kScreen+456,0);m.w32(kScreen+460,u32(t.integer(0,1)));m.w32(kScreen+464,u32(t.pick({0,1,2,13,14,15,16})));m.w32(kScreen+1660,u32(t.pick({0,1,2,3,4,5,38,39,40,41,179,180,181})));m.w32(kScreen+1732,u32(t.integer(0,1)));m.w32(kScreen+1736,u32(t.integer(0,1)));m.w32(kScreen+64,0);m.w32(kScreen+76,7);
        m.w8(0x0c92ed00,confirmed?0x80:0);calls.returns(0x0c09c580,u32(choice));calls.original.clear();
        if(!t.compare("challenge",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c16f640,kStack);const u32 to=m.r32(kScreen+64);return to==0?0u:to==32?4u:to==8?3u:to==(7u<<16|4)?2u:99u;},[&]{
            idas3::ChallengeScreen s{idas3::ChallengeStep(m.r32(kScreen+452)),m.r32(kScreen+460)!=0,s32(m.r32(kScreen+464)),m.r32(kScreen+1732)!=0,s32(m.r32(kScreen+1736)),s32(m.r32(kScreen+1660))};bool chosen=false;const auto r=idas3::update_challenge(s,choice,confirmed,time_up,theirs,flags,chosen);
            if(chosen)mine.mode=idas3::kDecided;if(r==idas3::ChallengeResult::JoinSession)calls.made(kJoin);
            m.w32(kScreen+452,u32(s.step));m.w32(kScreen+460,s.curtain);m.w32(kScreen+464,u32(s.curtain_time));m.w32(kScreen+1732,s.accepted);m.w32(kScreen+1736,u32(s.challenge));m.w32(kScreen+1660,u32(s.updates));return r==idas3::ChallengeResult::JoinSession?0u:u32(r);})||!calls.same("challenge",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu decisions of each kind",(unsigned long long)cases);t.report(0x0c16f640,0x0c16fa00,summary,start);
}
