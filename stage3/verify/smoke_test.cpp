// needs: effects/smoke.cpp
// Smoke behind a wheel: a trail and its puffs over many updates (0C13E160, 0C13E240, 0C13D800), and the sheet that is painted from them (0C13FC00).
//   smoke_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/smoke.h"
using namespace verify;
namespace {
constexpr u32 kTrail=0x0d010000,kPuffAt=0x0d011000,kSentinel=0x0d012000,kPuffTable=0x0d012100,kSheet=0x0d013000,kSheetTable=0x0d013100,kView=0x0d013200,kChannels=0x0d013400,kGrid=0x0d014000,kPixels=0x0d016000,kConfiguration=0x0d015000,kPool=0x0d015100,
    kSettings=0x0ca9badc,kSnow=0x0ca9bfb0,kFree=0x0c8ff1ac,kMask=0x0c31ddf4,kSamples=0x0ca9bb00,kRandom=0x0c1f9ea0,kTakeAway=0x0c022400,kAdd=0x0c022380,kMake=0x0c13d5c0,kAllocate=0x0c021960,kFillPicture=0x0c0d19a0;
struct Numbers final:idas3::RandomUnit{std::mt19937 rng;float next()override{return float(rng()%32768u)/32768.0f;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: smoke_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kTrail,256,"trail"},{kPuffAt,64*64,"puffs"},{kSheet,84,"sheet"},{kGrid,4096,"grid"},{kFree,4,"free puffs"},{kChannels,32,"grid's owner"}};t.scratch.push_back({0x0cb53400,0x100,"exception list"});t.scratch.push_back({0x0c380780,0x40,"exception list"});t.scratch.push_back({kSamples,1220,"puffs on the screen"});t.prepare();
    CallLog calls{t.cpu};auto& r=t.cpu.r;Numbers random,original_random;
    t.cpu.stubs.push_back({kRandom,0});t.cpu.watches.push_back({kRandom,[&](Cpu& c){c.fr[0]=as_bits(original_random.next());}});calls.replace(kTakeAway,2);calls.replace(kAdd,2);calls.replace(kAllocate,-1);calls.replace(kMake,-1);calls.replace(kFillPicture,-1);
    auto& trail=overlay<idas3::SmokeTrail>(m,kTrail+28);auto& settings=overlay<idas3::SmokeSettings>(m,kSettings);const auto puff=[&](int i)->idas3::SmokePuff&{return overlay<idas3::SmokePuff>(m,kPuffAt+64*u32(i));};
    struct Store final:idas3::PuffStore{Memory& m;CallLog& calls;std::function<idas3::SmokePuff*()> fresh;Store(Memory& x,CallLog& c):m(x),calls(c){}
        idas3::SmokePuff* take()override{if(s32(m.r32(kFree))<=0)return nullptr;m.w32(kFree,m.r32(kFree)-1);return fresh();}
        void put_back(idas3::SmokePuff& p)override{calls.made(kTakeAway,kTrail+36,kPuffAt+u32(reinterpret_cast<u8*>(&p)-m.at(kPuffAt,4))+4);m.w32(kFree,m.r32(kFree)+1);}}store{m,calls};
    constexpr u32 kFarthest=0x0c0ff0a0;t.cpu.stubs.push_back({kFarthest,0});t.cpu.watches.push_back({kFarthest,[](Cpu& c){c.fr[0]=c.fr[4];}});
    m.w32(kPuffTable+16,0);m.w32(kPuffTable+20,0x0c13d800);m.w32(kSheetTable+24,0);m.w32(kSheetTable+28,0x0c141160);m.w32(0x0c8ff170,kConfiguration);
    for(u32 k=0;k<0x2000;k+=4)m.w32(kPixels+k,t.rng());m.w32(kMask+16,kPixels);
    std::vector<int> order;const auto link=[&]{                 // the original keeps the puffs in a chain
        m.w32(kTrail+36,kSentinel);u32 before=kTrail+36;for(int i:order){const u32 at=kPuffAt+64*u32(i)+4;m.w32(before+4,at);before=at;}m.w32(before+4,kSentinel);};
    const auto vec=[&](float range){return idas3::Vec3{t.real(-range,range),t.real(-range,range),t.real(-range,range)};};
    u64 painted=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const bool snow=t.chance(30);const u32 set=snow?0x0c31dd78:t.chance(50)?0x0c31dd30:0x0c31dd54;for(u32 k=0;k<36;k+=4)m.w32(kSettings+k,m.r32(set+k));m.w32(kSnow,snow);order.clear();
        for(u32 k=0;k<256;k+=4)m.w32(kTrail+k,0);for(u32 k=0;k<4096;k+=4)m.w32(kPuffAt+k,0);trail.flags=0x30|(t.rng()&0xffffff0f);for(int k=0;k<3;++k)(&trail.direction[k].axis.x)[k]=1;
        m.w32(kFree,u32(t.pick({60,60,20,3,1})));idas3::Vec3 at=vec(100),speed=vec(t.pick({.2f,.7f,1.5f}));if(t.chance(20)){speed.x*=.01f;speed.z*=.01f;speed.y=t.pick({1.005f,-2.f,1.5f});}else speed.y*=.3f;trail.here=trail.before=trail.place=at;random.rng.seed(u32(i));original_random.rng=random.rng;const int stops=t.integer(5,80);
        for(int n=0;n<110;++n){
            if(!trail.ended){at={at.x+speed.x,at.y+speed.y,at.z+speed.z};const float strength=t.real(0,1);
                if(!t.compare("move",i,[&]{r[4]=kTrail;r[5]=as_bits(at.x);r[6]=as_bits(at.y);r[7]=as_bits(at.z);t.cpu.fr[4]=as_bits(strength);return t.cpu.call(0x0c13e160,kStack)*0;},[&]{idas3::move_smoke_trail(trail,at,strength);return 0u;}))return 1;}
            if(n==stops)trail.ended=1;
            int free=0;while(std::find(order.begin(),order.end(),free)!=order.end())++free;const u32 next=kPuffAt+64*u32(free);for(u32 k=0;k<60;k+=4)m.w32(next+k,0);m.w32(next,kPuffTable);puff(free).flags=t.rng()&0xfffffe0f;m.w32(next+20,kTrail);
            calls.returns(kAllocate,next);calls.returns(kMake,next);store.fresh=[&]{calls.made(kAdd,kTrail+36,next+4);return &puff(free);};link();
            std::vector<idas3::SmokePuff*> list;for(int k:order)list.push_back(&puff(k));const u32 was=m.r32(kFree);
            if(!t.compare("trail",i*1000+u64(n),[&]{r[4]=kTrail;return t.cpu.call(0x0c13e240,kStack)*0;},[&]{idas3::update_smoke_trail(trail,list.data(),int(list.size()),settings,snow,random,store);return 0u;})||!calls.same("trail",i)||random.rng!=original_random.rng)return std::puts("smoke differs"),1;
            std::vector<int> stay;for(int k:order)if(puff(k).flags&0x100)stay.push_back(k);const bool born=m.r32(kFree)+u32(stay.size())!=was+u32(order.size());order=stay;if(born)order.push_back(free);
            if((t.rng()&3)&&n!=50)continue;                     // paint it
            link();std::vector<idas3::SmokePuff*> seen;for(int k:order)seen.push_back(&puff(k));
            const int columns=t.pick({16,20,32}),rows=columns;m.w32(kConfiguration+4,u32(columns));m.w32(kConfiguration+8,u32(rows));idas3::SmokeMask mask{std::int16_t(t.pick({16,32,64})),std::int16_t(t.pick({16,32})),&overlay<std::uint16_t>(m,kPixels)};m.w16(kMask,u16(mask.width));m.w16(kMask+2,u16(mask.height));
            const float a=t.real(-3.1f,3.1f),b=t.real(-.5f,.5f);idas3::SmokeView view{idas3::Pose(vec(1)),t.real(.5f,2),t.real(200,500),{}};auto& pose=view.place;pose.right={std::cos(a),0,-std::sin(a)};pose.up={std::sin(a)*std::sin(b),std::cos(b),std::cos(a)*std::sin(b)};pose.ahead={std::sin(a)*std::cos(b),-std::sin(b),std::cos(a)*std::cos(b)};
            const idas3::Vec3 target{at.x+t.real(-2,2),at.y,at.z+t.real(-2,2)},turned=pose.turn_to_world(target);pose.origin={t.real(-3,3)-turned.x,t.real(-2,2)-turned.y,t.pick({t.real(-12,1),t.real(-1,.5f)})-turned.z};const bool wide=t.chance(40);
            const idas3::Vec3* parts[4]={&pose.right,&pose.up,&pose.ahead,&pose.origin};for(u32 k=0;k<4;++k){m.wf(kView+64+16*k,parts[k]->x);m.wf(kView+68+16*k,parts[k]->y);m.wf(kView+72+16*k,parts[k]->z);m.wf(kView+76+16*k,k==3);}
            m.wf(kView+168,view.zoom);m.wf(kView+180,view.scale);for(u32 k=0;k<4;++k){const float s=k&1?1.f:-1.f;view.edges[k]=k<2?idas3::Vec3{s*.77f,0,-.64f}:idas3::Vec3{0,s*.85f,-.52f};if(wide)view.edges[k]={0,0,0};m.wf(kView+192+12*k,view.edges[k].x);m.wf(kView+196+12*k,view.edges[k].y);m.wf(kView+200+12*k,view.edges[k].z);}
            const float amount=t.pick({1.f,.2f});for(u32 k=0;k<84;k+=4)m.w32(kSheet+k,0);m.w32(kSheet,kSheetTable);m.w32(kSheet+20,kPool);m.w32(kSheet+48,kChannels);m.wf(kSheet+56,amount);m.w32(kSheet+60,kTrail);m.w32(kSheet+64,kView);
            m.w32(kChannels+4,u32(columns));m.w32(kChannels+8,u32(rows));m.w32(kChannels+28,kGrid);m.w32(kChannels+12,0);
            const bool behind=t.chance(40);m.w32(kSheetTable+28,behind?kFarthest:0x0c141160);     // which class of sheet: smoke_drawn_test compares how a car's sheet decides
            if(!t.compare("sheet",i*1000+u64(n),[&]{r[4]=kSheet;return t.cpu.call(0x0c13fc00,kStack);},[&]{const bool drawn=idas3::paint_smoke(overlay<idas3::SmokeSheet>(m,kSheet+24),&overlay<float>(m,kGrid),columns,rows,seen.data(),int(seen.size()),view,settings,amount,mask,behind);if(drawn)m.w32(kChannels+12,1);painted+=drawn;return u32(drawn);}))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu trails of 110 updates, %llu sheets painted",(unsigned long long)cases,(unsigned long long)painted);t.report(0x0c13d500,0x0c141200,summary,start);
}
