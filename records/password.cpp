#include "password.h"
#include <algorithm>

namespace idas3 {
namespace {

constexpr std::uint32_t kSwapped=0x318b;                    // the bits the two halves exchange every round
constexpr int kRounds=14;

std::uint32_t checksum(const std::uint8_t* bytes,int count){
    std::uint32_t sum=0x57377534;
    for(int i=0;i<count;++i)sum+=(bytes[i]*13u+static_cast<std::uint32_t>(i)*71u+1u)*0x19660d+0x3c6ef35f;
    return sum;
}
// The table says where each bit goes, counted from the top.
std::uint32_t spread(std::uint32_t v,const std::uint32_t* where){std::uint32_t r=0;for(int i=0;i<32;++i)if(v&(1u<<(31-i)))r|=1u<<(31-where[i]);return r;}
std::uint32_t gather(std::uint32_t v,const std::uint32_t* where){std::uint32_t r=0;for(int i=0;i<32;++i)if(v&(1u<<(31-where[i])))r|=1u<<(31-i);return r;}
std::uint32_t replace_bytes(std::uint32_t v,const std::uint32_t* table){return (v&0xffff0000)|(table[(v>>8)&255]<<8)|table[v&255];}
std::uint32_t turn_left(std::uint32_t v,int bits){return ((v>>(bits-1))&1)|((v&((1u<<(bits-1))-1))<<1);}
std::uint32_t turn_right(std::uint32_t v,int bits){return ((v&1)<<(bits-1))|((v&((1u<<bits)-1))>>1);}
void exchange(std::uint32_t& a,std::uint32_t& b){const std::uint32_t old=a;a=(a&~kSwapped)|(b&kSwapped);b=(b&~kSwapped)|(old&kSwapped);}

// Two numbers of 24 or 25 bits are scrambled fourteen times and written as seven base-12 digits each.
struct Halves {std::uint32_t a,b;};
struct Shape {int letters,bits_a;const std::uint32_t *spread_a,*order,*order_back;};

void scramble(std::uint32_t* out,Halves h,std::uint32_t key,const PasswordTables& t,const Shape& s){
    for(int i=0;i<kRounds;++i){
        exchange(h.a,h.b);
        h.a=turn_left(replace_bytes(spread(h.a,s.spread_a)^key,t.bytes),s.bits_a);
        h.b=turn_left(replace_bytes(spread(h.b,t.spread_b)^key,t.bytes),25);
    }
    // The long form has two extra letters that are always the same: the table gives digits 5 and 2, shown as letters 0 and 5 (in places 12 and 7).
    std::uint8_t digits[16]={};
    for(std::uint32_t half=0,v=h.a;half<2;++half,v=h.b)for(int i=6;i>=0;--i){digits[half*7+static_cast<std::uint32_t>(i)]=static_cast<std::uint8_t>(v%12);v/=12;}
    digits[14]=static_cast<std::uint8_t>(t.letters_back[0]);digits[15]=static_cast<std::uint8_t>(t.letters_back[5]);
    for(int i=0;i<s.letters;++i)out[i]=t.letters[digits[s.order[i]]];
}
Halves unscramble(const std::uint32_t* in,std::uint32_t key,const PasswordTables& t,const Shape& s){
    std::uint32_t digits[16]={};
    for(int i=0;i<s.letters;++i)digits[i]=t.letters_back[in[s.order_back[i]]]&255;
    Halves h{0,0};
    for(int i=0;i<7;++i){h.a=h.a*12+digits[i];h.b=h.b*12+digits[7+i];}
    for(int i=0;i<kRounds;++i){
        h.a=gather(replace_bytes(turn_right(h.a,s.bits_a),t.bytes_back)^key,s.spread_a);
        h.b=gather(replace_bytes(turn_right(h.b,25),t.bytes_back)^key,t.spread_b);
        exchange(h.a,h.b);
    }
    return h;
}

std::uint32_t key_from(const std::uint8_t (&name)[5],std::uint32_t driver,bool making){
    std::uint8_t bytes[7];
    for(int i=0;i<5;++i)bytes[i]=making&&name[i]==0xca?55:name[i];     // two codes for the same letter (?). Reading forgets this step.
    bytes[5]=static_cast<std::uint8_t>(driver);bytes[6]=static_cast<std::uint8_t>(driver>>16);
    return checksum(bytes,7)&0xfffff;
}
std::uint32_t check_bits(Halves h,std::uint32_t top_of_a){
    const std::uint8_t bytes[7]={static_cast<std::uint8_t>((h.b>>24)&1),static_cast<std::uint8_t>(h.b>>16),static_cast<std::uint8_t>(h.b>>8),static_cast<std::uint8_t>(h.b),
        static_cast<std::uint8_t>(h.a),static_cast<std::uint8_t>(h.a>>8),static_cast<std::uint8_t>((h.a>>16)&top_of_a)};
    return checksum(bytes,7)&63;
}
Shape short_form(const PasswordTables& t){return {14,24,t.spread_a,t.order_14,t.order_14_back};}
Shape long_form(const PasswordTables& t){return {16,25,t.spread_b,t.order_16,t.order_16_back};}
}   // namespace

// ---- A course time ------------------------------------------------------------------------------------------------------------------

// Snowy Akina does not fit into the three bits for the course. It is written as Happogahara by day, which cannot happen.
constexpr std::uint32_t kHappogahara=4,kAkinaSnow=8;

void make_password(std::uint32_t (&out)[14],const TimePassword& p,const PasswordTables& t){
    Halves h{0,0};
    if(p.course==kAkinaSnow)h.a=kHappogahara<<5;
    else{h.a=(p.course&15)<<5;h.b=(p.at_night&1)<<2;}
    h.a|=(p.car&31)|(p.driver&0x3ff)<<8;
    h.b|=((p.car>>5)&1)|(p.manual&1)<<1|(p.direction&1)<<3|(p.wet&1)<<4|(static_cast<std::uint32_t>(t.slowest[p.wet][p.course]-p.time)&0xfffff)<<5;
    h.a|=check_bits(h,3)<<18;
    scramble(out,h,key_from(p.name,p.driver,true),t,short_form(t));
}

PasswordCheck read_password(TimePassword& p,const std::uint32_t (&in)[14],const PasswordTables& t){
    const Halves h=unscramble(in,key_from(p.name,p.driver,false),t,short_form(t));
    const std::uint32_t driver=p.driver;
    p.course=(h.a>>5)&7;p.at_night=(h.b>>2)&1;
    if(p.course==kHappogahara&&!p.at_night){p.course=kAkinaSnow;p.at_night=1;}
    p.direction=(h.b>>3)&1;p.wet=(h.b>>4)&1;
    p.time=t.slowest[p.wet][p.course]-static_cast<std::int32_t>((h.b>>5)&0xfffff);
    p.manual=(h.b>>1)&1;p.car=(h.a&31)|(h.b&1)<<5;p.driver=(h.a>>8)&0x3ff;
    if(check_bits(h,3)!=((h.a>>18)&63))return PasswordCheck::Misspelt;
    return p.driver==driver?PasswordCheck::Good:PasswordCheck::WrongDriver;
}

// ---- The long form ------------------------------------------------------------------------------------------------------------------

void make_password(std::uint32_t (&out)[16],const ScorePassword& p,const PasswordTables& t){
    const std::uint32_t value=std::min(p.value,0xffffffu);
    Halves h{((value>>15)&0x1ff)|(p.driver&0x3ff)<<9,(p.first&31)|(p.second&31)<<5|(value&0x7fff)<<10};
    h.a|=check_bits(h,7)<<19;
    scramble(out,h,key_from(p.name,p.driver,true),t,long_form(t));
}

PasswordCheck read_password(ScorePassword& p,const std::uint32_t (&in)[16],const PasswordTables& t){
    const Halves h=unscramble(in,key_from(p.name,p.driver,false),t,long_form(t));
    const std::uint32_t driver=p.driver;
    p.first=h.b&31;p.second=(h.b>>5)&31;p.value=(h.a&0x1ff)<<15|((h.b>>10)&0x7fff);p.driver=(h.a>>9)&0x3ff;
    if(check_bits(h,7)!=((h.a>>19)&63))return PasswordCheck::Misspelt;
    return p.driver==driver?PasswordCheck::Good:PasswordCheck::WrongDriver;
}
}   // namespace idas3
