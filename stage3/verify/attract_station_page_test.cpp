// needs: attract/station_page.cpp
// Compares the petrol station's page with attract/station_page.cpp: every picture and every line of text, with the original's own talks and made-up ones.
//   attract_station_page_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../attract/station_page.h"
using namespace verify;
namespace {
constexpr u32 kStation=0x0d010000,kPeople=0x0d012000,kSubject=0x0d012100,kRows=0x0d013000,kStrings=0x0d014000,kGrid=0x5550,kLetters=0x5560,kOverlay=0x5570,
    kCover=0x0c0c5200,kDrawing=0x0c112e60,kWrite=0x0c1cb200,kWidth=0x0c1cb420;
struct Screen final:idas3::StationScreen{
    Drawing& d;Memory& m;Screen(Drawing& dd,RecordedSheet& p,RecordedSheet& s):StationScreen(p,s),d(dd),m(dd.t.m){}
    u32 address(const char* text){return u32(reinterpret_cast<const u8*>(text)-m.ram.data())+kRamBase;}
    void cover(u32 c)override{d.calls.made(kCover,kOverlay,c,0);}void place_drawing()override{d.calls.made(kDrawing,kGrid);}
    void write(const char* text,int n,float x,float y)override{d.calls.made(kWrite,kLetters,1,address(text),4,n,as_bits(x),as_bits(y));}
    float text_width(const char* text)override{d.calls.made(kWidth,address(text));return float(std::strlen(text))*7.25f+float(address(text)&3);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_station_page_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kStation,420,"station"}};t.prepare();Drawing d{t};RecordedSheet people{d,kPeople},subject{d,kSubject};d.sheet(kPeople);d.sheet(kSubject);Screen screen{d,people,subject};auto& calls=d.calls;
    calls.replace({kCover,kWrite,kWidth},-1);calls.replace(kDrawing,1);d.on(kCover,[&](Cpu& c){d.note({kCover,c.r[4],c.r[5],c.r[6]});});
    d.on(kWrite,[&](Cpu& c){d.note({kWrite,c.r[4],c.r[5],c.r[6],c.r[7],m.r32(c.r[15]+8),c.fr[4],c.fr[5]});});
    d.on(kWidth,[&](Cpu& c){d.note({kWidth,c.r[5]});c.fr[0]=as_bits(float(std::strlen(reinterpret_cast<const char*>(m.at(c.r[5],1))))*7.25f+float(c.r[5]&3));});
    const auto& makers=overlay<s32[idas3::kMakersOfParts]>(m,0x0c2fbeb4);const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<420;k+=4)m.w32(kStation+k,t.rng());
        idas3::StationLine lines[4];idas3::StationTalk talk{lines,4};
        for(u32 k=0;k<4;++k){lines[k].speaker=t.integer(0,2);m.w32(kRows+16*k,u32(lines[k].speaker));const int filled=t.integer(1,3);
            for(int n=0;n<3;++n){const u32 at=kStrings+k*0x100+u32(n)*0x41;const int length=n<filled?t.integer(1,40):0;for(int c=0;c<length;++c)m.w8(at+u32(c),'a');m.w8(at+u32(length),0);m.w32(kRows+16*k+4+4*u32(n),at);lines[k].text[n]=reinterpret_cast<const char*>(m.at(at,1));}}
        idas3::PetrolStation s{};s.phase=t.pick({idas3::PetrolStation::Talking,idas3::PetrolStation::Talking,idas3::PetrolStation::FadingIn,idas3::PetrolStation::NextLine,idas3::PetrolStation::FadingOut});s.line=t.integer(0,3);s.speaker=t.integer(0,2);s.topic=t.integer(0,2);
        s.fading=t.chance(30);s.darkness=t.integer(0,15);s.speech_bubble=t.chance(70);s.makers_scroll_past=t.chance(50);s.web_address=t.chance(50);
        const idas3::Spot bubble{t.real(-3,3),t.real(-2,2),t.real(-0.2f,0)};float scroll=t.real(-30,4);
        const u32 k=kStation;m.w32(k+92,u32(s.phase));m.w32(k+96,kOverlay);m.w32(k+100,s.fading);m.w32(k+104,u32(s.darkness));m.w32(k+108,u32(s.topic));m.w32(k+112,u32(s.line));m.w32(k+116,u32(s.speaker));
        m.w32(k+360,kLetters);m.w32(k+364,kPeople);m.w32(k+368,kSubject);m.w32(k+372,kRows);m.w32(k+376,kGrid);m.w32(k+380,s.makers_scroll_past);m.wf(k+384,scroll);m.w32(k+388,s.speech_bubble);m.wf(k+392,bubble.x);m.wf(k+396,bubble.y);m.wf(k+400,bubble.z);m.w32(k+404,s.web_address);
        if(!t.compare("station",i,[&]{t.cpu.r[4]=k;t.cpu.call(0x0c0d0f60,kStack);return 0u;},[&]{idas3::draw_station(s,talk,bubble,scroll,makers,screen);m.wf(k+384,scroll);return 0u;})||!calls.same("station",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of the petrol station",(unsigned long long)cases);t.report(0x0c0d0f60,0x0c0d1520,summary,start);
}
