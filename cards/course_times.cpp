// How 36 best times and their section times fit into 144 bytes.
//
// Every course variant gets 19 bits for its time, in steps of four clock units (0.0007 s). The section times take 17 bits each, so there is
// only room for the eight variants driven last. The others lose their section times when the card is written.
#include "card.h"
#include <cstdlib>
#include <utility>

namespace idas3 {
namespace {

constexpr int kDetailed=8,kSectionBits=17,kTimeBits=19,kNumberBits=6;

// The first bit of a value is its highest one and goes to the lowest free place.
struct BitStream {
    std::uint32_t* words;int at=0;
    void write(std::uint32_t value,int bits){for(;bits>0;--bits,++at)words[at/32]|=(value>>(bits-1)&1)<<at%32;}
    std::uint32_t read(int bits){std::uint32_t v=0;for(;bits>0;--bits,++at)v=v<<1|(words[at/32]>>at%32&1);return v;}
};

// How far into the time the end of a section usually is.
float usual_part(const SectionShares& s,int course,int direction,int sections){
    const std::int32_t* share=s.share[course][direction];int so_far=0,all=0;
    for(int i=0;i<4;++i){all+=share[i];if(i<sections)so_far+=share[i];}
    return static_cast<float>(so_far)/static_cast<float>(all);
}

// A section is stored as its difference from the usual, moved to the middle of the range: an average section. Most values fall close to
// that, so the range is cut into eight steps that are narrow in the middle, and each step is halved fourteen times.
struct Steps {
    std::uint32_t edge[9];
    Steps(std::uint32_t total,int sections){
        constexpr std::uint32_t k[9]={0,53,60,63,0,65,68,75,0};
        for(int i=0;i<9;++i)edge[i]=sections==3?total*k[i]/192:total*k[i]>>8;
        edge[0]=total>>3;edge[4]=sections==3?total/3:total>>2;edge[8]=total>>1;
    }
};
}   // namespace

std::uint32_t pack_section(std::uint32_t value,std::uint32_t total,int sections,int bits){
    if(bits<3)return 0;
    const Steps s(total,sections);
    if(value<s.edge[0]||value>s.edge[8])return 0;           // unusually fast or slow: not stored
    int step=0;
    while(step<7&&value>=s.edge[step+1])++step;
    const float target=static_cast<float>(value/6*6+3);
    float low=static_cast<float>(s.edge[step]),high=static_cast<float>(s.edge[step+1]);
    std::uint32_t code=static_cast<std::uint32_t>(step);
    for(int i=3;i<bits;++i){
        const float middle=(low+high)*0.5f;
        code<<=1;
        if(middle>target)high=middle;
        else{low=middle;code|=1;}
    }
    return code;
}
std::uint32_t unpack_section(std::uint32_t code,std::uint32_t total,int sections,int bits){
    if(bits<3||code==0)return 0;
    const Steps s(total,sections);
    const std::uint32_t step=code>>(bits-3);
    float low=static_cast<float>(s.edge[step]),high=static_cast<float>(s.edge[step+1]);
    for(int i=bits-4;i>=0;--i){
        const float middle=(low+high)*0.5f;
        if(code>>i&1)low=middle;else high=middle;
    }
    return static_cast<std::uint32_t>(high)/6*6+5;          // the last of its six clock units: with the clock at 6,000 a second (panels/numbers.h) that is the end of its thousandth of a second
}

void write_times(Card& c,PlayerData& p,const SectionShares& s){
    c.table=1;
    for(auto& word:c.times)word=0;
    BitStream out{c.times};
    out.write(kDetailed,kNumberBits);
    for(int i=0;i<kDetailed;++i)out.write(p.recent[i],kNumberBits);
    // Which variants come first is on the card. The rest follow in order, so the list itself is put in order here.
    for(int i=kDetailed;i<kCourseVariants-1;++i)for(int j=i+1;j<kCourseVariants;++j)if(p.recent[i]>p.recent[j])std::swap(p.recent[i],p.recent[j]);

    for(int i=0;i<kCourseVariants;++i){
        const int id=p.recent[i],course=id/2%9,direction=id%2,sections=kSections[course],bits=i<kDetailed?kSectionBits:0;
        const std::uint32_t night=p.at_night[id]!=0,total=static_cast<std::uint32_t>(p.best_time[id]);
        if(id<24)c.night_dry=(c.night_dry&~(1u<<id))|night<<id;
        else c.night_rest=static_cast<std::uint16_t>((c.night_rest&~(1u<<(id-24)))|night<<(id-24));
        out.write(total>>2,kTimeBits);
        for(int k=0;k<sections-1;++k){
            const int usual=static_cast<int>(static_cast<float>(p.best_time[id])*usual_part(s,course,direction,k+1));
            out.write(pack_section(static_cast<std::uint32_t>(p.best_time[id]/sections+p.section_time[id][k]-usual),total,sections,bits),bits);
        }
    }
}

void read_times(PlayerData& p,Card& c,const SectionShares& s){
    c.table=1;
    BitStream in{c.times};
    in.read(kNumberBits);                                   // says 8, but nothing looks at it
    bool seen[kCourseVariants]={};
    for(int place=0;place<kDetailed;++place){
        const std::uint32_t id=in.read(kNumberBits);
        if(id>=kCourseVariants||seen[id])continue;          // damaged card (?)
        seen[id]=true;
        int from=kCourseVariants-1;
        while(from>place&&p.recent[from]!=id)--from;
        for(;from>place;--from)p.recent[from]=p.recent[from-1];
        p.recent[place]=static_cast<std::uint8_t>(id);
    }

    for(int i=0;i<kCourseVariants;++i){
        const int id=p.recent[i],course=id/2%9,direction=id%2,sections=kSections[course],bits=i<kDetailed?kSectionBits:0;
        const int total=static_cast<int>(in.read(kTimeBits)<<2);
        p.at_night[id]=id<24?c.night_dry>>id&1:c.night_rest>>(id-24)&1;
        p.best_time[id]=total;
        bool missing=false;
        for(int k=0;k<sections-1;++k){
            int time=static_cast<int>(unpack_section(in.read(bits),static_cast<std::uint32_t>(total),sections,bits));
            if(time==0)missing=true;
            else time+=-total/sections+static_cast<int>(static_cast<float>(total)*usual_part(s,course,direction,k+1));
            p.section_time[id][k]=time;
        }
        if(missing)for(int k=0;k<sections-1;++k)p.section_time[id][k]=0;          // one is missing: all are dropped
    }
}

// The packed section times are a little off. If this player holds the cabinet's record with the same time, the cabinet knows them exactly.
void restore_section_times(PlayerData& p,const CabinetTimes& cabinet){
    std::uint8_t name[5];
    for(int i=0;i<5;++i)name[i]=static_cast<std::uint8_t>(p.name[i]==221?kBlank:p.name[i]);
    for(int i=0;i<kDetailed;++i){
        const int id=p.recent[i],course=id/2%9,direction=id%2,wet=id/18;
        const CourseRecords& there=cabinet[course][direction][wet][1];
        const TimeRecord& best=there.best[0];
        const auto* letters=reinterpret_cast<const std::uint8_t*>(&best.name);
        bool same=true;
        for(int k=0;k<5;++k)same&=(letters[k]==221?kBlank:letters[k])==name[k];
        same=same&&static_cast<int>(best.car>>16&1023)==(p.player_number&1023)&&static_cast<int>(best.car_model())==(p.car&63);
        same=same&&static_cast<int>(best.flags>>1&1)==(p.at_night[id]&1)&&std::abs(best.time-p.best_time[id])<=5;
        if(!same)continue;
        bool wrong=false;
        for(int k=0;k<kSections[course]-1;++k){
            const int exact=there.best_section[k]&~3;
            if(std::abs(p.section_time[id][k]-exact)>11)wrong=true;
            else p.section_time[id][k]=exact;
        }
        if(wrong)for(int k=0;k<kSections[course]-1;++k)p.section_time[id][k]=0;
    }
}
}   // namespace idas3
