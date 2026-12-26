// needs: hardware/diagnostics.cpp
// The code for the board numbers, the switch that freezes the game, the page of loads, and the check of the button board.
//   hardware_diagnostics_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../hardware/diagnostics.h"
using namespace verify;
using namespace idas3;
namespace {constexpr u32 kSelf=0x0d010000,kGate=0x0c99a8c8,kKeys=0x0c92ece0,kSliders=0x0c92f0e0,kNumber=0x0c98c044,kBoards=0x0c9900c0,kPrint=0x0c1faae0;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_diagnostics_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);t.regions={{kSelf,64,"numbers"},{kGate,12,"gate"}};t.prepare();
    for(u32 a:{0x0c1f5720u,0x0c1fa9e0u,0x0c1fa860u,0x0c1f8360u,0x0c1d0100u,0x0c020460u,0x0c1cf500u,0x0c1f7140u,0x0c1edc80u,0x0c1edce0u,0x0c1edd80u,0x0c1edda0u,0x0c1eddc0u,0x0c1fee40u,0x0c1ef7c0u,0x0c1ea260u,0x0c1ed340u})c.stubs.push_back({a,0});
    c.stubs.push_back({0x0c1f7100,0});c.stubs.push_back({0x0c1f8d40,0});const std::size_t kFree=c.stubs.size()-2,kDrawing=kFree+1;c.stubs.push_back({kPrint,0});
    struct Found{BoardCheck what;};bool checking=false,drawn=false;std::vector<float> shown;
    c.watches.push_back({kPrint,[&](Cpu& r){drawn=true;if(r.r[4]==0x0c23ad3c||r.r[4]==0x0c23ad50||r.r[4]==0x0c23ad64)shown.push_back(as_float(r.fr[4]));if(checking)throw Found{r.r[4]==0x0c242b60?BoardCheck::NotConnected:BoardCheck::NotGoodEnough};}});
    for(u32 a:{0x0c1db8c0u,0x0c2007e0u})c.stubs.push_back({a,0});
    auto& numbers=overlay<BoardNumbers>(m,kSelf);auto& gate=overlay<FrameGate>(m,kGate);numbers={0,0};gate={1,0,0};u64 codes=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // Somebody who mostly tries the right code.
        CodeInput in{};const char wanted=kBoardCode[numbers.right_so_far&7];const bool good=t.chance(97);in.brake=u16((good?t.integer(129,255):t.integer(0,255))<<8|t.integer(0,255));in.accelerator=u16((good?t.integer(0,128):t.integer(0,255))<<8);in.other_shot3=t.chance(1);
        in.desk.first.held=u16(t.chance(2)?1<<t.integer(0,15):0);in.desk.second.pressed=u16(t.chance(50)?0:t.chance(92)?(wanted=='D'?kDown:kUp):1<<t.integer(0,7));if(numbers.updates_left>3&&t.chance(5))numbers.updates_left=3;for(u32 o=8;o<44;o+=4)m.w32(kSelf+o,t.rng());if(t.chance(50)){m.w32(kSelf+8,0x4f4e);m.w32(kSelf+24,0x4f4e00);}
        m.w16(kSliders+2,in.accelerator);m.w16(kSliders+4,in.brake);m.w16(kKeys,in.desk.first.held);m.w8(kKeys+65,in.other_shot3);m.w16(kKeys+96,in.desk.second.pressed);drawn=false;bool mine=false;
        if(!t.compare("code",i,[&]{c.r[4]=kSelf;c.call(0x0c075f20,kStack);return u32(drawn);},[&]{mine=show_board_numbers(numbers,in);return u32(mine);}))return 1;codes+=numbers.updates_left==600;
        const DeskPanel k{u16(t.chance(50)?0:t.rng()&15),0};m.w8(kKeys,k.held);auto& frozen=*m.at(kSelf+56,1);if(t.chance(80))frozen&=1;
        if(!t.compare("gate",i,[&]{c.r[4]=kSelf;c.call(0x0c021860,kStack);return 0u;},[&]{update_frame_gate(gate,frozen,k);return 0u;}))return 1;
        if(i%16==0){
            const int time=t.integer(0,40000),drawing=t.integer(0,40000);const u32 all=t.chance(90)?u32(t.integer(1<<20,1<<24)):t.rng()|0x80000000u,free=t.chance(90)?u32(t.integer(0,int(std::min(all,0x7fffffffu)))):t.rng();m.w32(kSelf+44,u32(time));m.w32(kSelf+52,all);c.stubs[kFree].second=free;c.stubs[kDrawing].second=u32(drawing);shown.clear();
            c.r[4]=kSelf;c.call(0x0c021580,kStack);const Loads l=measure_loads(time,all,free,drawing);++t.compared;if(shown.size()!=3||as_bits(shown[0])!=as_bits(l.processor)||as_bits(shown[1])!=as_bits(l.textures)||as_bits(shown[2])!=as_bits(l.drawing)){std::printf("the loads differ in case %llu\n",(unsigned long long)i);return 1;}
            const int number=t.integer(0,3);m.w32(kNumber,u32(number));ButtonBoard b{};b.players=s8(t.integer(-2,3));b.buttons=s8(t.integer(-1,15));if(t.chance(60))b.buttons=s8(t.integer(12,14));b.levers=s8(t.integer(-1,2));std::memcpy(m.at(kBoards+172*u32(number),4),&b,172);m.w8(0x0c98b089,0x10);
            BoardCheck found=BoardCheck::Fine;checking=true;try{const u32 record=c.call(0x0c0573e0,kStack);if(record!=kBoards+172*u32(number)){std::puts("another board");return 1;}}catch(const Found& f){found=f.what;}checking=false;++t.compared;
            if(found!=check_button_board(number,b)){std::printf("the board check differs in case %llu\n",(unsigned long long)i);return 1;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates, the code entered %llu times",(unsigned long long)cases,(unsigned long long)codes);t.report(0x0c021580,0x0c076100,summary,start);
}
