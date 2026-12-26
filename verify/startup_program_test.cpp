// needs: startup/program.cpp
// Compares the loop of the program, the settings of the test menu, the pause before the test menu and the beginning of the attract mode with startup/program.cpp.
//   startup_program_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../startup/program.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kMethods=0x0d010100,kSettings=0x0d010200,kLink=0x0d010300,kNetwork=0x0d010400,kPair=0x0d010500,kPacket=0x0d011000,kShows=0x0c99a8c8,kButtonA=0x0c92ecc1,kButtonB=0x0c92f102,kLoops=0x0c04ff08;
constexpr u32 kNow=0x0c1f7100,kInputA=0x0c2050a0,kInputB=0x0c1f8320,kInputC=0x0c1f8ce0,kBeginA=0x0c1f8f80,kBeginB=0x0c1fbc60,kUpdate=0x0c023480,kExchange=0x0c05a3a0,kEnd=0x0c1f9000,kReady=0x0c200b40,kBusy=0x0c1feb00,kTell=0x0c2029a0,
    kPicture=0x0c1db8c0,kLeave=0x0d020000,kReset=0x0c201920,kStop=0x0c1cfb20,kGraphics=0x0c1dbf00,kRoom=0x0c203100,kRead=0x0c203000,kWrite=0x0c203060,kFirst=0x0d020010,kHasReader=0x0c0b0ae0,kGiveCard=0x0c0b0b20,kDone=0x0c0b0c40,kAnswer=0x0c0b0bc0,
    kMessage=0x0c0b0a80,kSilence=0x0c1416a0,kRestartA=0x0c15a1a0,kRestartB=0x0c0b0b80;
