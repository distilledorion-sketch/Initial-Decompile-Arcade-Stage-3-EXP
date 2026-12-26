// needs: versus/session.cpp
// Compares how linked cabinets choose a host and gather players with versus/session.cpp, over made-up conversations with one or two others.
//   versus_session_test <idas3_main_0C020000.bin> [conversations] [seed]
#include "calls.h"
#include "compare.h"
#include "../versus/session.h"
using namespace verify;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kPackets=0x0d021000,kPacketSize=0x40,kClient=0x0d022000,kTable=0x0d022100;
constexpr u32 kHosting=0x0c380010,kInterested=0x0c380020,kJoined=0x0c380030,kClosed=0x0c380040;
struct Client final:idas3::SessionPlayer{
    CallLog& calls;bool wants=false;explicit Client(CallLog& c):calls(c){}
    void hosting(bool ok)override{calls.made(kHosting,ok);}bool interested(int kind)override{calls.made(kInterested,kind);return wants;}
    void joined(bool ok)override{calls.made(kJoined,ok);}void closed()override{calls.made(kClosed);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_session_test <idas3_main_0C020000.bin> [conversations] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 c=0x0caadf84;t.regions={{kPackets,5*kPacketSize,"messages"}};t.scratch={{0x0caadf50,0x100,"session"},{0x0c31ff60,0x80,"session states"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    calls.replace({0x0c15ff80,0x0c15ff00,0x0c15ff20},-1);
    for(u32 slot:{kHosting,kInterested,kJoined,kClosed}){cpu.stubs.push_back({slot,0});const bool no_argument=slot==kClosed;cpu.watches.push_back({slot,[&calls,slot,no_argument](Cpu& z){if(no_argument)calls.original.push_back({slot});else calls.original.push_back({slot,z.r[5]});}});}
    m.w32(kClient,kTable);const u32 entries[]={kHosting,kInterested,kJoined,kClosed};for(u32 k=0;k<4;++k){m.w32(kTable+16+8*k,0);m.w32(kTable+20+8*k,entries[k]);}
    m.w32(kManager+8,kClient);m.w32(kManager+20,kPairs);m.w32(kManager+24,kPairs+32);m.w32(kManager+28,c);for(u32 k=0;k<5;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}
    const auto id=[&](u32 at,std::initializer_list<u32> tables){const u32 table=m.r32(m.r32(at));u32 n=0;for(u32 x:tables){if(x==table)return n;++n;}return 99u;};
    const auto fold=[](std::initializer_list<u32> v){u32 h=0;for(u32 x:v)h=h*0x01000193u^x;return h;};
    const auto original=[&]{return fold({id(c+12,{0x0c38b774,0x0c38b71c,0x0c38b6c4,0x0c38b66c,0x0c38b614,0x0c38b5bc}),id(c+16,{0x0c38b53c,0x0c38b4fc,0x0c38b4bc,0x0c38b47c}),id(c+8,{0x0c38b864,0x0c38b844,0x0c38b824}),m.r32(c+20),m.r32(c+24),m.r32(c+28),m.r32(c+32),m.r32(c+36)});};
    const auto readable=[&](const idas3::Session& s){return fold({u32(s.host_state),u32(s.guest_state),u32(s.kind),u32(s.host),s.members,u32(s.member_count),u32(s.countdown),u32(s.start_timer)});};
    const auto ask=[&](u32 field,u32 slot,u32 value){const u32 object=m.r32(c+field),table=m.r32(object);cpu.r[4]=object;cpu.r[5]=c;cpu.r[6]=value;return cpu.call(m.r32(table+slot+4),kStack);};
    for(u32 k=0;k<3;++k){cpu.r[4]=k;cpu.call(0x0c162160,kStack);}for(u32 state:{0x0c1625a0u,0x0c162780u,0x0c162960u,0x0c162c20u,0x0c162d20u,0x0c162de0u,0x0c163180u,0x0c163380u,0x0c163520u,0x0c1636c0u})cpu.call(state,kStack);     // created on first use
    const auto start=std::chrono::steady_clock::now();u64 updates=0,hosted=0,joined=0;Client client(calls);
    try{for(u64 i=0;i<cases;++i){
        const int cabinets=t.integer(2,3),own=t.integer(0,cabinets-1);m.w32(kManager+12,u32(cabinets));m.w32(kManager+16,u32(own));for(u32 at=0;at<5*kPacketSize;at+=4)m.w32(kPackets+at,0);for(u32 k=0;k<3;++k)m.w32(kPackets+k*kPacketSize+4,0x000f0000);
        cpu.r[4]=kManager;cpu.r[5]=kClient;cpu.call(0x0c1637c0,kStack);cpu.r[4]=0;const u32 none=cpu.call(0x0c162160,kStack);m.w32(c+8,none);m.w32(c+24,0);m.w32(c+28,0);m.w32(c+32,0xffffffff);m.w32(c+36,0xffffffff);
        idas3::Session s{cabinets,own,{},reinterpret_cast<idas3::MessageHeader*>(m.at(kPackets+4*kPacketSize,4)),client};for(u32 k=0;k<3;++k)s.received[k]=reinterpret_cast<const idas3::MessageHeader*>(m.at(kPackets+k*kPacketSize,4));
        for(int update=0;update<150;++update,++updates){
            // What the others say: usually something sensible for the moment, now and then anything
            for(int k=0;k<cabinets;++k){u32& status=overlay<u32>(m,kPackets+u32(k)*kPacketSize+4);
                if(k==own){if(t.chance(95))for(u32 at=4;at<16;at+=4)m.w32(kPackets+u32(k)*kPacketSize+at,m.r32(kPackets+4*kPacketSize+at));continue;}
                if(!t.chance(12))continue;const u32 kind=u32(t.pick({2,2,2,1,0}));const bool answers=t.chance(50);
                status=u32(answers?t.pick({0,0,0,5}):t.integer(0,5))<<28|u32(answers?t.pick({1,2,2,3}):t.integer(0,3))<<24|kind<<20|u32(answers?(s.host<0?own:s.host):t.pick({0,1,2,15}))<<16|u32(t.integer(0,7));}
            client.wants=t.chance(50);for(auto& stub:cpu.stubs)if(stub.first==kInterested)stub.second=client.wants;calls.original.clear();
            const int what=t.integer(1,100),wanted=t.pick({1,2,2,2});
            if(what<=8&&s.guest_state==idas3::GuestState::None&&!t.compare("open",i,[&]{cpu.r[4]=u32(wanted);const u32 kind=cpu.call(0x0c162160,kStack);cpu.r[4]=c;cpu.r[5]=kind;return cpu.call(0x0c163a00,kStack)*7+original();},[&]{const bool ok=s.open(wanted);return u32(ok)*7+readable(s);}))return 1;
            if(what>8&&what<=11&&!t.compare("stop inviting",i,[&]{return ask(12,16,0)*7+original();},[&]{const bool ok=s.stop_inviting();return u32(ok)*7+readable(s);}))return 1;
            if(what==12&&!t.compare("close",i,[&]{return ask(12,24,0)*7+original();},[&]{const bool ok=s.close();return u32(ok)*7+readable(s);}))return 1;
            if(what>12&&what<=22){const bool yes=t.chance(60);if(!t.compare("answer",i,[&]{return ask(16,8,yes)*7+original();},[&]{const bool ok=s.answer(yes);return u32(ok)*7+readable(s);}))return 1;}
            if(what==23){const int left=t.integer(0,30);m.w32(c+36,u32(left));s.start_timer=left;}
            if(s.host_state==idas3::HostState::Inviting&&!t.compare("unanswered",i,[&]{return ask(12,32,0);},[&]{return u32(idas3::unanswered(s));}))return 1;
            if(!t.compare("update",i*1000+u64(update),[&]{cpu.r[4]=c;cpu.call(0x0c1638a0,kStack);return original();},[&]{s.update();return readable(s);})||!calls.same("update",i*1000+u64(update)))return 1;
            if((s.host<cabinets)&&!t.compare("start timer",i,[&]{cpu.r[4]=c;return cpu.call(0x0c163b40,kStack);},[&]{return u32(s.start_timer_left());}))return 1;
            hosted+=s.host_state==idas3::HostState::Running;joined+=s.guest_state==idas3::GuestState::Joined;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[160];std::snprintf(summary,sizeof summary,"%llu updates (%llu hosting a running session, %llu as a member)",(unsigned long long)updates,(unsigned long long)hosted,(unsigned long long)joined);t.report(0x0c162380,0x0c164900,summary,start);
}
