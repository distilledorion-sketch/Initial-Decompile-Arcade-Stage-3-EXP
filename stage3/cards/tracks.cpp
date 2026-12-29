#include "tracks.h"
#include <cstring>

namespace idas3 {
namespace {

// A stream of random numbers from a list of 521 words. This generator is in a well-known Japanese book of C algorithms (Haruhiko Okumura's), with
// the same starting multiplier.
class RandomWords {
    static constexpr int kLength=521;
    std::uint32_t words[kLength];int at;
    void refill(){
        for(int i=0;i<32;++i)words[i]^=words[i+kLength-32];
        for(int i=32;i<kLength;++i)words[i]^=words[i-32];
        at=0;
    }
public:
    RandomWords(std::uint32_t seed,int refills,int skipped){
        if(seed==0)seed=1;
        for(int i=0;i<17;++i){
            std::uint32_t word=0;
            for(int bit=0;bit<32;++bit){seed=seed*1566083941u+1;word=word>>1|(seed&0x80000000u);}
            words[i]=word;
        }
        words[16]=words[16]<<23^words[0]>>9^words[15];
        for(int i=17;i<kLength;++i)words[i]=words[i-17]<<23^words[i-16]>>9^words[i-1];
        for(int i=0;i<refills;++i)refill();
        at=kLength-1;
        for(int i=0;i<skipped;++i)next();
    }
    std::uint32_t next(){if(++at==kLength)refill();return words[at];}
};
}   // namespace

std::uint32_t stripe_key[3]{};

// Only the low half of every byte of the key is used: 65,536 different keys, one of which is written in front of the data.
void scramble(std::uint32_t key,const std::uint8_t* from,std::uint8_t* to,int bytes){
    const std::uint32_t words[4]={key,stripe_key[0],stripe_key[1],stripe_key[2]};
    std::uint32_t k[16];
    for(int i=0;i<16;++i)k[i]=words[i/4]>>(24-i%4*8)&15;

    std::uint32_t seed=0;for(int i=0;i<8;++i)seed=seed<<4|k[i];
    RandomWords random(seed,static_cast<int>(3+(k[8]^k[15])),static_cast<int>(k[9]^k[14]));

    // Eight bytes at a time, each block mixed with the one before.
    std::uint8_t mask[8];
    for(int i=0;i<8;++i){const std::uint32_t n=k[2*i+1];mask[i]=static_cast<std::uint8_t>((n&2)<<2|(n&4)|(n&1)<<1|n>>3);}
    const auto next_mask=[&]{
        const std::uint32_t pair[2]={random.next(),random.next()};
        std::uint8_t b[8];std::memcpy(b,pair,8);
        for(int i=0;i<8;++i)mask[i]^=b[i];
    };
    for(std::uint32_t i=(k[12]^k[11])+1;i>0;--i)next_mask();
    for(int i=0;i<bytes;++i){if(i%8==0)next_mask();to[i]=from[i]^mask[i%8];}
}

namespace {constexpr int kTag=138,kSecondPart=kTag+8,kFirstBytes=kTag-4;}

void make_stripe(std::uint8_t (&stripe)[kStripe],const std::uint8_t (&data)[kOnStripe],std::uint32_t key){
    std::uint8_t mixed[kOnStripe];
    scramble(key,data,mixed,kOnStripe);
    std::memcpy(stripe,&key,4);std::memcpy(stripe+4,mixed,kFirstBytes);
    std::memcpy(stripe+kTag,kThirdVersion.letters,8);std::memcpy(stripe+kSecondPart,mixed+kFirstBytes,kOnStripe-kFirstBytes);
}
bool read_stripe(std::uint8_t (&data)[kOnStripe],const std::uint8_t (&stripe)[kStripe],const GameTag& tag){
    if(std::memcmp(stripe+kTag,tag.letters,8)!=0)return false;
    std::uint8_t mixed[kOnStripe];
    std::memcpy(mixed,stripe+4,kFirstBytes);std::memcpy(mixed+kFirstBytes,stripe+kSecondPart,kOnStripe-kFirstBytes);
    std::uint32_t key;std::memcpy(&key,stripe,4);
    scramble(key,mixed,data,kOnStripe);
    return true;
}
}   // namespace idas3
