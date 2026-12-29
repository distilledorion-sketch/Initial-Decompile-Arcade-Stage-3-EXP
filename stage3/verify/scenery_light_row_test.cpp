// needs: scenery/lamps.cpp
// Compares the lights that fall on one object with scenery/lamps.cpp: a new row, adding a light, and handing the lights of a row or a list to the graphics chip.
//   scenery_light_row_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/lamps.h"
using namespace verify;
namespace {
constexpr u32 kRow=0x0d010000,kList=0x0d010100,kLights=0x0d011000,kLightSize=0x80,kTable=0x0d012000,kChip=0x0c92f704,kPlaces=0x0c92f104,kRecords=0x0c92f2c4,
    kGive=0x0c0ff000,kReady=0x0c1cf0a0,kBase=0x0c0219a0,kNew=0x0c0535c0,kAdd=0x0c0539e0,kHandRow=0x0c0538a0,kHandList=0x0c053480;
struct Places final:idas3::ChipPlaces{
    CallLog& calls;std::vector<u32> light;explicit Places(CallLog& c):calls(c){}
    void give(int i,int place,float strength)override{calls.readable.push_back({kGive,light[u32(i)],kPlaces+28*u32(place),kRecords+68*u32(place),as_bits(strength)});}
    void lights_ready()override{calls.made(kReady);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_light_row_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRow+4,80,"row"},{kRow+88,4,"row"},{kList,60,"list"},{kChip,64,"what the chip is told"}};t.scratch={{kRow,4,"methods"},{kRow+84,4,"methods"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;Places out{calls};
    calls.replace({kGive,kBase},-1);calls.replace(kReady,0);
    t.cpu.watches.push_back({kGive,[&](Cpu& c){original.push_back({kGive,c.r[4],c.r[5],c.r[6],c.fr[4]});}});
    m.w16(kTable+16,0);m.w32(kTable+20,kGive);                // the lights' second method
    auto& row=overlay<idas3::LightRowInMemory>(m,kRow);auto& list=overlay<idas3::LightListInMemory>(m,kList);auto& chip=overlay<idas3::ChipLights>(m,kChip);
    const auto light=[&](u32 k)->idas3::LightInMemory&{return overlay<idas3::LightInMemory>(m,kLights+kLightSize*k);};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto run=[&](u32 routine,u32 second=0){return [&,routine,second]{t.cpu.r[4]=routine==kHandList?kList:kRow;t.cpu.r[5]=second;t.cpu.call(routine,kStack);return 0u;};};
        for(u32 k=0;k<64;k+=4)m.w32(kChip+k,t.rng());for(u32 k=0;k<92;k+=4)m.w32(kRow+k,t.rng());
        // 24 lights, some of them off
        for(u32 k=0;k<24;++k){auto& l=light(k);l.methods=l.own_methods=kTable;l.on[0]=u8(t.chance(25)?0:t.pick({1,1,2,255}));l.on[1]=u8(t.rng());l.on[2]=u8(t.rng());}
        if(!t.compare("new row",i,run(kNew),[&]{idas3::start_lights(row);return 0u;}))return 1;
        row.surroundings={t.real(0,1),t.real(0,1),t.real(0,1)};row.strength=t.real(0,2);
        const int wanted=t.chance(15)?t.integer(16,20):t.integer(0,16);out.light.clear();
        for(int k=0;k<wanted;++k){
            const u32 a=kLights+kLightSize*u32(t.integer(0,23));
            if(!t.compare("adding",i,run(kAdd,a),[&]{idas3::add_light(row,{a});return 0u;}))return 1;
        }
        std::vector<const idas3::LightInMemory*> lights;for(int k=0;k<row.count;++k){out.light.push_back(row.lights[k].at);lights.push_back(&overlay<idas3::LightInMemory>(m,row.lights[k].at));}
        if(row.count!=std::min(wanted,16)){std::printf("%d lights in the row, not %d\n",row.count,std::min(wanted,16));return 1;}
        if(!t.compare("row",i,run(kHandRow),[&]{idas3::hand_lights(row.surroundings,row.strength,lights.data(),row.count,chip,out);return 0u;})||!calls.same("row",i))return 1;
        // the same lights in a list: each light is a member, and the list's two ends hold each other when it is empty
        const int members=t.chance(15)?t.integer(17,24):t.integer(0,16);const u32 near_end=kList+4,far_end=kList+4+16;std::vector<u32> order;
        for(int k=0;k<24;++k)order.push_back(u32(k));std::shuffle(order.begin(),order.end(),t.rng);order.resize(u32(members));
        list.surroundings={t.real(0,1),t.real(0,1),t.real(0,1)};list.strength=t.real(0,2);out.light.clear();lights.clear();
        u32 before=near_end;list.lights.first.at=far_end;list.lights.far_end.at=far_end;list.lights.near_end.at=near_end;
        for(u32 k:order){
            const u32 a=kLights+kLightSize*k;if(before==near_end)list.lights.first.at=a;else m.w32(before+4,a);
            light(k).links[0]=before;light(k).links[1]=far_end;before=a;out.light.push_back(a);lights.push_back(&light(k));
        }
        list.lights.last.at=before;
        if(!t.compare("list",i,run(kHandList),[&]{idas3::hand_lights(list.surroundings,list.strength,lights.data(),members,chip,out);return 0u;})||!calls.same("list",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu rows and lists of lights",(unsigned long long)cases);t.report(kHandList,0x0c053a20,summary,start);
}
