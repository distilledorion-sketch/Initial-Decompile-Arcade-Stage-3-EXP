// needs: versus/break_in.cpp
// Compares the screen that takes a game away for a challenger with versus/break_in.cpp: every corner of the frozen picture, the swinging sign and its flash.
//   versus_break_in_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../versus/break_in.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d010000,kSheet=0x0d012000,kTags=0x0d012100,kModel=0x0d012200,kMaterial=0x0d012300,kStrip=0x0d012400,kModeTable=0x0d013000,kLeave=0x0d0f0040,kBand=0x0c1f5920,kSound=0x0c141f40,kOpen=0x0c1d4be0,kNext=0x0c1d4c40;
struct Screen final:idas3::BreakInScreen{
    RecordedSheet& s;CallLog& calls;Memory& m;Screen(RecordedSheet& ss,CallLog& c,Memory& mm):s(ss),calls(c),m(mm){}
    void show(int n)override{s.show(n);}void show_moved(int n,idas3::Spot p)override{s.show_moved(n,p);}void put(int n,idas3::Spot p)override{s.put(n,p);}idas3::Spot place_of(int n)override{return s.place_of(n);}void set_size(float w,float h)override{s.set_size(w,h);}
    void band(const idas3::FrozenCorner* c,int n)override{CallLog::Call k{kBand,u32(n),777};k.resize(3+std::size_t(n)*7);std::memcpy(&k[3],c,std::size_t(n)*28);calls.readable.push_back(k);}
    void sign_opacity(int p,int o)override{if(p!=1)throw Fault("the wrong picture");m.w32(kMaterial+12,(m.r32(kMaterial+12)&0xffffff)|u32(o)<<24);m.w32(kStrip+8,m.r32(kStrip+8)|0x1000c0);}
    void sound()override{calls.made(kSound,3,1);}void leave()override{calls.made(kLeave,kScreen);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_break_in_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen,340,"screen"},{kMaterial,48,"material"},{kStrip,48,"strip"}};t.prepare();Drawing d{t};RecordedSheet sheet{d,kSheet};d.sheet(kSheet);auto& calls=d.calls;Screen screen{sheet,calls,m};
    calls.replace(kSound,2);calls.replace(kLeave,1);calls.replace({kBand,kOpen,kNext,0x0c1d0880},-1);
    d.on(kBand,[&](Cpu& c){CallLog::Call k{kBand,c.r[4],c.r[6]};for(u32 i=0;i<c.r[4]*7;++i)k.push_back(m.r32(c.r[5]+4*i));calls.original.push_back(k);});
    int step=0;d.on(kOpen,[&](Cpu& c){if(c.r[4]!=kModel)throw Fault("the wrong model");step=0;});
    d.on(kNext,[&](Cpu& c){const u32 kinds[4]={1,2,3,0x80000000},at[4]={kMaterial,kStrip,0,0};m.w32(c.r[5],kinds[step]);calls.returns(kNext,at[step]);++step;});
    m.w32(kSheet+60,kTags);m.w32(kTags+4,kModel);m.w16(kModeTable+40,0);m.w32(kModeTable+44,kLeave);
    auto& b=overlay<idas3::BreakIn>(m,kScreen+80);const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<48;k+=4){m.w32(kMaterial+k,t.rng());m.w32(kStrip+k,t.rng());}
        m.w32(kScreen+12,kModeTable);const bool taken=t.chance(80);m.w8(kScreen+336,taken);b={kSheet,t.chance(80)?s32(i%200):t.pick({0,39,40,47,48,64,180,181}),777};
        if(!t.compare("break in",i,[&]{t.cpu.r[4]=kScreen;t.cpu.call(0x0c16c860,kStack);return 0u;},[&]{idas3::update_break_in(b,taken,screen);return 0u;})||!calls.same("break in",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of a challenger breaking in",(unsigned long long)cases);t.report(0x0c16c860,0x0c16ccc0,summary,start);
}