struct Program final:idas3::ProgramHelp{
    CallLog& calls;Memory& m;std::function<u32(u32)> answer;explicit Program(CallLog& c,Memory& mem):calls(c),m(mem){}
    u32 now()override{calls.made(kNow);return answer(kNow);}
    void read_buttons()override{calls.made(kInputA);calls.made(kInputB);calls.made(kInputC);}
    bool shows_pictures()override{return m.r32(kShows)!=0;}
    void begin_picture()override{calls.made(kBeginA);calls.made(kBeginB);}
    void update()override{calls.made(kUpdate,kSelf);answer(kUpdate);}
    void exchange_with_other_cabinet()override{calls.made(kExchange,kLink);}
    u32 end_picture()override{calls.made(kEnd);return answer(kEnd);}
    bool board_is_ready()override{calls.made(kReady);return answer(kReady)!=0;}
    bool board_is_busy()override{calls.made(kBusy);return answer(kBusy)!=0;}
    void tell_board(u8 n)override{calls.made(kTell,n);}
    void wait_for_picture()override{calls.made(kPicture);}
    bool test_button()override{return (m.r8(kButtonA)&0x80)||(m.r8(kButtonB)&16);}
    void leave_for_test_menu()override{calls.made(kLeave,kSelf);calls.made(kReset);}
};
struct Settings final:idas3::SettingsMemory{
    CallLog& calls;Memory& m;std::function<u32(u32)> answer;std::function<void()> fill;int room=0;explicit Settings(CallLog& c,Memory& mem):calls(c),m(mem){}
    bool too_small()override{calls.made(kRoom);return room<36;}
    void wait_for_board()override{do calls.made(kReady);while(!answer(kReady));}
    idas3::SettingsFound read(idas3::Settings&)override{calls.made(kRead,36,kSettings);return idas3::SettingsFound(answer(kRead));}
    void write()override{calls.made(kWrite);}
};
struct Attract final:idas3::AttractBegin{
    CallLog& calls;Memory& m;std::function<u32(u32)> answer;explicit Attract(CallLog& c,Memory& mem):calls(c),m(mem){}
    void first_screen()override{calls.made(kFirst,kSelf,0);}
    bool has_card_reader()override{calls.made(kHasReader);return answer(kHasReader)!=0;}
    void return_card()override{calls.made(kGiveCard);}
    bool reader_is_done()override{calls.made(kDone);return answer(kDone)!=0;}
    idas3::ReaderAnswer reader_answer()override{calls.made(kAnswer);return idas3::ReaderAnswer(answer(kAnswer));}
    void ask_for_card()override{calls.made(kMessage,0x0c2412dc);}
    void report_reader()override{calls.made(kMessage,0x0c2412f0);}
    void wait_for_picture()override{calls.made(kPicture);}
    void silence()override{calls.made(kSilence,0);}
    void clear_packet()override{std::memset(m.at(kPacket,4),0,720);}
    bool endurance_test()override{return (overlay<idas3::Settings>(m,kSettings).switches&idas3::kEnduranceTest)!=0;}
    void restart_endurance_test()override{calls.made(kRestartA);calls.made(kRestartB);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: startup_program_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf+44,16,"program"},{kSettings,36,"settings"},{kPacket,720,"packet"}};t.prepare();for(u32 a:{kShows,kButtonA,kButtonB})t.scratch.push_back({a,4,"what the test itself changes"});
    CallLog calls{t.cpu};
    for(u32 r:{kNow,kInputA,kInputB,kInputC,kBeginA,kBeginB,kEnd,kReady,kBusy,kPicture,kReset,kStop,kGraphics,kRoom,kWrite,kHasReader,kGiveCard,kDone,kAnswer,kRestartA,kRestartB})calls.replace(r,0);
    for(u32 r:{kUpdate,kExchange,kTell,kLeave,kMessage,kSilence})calls.replace(r,1);calls.replace({kFirst,kRead},2);
    calls.replace({0x0c1fa9e0u,0x0c055d60u},-1);calls.replace(0x0c05a300,-1,kLink);calls.replace(0x0c161b00,-1,kPair);calls.replace(0x0c04fcc0,-1,kSettings);
    for(u32 o=0;o<200;o+=4)if(o<44||o>=60)m.w32(kSelf+o,kMethods);m.w32(kMethods+92,kLeave);m.w32(kMethods+60,kFirst);m.w32(kLink,kNetwork);m.w32(kPair,kPacket-64);m.w32(kPair+4,64);
    const u32 loops=m.r32(kLoops);if(loops!=20000000){std::puts("another pause after writing");return 1;}m.w32(kLoops,3);                       // the pause itself is no use here
    for(u32 pc=0x0c04fe20;pc<0x0c04ff00;pc+=2)if((m.r16(pc)&0xf0ff)==0x400e||(m.r16(pc)&0xf0ff)==0x0002)m.w16(pc,9);               // the test processor has no interrupts to switch off
    // Both sides get the same answers from one list. What an answer changes in memory happens on both sides as well.
    std::vector<u32> script;std::size_t next=0;int updates_left=0;const auto draw=[&](u32 which)->u32{
        const u32 v=next<script.size()?script[next]:1;++next;
        switch(which){
        case kReady:case kDone:return next>script.size()||v%3!=0;
        case kBusy:case kHasReader:return v%4==0;
        case kAnswer:return v%3==0?4:v%3==1?20:v%25;
        case kRead:return v%5==4?u32(-1):v%5;
        case kUpdate:if(--updates_left<=0)m.w8(kSelf+57,0);m.w32(kShows,v%16!=0);m.w8(kButtonA,v%7==0?0x80:0x7f);m.w8(kButtonB,v%11==0?16:0xef);return 0;
        default:return v;
        }};
    for(u32 r:{kNow,kUpdate,kEnd,kReady,kBusy,kHasReader,kDone,kAnswer,kRead})t.cpu.watches.push_back({r,[&,r](Cpu&){calls.returns(r,draw(r));}});
    // a picture may be switched off: then only the buttons can end it, so let the reading of the buttons count too
    int reads=0;t.cpu.watches.push_back({kInputC,[&](Cpu&){if(++reads>40)m.w8(kSelf+57,0);}});
    Program program{calls,m};Settings settings{calls,m};Attract attract{calls,m};program.answer=settings.answer=attract.answer=draw;
    const auto start=std::chrono::steady_clock::now();u64 pictures=0;
    try{for(u64 i=0;i<cases;++i){
        script.clear();for(int n=t.integer(0,40);n>0;--n)script.push_back(t.rng()>>4);
        const auto both=[&](const char* what,const std::function<void()>& before,const std::function<u32()>& a,const std::function<u32()>& b){
            return t.compare(what,i,[&]{next=0;before();return a();},[&]{next=0;before();return b();})&&calls.same(what,i);};
        // the loop
        for(u32 o=44;o<60;o+=4)m.w32(kSelf+o,t.rng());m.w8(kSelf+57,t.chance(95));const int n=t.integer(1,6);
        if(!both("loop",[&]{updates_left=n;reads=0;m.w32(kShows,1);m.w8(kButtonA,0);m.w8(kButtonB,0);},[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c021440,kStack);return 0u;},[&]{
            struct Wrapped final:idas3::ProgramHelp{Program& p;int& reads;Memory& m;Wrapped(Program& q,int& r,Memory& mem):p(q),reads(r),m(mem){}
                u32 now()override{return p.now();}void read_buttons()override{p.read_buttons();if(++reads>40)m.w8(kSelf+57,0);}bool shows_pictures()override{return p.shows_pictures();}void begin_picture()override{p.begin_picture();}
                void update()override{p.update();}void exchange_with_other_cabinet()override{p.exchange_with_other_cabinet();}u32 end_picture()override{return p.end_picture();}bool board_is_ready()override{return p.board_is_ready();}
                bool board_is_busy()override{return p.board_is_busy();}void tell_board(u8 k)override{p.tell_board(k);}void wait_for_picture()override{p.wait_for_picture();}bool test_button()override{return p.test_button();}
                void leave_for_test_menu()override{p.leave_for_test_menu();}} w{program,reads,m};
            idas3::run(overlay<idas3::Program>(m,kSelf+44),w);return 0u;}))return 1;
        pictures+=u64(n);
        // the settings
        for(u32 o=0;o<36;o+=4)m.w32(kSettings+o,t.rng());const int kind=t.integer(0,3);settings.room=t.chance(90)?t.integer(36,2000):36;calls.returns(kRoom,u32(settings.room));
        const auto found=[&]{if(kind)m.w32(kSettings,kind==3?0x42485242:0x42485241);m.w32(kSettings+4,kind==1?0:3);};
        // what is read arrives with the reading routine
        static bool hooked=false;static std::function<void()> arrives;arrives=found;if(!hooked){hooked=true;t.cpu.watches.push_back({kRead,[&](Cpu&){arrives();}});}
        settings.answer=[&](u32 r){const u32 v=draw(r);if(r==kRead)arrives();return v;};
        if(!both("settings",[]{},[&]{t.cpu.r[4]=kSettings;t.cpu.call(0x0c04ff20,kStack);return 1u;},[&]{return u32(idas3::load_settings(overlay<idas3::Settings>(m,kSettings),settings));}))return 1;
        // the attract mode
        m.w32(kSettings+12,t.rng());for(u32 o=0;o<720;o+=4)m.w32(kPacket+o,t.rng());
        if(!both("attract mode",[]{},[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c04f7a0,kStack);return 0u;},[&]{idas3::begin_attract_mode(attract);return 0u;}))return 1;
    }
    // Before the test menu. The pause is read from the program and shortened
    constexpr u32 kPause=0x0c021950;if(m.r32(kPause)!=u32(idas3::kPauseBeforeTestMenu)-1){std::printf("another pause: %u\n",m.r32(kPause));return 1;}
    m.w32(kPause,7);t.cpu.stubs.push_back({0x0c1f0020,0});script.clear();next=0;int rounds=0;t.cpu.watches.push_back({0x0c021924,[&](Cpu&){++rounds;}});t.cpu.call(0x0c0218e0,kStack);
    const std::vector<CallLog::Call> expected={{kStop},{kReady},{kGraphics}};if(calls.original!=expected||rounds!=8){std::printf("the pause: %zu calls, %d rounds\n",calls.original.size(),rounds);return 1;}
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu runs of the program with %llu pictures, as many starts",(unsigned long long)cases,(unsigned long long)pictures);t.report(0x0c021440,0x0c05a400,summary,start);
}
