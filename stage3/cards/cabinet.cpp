#include "cabinet.h"
#include <algorithm>
#include <cstring>
#include <iterator>

namespace idas3 {

// ---- Bookkeeping ------------------------------------------------------------------------------------------------------------------------

namespace {
void add(Counter& c,std::uint32_t n){
    const std::uint32_t before=c.count;
    c.count+=n;
    if(c.count<before)c.overflow|=1;
}
void set(Counter& c,std::uint32_t n){c.count=n;c.overflow&=~1u;}
void count_one(Counter& c,SaveRange& save){add(c,1);save.save(&c,sizeof c);}
}   // namespace

void note_length(CabinetMemory& c,std::uint32_t seconds,SaveRange& save){
    add(c.games,1);add(c.play_time,seconds);
    if(c.longest.count<seconds)set(c.longest,seconds);
    if(c.shortest.count>=seconds||c.shortest.count==0)set(c.shortest,seconds);
    save.save(&c.games,sizeof(Counter)*4);
    count_one(c.length[std::min(seconds/30,13u)],save);
}

void note_game(CabinetMemory& c,Game& g,std::uint32_t now,const PlayerData& p,GameEnd e,SaveRange& save){
    enum Kind {Story=0,Network=1,TimeAttack=2,Bunta=5};
    constexpr int kAkina=3,kAkinaSnow=8;
    g.started=now-g.started;                                // from here on it holds the length
    const std::uint32_t microseconds=g.started/100*128+g.started%100*128/100;
    note_length(c,microseconds/1000000,save);

    switch(g.kind){
    case Story:count_one(c.rival[g.rival],save);break;
    case Network:
        count_one(c.network_games,save);count_one(c.network[g.course],save);
        if(e.boost_off)count_one(c.other[1],save);
        if(g.wet)count_one(c.other[4],save);
        break;
    case TimeAttack:count_one(c.time_attack[g.course][g.direction],save);break;
    case Bunta:count_one(c.bunta[g.course==kAkinaSnow?kAkina:g.course],save);break;
    }
    count_one(g.automatic?c.automatic:c.manual,save);
    if(g.bought_card)count_one(c.cards,save);
    if(g.has_card)count_one(c.card_games,save);
    count_one(c.car[g.car],save);
    if(e.was_challenged)count_one(c.other[2],save);

    constexpr int kUses=51;
    const std::int32_t values[8]={kUses-p.uses_left,static_cast<std::int32_t>(p.points),p.versus.wins+p.versus.losses,p.versus.wins,p.versus.losses,p.versus.level,p.versus.run,p.versus.second_run};
    for(int i=0;i<8;++i)if(values[i]>=c.highest[i]){c.highest[i]=values[i];save.save(&c.highest[i],4);}
}

// Every 150 cards, once per time the cabinet is switched on; or when the operator asks for it in test mode.
bool cleaning_due(const CabinetMemory& c,bool cleaned_since_start,bool asked_for){
    return asked_for||(static_cast<std::int32_t>(c.cards_since_cleaning)>149&&!cleaned_since_start);
}

// ---- Defaults ---------------------------------------------------------------------------------------------------------------------------

void number_cars(CabinetMemory& c){
    for(auto& course:c.times)for(auto& direction:course)for(auto& weather:direction)
        for(std::uint32_t car=0;car<35;++car){auto& t=weather[1].by_car[car];t.car=(t.car&0x3ffffff)|car<<26;}
}

void set_defaults(CabinetMemory& c,const FirstTimes& f,DefaultsHelp& help){
    constexpr int kHappogahara=4,kNoLetter=221;
    constexpr std::uint32_t kNobody=1023;                   // a player number no card has
    c.game=kGameName;c.revision=0;
    for(Counter* k=&c.card_games;k<c.bunta+8;++k)set(*k,0);
    for(Counter* k=&c.automatic;k<c.other+5;++k)set(*k,0);
    std::fill(std::begin(c.highest),std::end(c.highest),0);

    const auto fill_in=[&](TimeRecord& t,int course,const FirstTimes::Entry& e){
        std::uint8_t name[6];
        bool ended=false;
        for(int i=0;i<6;++i){
            const int letter=ended||i==5?-1:help.letter(e.name,i);
            ended=letter<0;
            name[i]=static_cast<std::uint8_t>(ended?kNoLetter:letter);
        }
        t.time=f.seconds[course][3]*kSecond;
        std::memcpy(&t.name,name,4);
        t.car=name[4]|static_cast<std::uint32_t>(name[5])<<8|kNobody<<16|static_cast<std::uint32_t>(e.car)<<26;
        const std::uint32_t manual=static_cast<std::uint32_t>(help.random())&1;
        const std::uint32_t night=course==kHappogahara?1:static_cast<std::uint32_t>(help.random())&1;     // always night there
        t.flags=(t.flags&~3u)|manual|night<<1;
    };
    for(int course=0;course<9;++course)for(int direction=0;direction<2;++direction)for(int wet=0;wet<2;++wet)for(int card=0;card<2;++card){
        CourseRecords& r=c.times[course][direction][wet][card];
        for(int i=0;i<10;++i)fill_in(r.best[i],course,f.drivers[((course*2+direction)*2+wet)*10+i]);
        for(int i=0;i<35;++i)fill_in(r.by_car[i],course,f.cars[i]);
        for(int i=0;i<4;++i)r.best_section[i]=f.seconds[course][i]*kSecond;
        r.car_look=r.best[0].car_model()==RX7TypeA?0x02000000:0;                 // (?)
    }
    number_cars(c);
}

// ---- Storage ----------------------------------------------------------------------------------------------------------------------------

// What is left out: the overflow words but for one bit, times of 11 minutes and more, the car number where it is the place in the list, all of
// the dry times of Akina in snow, and every time driven without a card. Those last until the power goes off.
void kept_bits(std::uint8_t (&mask)[sizeof(CabinetMemory)]){
    std::memset(mask,0,sizeof mask);
    CabinetMemory& m=reinterpret_cast<CabinetMemory&>(mask);
    m.game=0xffffffff;m.revision=31;
    for(Counter* k=&m.card_games;k<m.bunta+9;++k)*k={0xffffffff,1};                 // one too many, which is also the next one
    for(Counter* k=&m.automatic;k<m.other+5;++k)*k={0xffffffff,1};
    for(auto& h:m.highest)h=-1;
    m.cards_since_cleaning=0xffffff;
    std::memset(m.cleaned_at,255,9);

    constexpr int kAkinaSnow=8;
    for(int course=0;course<9;++course)for(int direction=0;direction<2;++direction)for(int wet=course==kAkinaSnow?1:0;wet<2;++wet){
        CourseRecords& r=m.times[course][direction][wet][1];                        // only the times driven with a card
        for(auto& t:r.best)t={0x3fffff,-1,0xffff00ff,3};
        for(auto& t:r.by_car)t={0x3fffff,-1,0x03ff00ff,3};
        for(auto& s:r.best_section)s=-1;
        r.car_look=-1;
    }
}
int packed_size(const std::uint8_t* mask,int bytes){
    int bits=0;
    for(int i=0;i<bytes;++i)for(int b=0;b<8;++b)bits+=mask[i]>>b&1;
    return bits/8;
}
// Highest bit of a byte first; into the lowest free bit.
void pack(std::uint8_t* to,const std::uint8_t* from,const std::uint8_t* mask,int bytes){
    std::fill(to,to+bytes,std::uint8_t{0});
    int at=0;
    for(int i=0;i<bytes;++i)for(int b=7;b>=0;--b)if(mask[i]>>b&1){if(from[i]>>b&1)to[at/8]=static_cast<std::uint8_t>(to[at/8]|1<<at%8);++at;}
}
void unpack(std::uint8_t* to,const std::uint8_t* from,const std::uint8_t* mask,int bytes){
    std::fill(to,to+bytes,std::uint8_t{0});
    int at=0;
    for(int i=0;i<bytes;++i)for(int b=7;b>=0;--b)if(mask[i]>>b&1){if(from[at/8]>>at%8&1)to[i]=static_cast<std::uint8_t>(to[i]|1<<b);++at;}
}

// Looks like the usual 16-bit CRC, but adds where that one uses exclusive or.
std::uint32_t checksum(const std::uint8_t* data,int bytes){
    const auto shift=[](std::uint32_t v){for(int i=0;i<8;++i)v=v&0x80000000?v*2+0x10210000:v*2;return v;};
    std::uint32_t sum=0xdebdeb00;
    for(int i=0;i<bytes;++i)sum=shift((sum&0xffffff00)+data[i]);
    return shift(sum)>>16;
}

Restored restore(TwoCopies& s,std::uint8_t* to,int bytes){
    const int padded=(bytes+3)&~3;
    bool good[2]={};
    const TwoCopies::Header h[2]={s.header(0),s.header(1)};
    // Both headers must fit, even if only one copy is damaged.
    if(h[0].bytes==bytes&&h[1].bytes==bytes&&h[0].padded==padded&&h[1].padded==padded)
        for(int i=0;i<2;++i){s.read(i,to,padded);good[i]=checksum(to,padded)==(h[i].checksum&0xffff);}
    if(good[0]&&good[1])return Restored::Both;              // the second copy is the one in use now
    if(good[0])s.read(0,to,padded);
    else if(good[1])s.read(1,to,padded);
    else std::fill(to,to+padded,std::uint8_t{0});
    const TwoCopies::Header fixed{checksum(to,padded),bytes,padded};
    s.write(0,fixed,to);s.write(1,fixed,to);
    return good[0]?Restored::First:good[1]?Restored::Second:Restored::Neither;
}

void power_on(CabinetMemory& c,PowerOnHelp& help){
    static std::uint8_t mask[sizeof(CabinetMemory)],packed[sizeof(CabinetMemory)];
    kept_bits(mask);
    const Restored r=help.read(packed,packed_size(mask,sizeof mask));
    unpack(reinterpret_cast<std::uint8_t*>(&c),packed,mask,sizeof mask);
    number_cars(c);
    if(r==Restored::Neither||c.game!=kGameName||c.revision!=0){
        help.set_defaults();
        c.cards_since_cleaning=0;help.save(&c.cards_since_cleaning,4);
    }
    if(r==Restored::Neither)help.reset_settings();          // lost together: they share the battery (?)
}
}   // namespace idas3
