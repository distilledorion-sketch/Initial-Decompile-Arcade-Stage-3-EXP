// needs: hardware/network.cpp
// Compares how the cabinets find each other on the link board, and the exchange once per update, with hardware/network.cpp. The board itself is replaced.
//   hardware_network_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/network.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kLink=0x0cb0b2f0,kRing=0x0c379ca0,kIdentity=0x0c379cac,kWords=0x0c984434,kMessages=0x0cb0b400,kRound=0x0cb0b2e0,kHeader=0x0cb0b300,kOut=0x0d010000,kLinked=0x0caaa9a0,kRole=0x0c31ff1c,kEnabled=0x0c379c94;
constexpr u32 kHold=0x0c1e8a60,kSetRole=0x0c1e8bc0,kStride=0x0c1e8ae0,kSetIdentity=0x0c1e8b40,kStatus=0x0c1e8a40,kAcknowledge=0x0c1e8a20,kReadWords=0x0c1e89a0,kExchange=0x0c1e9280,kSend=0x0c1e8880,kReceive=0x0c1e8940,
    kSeal=0x0c15fbe0,kEmpty=0x0c15fc40,kAccept=0x0c15fcc0,kPresent=0x0c1e9440,kGreet=0x0c15f5c0,kText=0x0c1faae0,kPlatform=0x0c160180;
