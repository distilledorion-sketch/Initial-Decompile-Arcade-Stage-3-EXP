// needs: cards/tracks.cpp cards/old_cards.cpp cards/card.cpp cards/course_times.cpp
// Compares the scrambled stripe, made and read back, and cards of the first two versions of the game with cards/.
//   cards_stripe_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/tracks.h"
#include "../cards/old_cards.h"
#include <algorithm>
using namespace verify;
namespace {
constexpr u32 kPlayer=0x0c31c99c,kRecord=0x0c4015b0,kStripeAt=0x0c40180c,kRandom=0x0c1f9e60,kFirst=0x0c4018dc,kSecond=0x0c400f40;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_stripe_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}for(u32 k=0;k<3;++k)idas3::stripe_key[k]=m.r32(0x0c157378+4*k);
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPlayer,1228,"player"},{kRecord,192,"data"},{kRecord+192,3,"the last three bytes"},{kStripeAt,204,"stripe"},{kStripeAt+204,3,"its last three bytes"},{kFirst,196,"first version"},{kSecond,196,"second version"}};
    t.scratch={{kRecord+195,4,"beyond the data"},{kStripeAt+207,8,"beyond the stripe"},{kFirst+196,8,""},{kSecond+196,8,""},{0x0ca9c438,0xa00,"random words"},{0x0caa9490,0x30,"scrambler"},{0x0c401744,200,"work"},{0x0c4019a4,0x100,"work"}};
    t.prepare();CallLog calls{t.cpu};calls.replace(kRandom,-1);
    auto& p=overlay<idas3::PlayerData>(m,kPlayer);auto& stripe=overlay<std::uint8_t[idas3::kStripe]>(m,kStripeAt);
    const auto noise=[&](u32 at,u32 bytes){for(u32 i=0;i<bytes;++i)m.w8(at+i,u8(t.rng()));};
    const u32 readers[3]={0x0c0afd00,0x0c0afdc0,0x0c0afe80},places[3]={kFirst,kSecond,kRecord};const idas3::GameTag tags[3]={idas3::kFirstVersion,idas3::kSecondVersion,idas3::kThirdVersion};
    u64 read=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // The original copies eight bytes too many here, into the buffer for first-version cards, which is not in use then.
        noise(kRecord,199);const u32 number=u32(t.integer(0,32767));calls.returns(kRandom,number);
        if(!t.compare("make stripe",i,[&]{return t.cpu.call(0x0c0afc60,kStack)*0;},[&]{idas3::make_stripe(stripe,overlay<std::uint8_t[idas3::kOnStripe]>(m,kRecord),number<<16|number);
            for(u32 k=0;k<8;++k)m.w8(kStripeAt+207+k,m.r8(0x0c401a6b+k));return 0u;}))return 1;
        const int version=t.integer(0,2);std::memcpy(stripe+138,tags[version].letters,8);if(t.chance(20))stripe[t.integer(0,206)]^=u8(1<<t.integer(0,7));if(t.chance(30)){const u32 key=t.rng();std::memcpy(stripe,&key,4);}
        const int asked=t.chance(70)?version:t.integer(0,2);noise(kRecord,199);
        // The two older readers take one byte more than the card holds; it is whatever followed in memory.
        if(!t.compare("read stripe",i,[&]{return t.cpu.call(readers[asked],kStack)&255;},[&]{const bool ok=idas3::read_stripe(overlay<std::uint8_t[idas3::kOnStripe]>(m,places[asked]),stripe,tags[asked]);read+=ok;if(ok&&asked<2)m.w8(places[asked]+195,m.r8(0x0c401744+195));return u32(ok);}))return 1;
        // Old cards. The original assumes a new player, so no rivals have been beaten yet.
        noise(kPlayer,1228);for(auto& r:p.rivals)r=u8(t.integer(0,15));p.round=0;for(auto& x:p.name)x=t.chance(80)?220:t.integer(0,221);
        auto& first=overlay<idas3::FirstCard>(m,kFirst);auto& second=overlay<idas3::SecondCard>(m,kSecond);noise(kFirst,196);noise(kSecond,196);
        if(t.chance(80))first.car=u32(t.pick({t.integer(0,23),8,9,13,15}));if(first.car==8)first.colour=u32(t.integer(0,5));if(t.chance(70)){u32 name=0;const int letters=t.integer(0,5);for(int k=4;k>=0;--k)name=name*78+u32(k>=letters?77:t.integer(0,41));first.name=name;}
        if(t.chance(20))second.car=12;if(second.car==12)second.colour=u32(t.integer(0,5));for(auto& x:second.name)if(t.chance(60))x=u8(t.pick({220,220,221,222,t.integer(0,255)}));
        const bool one=t.chance(50);
        if(!t.compare(one?"first version":"second version",i,[&]{t.cpu.r[4]=one?kFirst:kSecond;return t.cpu.call(one?0x0c165120:0x0c166460,kStack)*0;},[&]{if(one)idas3::take_over(p,first);else idas3::take_over(p,second);return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu stripes made, %llu read",(unsigned long long)cases,(unsigned long long)read);t.report(0x0c156dc0,0x0c157300,summary,start);
}
