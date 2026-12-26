// needs: hardware/card_tests.cpp hardware/card_reader.cpp
// Compares starting the card reader, the developers' card test and the endurance test with hardware/card_tests.cpp.
//   hardware_card_tests_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/card_tests.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kDesk=0x0c2fae64,kUnit=0x0c2f9b94,kProblem=0x0c4019a0,kState=0x0c40199c,kStripe=0x0c40180c,kCopy=0x0c401674,kConfig=0x0d010000,kScreen=0x0d011000,kPictures=0x0c401010;
constexpr u32 kUpdate=0x0c0af820,kEmpty=0x0c0b09c0,kForget=0x0c0af860,kLook=0x0c149a00,kCancel=0x0c149860,kReset=0x0c1481a0,kOpen=0x0c0af9a0,kClose=0x0c0afa20,kTakeIn=0x0c0afaa0,kRead=0x0c0aff20,kWrite=0x0c0aff80,
    kEject=0x0c0af960,kNew=0x0c0af900,kFront=0x0c0b02a0,kPack=0x0c0afb00,kScramble=0x0c0afc60,kLoad=0x0c0afe80,kUse=0x0c0afb60,kStart=0x0c147fc0,kLetter=0x0c149bc0,kSetPrint=0x0c149e20,kStartOver=0x0c0b0b20,kClean=0x0c0b2a00;