struct Board final:LinkBoard,BoardCopy,LinkPoll{
    Memory& m;CallLog& calls;u32 word=0;bool still=false;Board(Memory& a,CallLog& c):m(a),calls(c){}
    bool present()override{return true;}void hold(bool s)override{calls.made(kHold,s);}void set_role(int r)override{calls.made(kSetRole,r);}void set_stride(int b)override{calls.made(kStride,b);}
    void set_identity(u32 p,u32 v)override{calls.made(kSetIdentity,p,v);}u32 status()override{calls.made(kStatus);return word;}void read_acknowledge()override{calls.made(kAcknowledge);}
    void read_identity(u8 (&w)[16])override{calls.made(kReadWords,kBoardIdentity,kWords,8);std::memcpy(w,m.at(kWords,4),16);}void exchange()override{calls.made(kExchange);}FirstWords& message(int place)override{return overlay<FirstWords>(m,kMessages+u32(place)*m.r32(kRing));}
    void send(u32 to,int n)override{calls.made(kSend,to,kMessages,n);}void receive(u32 from,int place,int n)override{calls.made(kReceive,from,kMessages+u32(place)*m.r32(kRing),n);}
    std::uint16_t receive_counter()override{calls.made(kReceive,0,kHeader,16);return m.r16(kHeader+6);}
    void seal()override{calls.made(kSeal);}bool stands_still()override{calls.made(kExchange);return still;}void empty_outgoing()override{calls.made(kEmpty);}void accept()override{calls.made(kAccept);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_network_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kLink,16,"link"},{kRing,12,"ring"},{kIdentity,8,"identity"},{kMessages,8,"own message"},{kRound,8,"round"}};t.scratch={{kOut,4,"phase"},{0x0cb0b2e8,8,"pointers"},{0x0c2f4b84,4,"phase"},{0x0c31ff20,4,"platform"}};t.prepare();
    CallLog calls{t.cpu};auto& cpu=t.cpu;Board board(m,calls);calls.replace({kHold,kSetRole,kStride},1);calls.replace(kSetIdentity,2);calls.replace({kStatus,kAcknowledge,kExchange,kSeal,kEmpty,kAccept},0);calls.replace({kReadWords,kSend,kReceive},3);
    auto& link=overlay<LinkState>(m,kLink);auto& ring=overlay<Ring>(m,kRing);auto& identity=overlay<RingIdentity>(m,kIdentity);auto& round=overlay<RoundCounter>(m,kRound);
    // one whole attempt, for the decision at its end: every routine below it is replaced
    calls.replace({kPresent,kGreet,kText,0x0c15ff80,0x0c15ff20,0x0c1fa9e0,0x0c15fea0,kPlatform},-1);const auto run=[&](u32 routine,u32 a,u32 b=0,u32 c=0,u32 d=0){cpu.r[4]=a;cpu.r[5]=b;cpu.r[6]=c;cpu.r[7]=d;cpu.r[9]=0;return cpu.call(routine,kStack);};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 at=0;at<16;at+=4)m.w32(kLink+at,t.rng()%7==0?0:t.rng());for(u32 at=0;at<20;at+=4)m.w32(kRing+at,t.rng());for(u32 at=0;at<16;at+=4)m.w32(kWords+at,t.rng());
        link.phase=LinkPhase(t.integer(0,3));link.updates=t.pick({0,1,2,3,4,5,118,119,120,121,-1});link.program=t.chance(50)?kProgram:t.rng();ring.stride=t.pick({3232,2048,768});ring.cabinets=t.integer(1,8);ring.own=t.integer(0,ring.cabinets-1);
        board.word=t.pick({0u,0x7fffu,0x8000u,0x8003u,0x0201u,0x0200u,0x0302u,u32(t.rng()&0xffff),u32(t.rng()&0x7fff)});calls.returns(kStatus,board.word);
        for(int place=0;place<=8;++place){auto& w=board.message(place);w.program=t.chance(70)?link.program:t.rng();w.version=t.chance(70)?link.version:t.rng();}
        const int role=t.integer(0,1),bytes=t.integer(1,4000),cabinet=t.integer(0,ring.cabinets-1);const u32 program=t.rng(),version=t.rng();
        if(!t.compare("begin",i,[&]{run(0x0c1e8ca0,u32(role),u32(bytes),program,version);m.w32(kRing,(u32(bytes)+31)&0xffe0);return 0u;},[&]{begin_link(link,ring,board,role,bytes,program,version);return 0u;})||!calls.same("begin",i))return 1;
        link.phase=LinkPhase(t.integer(0,3));link.updates=t.pick({0,1,2,3,4,5,118,119,120,121,-1});ring.stride=t.pick({3232,2048,768});for(int place=1;place<=8;++place){auto& w=board.message(place);w.program=t.chance(80)?link.program:t.rng();w.version=t.chance(80)?link.version:t.rng();}
        if(!t.compare("update",i,[&]{return run(0x0c1e8d20,kOut);},[&]{return update_link(link,ring,identity,board);})||!calls.same("update",i))return 1;
        ring.cabinets=t.integer(1,8);ring.own=t.integer(0,ring.cabinets-1);const int asked=cabinet%ring.cabinets;
        if(!t.compare("place",i,[&]{return run(0x0c15f420,u32(asked))-kMessages;},[&]{return u32(place_of(ring,asked)*ring.stride);}))return 1;
        round.same=t.pick({0,31,32,33,-1});round.last=t.rng()&0xffff;m.w16(kHeader+6,u16(t.chance(60)?round.last:t.rng()));const bool enabled=t.chance(90);m.w32(kEnabled,enabled);calls.allow(kExchange,true);
        if(!t.compare("exchange",i,[&]{return run(kExchange,0);},[&]{return u32(exchange_messages(round,ring,enabled,board));})||!calls.same("exchange",i))return 1;
        calls.allow(kExchange,false);
        const auto seat=SeatRole(t.integer(0,3));const bool linked=t.chance(90);m.w32(kRole,u32(seat));m.w32(kLinked,linked);board.still=t.chance(20);calls.returns(kExchange,board.still);u32 types[8];for(int k=0;k<ring.cabinets;++k){types[k]=t.chance(90)?0x10000u:kNothingYet;m.w32(kMessages+u32(place_of(ring,k)*ring.stride),types[k]);}
        if(!t.compare("poll",i,[&]{return run(0x0c15fdc0,0);},[&]{return u32(poll_link(linked,seat,types,ring.cabinets,board));})||!calls.same("poll",i))return 1;
        if(i%4==0){      // the decision: the search ends in its first step with whatever status the others' words give
            m.w32(kRole,1);link.phase=LinkPhase::Comparing;const bool greeted=t.chance(80);calls.returns(kPresent,1);calls.returns(kGreet,greeted);calls.returns(kStatus,0x201);const u32 step=0x0c1e8d20,wanted=t.pick({0u,0x8000u,0xa002u,0x9002u,0xb002u,0x201u,u32(t.rng()&0xffff)});
            cpu.stubs.push_back({step,wanted});cpu.watches.push_back({step,[&](Cpu& c){m.w32(c.r[4],0);}});cpu.stubs.push_back({0x0c1e8ca0,0});calls.original.clear();
            const bool ok=t.compare("decision",i,[&]{return run(0x0c15f760,0);},[&]{return u32(link_accepted(wanted)&&greeted);});cpu.stubs.pop_back();cpu.stubs.pop_back();cpu.watches.pop_back();calls.original.clear();calls.readable.clear();if(!ok)return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu steps of finding each other and of the exchange",(unsigned long long)cases);t.report(0x0c1e8800,0x0c1e9400,summary,start);
}
