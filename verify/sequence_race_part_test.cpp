// needs: sequence/race_part.cpp
// Compares the four screens around a race, what they keep of its result, and the passing on of news from the network with sequence/race_part.cpp.
//   sequence_race_part_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../sequence/race_part.h"
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kRace=0x0d230000,kTables=0x0d231000,kParent=0x0d232000,kKept=0x0d233000,kTimes=0x0d234000,kPair=0x0d235000,kMine=0x0d236000,kSetup=0x0c31c99c;
constexpr u32 kDelete=0x0d221000,kOpen=0x0d221010,kUpdate=0x0d221020,kClose=0x0d221030,kLeave=0x0d221040,kNews=0x0d221080,kConstruct=0x0c05d240,kLoad=0x0c061b00,kHost=0x0c1641e0,kStanding=0x0c16d740;
// where each class has its routines and fields: loading, opening, one update, closing; then the race, the catcher of its result, the screen above
struct Owner {const char* name;u32 load,open,update,close,receive,race,catcher,above;};
constexpr Owner kOwners[4]={{"story",0x0c090a80,0x0c090960,0x0c0909a0,0x0c090a00,0x0c090ac0,88,84,76},{"two players",0x0c08bf60,0x0c08be20,0x0c08be80,0x0c08bee0,0x0c08bfa0,92,88,80},
    {"time attack",0x0c07cc20,0x0c07ca40,0x0c07cb00,0x0c07cb60,0,92,88,80},{"Bunta",0x0c1876a0,0x0c1874c0,0x0c187580,0x0c1875e0,0x0c1876e0,92,88,80}};
