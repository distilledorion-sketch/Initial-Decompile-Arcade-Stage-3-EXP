// needs: cards/card.cpp cards/course_times.cpp
// Compares writing the player's data to the card's 196 bytes and reading it back with cards/.
//   cards_data_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/card.h"
#include <algorithm>
using namespace verify;
namespace {
constexpr u32 kPlayer=0x0c31c99c,kCard=0x0d010000,kCabinet=0x0d100000,kShares=0x0c2a655c;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_data_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPlayer,1228,"player"},{kCard,196,"card"}};t.scratch={{0x0c31ffbc,8,"place in the stream"},{0x0caaf1f0,720,"usual shares"}};
    t.prepare();CallLog calls{t.cpu};calls.replace(0x0c031560,-1,kCabinet);
    auto& p=overlay<idas3::PlayerData>(m,kPlayer);auto& c=overlay<idas3::Card>(m,kCard);auto& cabinet=overlay<idas3::CabinetTimes>(m,kCabinet+8);
    const idas3::SectionShares shares{reinterpret_cast<const std::int32_t(*)[2][4]>(m.at(kShares,4))};
    const auto noise=[&](void* at,std::size_t bytes){for(std::size_t i=0;i<bytes;++i)static_cast<u8*>(at)[i]=u8(t.rng());};
    u64 kept=0,restored=0,restarts=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        noise(&p,sizeof p);if(t.chance(70)){p.car=t.integer(0,34);p.parts.fitted[8]=u8(t.integer(0,63));p.name_length=t.integer(0,5);for(auto& x:p.name)x=t.integer(0,221);for(auto& x:p.at_night)x=t.integer(0,1);p.points=u32(t.integer(0,1100000000));p.round=t.integer(0,7);}
        const int met=t.integer(0,3);for(auto& r:p.rivals)r=u8(met==0?0:met==1?t.rng():met==2?t.pick({0x10,0x20,0x12,0x11}):t.pick({0,1,0x10,0x20,0x02}));
        if(t.chance(50))for(int r=28;r<31;++r)p.rivals[r]=u8(t.pick({0,0,1,0x10,0x20}));if(t.chance(15))for(auto& x:p.bunta_level)x=0;if(t.chance(20))p.round=0;if(t.chance(50))for(auto& x:p.course_printed)x=u8(t.integer(0,2)*t.integer(0,1));
        for(int k=0;k<36;++k)p.recent[k]=u8(k);std::shuffle(p.recent,p.recent+36,t.rng);
        for(int id=0;id<36;++id){
            const int course=id/2%9,n=idas3::kSections[course];const int total=t.chance(10)?0:t.integer(300000,2097151);p.best_time[id]=total;int share=0,all=0;const auto& part=shares.share[course][id%2];for(int x:part)all+=x;
            for(int k=0;k<3;++k){if(k<n)share+=part[k];p.section_time[id][k]=int(double(total)*share/(all?all:1))+(t.chance(10)?t.integer(-total/4,total/4):t.integer(-4000,4000));}
        }
        const bool fresh=t.chance(50);if(fresh)noise(&c,sizeof c);
        if(!t.compare("write",i,[&]{t.cpu.r[4]=kCard;return t.cpu.call(0x0c1aa3c0,kStack)*0;},[&]{idas3::write_card(c,p,shares);return 0u;}))return 1;
        // the cabinet: strangers' records, some of this player's own
        const idas3::PlayerData old=p;noise(&cabinet,sizeof cabinet);
        for(int k=0;k<8;++k)if(t.chance(60)){
            const int id=old.recent[k];auto& there=cabinet[id/2%9][id%2][id/18][1];auto& best=there.best[0];auto* letters=reinterpret_cast<u8*>(&best.name);
            u8 name[5];for(int n=0;n<5;++n)name[n]=u8(n<old.name_length?old.name[n]:220);std::copy(name,name+4,letters);best.car=(best.car&0xff00)|name[4]|u32(old.player_number&1023)<<16|u32(old.car)<<26;best.flags=u32(t.integer(0,1))|(old.at_night[id]!=0?2u:0);
            best.time=(old.best_time[id]&~3)+t.pick({0,1,3,5,6,-5,-6});for(int n=0;n<3;++n)there.best_section[n]=old.section_time[id][n]+(t.chance(5)?20:t.integer(-3,3));
            if(t.chance(20))letters[t.integer(0,3)]^=u8(t.pick({1,0,0}));if(t.chance(10))best.flags^=2;if(t.chance(10))best.car^=1u<<t.integer(0,31);
        }
        if(t.chance(30))for(int n=t.integer(1,6);n>0;--n)reinterpret_cast<u8*>(&c)[t.integer(0,193)]^=u8(1<<t.integer(0,7));          // a damaged card
        if(t.chance(30))c.name[t.integer(0,4)]=u8(t.integer(218,224));if(t.chance(20))c.round=u32(t.integer(0,15));
        noise(&p,sizeof p);if(t.chance(80))for(auto& r:p.rivals)r=0;p.rivals[27]=0;for(int k=0;k<36;++k)p.recent[k]=u8(k);if(t.chance(20))std::shuffle(p.recent,p.recent+36,t.rng);for(auto& x:p.name)x=t.pick({220,220,220,221});if(t.chance(50))p.flags=0x80;
        const int round=int(c.round);
        if(!t.compare("read",i,[&]{t.cpu.r[4]=kCard;return t.cpu.call(0x0c1aaa20,kStack)*0;},[&]{idas3::read_card(p,c,shares,cabinet);return 0u;}))return 1;
        restarts+=p.round>round;for(int k=0;k<8;++k){const int id=p.recent[k];kept+=p.section_time[id][0]!=0;restored+=p.section_time[id][0]!=0&&p.section_time[id][0]%4==0;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[200];std::snprintf(summary,sizeof summary,"%llu cards written and read; %llu courses kept their section times, %llu of them exactly; %llu stories restarted",(unsigned long long)cases,(unsigned long long)kept,(unsigned long long)restored,(unsigned long long)restarts);t.report(0x0c1aa280,0x0c1ac700,summary,start);
}
