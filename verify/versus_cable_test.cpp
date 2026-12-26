// needs: versus/cable.cpp
// Compares the messages on the cable, the greeting, commands and the shared settings with versus/cable.cpp.
//   versus_cable_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../versus/cable.h"
using namespace verify;
namespace {
constexpr u32 kManager=0x0d020000,kPairs=0x0d020100,kPackets=0x0d021000,kPacketSize=0x400,kUpdates=0x0d022000,kClient=0x0d022100,kTable=0x0d022200,kConfig=0x0d022300,kScreen=0x0d022400,kSequence=0x0d022500,kParent=0x0d022600;
constexpr u32 kKept=0x0caaa9e8,kStatistics=0x0caaa9a8,kCable=0x0cb0b400,kSize=3232,kCount=0x0c379ca4,kOwn=0x0c379ca8,kStride=0x0c379ca0,kRole=0x0c31ff1c;
constexpr u32 kCommand=0x0c380010,kDone=0x0c380020,kRestart=0x0c380030;
struct Receiver final:idas3::CommandReceiver{CallLog& calls;explicit Receiver(CallLog& c):calls(c){}void command(int from,int code,std::uint32_t argument)override{calls.made(kCommand,from,code,argument);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_cable_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kKept,3*kSize,"kept messages"},{kStatistics,48,"statistics"},{kCable,20,"outgoing message"},{kUpdates,28,"commands"},{kPackets,4*kPacketSize,"blocks"},{kConfig,40,"test menu"},{kSequence+84,8,"silence"}};
    t.scratch={{0x0caaa9a4,4,"master"},{kCable+kSize,3*kSize,"incoming messages"},{kScreen,0x100,"screen"},{0x0c2f4b4c,1,"first meeting"},{kSequence,0x54,"sequence"},{kSequence+92,8,"sequence"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;
    calls.replace({0x0c15ff80,0x0c15fea0,0x0c055d60,0x0c1f9fe0,0x0c1fa860,0x0c1fa9e0,0x0c226ae0,0x0c1fa060},-1);calls.replace(0x0c1faae0,-1);
    calls.replace({0x0c159fa0,0x0c1db8c0,0x0c023480,0x0c156700,0x0c1415e0,0x0c16dca0,0x0c057880,0x0c057660,0x0c156660,0x0c055fa0,0x0c1f8dc0},-1);calls.replace({kDone,kRestart},0);calls.replace({0x0c075ea0,0x0c02e5a0,0x0c202140},-1,kParent);
    cpu.stubs.push_back({kCommand,0});cpu.watches.push_back({kCommand,[&](Cpu& c){calls.original.push_back({kCommand,c.r[5],c.r[6],c.r[7]});}});
    const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);m.w32(kManager+8,kClient);m.w32(kManager+12,2);m.w32(kManager+20,kPairs);m.w32(kManager+24,kPairs+24);for(u32 k=0;k<4;++k){m.w32(kPairs+8*k,24);m.w32(kPairs+8*k+4,kPackets+k*kPacketSize);}
    m.w32(kClient,kTable);m.w32(kTable+48,0);m.w32(kTable+52,kCommand);for(u32 at:{40u}){m.w32(kTable+0x80+at,0);m.w32(kTable+0x84+at,kDone);}m.w32(kScreen+12,kTable+0x80);m.w32(kParent+0x108,0);m.w32(kParent+0x10c,kRestart);m.w32(kParent+60,kParent+0x100);m.w32(kSequence+72,kParent);m.w32(kSequence+88-8,1);m.w32(kSequence+92,1);m.w32(0x0c2f4b70,kConfig);m.w32(kStride,kSize);
    // The hardware is replaced: before each exchange returns, the others' answers are put where it leaves them.
    std::vector<std::vector<u32>> heard;std::vector<u32> said;std::size_t turn=0;cpu.stubs.push_back({0x0c1e9280,0});
    cpu.watches.push_back({0x0c1e9280,[&](Cpu&){said.push_back(m.r32(kCable));if(turn<heard.size()){const u32 count=m.r32(kCount),own=m.r32(kOwn);for(u32 k=0;k<count;++k)m.w32(kCable+(k==own?count:(own-k+count)%count)*kSize,heard[turn][k]);}++turn;}});
    const auto start=std::chrono::steady_clock::now();u64 good=0,damaged=0;
    try{for(u64 i=0;i<cases;++i){
        const int cabinets=t.integer(2,3),own=t.integer(0,cabinets-1);m.w32(kCount,u32(cabinets));m.w32(kOwn,u32(own));m.w32(kRole,own==0?1u:2u);
        auto& out=overlay<idas3::CableMessage>(m,kCable);const u32 bytes=t.chance(90)?744u:u32(t.pick({0,1,2,3,64,100}));u32 places[3];for(int k=0;k<cabinets;++k){cpu.r[4]=u32(k);places[k]=cpu.call(0x0c15f420,kStack);}const auto where=[&](int k){return places[k];};
        for(int k=0;k<cabinets;++k){
            auto& a=overlay<idas3::CableMessage>(m,where(k));auto& kept=overlay<idas3::CableMessage>(m,kKept+u32(k)*kSize);for(u32 at=0;at<744;at+=4){m.w32(where(k)+20+at,t.rng());m.w32(kKept+u32(k)*kSize+20+at,0);}
            a.type=t.chance(90)?idas3::kPlayMessage:idas3::kGreeting;a.role=k==0?1:2;a.number=t.integer(-5,1000);a.bytes=bytes;kept.number=a.number-t.integer(-1,4);a.checksum=idas3::checksum_of(a.data,int(bytes),a.type+a.role+u32(a.number)+bytes)+(t.chance(20)?u32(t.pick({1,0x10000,-1})):0);
        }
        for(u32 at=0;at<48;at+=4)m.w32(kStatistics+at,u32(t.integer(0,99)));auto* statistics=&overlay<idas3::CableStatistics>(m,kStatistics);
        if(!t.compare("receive",i,[&]{cpu.call(0x0c15fcc0,kStack);return 0u;},[&]{for(int k=0;k<cabinets;++k)good+=idas3::receive(overlay<idas3::CableMessage>(m,kKept+u32(k)*kSize),statistics[k],overlay<idas3::CableMessage>(m,where(k)));return 0u;}))return 1;
        damaged+=statistics[0].good==0;out.bytes=bytes;out.checksum=t.rng();
        if(!t.compare("seal",i,[&]{cpu.call(0x0c15fbe0,kStack);return 0u;},[&]{idas3::seal(out,own==0?1:2);return 0u;}))return 1;
        {   // the greeting. Everybody goes on repeating himself, so the right answers come sooner or later
            heard.clear();said.clear();turn=0;for(int k=0;k<40;++k){std::vector<u32> h;for(int c=0;c<3;++c)h.push_back(t.chance(85)?(own==0?(c==0?0x20000u+u32(std::min(k/8,1)):k<8?0x20000u:k<16?0x20002u:0x10000u):(k<8?0x20000u:k<16?0x20001u:0x20003u)):u32(t.pick({0x10000,0x20000,0x20001,0x20002,0x20003})));heard.push_back(h);}
            for(int k=0;k<20;++k)heard.push_back(own==0?std::vector<u32>{0x20000,k<5?0x20000u:k<10?0x20002u:0x10000u,k<5?0x20000u:k<10?0x20002u:0x10000u}:std::vector<u32>{k<5?0x20000u:k<10?0x20001u:0x20003u,0,0});
            u32 fold=0;out.number=0;for(int k=0;k<cabinets;++k)m.w32(where(k),k==own?0:t.rng());std::vector<u32> first;for(int k=0;k<3;++k)first.push_back(k<cabinets?m.r32(where(k)):0);const u32 type_before=m.r32(kCable);
            const bool ok=t.compare("greeting",i,[&]{const u32 r=cpu.call(0x0c15f5c0,kStack);u32 h=r;for(u32 s:said)h=h*31+s;fold=h;return h;},[&]{
                idas3::Greeting g{own==0,cabinets,own};u32 h=1,sent=type_before;std::vector<u32> hears=first;std::vector<u32> mine;
                for(std::size_t k=0;k<200;++k){const auto before=g.say;const int stage=g.stage;const bool done=g.step(hears.data());if(g.say!=before||(stage==0&&k==0))sent=g.say;mine.push_back(sent);++out.number;if(k<heard.size())hears=heard[k];if(done)break;}
                out.type=sent;for(u32 s:mine)h=h*31+s;return h;});if(!ok)return 1;(void)fold;
        }
        {   // commands
            for(int k=0;k<4;++k)for(u32 at=0;at<744;at+=4)m.w32(kPackets+u32(k)*kPacketSize+at,t.rng());for(u32 at=0;at<28;at+=4)m.w32(kUpdates+at,t.rng());m.w32(kManager+12,u32(cabinets));m.w32(kManager+16,u32(own));
            const idas3::MessageHeader* received[3];for(int k=0;k<3;++k){received[k]=&overlay<idas3::MessageHeader>(m,kPackets+u32(k)*kPacketSize);const int last=t.integer(0,255);m.w32(kUpdates+4+4*u32(k),u32(last));if(t.chance(40))m.w8(kPackets+u32(k)*kPacketSize+16,u8(last));}
            Receiver receiver(calls);if(!t.compare("commands",i,[&]{cpu.r[4]=kUpdates;cpu.r[5]=kManager;cpu.call(0x0c161fc0,kStack);return 0u;},[&]{auto& outgoing=overlay<idas3::MessageHeader>(m,kPackets+3*kPacketSize);outgoing.command=m.r32(kUpdates+20);outgoing.argument=m.r32(kUpdates+24);
                idas3::take_commands(overlay<u32[4]>(m,kUpdates+4),received,cabinets,own,receiver);return 0u;})||!calls.same("commands",i))return 1;
        }
        {   // the first meeting, two cabinets
            const int me=t.integer(0,1);m.w32(kManager+12,2);m.w32(kManager+16,u32(me));m.w32(kRole,me==0?1u:2u);const auto block=[&](int k)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPackets+u32(k)*kPacketSize+24);};auto& theirs=block(1-me);auto& mine=block(3);theirs.absent=0;
            for(u32 at=0;at<40;at+=4)m.w32(kConfig+at,t.rng());m.w8(kConfig+37,0);m.w16(kConfig+38,0);m.w8(kConfig+36,0);auto& menu=overlay<u32[10]>(m,kConfig);const auto as_menu=[&]{return idas3::TestMenu{menu[2],menu[3],u8(m.r8(kConfig+36))};};const auto back=[&](const idas3::TestMenu& x){menu[2]=x.word_8;menu[3]=x.word_12;m.w8(kConfig+36,x.changed);};
            m.w8(0x0c2f4b4c,1);if(me==0){if(!t.compare("share settings",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c04eac0,kStack);mine.region=7;return 0u;},[&]{mine.settings=idas3::share_settings(mine.settings,as_menu());mine.region=7;return 0u;}))return 1;}
            theirs.step=t.chance(80)?idas3::kFirstStep:t.rng();if(t.chance(80))theirs.region=mine.region;m.w8(0x0c2f4b4c,1);m.w32(kScreen+84,0);calls.original.clear();
            if(!t.compare("first meeting",i,[&]{cpu.r[4]=kScreen;cpu.call(0x0c04ec00,kStack);return u32(!calls.original.empty());},[&]{idas3::TestMenu x=as_menu();const auto r=idas3::first_meeting(x,mine,theirs,block(0),me==0);back(x);if(r==idas3::FirstMeeting::Play)calls.made(kDone);return u32(r==idas3::FirstMeeting::Play);})||!calls.same("first meeting",i))return 1;
            // silence
            auto& silence=overlay<idas3::Silence>(m,kSequence+84);silence.last_frame=t.chance(80)?theirs.frames:0;silence.updates=t.pick({0,5,1797,1798,1799,1800});
            if(!t.compare("silence",i,[&]{cpu.r[4]=kSequence;cpu.call(0x0c056d80,kStack);return 0u;},[&]{if(idas3::other_cabinet_lost(silence,theirs))calls.made(kRestart);return 0u;})||!calls.same("silence",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu exchanges, %llu good messages, %llu damaged",(unsigned long long)cases,(unsigned long long)good,(unsigned long long)damaged);t.report(0x0c15fba0,0x0c15fe40,summary,start);
}
