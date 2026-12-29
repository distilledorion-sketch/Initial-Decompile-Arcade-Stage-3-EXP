// needs: hardware/cabinet.cpp
// Compares the heap, the routines called by the timer, the line to the motor of the wheel and collecting the buttons with hardware/cabinet.cpp.
//   hardware_cabinet_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/cabinet.h"
#include <set>
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kHeapA=0x0d010000,kHeapB=0x0d010020,kRoomA=0x0d100000,kRoomB=0x0d800000,kFill=0x0c020160;     // the original works in A, the readable version in B: 7 MB each
constexpr u32 kTimer=0x0c31ee40,kMotor=0x0c901690,kMotorNext=0x0c90171c,kMotorWaiting=0x0c901714,kInput=0x0d010100,kKept=0x0c400670,kNow=0x0c92ecc0,kWatch=0x0ca9b32c,kSilent=0x0c98b870,kNode=0x0c98c044;
constexpr u32 kRoutine=0x0c380010,kTimerStart=0x0c1f0000,kTimerLoad=0x0c1f0160,kTimerMode=0x0c1f0040,kWarning=0x0c057580,kReply=0x0c9016d0,kPosition=0x0c901688,kSteer=0x0c159d40,kWheel=0x0c92f0e0,kMiddle=0x0c9015e8,kLast=0x0caa9754;
struct Pieces final:HeapMemory{
    Memory& m;std::vector<u32> cleared;explicit Pieces(Memory& a):m(a){}
    HeapPiece& at(u32 a)override{return overlay<HeapPiece>(m,a);}void clear(u32 a,u32 bytes)override{cleared.push_back(a-kRoomB);cleared.push_back(bytes);}
};
struct Timer final:TimerHelp{CallLog& calls;explicit Timer(CallLog& c):calls(c){}void call(u32 r,u32 a)override{calls.made(r,a);}void start(u32 ticks)override{calls.made(kTimerLoad,0u-ticks);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_cabinet_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kTimer,80,"timer"},{kMotor,64,"motor"},{kMotorNext,4,"next"},{kMotorWaiting,4,"waiting"},{kKept,276,"kept presses"},{kWatch,4,"updates"}};
    t.scratch={{0x0c98bc60,0x400,"to the button board"},{0x0c991f54,64,"sizes"},{0x0caa9760,4,"busy"},{0x0c901688,4,"position"},{0x0c901718,4,"position"},{0x0c901710,4,"status"},{0x0c90168c,4,"command"},{kReply,64,"reply"},{kLast,4,"last"}};t.prepare();
    CallLog calls{t.cpu};auto& cpu=t.cpu;Pieces pieces(m);Timer timer(calls);std::vector<u32> cleared;
    cpu.stubs.push_back({kFill,0});cpu.watches.push_back({kFill,[&](Cpu& c){cleared.push_back(c.r[4]-kRoomA);cleared.push_back(c.r[6]);if(c.r[5])cleared.push_back(c.r[5]);}});
    for(u32 k=0;k<10;++k)calls.replace(kRoutine+16*k,1);calls.replace(kTimerLoad,1);calls.replace({kTimerMode,kTimerStart,0x0c1ced00,0x0c1cee80,0x0c0578e0,0x0c15a440,0x0c15a5e0},-1);calls.replace(kWarning,0);calls.replace({0x0c1f25a0,0x0c1f2700,0x0c1f2180,0x0c1f2440},-1);calls.replace(kSteer,1);
    const auto run=[&](u32 routine,u32 a,u32 b=0,u32 c=0){cpu.r[4]=a;cpu.r[5]=b;cpu.r[6]=c;return cpu.call(routine,kStack);};
    auto& a=overlay<Heap>(m,kHeapA);auto& b=overlay<Heap>(m,kHeapB);std::vector<u32> held;std::set<u32> known;u64 requests=0,refused=0;
    const auto start=std::chrono::steady_clock::now();
    const auto same_heaps=[&](const char* what,u64 i){       // every piece there ever was, with addresses counted from the beginning of the memory
        known.insert(a.first-kRoomA);known.insert(a.last-kRoomA);for(u32 p=a.first;p;p=m.r32(p+16))known.insert(p-kRoomA);
        const auto place=[](u32 v,u32 from){return v?v-from:0;};bool ok=cleared==pieces.cleared&&a.room==b.room&&a.first-kRoomA==b.first-kRoomB&&a.last-kRoomA==b.last-kRoomB;
        for(u32 p:known){const auto &x=pieces.at(kRoomA+p),&y=pieces.at(kRoomB+p);ok&=x.bytes==y.bytes&&place(x.free_before,kRoomA)==place(y.free_before,kRoomB)&&place(x.free_after,kRoomA)==place(y.free_after,kRoomB)&&place(x.before,kRoomA)==place(y.before,kRoomB)&&place(x.after,kRoomA)==place(y.after,kRoomB);}
        if(!ok)std::printf("MISMATCH in %s %llu: the heaps differ\n",what,(unsigned long long)i);
        cleared.clear();pieces.cleared.clear();++t.compared;return ok;
    };
    try{for(u64 i=0;i<cases;++i){
        if(i%2000==0){
            held.clear();known.clear();std::memset(m.at(kRoomA,4),0,0x600000);std::memset(m.at(kRoomB,4),0,0x600000);const u32 offset=u32(t.pick({0,0,31,32,33,t.integer(0,40)})),bytes=u32(t.pick({0x600000,0x10000,0x300000}))-offset-u32(t.integer(0,40));
            run(0x0c020200,kHeapA,kRoomA+offset,bytes);begin_heap(b,kRoomB+offset,bytes,pieces);if(!same_heaps("begin",i))return 1;
        }
        if(held.empty()||t.chance(52)){
            const u32 bytes=u32(t.pick({0,1,32,33,t.integer(0,300),t.integer(0,20000),t.integer(0xff000,0x101000),t.integer(0x100000,0x180000)}));const u32 x=run(0x0c0202c0,kHeapA,bytes),y=allocate(b,bytes,pieces);++requests;refused+=!x;
            if((x?x-kRoomA:0)!=(y?y-kRoomB:0)){std::printf("MISMATCH in allocate %llu: %08X, readable %08X\n",(unsigned long long)i,x,y);return 1;}
            if(!same_heaps("allocate",i))return 1;if(x)held.push_back(x-kRoomA);
        }else{
            const std::size_t n=std::size_t(t.integer(0,int(held.size())-1));const u32 at=held[n];const bool twice=t.chance(5);for(int k=0;k<(twice?2:1);++k){run(0x0c0203c0,kHeapA,kRoomA+at);release(b,kRoomB+at,pieces);if(!same_heaps("release",i))return 1;}
            held.erase(held.begin()+std::ptrdiff_t(n));if(t.chance(5)){run(0x0c0203c0,kHeapA,0);release(b,0,pieces);if(!same_heaps("release nothing",i))return 1;}
        }
        if(i%1000==0){Heap none{};m.w32(kInput,0);m.w32(kInput+4,0);if(run(0x0c0202c0,kInput,32)||allocate(none,32,pieces)){std::puts("MISMATCH: memory from a heap that is not there");return 1;}}
        if(run(0x0c020460,kHeapA)!=free_bytes(b,pieces)){std::printf("MISMATCH in free bytes %llu\n",(unsigned long long)i);return 1;}

        auto& list=overlay<TimerList>(m,kTimer);list.milliseconds=3;list.rounds=int(t.rng());list.timer_ticks=t.rng();list.count=0;for(u32 k=0;k<8;++k){list.routines[k]=t.chance(60)?kRoutine+16*u32(t.integer(0,9)):0;list.arguments[k]=t.chance(20)?kRoutine+16*u32(t.integer(0,9)):t.rng();list.count+=list.routines[k]!=0;}if(t.chance(5))list.count=t.integer(0,9);
        const u32 routine=kRoutine+16*u32(t.integer(0,9)),argument=t.rng();
        switch(t.integer(0,2)){
        case 0:if(!t.compare("add routine",i,[&]{return run(0x0c14a9c0,routine,argument);},[&]{return u32(add_routine(list,routine,argument));}))return 1;break;
        case 1:if(!t.compare("remove routine",i,[&]{return run(0x0c14aa40,routine);},[&]{return u32(remove_routine(list,routine));}))return 1;break;
        default:if(!t.compare("timer round",i,[&]{run(0x0c14a8a0,0);return 0u;},[&]{timer_round(list,timer);return 0u;})||!calls.same("timer round",i))return 1;
        }

        MotorLine line;for(u32 at=0;at<64;at+=4)m.w32(kMotor+at,t.rng());m.w32(kMotorNext,u32(t.integer(0,63)));m.w32(kMotorWaiting,u32(t.integer(0,60)));for(u32 k=0;k<4;++k)m.w8(kInput+k,u8(t.rng()));
        if(!t.compare("motor",i,[&]{run(0x0c15ac80,kInput);return 0u;},[&]{std::memcpy(line.bytes,m.at(kMotor,1),64);line.next=m.r32(kMotorNext);line.waiting=m.r32(kMotorWaiting);send_to_motor(line,m.r8(kInput),m.r8(kInput+1),m.r8(kInput+2));
            std::memcpy(m.at(kMotor,1),line.bytes,64);m.w32(kMotorNext,line.next);m.w32(kMotorWaiting,line.waiting);return 0u;}))return 1;

        auto& kept=overlay<PressedSince>(m,kKept);auto& now=overlay<PressedNow>(m,kNow);for(u32 at=0;at<276;at+=4)m.w32(kKept+at,t.rng()&t.rng()&t.rng());for(u32 at=0;at<0x444;at+=4)m.w32(kNow+at,t.rng()&t.rng()&t.rng());m.w32(kNode,0);m.w32(0x0c991f54,0);m.w32(0x0c2f4b88,u32(t.integer(0,3)));
        if(!t.compare("buttons",i,[&]{run(0x0c057720,0);return 0u;},[&]{collect_presses(kept,now);return 0u;}))return 1;
        auto& updates=overlay<std::int32_t>(m,kWatch);updates=t.pick({0,298,299,300,301,t.integer(0,1000)});auto& silent=overlay<std::int32_t[8]>(m,kSilent);for(auto& s:silent)s=t.pick({0,0,1,59,60,60,t.integer(0,61)});m.w32(kSilent+32,1000);
        if(!t.compare("buttons lost",i,[&]{calls.original.clear();run(0x0c057660,0);const bool r=!calls.original.empty();calls.original.clear();return u32(r);},[&]{return u32(buttons_lost(updates,silent));}))return 1;
        // the motor's answer, with nothing more to receive or to send, and where it is told to go
        const std::uint8_t reply[3]={u8(t.rng()),u8(t.rng()),u8(t.rng())};for(u32 k=0;k<3;++k)m.w8(kReply+k,reply[k]);m.w32(0x0c31fe94,kInput+16);m.w32(kInput+16,0);m.w32(0x0c31fe90,kInput+20);m.w32(kInput+20,0x1100);
        if(!t.compare("wheel position",i,[&]{run(0x0c15ab40,0);return u32(m.r16(kPosition));},[&]{return u32(wheel_position(reply));}))return 1;
        const int middle=t.pick({128,100,150,t.integer(0,255)});const u16 wheel=u16(t.rng());m.w16(kWheel,wheel);m.w32(kMiddle,u32(middle));m.w32(kLast,0xffffffff);
        if(!t.compare("steer",i,[&]{calls.original.clear();run(0x0c15a520,0);return calls.original.empty()?0u:calls.original[0][1];},[&]{return u32(steer_target(wheel,middle));}))return 1;
        calls.original.clear();calls.readable.clear();
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu rounds, %llu pieces of memory asked for, %llu refused",(unsigned long long)cases,(unsigned long long)requests,(unsigned long long)refused);t.report(0x0c020160,0x0c0204c0,summary,start);
}
