// needs: panels/password.cpp
// Compares panels/password.cpp: the screen with the password after a time attack.
//   panels_password_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/password.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d010000,kPanel=kScreen+444,kBack=0x0d012100,kFrame=0x0d012200,kWords=0x0d012300,kLetters=0x0d012400,kCut=0x0d013000,kCutTable=0x0d013100,kLight=0x0d014000,kLightTable=0x0d014100,kFloor=0x0d015000,
    kModels=0x0d016000,kClock=0x0c134680,kDrawClock=0x0c111000,kCar=0x0c10f480,kFloorAt=0x0c10fb40,kSelect=0x0d0f0400,kShine=0x0d0f0410,kColour=0x0c0d7e60,kSubmit=0x0c145ce0,kBlack=0x0c0c5200,kFresh=0x0c1d5400,kChannels=0x0c0d28c0;
struct Screen final:idas3::PasswordScreen{
    Drawing& d;CallLog& calls;explicit Screen(Drawing& x):d(x),calls(x.calls){}
    void background()override{for(auto [s,n]:{std::pair{kBack,0},{kBack,1},{kFrame,0},{kFrame,1},{kWords,20},{kLetters,0}})RecordedSheet(d,s).show(n);}
    void letter(int n,idas3::Spot at)override{calls.made(kSelect,kCut+8,n);calls.made(Drawing::kMoved,kLetters,3,as_bits(at.x),as_bits(at.y),as_bits(at.z),0x77);}
    void clock()override{calls.made(kDrawClock,kCut+4,4321);}
    void car_and_floor()override{calls.made(kCar,kFloor);calls.made(kFloorAt,kFloor);}
    void light(idas3::Spot at,float w,u32 c)override{calls.made(kColour,kLight,c);calls.made(kShine,kLight+8);calls.made(kSubmit,kFrame,2,as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(w),0x77);}
    void black(int o)override{calls.made(kBlack,kFloor+4,u32(o)<<24,0);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_password_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kPanel,104,"panel"}};t.scratch.push_back({0x0c380780,64,"error handling"});t.scratch.push_back({0x0cb53400,0x100,"error handling"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Screen screen{d};for(u32 s:{kBack,kFrame,kWords,kLetters}){d.sheet(s);m.w32(s+16,kModels);}
    calls.replace(kClock,-1,4321);calls.replace({kDrawClock,kSelect,kColour},2);calls.replace({kCar,kFloorAt,kShine},1);calls.replace(kBlack,3);calls.replace({kFresh,kChannels},-1,0x77);
    calls.replace({kSubmit,0x0c10f420u,0x0c10f460u,0x0c1f6610u,0x0c1f68a0u,0x0c05a8e0u,0x0c1d7120u},-1);d.on(kSubmit,[&](Cpu& c){d.note({kSubmit,c.r[4],c.r[5],as_bits(d.at[0]),as_bits(d.at[1]),as_bits(d.at[2]),as_bits(d.size[0]),c.r[7]});});
    const auto w=[&](u32 o,u32 v){m.w32(kScreen+o,v);};w(380+52,kBack);w(380+40,kFrame);w(380+44,kWords);w(380+56,kLetters);w(380+48,kLight);w(400,kModels);
    m.w16(kCutTable+16,8);m.w32(kCutTable+20,kSelect);m.w32(kCut,kCutTable);m.w16(kLightTable+24,8);m.w32(kLightTable+28,kShine);m.w32(kLight,kLightTable);
    auto& p=overlay<idas3::PasswordPanel>(m,kPanel);const idas3::PasswordLetters letters{reinterpret_cast<const s32*>(m.at(0x0c261518,4)),reinterpret_cast<const s32*>(m.at(0x0c261548,4))};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        p.unknown_0[0]=kFloor+4;p.unknown_0[1]=kCut+4;p.unknown_0[2]=kCut;p.unknown_0[6]=kFloor;p.fade=t.integer(0,15);p.black=t.integer(0,1);p.updates=u32(t.integer(0,5000));for(auto& l:p.letters)l=t.integer(0,63);
        if(!t.compare("password",i,[&]{r[4]=kScreen;t.cpu.call(0x0c130980,kStack);return 0u;},[&]{idas3::draw_password(p,letters,screen);return 0u;})||!calls.same("password",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu password screens",(unsigned long long)cases);t.report(0x0c130980,0x0c130e00,summary,start);
}
