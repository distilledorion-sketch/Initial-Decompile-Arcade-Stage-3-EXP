// needs: cards/cabinet.cpp
// Compares the cabinet's bookkeeping, its default times, the packing of what it keeps and the repair of damaged copies with cards/.
//   cards_cabinet_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/cabinet.h"
#include <algorithm>
#include <memory>
using namespace verify;
namespace {
constexpr u32 kMemory=0x0d100000,kPlayer=0x0c31c99c,kGame=0x0d010000,kSave=0x0c0317c0,kRandom=0x0c1f9e60,kStore=0x0c031760,kReadAll=0x0c202fc0,kDefaults=0x0c031860,kSettings=0x0c0500c0,kSize=0xee20;
constexpr u32 kA=0x0d200000,kB=0x0d220000,kMask=0x0d240000,kBattery=0x0d260000,kData=0x0d270000,kLargeHeaders=0x0cb11e28,kSmall=0x0cb11b48;
struct Saves final:idas3::SaveRange{Memory& m;CallLog& calls;Saves(Memory& a,CallLog& c):m(a),calls(c){}void save(const void* first,std::size_t bytes)override{calls.made(kSave,kMemory,u32(static_cast<const u8*>(first)-m.at(kMemory,1)),u32(bytes));}};
struct Help final:idas3::DefaultsHelp{
    Memory& m;std::mt19937 rng;explicit Help(Memory& a):m(a){}
    int random()override{return int(rng()&0x7fff);}
    int letter(std::uint32_t name,int place)override{
        const u8* two=m.at(name+2*u32(place),1);if(two[0]==0)return -1;
        for(u32 i=0;i<=220;++i)if(!std::memcmp(m.at(m.r32(0x0c33b2e0+4*i),1),two,2))return int(i);
        return 221;
    }
};
struct Starts final:idas3::PowerOnHelp{
    Memory& m;CallLog& calls;Starts(Memory& a,CallLog& c):m(a),calls(c){}
    void save(const void* first,std::size_t bytes)override{calls.made(kSave,kMemory,u32(static_cast<const u8*>(first)-m.at(kMemory,1)),u32(bytes));}
    idas3::Restored read(std::uint8_t* to,int n)override{calls.made(kReadAll,n,kMemory+kSize);std::memcpy(to,m.at(kData,1),std::size_t(n));return idas3::Restored(m.r32(kA));}
    void set_defaults()override{calls.made(kDefaults,kMemory);}
    void reset_settings()override{calls.made(kSettings);}
};
struct Large final:idas3::TwoCopies{           // as in the memory with the battery: header, header, data, data
    Memory& m;explicit Large(Memory& a):m(a){}
    Header header(int i)override{const u32 a=kBattery+16*u32(i);return {m.r32(a),int(m.r32(a+4)),int(m.r32(a+8))};}
    void read(int i,std::uint8_t* to,int n)override{std::memcpy(to,m.at(kBattery+32+u32(i*n),1),std::size_t(n));}
    void write(int i,const Header& h,const std::uint8_t* from)override{const u32 a=kBattery+16*u32(i);m.w32(a,h.checksum);m.w32(a+4,u32(h.bytes));m.w32(a+8,u32(h.padded));m.w32(a+12,0);std::memcpy(m.at(kBattery+32+u32(i*h.padded),1),from,std::size_t(h.padded));}
};
struct Small final:idas3::TwoCopies{           // the settings of test mode, with shorter headers
    Memory& m;explicit Small(Memory& a):m(a){}
    Header header(int i)override{const u32 a=kSmall+4*u32(i);return {m.r16(a),int(m.r8(a+2)),int(m.r8(a+3))};}
    void read(int i,std::uint8_t* to,int n)override{std::memcpy(to,m.at(kSmall+8+u32(i*n),1),std::size_t(n));}
    void write(int i,const Header& h,const std::uint8_t* from)override{const u32 a=kSmall+4*u32(i);m.w16(a,h.checksum);m.w8(a+2,u32(h.bytes));m.w8(a+3,u32(h.padded));std::memcpy(m.at(kSmall+8+u32(i*h.padded),1),from,std::size_t(h.padded));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_cabinet_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();const u32 seed=argc>3?u32(std::strtoul(argv[3],nullptr,10)):1;const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;u64 checked=0,repaired=0;
    const auto start=std::chrono::steady_clock::now();const auto one=std::make_unique<Harness>();Harness& t=*one;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    t.rng.seed(seed);CallLog calls{t.cpu};Help original_help(m),help(m);Saves saves(m,calls);Large large(m);Small small(m);
    const auto noise=[&](u32 at,u32 bytes){for(u32 i=0;i<bytes;++i)m.w8(at+i,u8(t.rng()));};const auto copy=[&](u32 to,u32 from,u32 n){for(u32 i=0;i<n;++i)m.w8(to+i,m.r8(from+i));};
    calls.replace(kSave,3);calls.replace(0x0c031560,-1,kMemory);calls.replace(kStore,1);calls.replace(kRandom,-1);t.cpu.watches.push_back({kRandom,[&](Cpu&){calls.returns(kRandom,u32(original_help.random()));}});
    calls.replace({0x0c1efd20,0x0c16d1e0,0x0c16d500,0x0c16de40,0x0c04fcc0,0x0c203120,0x0c0b0ae0},-1);
    // the battery memory is outside the test computer: the six routines that touch it are done here
    calls.replace({0x0c200c40,0x0c200cc0,0x0c200d00,0x0c200dc0,0x0c200e00,0x0c201060,0x0c2010a0},-1);
    const auto does=[&](u32 pc,std::function<void(Cpu&)> f){t.cpu.watches.push_back({pc,std::move(f)});};
    does(0x0c200c40,[&](Cpu&){copy(kLargeHeaders,kBattery,32);});does(0x0c200cc0,[&](Cpu&){copy(kBattery,kLargeHeaders,16);});does(0x0c200d00,[&](Cpu&){copy(kBattery+16,kLargeHeaders+16,16);});
    does(0x0c200dc0,[&](Cpu&){const u32 n=m.r32(0x0cb11e50);copy(kBattery+32,m.r32(0x0cb11e48),n);});does(0x0c200e00,[&](Cpu&){const u32 n=m.r32(0x0cb11e50);copy(kBattery+32+n,m.r32(0x0cb11e48),n);});
    does(0x0c201060,[&](Cpu& c){copy(c.r[5],kBattery+32,c.r[4]);});does(0x0c2010a0,[&](Cpu& c){copy(c.r[5],kBattery+32+c.r[4],c.r[4]);});
    auto& memory=overlay<idas3::CabinetMemory>(m,kMemory);auto& player=overlay<idas3::PlayerData>(m,kPlayer);auto& game=overlay<idas3::Game>(m,kGame);
    const idas3::FirstTimes first{reinterpret_cast<const idas3::FirstTimes::Entry*>(m.at(0x0c29ff64,4)),reinterpret_cast<const idas3::FirstTimes::Entry*>(m.at(0x0c2a0bd8,4)),reinterpret_cast<const std::int32_t(*)[4]>(m.at(0x0c2ef2ac,4))};
    const std::vector<Region> none;const std::vector<Region> big={{kMemory,kSize,"cabinet"},{kMemory+0x1dc40,kSize,"kept bits"}},bits={{kA,0x400,"packed"},{kB,0x400,"unpacked"}},book={{kMemory+0xe7b8,0x668,"bookkeeping"},{kGame,36,"game"}},
        store={{kBattery,0x800,"copies"},{kData,0x400,"data"},{kSmall,0x60,"small copies"}};
    t.scratch={{0x0cb11e20,0x50,"storage state"}};t.regions=big;t.prepare();
    const auto use=[&](const std::vector<Region>& r){t.regions=r;t.before.resize(r.size());t.original.resize(r.size());};
    u8 mask[kSize];
    try{
        noise(kMemory,kSize);original_help.rng.seed(seed);help.rng.seed(seed);
        if(!t.compare("defaults",0,[&]{t.cpu.r[4]=kMemory;return t.cpu.call(0x0c031860,kStack,4000000000ull)*0;},[&]{idas3::set_defaults(memory,first,help);calls.made(kStore,kMemory);return 0u;})||!calls.same("defaults",0))return 1;
        if(!t.compare("kept bits",0,[&]{t.cpu.r[4]=kMemory;return t.cpu.call(0x0c032e60,kStack)*0;},[&]{idas3::kept_bits(overlay<std::uint8_t[kSize]>(m,kMemory+0x1dc40));return 0u;}))return 1;
        noise(kMemory,kSize);if(!t.compare("car numbers",0,[&]{t.cpu.r[4]=kMemory;return t.cpu.call(0x0c032da0,kStack)*0;},[&]{idas3::number_cars(memory);return 0u;}))return 1;
        idas3::kept_bits(mask);
        if(!t.compare("size",0,[&]{t.cpu.r[4]=kMemory+0x1dc40;t.cpu.r[5]=kSize;return t.cpu.call(0x0c177340,kStack);},[&]{return u32(idas3::packed_size(mask,kSize));}))return 1;
        // power on, with what the last run left
        calls.replace({kReadAll},2);calls.replace(kDefaults,1);calls.replace(kSettings,0);calls.replace(0x0c200b40,-1,1);t.cpu.watches.push_back({kReadAll,[&](Cpu& c){copy(kMemory+kSize,kData,c.r[4]);}});Starts starts(m,calls);
        use({{kMemory,kSize,"cabinet"}});t.scratch.push_back({kMemory+kSize,0x1dc60,"packed copy and kept bits"});
        for(int k=0;k<12;++k){
            noise(kMemory,kSize);if(t.chance(80))memory.game=idas3::kGameName;memory.revision=u32(t.pick({0,0,0,1,32}));idas3::pack(m.at(kData,1),m.at(kMemory,1),mask,kSize);noise(kMemory,kSize);
            const u32 result=u32(t.integer(0,3));m.w32(kA,result);calls.returns(kReadAll,result);
            if(!t.compare("power on",u64(k),[&]{t.cpu.r[4]=kMemory;return t.cpu.call(0x0c031de0,kStack)*0;},[&]{idas3::power_on(memory,starts);return 0u;})||!calls.same("power on",u64(k)))return 1;
        }
        for(u64 i=0;i<cases;++i){
            if(i%4==0){
                use(bits);const u32 n=u32(t.integer(0,120));noise(kA,n);noise(kMask,n);if(t.chance(50))for(u32 k=0;k<n;++k)m.w8(kMask+k,mask[t.integer(0,int(kSize)-1)]);noise(kB,n);
                if(!t.compare("pack",i,[&]{auto& r=t.cpu.r;r[4]=kB;r[5]=kA;r[6]=kMask;r[7]=n;return t.cpu.call(0x0c177400,kStack)*0;},[&]{idas3::pack(m.at(kA,1),m.at(kB,1),m.at(kMask,1),int(n));return 0u;}))return 1;
                if(!t.compare("unpack",i,[&]{auto& r=t.cpu.r;r[4]=kA;r[5]=kB;r[6]=kMask;r[7]=n;return t.cpu.call(0x0c1774a0,kStack)*0;},[&]{idas3::unpack(m.at(kB,1),m.at(kA,1),m.at(kMask,1),int(n));return 0u;}))return 1;
                if(!t.compare("size",i,[&]{t.cpu.r[4]=kMask;t.cpu.r[5]=n;return t.cpu.call(0x0c177340,kStack);},[&]{return u32(idas3::packed_size(m.at(kMask,1),int(n)));}))return 1;
            }
            use(book);noise(kMemory+0xe7b8,0x668);noise(kPlayer,1228);
            for(u32 a=0xe7b8;a<0xedf0;a+=8){if(t.chance(5))m.w32(kMemory+a,0xffffffffu-u32(t.integer(0,1)));m.w32(kMemory+a+4,u32(t.integer(0,1)));}
            for(u32 a:{0xe7e0u,0xe7e8u})m.w32(kMemory+a,t.chance(20)?0u:u32(t.integer(1,800)));if(t.chance(60)){player.uses_left=t.integer(0,127);player.points=u32(t.integer(0,99999));player.versus={t.integer(0,99),t.integer(0,99),t.integer(0,30),0,0,0,t.integer(0,20),t.integer(0,20)};for(auto& h:memory.highest)h=t.integer(-1,100);if(t.chance(30))memory.highest[t.integer(0,7)]=player.versus.wins;}
            game={u32(t.rng()),t.pick({0,1,2,3,4,5}),u8(t.integer(0,1)),u8(t.integer(0,1)),{},t.integer(0,30),t.integer(0,8),t.integer(0,1),t.integer(0,2),u8(t.integer(0,1)),{},t.integer(0,34)};if(game.kind==5&&t.chance(30))game.course=8;
            const u32 now=game.started+(t.chance(80)?u32(double(t.integer(0,520))*781250.0+t.integer(-3,3)):u32(t.rng()));const idas3::GameEnd end{t.chance(50),t.chance(50)};calls.returns(0x0c1efd20,now);calls.returns(0x0c16de40,end.boost_off);calls.returns(0x0c16d1e0,end.was_challenged);
            if(!t.compare("game",i,[&]{t.cpu.r[4]=kGame;return t.cpu.call(0x0c077980,kStack)*0;},[&]{idas3::note_game(memory,game,now,player,end,saves);return 0u;})||!calls.same("game",i))return 1;
            {   // time to clean?
                const bool cleaned=t.chance(50),asked=t.chance(30);memory.cards_since_cleaning=u32(t.pick({0,149,150,t.integer(0,300),-1}));m.w32(0x0cbfbf04,cleaned?0x87654321u:0u);m.w32(0x0cbfbf08,asked?0x87654321u:0u);
                m.w32(kGame+12,0);calls.returns(0x0c04fcc0,kGame);calls.returns(0x0c0b0ae0,1);m.w8(kA+88,1);
                if(!t.compare("cleaning",i,[&]{t.cpu.r[4]=kA;return t.cpu.call(0x0c035960,kStack);},[&]{return u32(idas3::cleaning_due(memory,cleaned,asked));}))return 1;
            }
            {   // two copies, one or both of them damaged
                use(store);const bool wide=t.chance(50);const u32 n=u32(wide?t.integer(1,500):t.integer(1,40)),padded=(n+3)&~3u;noise(kData,padded);
                idas3::TwoCopies& s=wide?static_cast<idas3::TwoCopies&>(large):small;const idas3::TwoCopies::Header h{idas3::checksum(m.at(kData,1),int(padded))|(t.chance(10)&&wide?0xabcd0000u:0u),int(n),int(padded)};s.write(0,h,m.at(kData,1));if(t.chance(30))m.w8(kData,m.r8(kData)^1);
                idas3::TwoCopies::Header h2=h;h2.checksum=idas3::checksum(m.at(kData,1),int(padded));s.write(1,h2,m.at(kData,1));const u32 at=wide?kBattery:kSmall,size=wide?32+2*padded:8+2*padded;
                for(int k=t.pick({0,0,1,2});k>0;--k){const u32 a=at+u32(t.integer(0,int(size)-1));m.w8(a,m.r8(a)^(1u<<t.integer(0,7)));}noise(kData,padded);
                if(!t.compare(wide?"copies":"small copies",i,[&]{t.cpu.r[4]=n;t.cpu.r[5]=kData;return t.cpu.call(wide?0x0c201120:0x0c2014c0,kStack);},[&]{const auto r=idas3::restore(s,m.at(kData,1),int(n));repaired+=r==idas3::Restored::First||r==idas3::Restored::Second;++checked;return u32(r);}))return 1;
            }
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("the cabinet keeps %d of its %d bytes\n",idas3::packed_size(mask,kSize),int(kSize));
    char summary[160];std::snprintf(summary,sizeof summary,"%llu games noted, %llu pairs of copies checked and %llu repaired",(unsigned long long)cases,(unsigned long long)checked,(unsigned long long)repaired);t.report(0x0c031860,0x0c033100,summary,start);
}
