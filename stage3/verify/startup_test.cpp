// needs: startup/main_loop.cpp
// Compares the outermost loop with startup/main_loop.cpp.
//   startup_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../startup/main_loop.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kOwner=0x0d011000,kConfig=0x0d012000,kLink=0x0d013000,kCabinets=0x0d014000,kPairs=0x0d015000,kRestart=0x0c0ff000,kLoop=kSelf+72;
constexpr u32 kInput=0x0c057660,kVideo=0x0c055fa0,kSettings=0x0c04fcc0,kReady=0x0c0b2880,kState=0x0c0b0bc0,kCentered=0x0c0b0a80,kPosition=0x0c1fa9e0,kPrint=0x0c1faae0,kWheel=0x0c159fa0,kRun=0x0c023480,kMark=0x0c156700,
    kSound=0x0c1415e0,kPeers=0x0c16dca0,kMode=0x0c160160,kStorage=0x0c05a300,kPair=0x0c161b20,kForget=0x0c057880;
struct Test final:idas3::Cabinet{
    CallLog& calls;bool ready=false,needed=false,moved=false;int state=0,mode=0;s32 partner=0;explicit Test(CallLog& c):calls(c){}
    void collect_input()override{calls.made(kInput);calls.made(kVideo);}
    bool card_reader_ready()override{calls.made(kReady);return ready;}
    idas3::ReaderState card_reader_state()override{return idas3::ReaderState(state);}
    bool card_reader_needed()override{return needed;}
    void show(idas3::StartupMessage k)override{using M=idas3::StartupMessage;
        if(k==M::WheelStarting)calls.made(kPrint,0x0c2429bc);else calls.made(kCentered,k==M::PleaseGetCard?0x0c242984:k==M::CardReaderError?0x0c2429ac:0x0c242994);}
    bool move_wheel()override{calls.made(kWheel);return moved;}
    void run_screen()override{calls.made(kRun,kSelf);calls.made(kMark,0);}
    void update_sound()override{calls.made(kSound);calls.made(kPeers);}
    bool linked()override{return mode==1||mode==2;}
    s32 partner_updates()override{return partner;}
    void start_over()override{calls.made(kRestart,kOwner+60+16);}
    void forget_input()override{calls.made(kForget);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: startup_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kLoop,28,"main loop"}};t.prepare();CallLog calls{t.cpu};
    for(u32 r:{kInput,kVideo,kReady,kWheel,kSound,kPeers,kForget})calls.replace(r,0);for(u32 r:{kCentered,kPrint,kRun,kMark,kRestart})calls.replace(r,1);for(u32 r:{kPosition,kState,kMode})calls.replace(r,-1);
    calls.replace(kSettings,-1,kConfig);calls.replace(kStorage,-1,kLink);calls.replace(kPair,-1,0);t.cpu.watches.push_back({kPair,[&](Cpu& c){calls.returns(kPair,kPairs+16*c.r[5]);}});
    // two or three cabinets; the first that is neither this one nor marked absent is the partner
    m.w32(kLoop,kOwner);m.w32(kOwner+60,kOwner+0x100);m.w16(kOwner+0x108,16);m.w32(kOwner+0x10c,kRestart);m.w32(kLink,kCabinets);
    Test test{calls};auto& loop=overlay<idas3::MainLoop>(m,kLoop);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%200==0){loop.card_reader=t.integer(0,2);loop.wheel_ready=t.integer(0,1);loop.updates=t.integer(0,100000);loop.screenshot=0;loop.partner_silent=t.chance(50)?t.integer(1600,1810):t.integer(0,100);}
        test.ready=t.chance(3);test.needed=t.chance(50);test.moved=t.chance(3);test.state=t.pick({4,20,0,1,5,19,21,3});test.mode=t.integer(0,3);if(t.chance(2))++test.partner;if(t.chance(1))loop.updates=t.integer(0,100000);
        calls.returns(kReady,test.ready);calls.returns(kWheel,test.moved);calls.returns(kState,u32(test.state));calls.returns(kMode,u32(test.mode));m.w32(kConfig+12,test.needed?0xffffffffu:~16u);
        const int own=t.integer(0,1);m.w32(kCabinets+12,2);m.w32(kCabinets+16,u32(own));
        for(u32 k=0;k<2;++k){m.w32(kPairs+16*k,0x0d016000+0x1000*k);m.w32(kPairs+16*k+4,64);m.w8(0x0d016000+0x1000*k+64+92,0);m.w32(0x0d016000+0x1000*k+64+548,int(k)==own?12345u:u32(test.partner));}
        if(!t.compare("main loop",i,[&]{t.cpu.r[4]=kSelf;return t.cpu.call(0x0c056d80,kStack)*0;},[&]{idas3::update_main_loop(loop,test);return 0u;})||!calls.same("main loop",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the outermost loop",(unsigned long long)cases);t.report(0x0c056d80,0x0c057080,summary,start);
}
