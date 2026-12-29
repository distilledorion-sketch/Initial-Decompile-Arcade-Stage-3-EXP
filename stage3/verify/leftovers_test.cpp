// needs: leftovers/small_methods.cpp
// The routines that had no source anywhere: the ones that decide something are compared with leftovers/small_methods.cpp. For the rest the test proves the claim in the README: that they do nothing,
// return 1, or only take an object apart.
//   leftovers_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../leftovers/small_methods.h"
using namespace verify;
namespace {
const u32 kNothing[]={
    0x0c0212a0,0x0c02a9c0,0x0c03da20,0x0c03da40,0x0c03da60,0x0c03dac0,0x0c03dae0,0x0c03db00,0x0c03db20,0x0c03db60,0x0c03db80,0x0c03dbc0,
    0x0c03dbe0,0x0c03ddc0,0x0c03dde0,0x0c03de00,0x0c03de60,0x0c03de80,0x0c03dea0,0x0c03dee0,0x0c03df00,0x0c03df20,0x0c03e120,0x0c03e140,
    0x0c03e160,0x0c03e1c0,0x0c03e1e0,0x0c03e200,0x0c03e220,0x0c03e240,0x0c03e280,0x0c03e2a0,0x0c03e4c0,0x0c03e4e0,0x0c03e500,0x0c03e520,
    0x0c03e540,0x0c03e560,0x0c03e580,0x0c03e5c0,0x0c03e5e0,0x0c03e600,0x0c03e800,0x0c03e820,0x0c03e840,0x0c03e8a0,0x0c03e8c0,0x0c03e8e0,
    0x0c03e900,0x0c03e920,0x0c03e940,0x0c03e980,0x0c03e9a0,0x0c03eb80,0x0c03eba0,0x0c03ebc0,0x0c03ec20,0x0c03ec40,0x0c03ec60,0x0c03ec80,
    0x0c03ecc0,0x0c03ece0,0x0c03ed00,0x0c03ef00,0x0c03ef20,0x0c03ef40,0x0c03efa0,0x0c03efc0,0x0c03efe0,0x0c03f000,0x0c03f020,0x0c03f040,
    0x0c03f080,0x0c03f0a0,0x0c03f280,0x0c03f2a0,0x0c03f2c0,0x0c03f320,0x0c03f340,0x0c03f360,0x0c03f380,0x0c03f3c0,0x0c03f3e0,0x0c03f400,
    0x0c040220,0x0c040240,0x0c040260,0x0c0402c0,0x0c0402e0,0x0c040300,0x0c040320,0x0c040340,0x0c040360,0x0c0403a0,0x0c0403c0,0x0c0405a0,
    0x0c0405c0,0x0c0405e0,0x0c040640,0x0c040660,0x0c040680,0x0c0406a0,0x0c0406e0,0x0c040700,0x0c040720,0x0c040920,0x0c040940,0x0c040960,
    0x0c0409c0,0x0c0409e0,0x0c040a00,0x0c040a20,0x0c040a60,0x0c040a80,0x0c040aa0,0x0c229780,0x0c2297a0,0x0c22a600,0x0c22a620,0x0c22a640};
const u32 kOne[]={0x0c02e860,0x0c03df40,0x0c03e620,0x0c03ed20,0x0c03f420,0x0c040740,0x0c040ac0,0x0c041cc0,0x0c2297c0};
// a routine that takes an object apart, and the routines it calls for that
const std::vector<std::pair<u32,std::vector<u32>>> kTakeApart={
    {0x0c03da80,{0x0c03ada0}},
    {0x0c03de20,{0x0c03ada0}},
    {0x0c03e180,{0x0c03ada0}},
    {0x0c03e480,{0x0c03ada0}},
    {0x0c03e860,{0x0c03b720}},
    {0x0c03ebe0,{0x0c03b720}},
    {0x0c03ef60,{0x0c03b720}},
    {0x0c03f2e0,{0x0c03b720}},
    {0x0c040280,{0x0c03b720}},
    {0x0c040600,{0x0c03b720}},
    {0x0c040980,{0x0c03b720}},
    {0x0c228700,{0x0c0201c0}},
    {0x0c2289a0,{0x0c021f20}},
    {0x0c228c80,{0x0c025040}},
    {0x0c228e40,{0x0c0236e0}},
    {0x0c22a480,{0x0c023360,0x0c0236e0}},
    {0x0c22a4e0,{0x0c0513c0}},
    {0x0c22a5c0,{0x0c0223c0,0x0c021d40}},
    {0x0c22af80,{0x0c0513c0}},
    {0x0c22b1c0,{0x0c021f20}},
    {0x0c22b2a0,{0x0c021f20}},
    {0x0c22b480,{0x0c0240a0}},
    {0x0c22b520,{0x0c0240a0}},
    {0x0c22b5c0,{0x0c0240a0}},
    {0x0c22bba0,{0x0c0236e0}},
    {0x0c22cdc0,{0x0c025040}},
    {0x0c22cfa0,{0x0c0513c0}},
    {0x0c22dfa0,{0x0c021f20}},
    {0x0c22e880,{0x0c021d40,0x0c0219c0,0x0c021980}},
    {0x0c22e900,{0x0c021d40,0x0c0219c0,0x0c021980}}};
constexpr u32 kSelf=0x0d010000,kTable=0x0d011000,kChild=0x0d012000,kChildTable=0x0d013000,kLeave=0x0c0ff000,kInner=0x0c0ff100,kPanel=0x0d014000,kPressed=0x0c92ed00,kVoice=0x0c31de08,kOptions=0x0c31ce3c;
struct Loss final:idas3::BuntaLossHost{
    CallLog& calls;bool start=false,over=false,closed=false,voice=false;explicit Loss(CallLog& c):calls(c){}
    void read_input()override{calls.made(0x0c0f0560,kSelf);}bool start_pressed()override{return start;}void hurry_talk()override{calls.made(0x0c0fad20,kPanel);}
    bool talk_over()override{calls.made(0x0c0faa80,kPanel);return over;}void close_panel()override{calls.made(0x0c0faaa0,kPanel);}void stop_voice()override{if(voice)calls.made(0x0c1431e0,99);}
    bool panel_closed()override{return closed;}void music_by_rival()override{calls.made(0x0c0f0760,kSelf);}void leave()override{calls.made(kLeave,kSelf+8);}
};
struct Inner final:idas3::InnerScreen{CallLog& calls;u32 self;bool finished;Inner(CallLog& c,u32 s,bool f):calls(c),self(s),finished(f){}void update()override{calls.made(kInner,self+4);}bool take_finished()override{return finished;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: leftovers_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,0x200,"object"},{kChild,0x200,"inner object"},{0x0c31ce18,64,"player"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;
    for(u32 a:{0x0c0f0560u,0x0c0fad20u,0x0c0faa80u,0x0c0faaa0u,0x0c1431e0u,0x0c0f0760u,kLeave,kInner})calls.replace(a,1);for(u32 a:{0x0c1d0880u,0x0c0cff60u})calls.replace(a,-1);
    for(const auto& k:kTakeApart)for(u32 a:k.second){bool known=false;for(const auto& s:t.cpu.stubs)known|=s.first==a;if(!known)calls.replace(a,0);}
    Loss loss{calls};const auto start=std::chrono::steady_clock::now();
    try{
        for(int again=0;again<20;++again){
            for(u32 k=0;k<0x200;k+=4)m.w32(kSelf+k,t.rng());
            for(u32 a:kNothing)if(!t.compare("does nothing",a,[&]{for(int k=0;k<8;++k)r[k]=t.rng();r[4]=kSelf;const u32 before=r[0];return u32(t.cpu.call(a,kStack)==before);},[&]{return 1u;}))return 1;
            for(u32 a:kOne)if(!t.compare("returns 1",a,[&]{for(int k=0;k<8;++k)r[k]=t.rng();r[4]=kSelf;return t.cpu.call(a,kStack);},[&]{return 1u;}))return 1;
            for(const auto& k:kTakeApart){                  // it may only put method tables into the object, and must call these routines
                const u32 flags=u32(t.integer(0,3));m.journal.clear();m.journalling=true;r[4]=kSelf;r[5]=flags;t.cpu.call(k.first,kStack);m.journalling=false;
                for(const auto& w:m.journal){const bool stack=w.address>=kStack-0x2000&&w.address<kStack;const u32 v=stack?0:m.r32(w.address);if(!stack&&(w.address<kSelf||w.address>=kSelf+128||v<0x0c370000||v>=0x0c3b0000)){std::printf("%08X wrote %08X to %08X\n",k.first,v,w.address);return 1;}}
                std::vector<u32> called,expected;for(const auto& c:calls.original)called.push_back(c[0]);for(u32 a:k.second)if((a!=0x0c021f20&&a!=0x0c021980)||(flags&1))expected.push_back(a);calls.original.clear();
                if(called!=expected){std::printf("%08X calls other routines than listed\n",k.first);return 1;}
            }
        }
        for(u64 i=0;i<cases;++i){
            const auto method=[&](u32 self,u32 table,u32 slot,u32 routine,u32 offset){m.w32(self+12,table);m.w16(table+slot,u16(offset));m.w32(table+slot+4,routine);};
            const bool pressed=t.chance(30);m.w8(kPressed,pressed?0x80:0);for(u32 k=0;k<0x200;k+=4)m.w32(kSelf+k,t.rng());method(kSelf,kTable,40,kLeave,8);
            {   auto& s=overlay<idas3::BuntaLossScreen>(m,kSelf+64+44);s.state=t.pick({0,0,2,1,3});m.w32(kSelf+80,kPanel);loss.start=pressed;loss.over=t.chance(40);loss.closed=t.chance(40);loss.voice=t.chance(50);
                m.w32(kPanel+20,loss.closed?0xffffffffu:~8u);m.w32(kVoice,loss.voice?99:0);calls.returns(0x0c0faa80,loss.over);
                if(!t.compare("Bunta lost",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c182b20,kStack)*0;},[&]{idas3::update_bunta_loss(s,loss);return 0u;})||!calls.same("Bunta lost",i))return 1;}
            {   m.w32(kSelf+316+12,kChild);auto& updates=overlay<s32>(m,kSelf+84);updates=t.chance(50)?t.integer(265,305):t.integer(0,400);const s32 phase=t.integer(0,99);m.w32(kChild+4,u32(phase));
                if(!t.compare("Bunta game over",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c189c20,kStack)*0;},[&]{idas3::GameOverPicture p{updates,phase};bool leave=false;idas3::update_bunta_game_over(p,pressed,leave);updates=p.updates;m.w32(kChild+4,u32(p.phase));if(leave)calls.made(kLeave,kSelf+8);return 0u;})||!calls.same("Bunta game over",i))return 1;}
            const bool finished=t.chance(50);
            {   m.w32(kSelf+80,kChild);method(kChild+44,kChildTable,24,kInner,4);m.w32(kChild+44+20,finished?8:~8u);
                if(!t.compare("inner screen 1",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c052300,kStack)*0;},[&]{Inner in{calls,kChild+44,finished};if(idas3::update_outer_screen(in))calls.made(kLeave,kSelf+8);return 0u;})||!calls.same("inner screen 1",i))return 1;}
            {   m.w32(kSelf+84,kChild-344);method(kChild,kChildTable,24,kInner,4);m.w8(kChild+28,finished);
                if(!t.compare("inner screen 2",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c089b60,kStack)*0;},[&]{Inner in{calls,kChild,finished};const bool leave=idas3::update_outer_screen(in);m.w8(kChild+28,0);if(leave)calls.made(kLeave,kSelf+8);return 0u;})||!calls.same("inner screen 2",i))return 1;}
            {   m.w32(kSelf+92,kChild);m.w8(kChild+28,finished);
                if(!t.compare("inner screen 3",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c187580,kStack)*0;},[&]{Inner in{calls,kChild,finished};const bool leave=idas3::update_outer_screen(in);m.w8(kChild+28,0);if(leave)calls.made(kLeave,kSelf+8);return 0u;})||!calls.same("inner screen 3",i))return 1;}
            {   m.w32(kSelf+4,kTable);m.w16(kTable+8,4);m.w32(kTable+12,kInner);const bool other=t.chance(50);m.w32(kSelf+48,other?u32(t.integer(1,5)):0);std::vector<u32> seen;
                m.journal.clear();r[4]=kSelf;auto& watches=t.cpu.watches;watches.push_back({kInner,[&](Cpu& c){seen.push_back(c.r[5]);}});t.cpu.call(0x0c041ae0,kStack);watches.pop_back();calls.original.clear();const auto p=idas3::late_pieces(other);
                if(seen!=std::vector<u32>{u32(p.first),u32(p.second)}){std::puts("late pieces differ");return 1;}}
            {   auto& choice=overlay<idas3::MusicChoice>(m,kSelf+0x100);auto& flags=overlay<std::uint32_t>(m,0x0c31ce38);flags=t.rng();m.w8(kOptions,u8(t.pick({0,1,2,2,255})));m.w8(kOptions+1,u8(t.rng()));const s32 suggested=t.integer(-1,40);
                if(!t.compare("music choice",i,[&]{r[4]=kSelf+0x100;r[6]=u32(suggested);return t.cpu.call(0x0c113f60,kStack);},[&]{const std::uint8_t option[2]={u8(m.r8(kOptions)),u8(m.r8(kOptions+1))};idas3::open_music_choice(choice,suggested,flags,option);return kSelf+0x100;}))return 1;}
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu rounds, %d empty methods, %d that take objects apart",(unsigned long long)cases,int(std::size(kNothing)+std::size(kOne)),int(kTakeApart.size()));t.report(0x0c182b20,0x0c182c00,summary,start);
}