constexpr u32 kCharacter=0x0c0ddc60,kShowRecord=0x0c133fe0;
struct Bench final:TestReader,CardData{
    Memory& m;CallLog& calls;bool known=false;Bench(Memory& a,CallLog& c):m(a),calls(c){}
    void update()override{calls.made(kUpdate);}bool busy()override{return m.r32(kUnit+0x834)!=0;}CardPlace card()override{return CardPlace::None;}Shutter shutter()override{return Shutter::Error;}
    bool failed()override{return m.r32(kState)==3;}bool waiting_for_card()override{return m.r32(kUnit+0x11a8)==3;}bool empty()override{return false;}void forget_fault()override{calls.made(kForget);}
    void look()override{calls.made(kLook,kUnit);}void cancel()override{calls.made(kCancel,kUnit);}void reset_shutter()override{calls.made(kReset,kUnit);}void open_shutter()override{calls.made(kOpen);}
    void close_shutter()override{calls.made(kClose);}void take_in()override{calls.made(kTakeIn);}bool read()override{calls.made(kRead);return true;}void write()override{calls.made(kWrite);}void eject()override{calls.made(kEject);}
    void new_card()override{calls.made(kNew);}void cross_out()override{}void print_front()override{calls.made(kFront);}void print_courses()override{}bool print_stars()override{return true;}
    bool load(int v)override{calls.made(v==3?kLoad:0);return known;}void use(int v)override{calls.made(v==3?kUse:0);}void pack()override{calls.made(kPack);}void scramble()override{calls.made(kScramble);}
    void remember()override{std::memcpy(m.at(kCopy,1),m.at(kStripe,1),207);}bool unchanged()override{return !std::memcmp(m.at(kCopy,1),m.at(kStripe,1),207);}bool prepare_star()override{return true;}
    bool wait_eject()override{return m.r32(kUnit+0x834)==2;}void start()override{calls.made(kStart,kUnit,1);}void load_letter(int n)override{calls.made(kLetter,kUnit,kPictures+72*u32(n),(n+1)&255);}
    void set_print()override{calls.made(kSetPrint,kUnit);}bool box_empty()override{return m.r8(kUnit+0x11b8)!=0;}
};
struct Help final:CardTestHelp{
    CallLog& calls;bool cleaned=false;explicit Help(CallLog& c):calls(c){}
    void start_over()override{calls.made(kStartOver);}bool clean()override{calls.made(kClean);return cleaned;}void next_player()override{for(int i=0;i<5;++i)calls.made(kCharacter);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_card_tests_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kDesk,64,"desk"},{kProblem,4,"problem"},{kCopy,208,"copy of the stripe"},{kScreen,sizeof(CardTestScreen),"screen"}};t.scratch={{kScreen+380,40,"made-up player"},{0x0c31c900,0x600,"player"}};t.prepare();
    CallLog calls{t.cpu};calls.replace({kUpdate,kForget,kOpen,kClose,kTakeIn,kRead,kWrite,kEject,kNew,kFront,kPack,kScramble,kLoad,kUse,kStartOver,kClean,kCharacter},0);
    calls.replace({kLook,kCancel,kReset,kSetPrint},1);calls.replace(kStart,2);calls.replace(kLetter,3);calls.replace({0x0c1fa9e0,0x0c1faae0,kShowRecord},-1);calls.replace(0x0c04fcc0,-1,kConfig);
    Bench bench(m,calls);Help help(calls);auto& d=overlay<CardDesk>(m,kDesk);auto& problem=overlay<Problem>(m,kProblem);auto& screen=overlay<CardTestScreen>(m,kScreen);TestJob job{d,bench,bench,problem};int argument=0;bool select=false,begin=false;
    struct Procedure{const char* name;u32 address;std::function<u32()> readable;};
    const std::vector<Procedure> procedures={{"start",0x0c0b2880,[&]{return u32(start_card_reader(job));}},{"check",0x0c0b3140,[&]{return u32(check_card_reader(job,argument!=0));}},{"return any",0x0c0b0c40,[&]{return u32(return_any_card(job));}},
        {"reading",0x0c0b0de0,[&]{return u32(test_reading(job));}},{"writing",0x0c0b0f40,[&]{return u32(test_writing(job));}},{"printing",0x0c0b1080,[&]{return u32(test_printing(job,argument!=0));}},
        {"everything",0x0c0b2c00,[&]{return u32(test_everything(job));}},{"endurance",0x0c0b2ee0,[&]{endurance_step(job);return 0u;}},{"screen",0x0c151d60,[&]{update_card_test(screen,job,select,begin,help);return 0u;}}};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 at=0;at<64;at+=4)m.w32(kDesk+at,t.rng());d.step=t.integer(0,t.chance(30)?20:15);if(t.chance(10))d.step=t.pick({19,20});d.star_step=t.pick({0,0,0,1,2,3});d.unknown_4=t.integer(0,20);
        for(u32 at=0;at<208;++at)m.w8(kStripe+at,u8(t.rng()));std::memcpy(m.at(kCopy,1),m.at(kStripe,1),207);if(t.chance(40))m.w8(kCopy+u32(t.integer(0,206)),t.rng()&255);
        m.w32(kUnit+0x834,u32(t.pick({0,0,0,1,2,3})));m.w32(kState,u32(t.pick({0,1,2,3})));m.w32(kUnit+0x11a8,u32(t.integer(0,5)));m.w8(kUnit+0x11b8,u8(t.pick({0,0,1})));m.w32(kProblem,u32(t.integer(0,13)));
        argument=t.integer(0,1);select=t.chance(30);begin=t.chance(20);bench.known=t.chance(50);calls.returns(kLoad,bench.known);help.cleaned=t.chance(40);calls.returns(kClean,help.cleaned);
        for(u32 at=0;at<sizeof(CardTestScreen);at+=4)m.w32(kScreen+at,t.rng());screen.running=t.integer(0,6);screen.selected=t.integer(0,5);screen.step=t.integer(0,4);
        const Procedure& p=procedures[u32(t.integer(0,int(procedures.size())-1))];m.w32(kConfig+12,(t.rng()&~0x10000u)|(argument?0x10000u:0u));m.w8(0x0c92ed00,u8((t.rng()&~0x90u)|(select?0x10u:0u)|(begin?0x80u:0u)));
        const bool is_void=p.address==0x0c0b2ee0||p.address==0x0c151d60;
        if(!t.compare(p.name,i,[&]{t.cpu.r[4]=p.address==0x0c151d60?kScreen:u32(argument);const u32 r=t.cpu.call(p.address,kStack);return is_void?0u:r;},p.readable)||!calls.same(p.name,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu steps of nine procedures",(unsigned long long)cases);t.report(0x0c0b0a00,0x0c0b3300,summary,start);
}
