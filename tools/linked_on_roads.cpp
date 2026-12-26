// A whole race of two linked cabinets on the real roads: two complete cabinets, each with its own memory, its own driver and its own copy of the race, and a cable between them that is late and
// sometimes loses a message. In every update both run Sega's code and the readable code, which have to agree to the last bit, also in the 720 bytes they send (versus/link.h, versus/linked_race.h).
// The cable itself is only imitated: how it works is in versus/cable.h and has a test of its own. Everything else as in phases_on_roads.cpp.
//   <image> <folder with the road files> <course direction> <f = both codes, t = the readable code alone> [seed] [0, 1, 2: only every third race]      Started by finish_drive.py with the word linked.
#define WITH_LINK
#include "phases_on_roads.cpp"
#include <memory>
constexpr u32 packet(int k){return kPackets+kPacketSize*u32(k);}
struct LinkedRig:PhaseRig{
    std::unique_ptr<Link> wire;int point=0,was=0,back=0,updates[5]={},over=0;float push=14,aside=0;bool view=false;
    CabinetState& block(int k){return at<CabinetState>(packet(k)+24);}       // 0, 1: received from that cabinet; 2: about to be sent
    void begin(ClockStart& s)override{Cabinets c=link->cabinets();start_linked_race(s,c);}
    void connect(int number,bool host){
        cabinet=number;linked=host;
        for(u32 a:{0x0c069e40u,0x0c05a300u,0x0c161be0u,0x0c05a600u,0x0c16db80u,0x0c16d860u,0x0c16d940u}){forget(a);std::erase_if(cpu.watches,[a](const auto& w){return w.first==a;});}      // Sega's own again
        calls.returns(0x0c160160,1);
        const u32 slot=cpu.call(0x0c05a300,kStack);m.w32(slot,kManager);std::memset(m.at(kManager,4),0,0x400);
        m.w32(kManager+12,2);m.w32(kManager+16,u32(number));m.w32(kManager+20,kPairs);m.w32(kManager+24,kPairs+16);m.w32(kManager+28,kCoordinator);m.w32(kCoordinator,kManager);m.w32(kCoordinator+20,u32(host?number:1-number));m.w32(kCoordinator+24,3);        // both are members
        for(int k=0;k<3;++k){m.w32(kPairs+8*u32(k),24);m.w32(kPairs+8*u32(k)+4,packet(k));}
        m.w32(kAura+12,kVoid);wire=std::make_unique<Link>(Link{block(2),block(1-number),block(number),host});link=wire.get();
    }
};
static bool (*after_linked)(LinkedRig& t,int seed)=nullptr;      // after_on_roads.cpp goes on from the end of the race
int linked_main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static LinkedRig rigs[2];
    for(auto& t:rigs){
        if(!t.m.load_image(v[1]))return 2;
        prepare_phases(t,{{packet(2)+24,720,"message"},{0x0c4007ec,168,"own car as received"},{kChampion,8,"streak"}},{{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"},{0x0ca9b330,4,"first call"}});
    }
    const int cd=std::atoi(v[3]);const bool both=v[4][0]=='f';const u32 seed=argc>5?u32(std::atoi(v[5])):1;const int part=argc>6?std::atoi(v[6]):-1;
    static const char* results[]={"WON","LOST","TIME UP in front","TIME UP behind"};
    for(int number=0;number<3;++number){
        if(part>=0&&number!=part)continue;
        std::mt19937 dice(seed*7919+u32(cd)*31+u32(number));const auto roll=[&](int a,int b){return a+int(dice()%u32(b-a+1));};
        const int wet=cd<16&&roll(0,1),host=roll(0,1),night=roll(0,1),boost_off=roll(0,2)==0,delay=roll(1,4),lost=roll(0,1)?roll(1,10):0,late=roll(0,12),difficulty=roll(0,4),champion=roll(0,1);const bool near_end=roll(0,2)==0;
        const int own_delay=roll(0,1)?delay:roll(1,4);const bool slow=roll(0,2)==0;         // slow: two drivers who run out of time
        bool same=true;int cars[2]={roll(0,34),roll(0,34)},contacts=0,lead_changes=0;float furthest=0;
        std::vector<CabinetState> sent[2];
        for(int k=0;k<2&&same;++k){
            LinkedRig& t=rigs[k];t.course_files(v[2],cd,0);t.strip(v[2]);t.rng.seed(seed*104729+u32(cd*100+number*10+k));t.connect(k,k==host);
            original_sounds.clear();readable_sounds.clear();sega_events.clear();our_events.clear();t.calls.original.clear();t.calls.readable.clear();t.heap_on=false;
            t.challenger=champion;t.calls.returns(0x0c16d1e0,u32(champion));
            same=t.grid(cars[k],0,cars[1-k],0,wet,false,both);same=t.set_up(slow?4:near_end?0:difficulty,false,wet,both)&&same;if(cd==11)t.points=std::min(int(t.line.size()),530);
            auto& r=t.race();t.build_phases();r.night=night;t.m.w32(kRace+0x6cc,kAura);t.m.w32(kFlags,t.chance(70)?3:0);*t.m.at(kEnding,1)=0;t.m.w32(0x0c31ce0c,u32(t.integer(-1,20)));t.m.w32(0x0c4004d8,u32(boost_off));
            for(u32 a=0;a<0xf000;a+=4)t.m.w32(kWorker+a,1250000);for(u32 a=0x0c31cb6c;a<0x0c31cb8c;a+=4)t.m.w32(a,u32(t.integer(0,30)));for(u32 a=0;a<6;++a)t.m.w32(0x0c31c9c8+4*a,u32(t.integer(1,80)));t.m.w32(0x0c31c9e8,5);t.m.w32(0x0c31c9ac,u32(cars[k]));
            for(int b=0;b<3;++b){auto& s=t.block(b);std::memset(&s,0,sizeof s);s.cabinet=b==2?k:b;s.taking_part=1;s.boost_vote=u8(boost_off);s.level=t.integer(0,20);s.streak=t.integer(0,9);}
            sent[k].assign(1,t.block(2));t.point=t.was=t.back=t.over=0;std::memset(t.updates,0,sizeof t.updates);t.push=slow?t.pick({5.0f,6.0f}):t.pick({12.0f,14.0f,16.0f,19.0f});t.aside=t.real(-1.5f,1.5f);t.view=t.chance(50);
        }
        int i=0,ended[2]={};s32 behind=-1;
        try{for(;same&&i<60000&&!(rigs[0].over&&rigs[1].over);++i){
            for(int k=0;k<2&&same;++k){
                LinkedRig& t=rigs[k];auto& r=t.race();if(t.over||i<(k==host?0:late))continue;               // one finishes loading a little later than the other
                const int own_time=i-(k==host?0:late),phase=t.phase_now();const bool settled=own_time>=kSettling,racing=phase==2;t.point=t.near(t.point);
                if(racing&&own_time%300==299){if(std::abs(t.point-t.was)<2&&t.point<t.points-12){t.point=std::min(t.points-13,t.point+2);auto& c=t.car();c.position=t.at<CarSnapshot>(kPlayerShown).position=t.line[size_t(t.point)];c.speed=8;
                    const float f=std::atan2(t.line[size_t(t.point)].x-t.line[size_t(t.point)+1].x,t.line[size_t(t.point)].z-t.line[size_t(t.point)+1].z);c.facing=c.facing_total=c.travel=c.travel_total=t.at<CarSnapshot>(kPlayerShown).facing=f;
                    auto& w=t.at<ContactWork>(kContactWork);for(int p=0;p<4;++p)for(auto* q:{&w.road_probe[p],&w.wall_probe[p]}){q->section=q->triangle=-1;q->position=c.position;}++t.back;}t.was=t.point;}
                t.press(racing?t.racer(std::max(t.point,1),t.push,t.aside):phase>=3?In{0.4f,1.27f,0}:In{0,own_time%100<50?1.27f:0.0f,0});
                t.m.w32(0x0c92de30,u32(r.player_now.place.segment));t.m.w8(kHeld,t.view&&phase==0?0x10:0);t.m.w8(kPressed,phase==3&&own_time%200==0?0x80:0);      // START does not end the finish of a linked race
                // What has come over the cable by now
                for(int from=0;from<2;++from)if(int(dice()%100)>=lost){const int d=from==k?own_delay:delay;const auto& all=sent[from];t.block(from)=all[size_t(std::max(0,int(all.size())-1-d))];}
                const char* what=settled?"update":"settling";const u64 at_=u64(i)*10+u64(k);
                const auto original=[&]{if(settled)t.update_original();else{t.cpu.r[4]=kRace;t.cpu.call(0x0c062de0,kStack);t.place_original();}return 0u;};
                const auto readable=[&]{if(settled)t.update_readable();else RoadLoop(t).move_cars();return 0u;};
                if(both){if(!t.compare(what,at_,original,readable)||!same_sounds(what,at_)||!t.calls.same(what,at_)){same=false;break;}}else{readable();readable_sounds.clear();t.calls.readable.clear();}
                sega_events.clear();our_events.clear();
                if(settled&&phase>=0&&phase<5)++t.updates[phase];contacts+=t.car().touching_car;
                if(racing){furthest=std::max(furthest,float(t.along(t.car().position,t.at<Vec3>(kOwn+0x9a8))));if(k==host){if(behind>=0&&behind!=r.player_behind)++lead_changes;behind=r.player_behind;}}
                if(t.m.r8(kRace+28)){t.over=1;ended[k]=i;}
            }
            for(int k=0;k<2;++k)sent[k].push_back(rigs[k].block(2));
        }}catch(const Fault& f){std::printf("original code stopped at %08X / %08X: %s\n",rigs[0].cpu.where,rigs[1].cpu.where,f.what());same=false;}
        std::printf("course %2d  %s %s, cabinet %d is the host, delay %d (own %d), %d%% lost, guest %d later, boost %s: %s in %d updates | contacts %d, lead changed %d, own car up to %.2f m ahead of its picture",cd,wet?"wet":"dry",night?"night":"day",host,delay,own_delay,lost,late,boost_off?"off":"on",
            both?(same?"THE SAME":"DIFFERENT"):"alone",i,contacts,lead_changes,double(furthest));
        for(int k:{host,1-host}){LinkedRig& t=rigs[k];const auto& r=t.race();std::printf(" | %s car %d: %s, sign %d, goal %.3f s, elapsed %.3f, passed %d of %d, standby %d, countdown %d, race %d, finish %d, fade %d, put back %d",k==host?"host":"guest",cars[k],!t.over?"not over":r.outcome>=0&&r.outcome<4?results[r.outcome]:"?",r.sign,
            t.at<RaceTimes>(kTimes).goal/6000.0,t.at<RaceClock>(kClocks+20).time/6000.0,r.player.segments,t.marks().goal[r.course],t.updates[0],t.updates[1],t.updates[2],t.updates[3],t.updates[4],t.back);}
        std::puts("");std::fflush(stdout);
        if(after_linked)for(int k=0;k<2;++k)if(!same||(rigs[k].over&&!after_linked(rigs[k],int(seed))))return 1;
    }
    return 0;
}
#ifndef WITH_AFTER
int main(int argc,char** v){return linked_main(argc,v);}
#endif
