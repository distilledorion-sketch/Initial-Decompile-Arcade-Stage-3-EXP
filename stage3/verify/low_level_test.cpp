// needs: hardware/low_level.cpp
// Dividing whole numbers and throwing an error: the original against hardware/low_level.cpp.
//   low_level_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../hardware/low_level.h"
#include <map>
#include <deque>
using namespace verify;
namespace {
constexpr u32 kErrors=0x0d010000,kCatchers=0x0d011000,kCleanUps=0x0d012000,kGive=0x0c0ff000,kDestroy=0x0c0ff100,kEnd=0x0c221ee0;
struct Over{};
struct Seen{std::vector<std::array<u32,4>> destroyed;bool ended=false;u32 frame=0,stack=0,place=0,catcher=0,left=0;bool operator==(const Seen& b)const{return destroyed==b.destroyed&&ended==b.ended&&frame==b.frame&&stack==b.stack&&place==b.place&&catcher==b.catcher&&left==b.left;}};
Seen* now;idas3::Errors* errors;
u32 number(const void* p){return p?u32(reinterpret_cast<std::uintptr_t>(p)):0;}
template<int N>void destroy(void* o,int how){now->destroyed.push_back({kDestroy+u32(N)*16,number(o),u32(how),u32(errors->catchers->clean_ups==nullptr&&errors->catchers->place==0x0c2220e0)});}
struct Host final:idas3::ErrorHost{
    void end_the_program()override{now->ended=true;throw Over();}
    void go_on(u32 f,u32 s,u32 p)override{now->frame=f;now->stack=s;now->place=p;}};
}
int main(int argc,char** argv){
    if(argc<2)return 2;
    use_sh4_float_mode();static Memory m;if(!m.load_image(argv[1]))return 2;const int cases=argc>2?std::atoi(argv[2]):20000;std::mt19937 rng(argc>3?std::atoi(argv[3]):1);static Cpu cpu(m);
    int bad=0;const auto any=[&]()->u32{const u32 k=rng()%8;return k<2?rng():k<4?rng()%2000:k==4?0u-rng()%2000:k==5?0x80000000u-rng()%3:k==6?rng()%3:~0u-rng()%3;};
    for(int i=0;i<cases;++i){const u32 a=any(),b=any();
        cpu.r[4]=a;cpu.r[5]=b;cpu.fpscr=0x00040000;cpu.call(0x0c2223b8,0x0df00000);const u32 x=cpu.fpul;
        cpu.r[4]=a;cpu.r[5]=b;cpu.call(0x0c2223e0,0x0df00000);const u32 y=cpu.fpul;
        if(x!=u32(idas3::divide(s32(a),s32(b)))||y!=idas3::divide_unsigned(a,b)||cpu.fpscr!=0x00040000){if(bad++<5)std::printf("divide %d / %d: %d, original %d; %u, original %u\n",s32(a),s32(b),idas3::divide(s32(a),s32(b)),s32(x),idas3::divide_unsigned(a,b),y);}}
    int ended=0,cleaned=0;const std::unordered_set<u32> open;cpu.ends=&open;
    for(int i=0;i<cases/4;++i){
        const u32 old=m.r32(0x0c3807a0);m.w32(0x0c3807a0,kGive);const u32 many=1+rng()%4;std::deque<idas3::Catcher> catchers(many);std::deque<idas3::CleanUp> clean;std::map<const void*,u32> where{{nullptr,0}};
        void (*const how[])(void*,int)={destroy<0>,destroy<1>,destroy<2>};
        for(u32 k=0;k<many;++k){
            const u32 at=kCatchers+k*32;where[&catchers[k]]=at;auto& c=catchers[k];c.outer=k+1<many?&catchers[k+1]:nullptr;c.clean_ups=nullptr;c.frame=rng();c.stack=rng()&~3u;c.place=kReturn;
            m.w32(at,k+1<many?at+32:0);m.w32(at+8,c.frame);m.w32(at+12,c.place);m.w32(at+16,c.stack);u32 first=0;
            for(u32 n=rng()%4;n;--n){const u32 f=rng()%3,object=0x0d020000+(rng()&0xffc),cell=kCleanUps+u32(clean.size())*16;clean.push_back({c.clean_ups,how[f],reinterpret_cast<void*>(std::uintptr_t(object))});c.clean_ups=&clean.back();where[c.clean_ups]=cell;m.w32(cell,first);m.w32(cell+4,kDestroy+f*16);m.w32(cell+8,object);first=cell;}
            m.w32(at+4,first);}
        idas3::Errors e{7,&catchers[0],rng()%5?reinterpret_cast<void*>(std::uintptr_t(0x0d030000)):nullptr};m.w32(kErrors,7);m.w32(kErrors+4,kCatchers);m.w32(kErrors+8,number(e.thrown));
        Seen ours,theirs;errors=&e;now=&ours;Host host;try{idas3::throw_error(e,host);}catch(const Over&){}ours.catcher=where[e.catchers];ours.left=where[catchers[0].clean_ups];
        cpu.stubs={{kGive,kErrors},{kDestroy,0},{kDestroy+16,0},{kDestroy+32,0},{kEnd,0}};cpu.watches.clear();
        for(u32 k=0;k<3;++k)cpu.watches.push_back({kDestroy+k*16,[&,k](Cpu& c){const u32 g=m.r32(kErrors+4);theirs.destroyed.push_back({kDestroy+k*16,c.r[4],c.r[5],u32(m.r32(g+4)==0&&m.r32(g+12)==0x0c2220e0)});}});
        cpu.watches.push_back({kEnd,[&](Cpu&){theirs.ended=true;throw Over();}});
        cpu.fpscr=0x00040000;try{cpu.call(0x0c222080,0x0df00000);theirs.frame=cpu.r[14];theirs.stack=cpu.r[15];theirs.place=kReturn;}catch(const Over&){}theirs.catcher=m.r32(kErrors+4);theirs.left=m.r32(kCatchers+4);
        if(!(ours==theirs)&&bad++<10)std::printf("throw %d: destroyed %zu, original %zu; ended %d, original %d; catcher %08X, original %08X\n",i,ours.destroyed.size(),theirs.destroyed.size(),ours.ended,theirs.ended,ours.catcher,theirs.catcher);
        ended+=ours.ended;cleaned+=int(ours.destroyed.size());m.w32(0x0c3807a0,old);}
    cpu.watches.clear();cpu.stubs.clear();int asked=0,switched=0;
    for(int i=0;i<cases/4;++i){                                           // questions about a sound
        idas3::SoundNote n;auto* p=reinterpret_cast<unsigned char*>(&n);static_assert(sizeof n==52);unsigned char all[64];for(auto& x:all)x=(unsigned char)rng();all[8]&=3;if((all[9]&3)==3)all[9]^=1;if(rng()%2)all[31]=0;if(rng()%4==0)all[22]&=63,all[23]=0;
        std::memcpy(p,all,52);const u32 which=rng()%16?rng()%11:rng();const int track=0;for(u32 k=0;k<64;++k)m.w8(0x0d040000+k,all[k]);
        cpu.r[4]=0x0d040000;cpu.r[5]=which;cpu.r[6]=u32(track);cpu.fpscr=0x00040000;cpu.call(0x0c1ee900,0x0df00000);const int r=idas3::about_sound(n,which,track);++asked;
        if(u32(r)!=cpu.r[0]&&bad++<10)std::printf("sound question %u: %d, original %d\n",which,r,s32(cpu.r[0]));}
    for(int i=0;i<2000;++i){                                              // the stack of its own
        const u32 a=rng(),b=rng(),f=rng()%2?0x00040000u:0x00140000u;const bool plain=rng()%2;idas3::OwnStackCall got{};u32 fr[16];for(u32 k=0;k<16;++k)cpu.fr[k]=fr[k]=rng();
        cpu.stubs={{kGive,0}};cpu.watches={{kGive,[&](Cpu& c){got={kGive,c.r[15],c.r[4],c.r[5],c.fpscr};for(auto& x:c.fr)x=7;}}};cpu.r[4]=plain?1:kGive;cpu.r[5]=a;cpu.r[6]=b;const u32 was=m.r32(0x0c20c368);if(plain)m.w32(0x0c20c368,kGive);
        const u32 r5=plain?cpu.r[5]:b;cpu.fpscr=f;cpu.call(plain?0x0c20c36c:0x0c20c2e8,0x0df00000);const auto want=idas3::call_on_own_stack(kGive,a,b,f);bool same=got.routine==want.routine&&got.stack==want.stack&&got.fpscr==want.fpscr&&cpu.r[15]==0x0df00000&&cpu.fpscr==f&&std::memcmp(fr,&cpu.fr[0],sizeof fr)==0;
        if(!plain)same=same&&got.r4==want.r4&&got.r5==r5;m.w32(0x0c20c368,was);++switched;
        if(!same&&bad++<10)std::printf("own stack %d: stack %08X, original %08X; fpscr %08X, original %08X\n",i,want.stack,got.stack,want.fpscr,got.fpscr);}
    std::printf("%d questions about sounds, %d calls on another stack; ",asked,switched);
    std::printf("%d divisions of both kinds, %d errors thrown (%d ended the program, %d objects destroyed), %d different: %s\n",cases,cases/4,ended,cleaned,bad,bad?"FAIL":"PASS");return bad!=0;
}
