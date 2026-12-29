// needs: story/ending.cpp
// Compares the course of the ending with story/ending.cpp.
//   screens_ending_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/ending.h"
using namespace verify;
namespace {
constexpr u32 kScene=0x0d100000,kShown=0x0d200000,kTable=0x0d101000,kPart=0x0d102000,kOut=0x0d103000,kHeld=0x0c92ece0,kLength=0x0d104000;
constexpr u32 kVolume=0x0c141e40,kAdvance=0x0c157640,kLoad=0x0c157580,kFade=0x0c141dc0,kCover=0x0c0c5200,kLast=0x0c0ebd00;
struct Output final:idas3::EndingOutput{
    CallLog& calls;int status=0;explicit Output(CallLog& c):calls(c){}
    void full_volume()override{calls.made(kVolume,127);}
    idas3::Playback advance(int r)override{calls.made(kAdvance,r?kPart+8:kPart+16);return static_cast<idas3::Playback>(status);}
    void next_part()override{calls.made(kPart);}
    void load_second()override{calls.made(kLoad,kPart+8);calls.made(kLoad,kPart+8);}
    void fade_music()override{calls.made(kFade,8);}
    void cover(float b)override{calls.made(kCover,kShown,u32(b)<<24);}
    void last_picture()override{calls.made(kLast);}
    void leave()override{calls.made(kOut);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_ending_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScene+1144,44,"ending"}};t.scratch={{kScene,0x1000,"scene"},{kShown,0x1000,"what is shown"}};t.prepare();CallLog calls{t.cpu};
    calls.replace({kVolume,kAdvance,kLoad,kFade},1);calls.replace(kCover,2);calls.replace({kLast,kPart,kOut},0);
    calls.replace({0x0c0eba20,0x0c0ebbc0,0x0c1458c0,0x0c099440,0x0c0ac320,0x0c1416a0,0x0c141d40,0x0c141d80,kShown,kLength},-1);
    Output out{calls};for(u32 o=0;o<0x1000;o+=4)m.w32(kShown+o,kShown);
    for(u32 o=0;o<0x80;o+=8){m.w32(kTable+o,0);m.w32(kTable+o+4,o==40?kOut:kPart);}
    auto& e=overlay<idas3::Ending>(m,kScene+1144);u64 finished=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<1400;o+=4)m.w32(kScene+o,kShown);m.w32(kScene+12,kTable);m.w32(kScene+1060+12,kTable);m.w32(kScene+1056,kPart+16);m.w32(kScene+1188,kPart+8);
        e={};e.overlay=kShown;e.black=255;const int impatient=t.pick({0,0,1,3});
        for(int n=0;n<6000;++n){
            const bool press=t.chance(impatient)&&t.chance(20);m.w8(kHeld+32,u8(press?0x80:t.chance(5)?0x7f:0));out.status=t.chance(1)&&t.chance(20)?t.integer(1,2):0;calls.returns(kAdvance,u32(out.status));
            if(e.phase==5&&t.chance(2))e.elapsed+=t.integer(0,300);
            if(!t.compare("ending",i*10000+u64(n),[&]{t.cpu.r[4]=kScene;t.cpu.call(0x0c0eb2c0,kStack);return 0u;},[&]{idas3::update_ending(e,press,out);return 0u;}))return 1;
            const bool left=!calls.original.empty()&&calls.original.back()[0]==kOut;if(!calls.same("ending",i*10000+u64(n)))return 1;if(left){++finished;break;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu endings, %llu watched to the end",(unsigned long long)cases,(unsigned long long)finished);t.report(0x0c0eb2c0,0x0c0eba20,summary,start);
}
