// needs: attract/card_cleaning.cpp rules/events.cpp credits/letters.cpp controls/endurance.cpp cars/ready.cpp scenery/lamps.cpp models/screen_picture.cpp time_attack/opening.cpp
// Compares small updates that belong to different screens: CARD CLEAN, the two events beside a race, the letters of GAME OVER, the page with the password, the endurance test of the wheel,
// a car that waits for its files, lamps for the graphics chip, pictures taken from the screen, times written as digits.
//   screen_updates_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/card_cleaning.h"
#include "../cards/time_digits.h"
#include "../cars/ready.h"
#include "../controls/endurance.h"
#include "../credits/letters.h"
#include "../models/screen_picture.h"
#include "../rules/events.h"
#include "../scenery/lamps.h"
#include "../time_attack/opening.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kMethods=0x0d011000,kOther=0x0d012000,kOut=0x0d013000,kGrid=0x0d014000,kLeave=0x0d220000,kPicture=0x0d220010,kShape=0x0d220020,kSheet=0x0d220030,kFrame=0x0d300000;
constexpr u32 kMarks=0x0cbfbf04,kClock=0x0c31ce34,kButtons=0x0c92ed00,kWheel=0x0caa9748,kLetters=0x0c25de50;
constexpr u32 kDue=0x0c035960,kBegin=0x0c0b0b20,kFinished=0x0c0b2a00,kText=0x0c0b0be0,kWaits=0x0c0aef80,kPrint=0x0c1faae0,kForget=0x0c032b80,kSave=0x0c032bc0,kWorker=0x0c031560;
constexpr u32 kTick=0x0c1341a0,kShapes=0x0c058d20,kReset=0x0c026200,kColour1=0x0c028b80,kColour2=0x0c028c80,kDress=0x0c034fa0,kWake=0x0c159c00,kPull=0x0c159d40,kShake=0x0c159d80,kStrength=0x0c159dc0;
struct Cleaning final:idas3::CleaningHost{
    CallLog& c;bool is_due=true,done=false,waits=false;int line=0;explicit Cleaning(CallLog& l):c(l){}
    bool due()override{c.made(kDue,kSelf);return is_due;}
    void begin()override{c.made(kBegin);}
    bool finished()override{c.made(kFinished);return done;}
    int text()override{return line;}
    bool waits_for_card()override{return waits;}
    void show(idas3::CleaningLine l,int dots)override{using L=idas3::CleaningLine;c.made(kPrint,l==L::InsertCard?0x0c23cd94:l==L::Cleaning?0x0c23cdb4:0x0c23cdc8);for(int i=0;i<dots;++i)c.made(kPrint,0x0c23cdc4);}
    void forget_cards()override{c.made(kForget,kOther);}
    void save_mark()override{c.made(kSave,kOther);}
    void leave()override{c.made(kLeave,kSelf);}
};
struct Flight final:idas3::FlightScreen{
    CallLog& c;explicit Flight(CallLog& l):c(l){}
    void background()override{c.made(kPicture,kOther,10);}
    void shape(int n,float x)override{c.made(kShape,kOther,n,as_bits(x));}
};
struct Motor final:idas3::TestedMotor{
    CallLog& c;explicit Motor(CallLog& l):c(l){}
    void wake()override{c.made(kWake);}void strength(int)override{}void strength(int a,int b)override{c.made(kStrength,a,b);}
    void pull_towards(int p)override{c.made(kPull,p);}void shake(int a,int b)override{c.made(kShake,a,b);}
};
struct Files final:idas3::CarFiles{
    CallLog& c;int s[5]{};explicit Files(CallLog& l):c(l){}static constexpr u32 sheet(int i){return kOther+0x100*u32(i);}
    idas3::Loading shape()override{c.made(kShapes,kSelf);return idas3::Loading(s[0]);}
    idas3::Loading parts()override{return idas3::Loading(s[1]);}
    idas3::Loading first_sheet()override{c.made(kSheet,sheet(2)+4);return idas3::Loading(s[2]);}
    idas3::Loading second_sheet()override{c.made(kSheet,sheet(3)+32);return idas3::Loading(s[3]);}
    idas3::Loading own_sheet()override{c.made(kSheet,sheet(4)+32);return idas3::Loading(s[4]);}
    void put_on_the_road()override{c.made(kReset,kSelf);}
    void colour_first(float a,float b)override{c.made(kColour1,kSelf,-1,as_bits(a));c.made(kColour1,kSelf,81,as_bits(b));}
    void colour_second(float a,float b)override{c.made(kColour2,kSelf,-1,as_bits(a));c.made(kColour2,kSelf,141,as_bits(b));}
    void dress()override{c.made(kDress,kSelf);}
};
struct Clock final:idas3::PageClock{CallLog& c;Memory& m;Clock(CallLog& l,Memory& mem):c(l),m(mem){}s32 tick()override{c.made(kTick);return s32(m.r32(kClock));}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screen_updates_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,0xb00,"object"},{kMarks,8,"marks"},{kWheel,4,"wheel"},{kOut,0x100,"record"},{kGrid,0x100,"corners"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;
    calls.replace({kDue,kForget,kSave,kReset,kDress,kShapes,kPull,kLeave},1);calls.replace({kBegin,kFinished,kTick,kWake},0);calls.replace({kShake,kStrength,kPicture},2);
    calls.replace({kText,kWaits,0x0c1fa9e0,0x0c055d60,0x0c02e5a0,0x0c1458c0,0x0c1fc5a0,0x0c1f66a0},-1);calls.replace(kWorker,-1,kOther);
    for(u32 r:{kPrint,kColour1,kColour2,kShape,kSheet})calls.replace(r,-1);
    t.cpu.watches.push_back({kPrint,[&](Cpu& c){original.push_back({kPrint,c.r[4]});}});
    t.cpu.watches.push_back({kShape,[&](Cpu& c){original.push_back({kShape,c.r[4],c.r[5],m.r32(c.r[6])});if(m.r32(c.r[6]+4)||m.r32(c.r[6]+8))original.push_back({0});}});
    for(u32 r:{kColour1,kColour2})t.cpu.watches.push_back({r,[&,r](Cpu& c){original.push_back({r,c.r[4],c.r[5],c.fr[4]});}});
    Files files{calls};t.cpu.watches.push_back({kSheet,[&](Cpu& c){original.push_back({kSheet,c.r[4]});calls.returns(kSheet,u32(files.s[(c.r[4]-kOther)/0x100]));}});
    for(u32 o=0;o<0x80;o+=8)m.w32(kMethods+o+4,kLeave);const auto objects=[&](u32 at,u32 method){m.w32(kMethods+at+4,method);};
    objects(0x80+40,kPicture);objects(0x80+56,kShape);for(u32 k=0;k<0x100;k+=8)m.w32(kMethods+0x200+k+4,kSheet);m.w32(kMethods+0x400+16+4,0x0d220040);m.w32(kMethods+0x400+24+4,0x0d220040);m.w32(kMethods+0x400+48+4,0x0d220040);calls.replace(0x0d220040,-1);
    const auto word=[&](u32 a)->s32&{return overlay<s32>(m,a);};
    Cleaning cleaning{calls};Flight flight{calls};Motor motor{calls};Clock clock{calls,m};
    const auto start=std::chrono::steady_clock::now();
    try{
    for(u32 w=0;w<u32(idas3::kWheelRound)+2;++w){word(kWheel)=s32(w);if(!t.compare("wheel",w,[&]{t.cpu.call(0x0c15a1c0,kStack);return 0u;},[&]{idas3::exercise_wheel(word(kWheel),motor);return 0u;})||!calls.same("wheel",w))return 1;}
    if(!t.compare("wheel again",0,[&]{t.cpu.call(0x0c15a1a0,kStack);return 0u;},[&]{word(kWheel)=0;return 0u;}))return 1;
    if(m.r32(0x0c0d7810)!=u32(idas3::kGreyPixels)){std::puts("another size of picture");return 1;}
    m.w32(0x0c0d7804,kFrame);m.w32(0x0c0d7810,65536);for(u32 p=0;p<65536;++p)m.w16(kFrame+2*p,u16(p));t.cpu.call(0x0c0d7780,kStack);
    for(u32 p=0;p<65536;++p,++t.compared)if(m.r16(kFrame+2*p)!=idas3::grey(u16(p))){std::printf("grey %04X: original %04X, readable %04X\n",p,m.r16(kFrame+2*p),idas3::grey(u16(p)));return 1;}
    // The two halves: the addresses of the video memory are replaced by ordinary memory, and the picture is made smaller
    constexpr u32 kFirst=0x0d400000,kSecond=0x0d500000,kPixels=2000;m.w32(kFrame,64);m.w32(0x0c1770ac,kFrame);m.w32(0x0c1770b0,kFirst);m.w32(0x0c1770b4,2*kPixels);m.w32(0x0c1770b8,kSecond);
    for(u32 p=0;p<kPixels;++p){m.w16(kFirst+64+2*p,u16(t.rng()));m.w16(kSecond+64+2*p,u16(t.rng()));}
    {std::vector<u16> joined(kPixels+2,0x1234);idas3::join_halves(joined.data()+1,&overlay<u16>(m,kFirst+64),&overlay<u16>(m,kSecond+64),int(kPixels));m.w16(kFrame+0x1000,0x1234);m.w16(kFrame+0x1002+2*kPixels,0x1234);t.cpu.r[4]=kFrame+0x1002;t.cpu.call(0x0c177080,kStack);
    for(u32 p=0;p<kPixels+2;++p,++t.compared)if(m.r16(kFrame+0x1000+2*p)!=joined[p]){std::printf("halves, pixel %u\n",p);return 1;}}
    for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<0xb00;o+=4)m.w32(kSelf+o,t.rng());m.w32(kSelf+12,kMethods);
        // CARD CLEAN
        auto& screen=overlay<idas3::CardCleaningScreen>(m,kSelf+84);screen.updates=t.chance(90)?t.integer(0,250):t.integer(0,100000);auto& marks=overlay<idas3::CleaningMarks>(m,kMarks);
        cleaning.is_due=t.chance(80);cleaning.done=t.chance(20);cleaning.waits=t.chance(40);cleaning.line=t.pick({0,2,2,7,t.integer(0,9)});
        calls.returns(kDue,cleaning.is_due);calls.returns(kFinished,cleaning.done);calls.returns(kText,u32(cleaning.line));calls.returns(kWaits,cleaning.waits?1u:u32(t.pick({0,2,3})));
        if(!t.compare("card cleaning",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c0357a0,kStack);return 0u;},[&]{idas3::update_card_cleaning(screen,marks,cleaning);return 0u;})||!calls.same("card cleaning",i))return 1;
        if(!t.compare("card cleaning opened",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c035760,kStack);return 0u;},[&]{idas3::open_card_cleaning(screen,cleaning);return 0u;})||!calls.same("card cleaning opened",i))return 1;
        // Events: the race lies in the same memory
        const int left=t.chance(20)?1:t.integer(1,121);word(kSelf+20)=left;word(kSelf+24)=s32(kSelf);word(kSelf+0x630)=t.integer(0,7);
        if(!t.compare("time extension",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c05b0e0,kStack);return 0u;},[&]{if(idas3::update_time_extension(word(kSelf+20),word(kSelf+0x630)))m.w8(kSelf+16,1);return 0u;}))return 1;
        word(kSelf+20)=s32(kSelf);word(kSelf+24)=left;word(kSelf+0x57c)=s32(kSelf+0x100);
        if(!t.compare("difference",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c05b340,kStack);return 0u;},[&]{if(idas3::update_difference(word(kSelf+24),overlay<u32>(m,kSelf+0x100+104)))m.w8(kSelf+16,1);return 0u;}))return 1;
        // GAME OVER
        m.w32(kOther,kMethods+0x80);m.w32(kSelf+12,kOther);auto& f=overlay<idas3::LetterFlight>(m,kSelf+4);f={t.integer(0,50),t.integer(0,idas3::kFlyingShapes)};
        if(!t.compare("game over",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=0;t.cpu.call(0x0c0cff60,kStack);return 0u;},[&]{idas3::update_letters(f,&overlay<idas3::FlyingLetter>(m,kLetters),flight);return 0u;})||!calls.same("game over",i))return 1;
        // The page with the password
        m.w32(kSelf+12,kMethods);for(u32 o:{kSelf+380+56,kSelf+380+60})m.w32(o,kOther);m.w32(kSelf+76+0x150,kMethods+0x400);
        auto& page=overlay<idas3::PasswordPage>(m,kSelf+472);page.phase=idas3::PasswordPage::Phase(t.integer(0,3));page.fade=t.integer(0,16);page.pictures=t.integer(0,7);word(kClock)=t.chance(50)?0:t.integer(-2,900);
        m.w32(kButtons,t.chance(80)?t.rng()&~0x90u:t.rng());const bool confirm=(m.r8(kButtons)&0x90)!=0;
        if(!t.compare("password",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c1307e0,kStack);return 0u;},[&]{if(idas3::update_password_page(page,confirm,clock))calls.made(kLeave,kSelf);return 0u;})||!calls.same("password",i))return 1;
        // A car waiting for its files
        for(int k=0;k<5;++k){files.s[k]=t.chance(85)?1:t.integer(0,3);m.w32(kOther+0x100*u32(k)+4,kMethods+0x200);m.w32(kOther+0x100*u32(k)+32,kMethods+0x200);}
        m.w32(kOther+0x100+16,u32(files.s[1]));calls.returns(kShapes,u32(files.s[0]));m.w8(kSelf+0x6c0,t.chance(20));m.w8(kSelf+0xae8,t.chance(10));m.w32(kSelf+0xae4,kOther+0x400);
        const u32 body=kSelf;m.w32(body+0x6bc,kOther+0x100);m.w32(body+0x32c,kOther+0x200);m.w32(body+0x330,kOther+0x300);
        if(!t.compare("body",i,[&]{t.cpu.r[4]=body;return t.cpu.call(0x0c029bc0,kStack);},[&]{return u32(idas3::finish_body(overlay<u8>(m,body+0x6c0),files));})||!calls.same("body",i))return 1;
        m.w8(kSelf+0x6c0,t.chance(20));
        if(!t.compare("car",i,[&]{t.cpu.r[4]=body;return t.cpu.call(0x0c034ee0,kStack);},[&]{return u32(idas3::finish_car(overlay<u8>(m,body+0x6c0),overlay<u8>(m,body+0xae8),overlay<idas3::CarPaint>(m,body+0xa7c),files));})||!calls.same("car",i))return 1;
        // Lamps
        for(u32 o=32;o<84;o+=4)m.wf(kSelf+o,t.real(-50,50));const float bright=t.real(0,2);for(u32 o=0;o<0x100;o+=4)m.w32(kOut+o,t.rng());auto& place=overlay<idas3::LampPlace>(m,kOut+0x80);auto& chip=overlay<idas3::ChipLamp>(m,kOut);
        for(int kind=0;kind<3;++kind){const u32 entry=kind==0?0x0c054380:kind==1?0x0c054980:0x0c054f80;
            const idas3::ParallelLightInMemory* parallel=kind==0?&overlay<idas3::ParallelLightInMemory>(m,kSelf):nullptr;const idas3::PointLightInMemory* point=kind==1?&overlay<idas3::PointLightInMemory>(m,kSelf):nullptr;const idas3::SpotLight* spot=kind==2?&overlay<idas3::SpotLight>(m,kSelf):nullptr;
            if(!t.compare("lamp",i,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=kOut+0x80;r[6]=kOut;t.cpu.fr[4]=as_bits(bright);t.cpu.call(entry,kStack);return 0u;},[&]{
            if(parallel)idas3::give_parallel(*parallel,place,chip,bright);else if(point)idas3::give_point(*point,place,chip,bright);else idas3::give_spot(*spot,place,chip,bright);return 0u;}))return 1;}
        // Cells of a sheet, times in digits, the two halves of a picture
        const int columns=t.integer(1,16),rows=t.integer(1,16),cell=t.integer(0,columns*rows-1);const float w=1.0f/float(t.integer(columns,20)),h=1.0f/float(t.integer(rows,20));
        static constexpr u32 kColumns=16,kRows=20,kCorners=24,kWidth=28,kHeight=32;m.w32(kSelf+kColumns,u32(columns));m.w32(kSelf+kRows,u32(rows));m.wf(kSelf+kWidth,w);m.wf(kSelf+kHeight,h);m.w32(kSelf+kCorners,kOther+0x600);
        for(u32 o=0;o<0x40;o+=4)m.w32(kOther+0x600+o,kGrid+(o/4%2)*0x40);
        if(!t.compare("cell",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(cell);t.cpu.call(0x0c0d2900,kStack);return 0u;},[&]{const auto c=idas3::corners_of_cell(cell,columns,rows,w,h);for(u32 k=0;k<4;++k){m.wf(kGrid+4*k,c.u[k]);m.wf(kGrid+0x40+4*k,c.v[k]);}return 0u;}))return 1;
        u32 digits=0;for(int k=0;k<8;++k)digits=digits<<4|u32(t.integer(0,9));if(!t.compare("digits",i,[&]{t.cpu.r[4]=digits;return t.cpu.call(0x0c156800,kStack);},[&]{return u32(idas3::time_from_digits(digits));}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu rounds of thirteen small updates",(unsigned long long)cases);t.report(0x0c026200,0x0c190000,summary,start);
}