struct Race final:idas3::RaceInside{
    CallLog& calls;Memory& m;const Owner* o=nullptr;Race(CallLog& c,Memory& x):calls(c),m(x){}
    void create(idas3::RaceMode mode)override{calls.made(kConstruct,kSelf+o->catcher,int(mode));m.w32(kSelf+o->race,kRace);}
    void load()override{calls.made(kLoad,kRace);}
    void open()override{calls.made(kOpen,kRace);}
    void update()override{calls.made(kUpdate,kRace);}
    void close()override{calls.made(kClose,kRace);}
    void destroy()override{calls.made(kDelete,kRace);m.w32(kSelf+o->race,0);}
    bool finished()override{const bool f=m.r8(kRace+28)!=0;m.w8(kRace+28,0);return f;}
};
struct Reader final:idas3::NewsReader{CallLog& calls;explicit Reader(CallLog& c):calls(c){}void read(idas3::NetworkNews n)override{calls.made(kNews+0x10*u32(n),kRace+24);}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_race_part_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};CallLog& calls=stage.calls;Race race{calls,m};Reader reader{calls};
    for(u32 r:{0x0c0907e0u,0x0c08bca0u,0x0c07c8a0u,0x0c1871c0u})stage.real.push_back({r,r+1});                        // creating the race
    for(const auto& r:std::initializer_list<std::pair<u32,u32>>{{0x0c0907e0,0x0c090b20},{0x0c08bca0,0x0c08c0a0},{0x0c07c8a0,0x0c07cc60},{0x0c1871c0,0x0c187760}})stage.replace_calls(r.first,r.second);
    stage.note(kConstruct,-1,kRace);t.cpu.watches.push_back({kConstruct,[&](Cpu& c){calls.original.push_back({kConstruct,c.r[5],c.r[6]});}});stage.note(kLoad,1);stage.note(kHost,-1);stage.note(kStanding,0);calls.returns(0x0c161b00,kPair);m.w32(kPair,kMine);m.w32(kPair+4,0);
    // the race and the screen have their own methods: 8 delete, 16 open, 24 update, 32 close, 40 leave
    for(u32 r:{kDelete,kOpen,kUpdate,kClose,kLeave}){t.cpu.stubs.push_back({r,kObject});t.cpu.watches.push_back({r,[&calls,r](Cpu& c){calls.original.push_back({r,c.r[4]});}});}
    for(u32 k=0;k<5;++k)m.w32(kTables+8+8*k+4,std::array<u32,5>{kDelete,kOpen,kUpdate,kClose,kLeave}[k]);
    for(u32 k=1;k<=6;++k){const u32 r=kNews+0x10*k;m.w32(kTables+0x100+8*k+4,r);t.cpu.stubs.push_back({r,kObject});t.cpu.watches.push_back({r,[&calls,r](Cpu& c){calls.original.push_back({r,c.r[4]});}});}
    const std::vector<Region> none;const auto start=std::chrono::steady_clock::now();
    static constexpr u32 kPassers[7][6]={{0x0c02e6a0,0x0c02e6e0,0x0c02e720,0x0c02e760,0x0c02e7a0,0x0c02e7e0},{0x0c04fb00,0x0c04fb40,0x0c04fb80,0x0c04fbc0,0x0c04fc00,0x0c04fc40},{0x0c0514a0,0x0c0514e0,0x0c051520,0x0c051560,0x0c0515a0,0x0c0515e0},
        {0x0c055ba0,0x0c055be0,0x0c055c20,0x0c055c60,0x0c055ca0,0x0c055ce0},{0x0c076c20,0x0c076c60,0x0c076ca0,0x0c076ce0,0x0c076d20,0x0c076d60},{0,0,0,0,0x0c07b540,0x0c07b580},{0,0,0,0,0x0c0895c0,0x0c089600}};
    try{for(u64 i=0;i<cases;++i){
        const int k=int(i&3);const Owner& o=kOwners[k];race.o=&o;const auto run=[&](u32 entry){return [&t=t,entry]{t.cpu.r[4]=kSelf;t.cpu.call(entry,kStack);return 0u;};};
        for(u32 a=0;a<128;a+=4)m.w32(kSelf+a,0);m.w32(kSelf+12,kTables);m.w32(kRace+12,kTables);m.w32(kRace+24,kTables+0x100);const int course=t.chance(20)?9:t.integer(0,8);m.w32(kSetup+4,u32(course));
        const bool exists=t.chance(50);m.w32(kSelf+o.race,exists?kRace:0);m.w8(kRace+28,t.chance(30));
        const std::vector<Region> fields={{kSelf+o.race,4,"race"},{kRace+28,1,"finished"}};idas3::RacePart part{idas3::RaceOwner(k),exists};
        if(!stage.same(o.name,i,fields,none,run(o.load),[&]{auto p=part;idas3::load_race(p,course,race);return 0u;}))return 1;
        m.w32(kSelf+o.race,exists?kRace:0);
        if(!stage.same(o.name,i,fields,none,run(o.open),[&]{auto p=part;idas3::open_race(p,course,race);return 0u;}))return 1;
        m.w32(kSelf+o.race,kRace);
        if(!stage.same(o.name,i,fields,none,run(o.update),[&]{if(idas3::update_race_part(race))calls.made(kLeave,kSelf);return 0u;}))return 1;
        m.w32(kSelf+o.race,exists?kRace:0);
        if(!stage.same(o.name,i,fields,none,run(o.close),[&]{auto p=part;idas3::close_race(p,race);return 0u;}))return 1;
        // the result
        if(o.receive){
            m.w32(kSelf+o.above,kParent);m.w32(kParent+88,kKept);for(u32 a=0;a<48;a+=4){m.w32(kKept+a,t.rng());m.w32(kTimes+a,t.rng());}
            const int outcome=t.integer(0,3);const float gap=t.real(-300,300);const bool host=t.chance(50);calls.returns(kHost,host);m.w8(kMine+72,1);
            const auto original=[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(outcome);t.cpu.r[6]=kTimes;t.cpu.fr[4]=as_bits(gap);t.cpu.call(o.receive,kStack);
                if(k==3)m.wf(kParent+84,gap);return 0u;};       // the leftover throws the gap away
            if(!stage.same(o.name,i,{{kParent+80,8,"outcome"},{kKept,48,"times"},{kMine+72,1,"boost"}},none,original,[&]{
                idas3::keep_result(overlay<idas3::RaceOutcome>(m,kParent+80),overlay<idas3::RaceTimes>(m,kKept),outcome,gap,overlay<const idas3::RaceTimes>(m,kTimes));
                if(k==1){calls.made(kStanding);idas3::after_linked_race(overlay<idas3::CabinetState>(m,kMine),host);}return 0u;}))return 1;
        }
        // news from the network
        const int who=t.integer(0,6),what=t.integer(who<5?1:5,6);m.w32(kSelf+32,kSelf+32);m.w32(kSelf+36,kRace);m.w32(kSelf+68,kRace);
        if(!stage.same("news",i,{},none,run(kPassers[who][what-1]),[&]{idas3::pass_on({false,&reader},idas3::NetworkNews(what));return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu races and pieces of news",(unsigned long long)cases);t.report(0x0c02e000,0x0c188000,summary,start);
}
