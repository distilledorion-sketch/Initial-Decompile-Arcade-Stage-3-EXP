// Verification tool only: runs original SH-4 routines from the program image so readable source can be compared with
// them bit for bit. It has no devices, interrupts, caches or timing, and it is not a way to run the game.
//
// Floating point uses the host with flush-to-zero (FPSCR.DN=1, round to nearest). FIPR and FSRRA, which are approximate
// on real hardware, use the correctly rounded result; the readable code is compared under the same rule.
#pragma once
#include <cmath>
#include <bitset>
#include <cstdint>
#include <functional>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <map>
#include <set>
#include <string>
#include <unordered_set>
#include <typeinfo>
#include <vector>
#include <xmmintrin.h>
#include <pmmintrin.h>

namespace sh4 {
using u8=std::uint8_t;using u16=std::uint16_t;using u32=std::uint32_t;using u64=std::uint64_t;
// Where the tests lay the readable structs over the original's memory, and what they call the original with. Written only if LAYOUT names a file; a small program (not included) takes the names of fields from it.
struct Layouts{
    std::FILE* file=std::getenv("LAYOUT")?std::fopen(std::getenv("LAYOUT"),"w"):nullptr;using Count=std::map<std::string,int>;using Pairs=std::map<std::pair<std::string,std::string>,int>;
    Count structs,calls,compared;Pairs before,after,together;std::set<std::string> recent,made,laid_here;std::string last;char first=0;bool open=false;
    // A test may use one address for objects of different classes. So it is also counted which struct was used together with which call: in the same comparison or while it was being prepared, or, in a test without compare(), right before or after.
    static void add(Pairs& p,const std::string& c,const std::string& s){if(p.size()<300000)++p[{c,s}];}
    void laid(const std::string& s){if(!first)first='s';++structs[s];if(open)laid_here.insert(s);if(!last.empty()&&!recent.count(s))add(after,last,s);recent.insert(s);}
    void called(const std::string& c){if(!first)first='c';++calls[c];if(open)made.insert(c);for(const auto& s:recent)add(before,c,s);recent.clear();last=c;}
    void begin(){if(file){open=true;made.clear();laid_here=recent;}}
    void end(){if(!file)return;open=false;for(const auto& c:made){++compared[c];for(const auto& s:laid_here)add(together,c,s);}recent.clear();}       // what was laid during this comparison does not count for the next one
    ~Layouts(){
        if(!file)return;
        for(const auto& [s,n]:structs)std::fprintf(file,"struct %s %d\n",s.c_str(),n);
        for(const auto& [c,n]:calls){const auto k=compared.find(c);std::fprintf(file,"call %s %d\n",c.c_str(),compared.empty()?n:k==compared.end()?0:k->second);}
        for(const auto& [p,n]:!compared.empty()?together:first=='c'?after:before)std::fprintf(file,"near %s %s %d\n",p.first.c_str(),p.second.c_str(),n);
        std::fclose(file);
    }
};
inline Layouts layouts;
template<class T>void note_layout(u32 address){if(layouts.file){char a[16];std::snprintf(a,sizeof a," %08X",address);layouts.laid(std::string(typeid(T).name())+a);}}
using s8=std::int8_t;using s16=std::int16_t;using s32=std::int32_t;using s64=std::int64_t;

constexpr u32 kRamBase=0x0c000000,kRamSize=0x02000000;      // 32 MB main memory
constexpr u32 kImageBase=0x0c020000,kReturn=0x0beef000;

struct Fault:std::runtime_error{using std::runtime_error::runtime_error;};
inline std::string hex(u32 v){char b[16];std::snprintf(b,sizeof b,"%08X",v);return b;}
inline float as_float(u32 v){float f;std::memcpy(&f,&v,4);return f;}
inline u32 as_bits(float f){u32 v;std::memcpy(&v,&f,4);return v;}
inline void use_sh4_float_mode(){_MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);_MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);}

// Main memory. Writes can be journalled so a test can compare and undo them cheaply.
class Memory{
public:
    std::vector<u8> ram=std::vector<u8>(kRamSize);
    struct Write{u32 address,old_value;u8 size;};
    std::vector<Write> journal;bool journalling=false;
    bool wild=false;                             // With this, no address is wrong: what is not memory leads somewhere into `nothing`. For testing single routines with random numbers.
    std::vector<u8> nothing;                     // Normally empty. If it holds 64 KB, missing objects (address 0) and hardware read as zeros instead of stopping. Only for measuring.
    u8* at(u32 a,unsigned n){
        const u32 p=(a&0x1fffffff)-kRamBase;
        if(p>=kRamSize&&!nothing.empty()&&!(a&(n-1))&&(a<0x10000||a>>16==0xa05f||a>=0xff000000u))return nothing.data()+(a&0xffff);
        if((p>=kRamSize||(a&(n-1)))&&wild){a&=~(n-1);const u32 q=(a&0x1fffffff)-kRamBase;return q<kRamSize?ram.data()+q:nothing.data()+((a^a>>15)&0xfff8)+(a&7);}
        if(p>=kRamSize||(a&(n-1)))throw Fault("bad address "+hex(a)+" size "+std::to_string(n));
        return ram.data()+p;
    }
    u32 r8(u32 a){return *at(a,1);}
    u32 r16(u32 a){u16 v;std::memcpy(&v,at(a,2),2);return v;}
    u32 r32(u32 a){u32 v;std::memcpy(&v,at(a,4),4);return v;}
    float rf(u32 a){return as_float(r32(a));}
    void write(u32 a,u32 v,unsigned n){
        u8* p=at(a,n);
        if(journalling){u32 old=0;std::memcpy(&old,p,n);journal.push_back({a,old,static_cast<u8>(n)});}
        std::memcpy(p,&v,n);
    }
    void w8(u32 a,u32 v){write(a,v,1);}void w16(u32 a,u32 v){write(a,v,2);}void w32(u32 a,u32 v){write(a,v,4);}
    void wf(u32 a,float v){w32(a,as_bits(v));}
    void undo(){for(auto i=journal.rbegin();i!=journal.rend();++i)std::memcpy(at(i->address,i->size),&i->old_value,i->size);journal.clear();}
    bool load_image(const char* path){
        std::FILE* f=std::fopen(path,"rb");if(!f)return false;
        const std::size_t n=std::fread(ram.data()+(kImageBase-kRamBase),1,kRamSize-(kImageBase-kRamBase),f);std::fclose(f);return n!=0;
    }
};

class Cpu{
public:
    explicit Cpu(Memory& memory):m(memory){}
    u32 r[16]{},fr[16]{},xf[16]{},pr=0,macl=0,mach=0,fpul=0,fpscr=0x00040000,gbr=0;bool t=false,q=false,mflag=false;
    u64 steps=0;u32 where=0;std::unordered_set<u32>* coverage=nullptr;       // where = the instruction now running
    // Called when execution reaches an address, before the instruction runs. For recording calls such as sounds.
    std::vector<std::pair<u32,std::function<void(Cpu&)>>> watches;
    // Routines that are not run at all: the call returns at once with this value in r0. Only for screens, sound and memory.
    std::vector<std::pair<u32,u32>> stubs;
    // Every call and jump to an address in a register, with the place it comes from. For tracing.
    std::function<void(u32 from,u32 to)> on_call;
    // For testing one routine alone: every call that leaves these addresses goes to `outside` instead, which sets the result.
    const std::unordered_set<u32>* only=nullptr;const std::unordered_set<u32>* mine=nullptr;u32 top=0;      // mine: a call to one of these is a call outside, although they are run: the routine shares its end with another. top: r15 at the beginning; a jump that has not put it back stays in the routine
    std::function<void(Cpu&,u32 target)> outside;
    std::function<u32(int which,u32 value)> own_registers;                // if set, asked for SR (1 read, 2 set) and FPSCR (3, 4), and told of cache lines (5, 6, 7); 8: VBR, 0x100+n: trapa #n


    std::unordered_set<u64>* edges=nullptr;                               // if set: which way every condition went, (place<<32|where it went on)
    std::function<void(Cpu&,u32 pc)> before,after;                        // if set, called around every instruction (one with a delay slot counts as one). See aim.h
    const std::unordered_set<u32>* ends=nullptr;                           // if set: a return at one of these places is the end, wherever it leads
    // Call an original routine and run it to its return.
    u32 call(u32 entry,u32 stack,u64 budget=50'000'000){
        r[15]=stack;pr=kReturn;u32 pc=entry;bool first=true,back=false;const u64 end=steps+budget;
        if(layouts.file){char l[64];const auto place=[](u32 v){return v>=0x0c2e0000&&v<0x0e000000?v:0;};std::snprintf(l,sizeof l,"%08X %08X %08X %08X %08X",entry,place(r[4]),place(r[5]),place(r[6]),place(r[7]));layouts.called(l);}
        hooked.reset();for(const auto& stub:stubs)hooked.set(stub.first>>1&0xffff);for(const auto& watch:watches)hooked.set(watch.first>>1&0xffff);
        while(pc!=kReturn){
            if(steps++>end)throw Fault("step budget at "+hex(pc));
            bool skipped=false;
            if(only&&(!only->count(pc)||(mine&&!first&&!back&&pc!=entry&&mine->count(pc)&&(m.r16(where)>>12==0xb||(m.r16(where)&0xf0ff)==0x400b||((m.r16(where)&0xf0ff)==0x402b&&r[15]==top)))||(pc==entry&&!first&&(m.r16(where)>>12)!=8&&(m.r16(where)>>12)!=0xa))){outside(*this,pc);pc=pr;back=true;continue;}       // a routine that calls itself calls something outside, too; a branch back to its first instruction is a loop
            first=back=false;
            if(pc==0&&!m.nothing.empty()){r[0]=0;pc=pr;continue;}            // a method of a missing object
            if(hooked[pc>>1&0xffff])for(const auto& stub:stubs)if(stub.first==pc){for(const auto& watch:watches)if(watch.first==pc)watch.second(*this);r[0]=stub.second;pc=pr;skipped=true;break;}
            if(!skipped){where=pc;const bool last=ends&&m.r16(pc)==0x000b&&ends->count(pc);if(before)before(*this,pc);pc=step(pc);if(last)pc=kReturn;if(after)after(*this,pc);if(edges){const u32 k=m.r16(where)>>8;if(k==0x89||k==0x8b||k==0x8d||k==0x8f)edges->insert(u64(where)<<32|pc);}}
        }
        if(r[15]!=stack&&!ends)throw Fault("unbalanced stack");
        return r[0];
    }
private:
    Memory& m;std::bitset<65536> hooked;      // a quick test for "is there a stub or watch here?"
    static constexpr u32 kSz=1u<<20,kPr=1u<<19,kFr=1u<<21;
    float f(unsigned i)const{return as_float(fr[i]);}
    void setf(unsigned i,float v){fr[i]=as_bits(v);}
    double d(unsigned i)const{u64 v=(u64(fr[i&14])<<32)|fr[i|1];double x;std::memcpy(&x,&v,8);return x;}
    void setd(unsigned i,double x){u64 v;std::memcpy(&v,&x,8);fr[i&14]=u32(v>>32);fr[i|1]=u32(v);}
    void set_fpscr(u32 v){if((v^fpscr)&kFr)for(int i=0;i<16;++i)std::swap(fr[i],xf[i]);fpscr=v;}
    static u32 truncate(double v){if(v!=v)return 0x80000000u;if(v>=2147483648.0)return 0x7fffffffu;if(v<=-2147483648.0)return 0x80000000u;return u32(s32(v));}
    u32* pair(unsigned i){return (i&1)?&xf[i&14]:&fr[i&14];}
    void fload(unsigned n,u32 a){if(fpscr&kSz){u32*p=pair(n);p[0]=m.r32(a);p[1]=m.r32(a+4);}else fr[n]=m.r32(a);}
    void fstore(u32 a,unsigned n){if(fpscr&kSz){u32*p=pair(n);m.w32(a,p[0]);m.w32(a+4,p[1]);}else m.w32(a,fr[n]);}
    unsigned fsize()const{return fpscr&kSz?8:4;}

    u32 step(u32 pc){
        if(coverage)coverage->insert(pc);
        if(hooked[pc>>1&0xffff])for(const auto& watch:watches)if(watch.first==pc)watch.second(*this);
        const u32 w=m.r16(pc);const unsigned n=(w>>8)&15,k=(w>>4)&15,lo=w&15;const s32 i8=s8(w);const u32 u8v=w&0xff;
        const u32 next=pc+2;
        auto branch=[&](u32 target){delay(next);return target;};
        auto bad=[&]()->u32{throw Fault("unsupported instruction "+hex(w)+" at "+hex(pc));};
        switch(w>>12){
        case 0x0:
            switch(lo){
            case 2:if(k==1)r[n]=gbr;else if(k==0)r[n]=own_registers?own_registers(1,0):t;else if(k==2&&own_registers)r[n]=own_registers(8,0);else return bad();return next;
            case 3:
                switch(k){case 0:{const u32 to=pc+4+r[n];pr=pc+4;branch(to);if(on_call)on_call(pc,to);return to;}case 2:{const u32 to=pc+4+r[n];return branch(to);}
                case 8:return next;case 9:case 10:case 11:if(own_registers)own_registers(int(k)-4,r[n]);return next;case 12:m.w32(r[n],r[0]);return next;}return bad();
            case 4:m.w8(r[n]+r[0],r[k]);return next;case 5:m.w16(r[n]+r[0],r[k]);return next;case 6:m.w32(r[n]+r[0],r[k]);return next;
            case 7:macl=r[n]*r[k];return next;
            case 8:if(w==0x0008)t=false;else if(w==0x0018)t=true;else if(w==0x0028)mach=macl=0;else return bad();return next;
            case 9:if(w==0x0009)return next;if(w==0x0019){q=mflag=t=false;return next;}if(k==2){r[n]=t;return next;}return bad();
            case 10:switch(k){case 0:r[n]=mach;return next;case 1:r[n]=macl;return next;case 2:r[n]=pr;return next;case 5:r[n]=fpul;return next;case 6:r[n]=own_registers?own_registers(3,0):fpscr;return next;}return bad();
            case 11:if(w==0x000b){const u32 to=pr;return branch(to);}return bad();
            case 12:r[n]=s32(s8(m.r8(r[k]+r[0])));return next;case 13:r[n]=s32(s16(m.r16(r[k]+r[0])));return next;case 14:r[n]=m.r32(r[k]+r[0]);return next;
            case 15:{const s64 v=s64((u64(mach)<<32)|macl)+s64(s32(m.r32(r[n])))*s32(m.r32(r[k]));r[n]+=4;r[k]+=4;mach=u32(u64(v)>>32);macl=u32(v);return next;}
            }return bad();
        case 0x1:m.w32(r[n]+lo*4,r[k]);return next;
        case 0x2:
            switch(lo){
            case 0:m.w8(r[n],r[k]);return next;case 1:m.w16(r[n],r[k]);return next;case 2:m.w32(r[n],r[k]);return next;
            case 4:{const u32 v=r[k];r[n]-=1;m.w8(r[n],v);return next;}case 5:{const u32 v=r[k];r[n]-=2;m.w16(r[n],v);return next;}case 6:{const u32 v=r[k];r[n]-=4;m.w32(r[n],v);return next;}
            case 7:q=r[n]>>31;mflag=r[k]>>31;t=q!=mflag;return next;
            case 8:t=(r[n]&r[k])==0;return next;case 9:r[n]&=r[k];return next;case 10:r[n]^=r[k];return next;case 11:r[n]|=r[k];return next;
            case 12:{const u32 x=r[n]^r[k];t=!(x&0xff)||!(x&0xff00)||!(x&0xff0000)||!(x&0xff000000);return next;}
            case 13:r[n]=(r[n]>>16)|(r[k]<<16);return next;case 14:macl=u32(u16(r[n]))*u16(r[k]);return next;case 15:macl=u32(s32(s16(r[n]))*s16(r[k]));return next;
            }return bad();
        case 0x3:
            switch(lo){
            case 0:t=r[n]==r[k];return next;case 2:t=r[n]>=r[k];return next;case 3:t=s32(r[n])>=s32(r[k]);return next;
            case 4:{const bool old=q;q=r[n]>>31;r[n]=(r[n]<<1)|(t?1:0);const u32 before=r[n];bool c;
                if(!old){if(!mflag){r[n]-=r[k];c=r[n]>before;q=q?!c:c;}else{r[n]+=r[k];c=r[n]<before;q=q?c:!c;}}
                else{if(!mflag){r[n]+=r[k];c=r[n]<before;q=q?!c:c;}else{r[n]-=r[k];c=r[n]>before;q=q?c:!c;}}
                t=q==mflag;return next;}
            case 5:{const u64 v=u64(r[n])*r[k];mach=u32(v>>32);macl=u32(v);return next;}
            case 6:t=r[n]>r[k];return next;case 7:t=s32(r[n])>s32(r[k]);return next;case 8:r[n]-=r[k];return next;
            case 10:{const u32 a=r[n]-r[k],b=a-(t?1:0);t=r[n]<a||a<b;r[n]=b;return next;}
            case 11:{const s64 v=s64(s32(r[n]))-s32(r[k]);r[n]=u32(v);t=v!=s32(v);return next;}
            case 12:r[n]+=r[k];return next;
            case 13:{const s64 v=s64(s32(r[n]))*s32(r[k]);mach=u32(u64(v)>>32);macl=u32(v);return next;}
            case 14:{const u32 a=r[n]+r[k],b=a+(t?1:0);t=r[n]>a||a>b;r[n]=b;return next;}
            case 15:{const s64 v=s64(s32(r[n]))+s32(r[k]);r[n]=u32(v);t=v!=s32(v);return next;}
            }return bad();
        case 0x4:return group4(w,n,k,pc,next);
        case 0x5:r[n]=m.r32(r[k]+lo*4);return next;
        case 0x6:
            switch(lo){
            case 0:r[n]=s32(s8(m.r8(r[k])));return next;case 1:r[n]=s32(s16(m.r16(r[k])));return next;case 2:r[n]=m.r32(r[k]);return next;case 3:r[n]=r[k];return next;
            case 4:{const u32 v=s32(s8(m.r8(r[k])));r[k]+=1;r[n]=v;return next;}case 5:{const u32 v=s32(s16(m.r16(r[k])));r[k]+=2;r[n]=v;return next;}case 6:{const u32 v=m.r32(r[k]);r[k]+=4;r[n]=v;return next;}
            case 7:r[n]=~r[k];return next;case 8:r[n]=(r[k]&0xffff0000)|((r[k]&0xff)<<8)|((r[k]>>8)&0xff);return next;case 9:r[n]=(r[k]<<16)|(r[k]>>16);return next;
            case 10:{const u32 a=0-r[k],b=a-(t?1:0);t=0<a||a<b;r[n]=b;return next;}
            case 11:r[n]=0-r[k];return next;case 12:r[n]=u8(r[k]);return next;case 13:r[n]=u16(r[k]);return next;case 14:r[n]=s32(s8(r[k]));return next;case 15:r[n]=s32(s16(r[k]));return next;
            }return bad();
        case 0x7:r[n]+=i8;return next;
        case 0x8:
            switch(n){
            case 0:m.w8(r[k]+lo,r[0]);return next;case 1:m.w16(r[k]+lo*2,r[0]);return next;case 4:r[0]=s32(s8(m.r8(r[k]+lo)));return next;case 5:r[0]=s32(s16(m.r16(r[k]+lo*2)));return next;
            case 8:t=r[0]==u32(i8);return next;case 9:return t?pc+4+i8*2:next;case 11:return t?next:pc+4+i8*2;
            case 13:{const bool go=t;delay(next);return go?pc+4+i8*2:pc+4;}case 15:{const bool go=!t;delay(next);return go?pc+4+i8*2:pc+4;}
            }return bad();
        case 0x9:r[n]=s32(s16(m.r16(pc+4+u8v*2)));return next;
        case 0xa:{const s32 disp=s32(w<<20)>>19;return branch(pc+4+disp);}
        case 0xb:{const s32 disp=s32(w<<20)>>19;pr=pc+4;branch(0);if(on_call)on_call(pc,pc+4+disp);return pc+4+disp;}
        case 0xc:
            switch(n){
            case 0:m.w8(gbr+u8v,r[0]);return next;case 1:m.w16(gbr+u8v*2,r[0]);return next;case 2:m.w32(gbr+u8v*4,r[0]);return next;
            case 3:if(!own_registers)return bad();r[0]=own_registers(int(0x100+u8v),0);return next;            // trapa
            case 4:r[0]=s32(s8(m.r8(gbr+u8v)));return next;case 5:r[0]=s32(s16(m.r16(gbr+u8v*2)));return next;case 6:r[0]=m.r32(gbr+u8v*4);return next;
            case 7:r[0]=((pc+4)&~3u)+u8v*4;return next;case 8:t=(r[0]&u8v)==0;return next;case 9:r[0]&=u8v;return next;case 10:r[0]^=u8v;return next;case 11:r[0]|=u8v;return next;
            }return bad();
        case 0xd:r[n]=m.r32(((pc+4)&~3u)+u8v*4);return next;
        case 0xe:r[n]=i8;return next;
        default:return fpu(w,n,k,lo,next,pc);
        }
    }
    void delay(u32 pc){
        const u32 w=m.r16(pc);const unsigned top=w>>12;
        if(top==0xa||top==0xb||(top==0x8&&(((w>>8)&15)==9||((w>>8)&15)==11||((w>>8)&15)==13||((w>>8)&15)==15))||w==0x000b||(top==4&&((w&0xff)==0x0b||(w&0xff)==0x2b)))throw Fault("branch in delay slot "+hex(pc));
        ++steps;step(pc);
    }
    u32 group4(u32 w,unsigned n,unsigned k,u32 pc,u32 next){
        if((w&15)==12){const s32 s=s32(r[k]);if(s>=0)r[n]<<=(s&31);else if((s&31)==0)r[n]=u32(s32(r[n])>>31);else r[n]=u32(s32(r[n])>>((~s&31)+1));return next;}
        if((w&15)==13){const s32 s=s32(r[k]);if(s>=0)r[n]<<=(s&31);else if((s&31)==0)r[n]=0;else r[n]>>=((~s&31)+1);return next;}
        if((w&15)==15){const s32 v=s32(s16(m.r16(r[n])))*s16(m.r16(r[k]));r[n]+=2;r[k]+=2;const s64 a=s64((u64(mach)<<32)|macl)+v;mach=u32(u64(a)>>32);macl=u32(a);return next;}
        auto push=[&](u32 v){r[n]-=4;m.w32(r[n],v);};auto pop=[&]{const u32 v=m.r32(r[n]);r[n]+=4;return v;};
        switch(w&0xff){
        case 0x00:case 0x20:t=r[n]>>31;r[n]<<=1;return next;case 0x01:t=r[n]&1;r[n]>>=1;return next;case 0x21:t=r[n]&1;r[n]=u32(s32(r[n])>>1);return next;
        case 0x04:t=r[n]>>31;r[n]=(r[n]<<1)|(r[n]>>31);return next;case 0x05:t=r[n]&1;r[n]=(r[n]>>1)|(r[n]<<31);return next;
        case 0x24:{const u32 c=t;t=r[n]>>31;r[n]=(r[n]<<1)|c;return next;}case 0x25:{const u32 c=t;t=r[n]&1;r[n]=(r[n]>>1)|(c<<31);return next;}
        case 0x08:r[n]<<=2;return next;case 0x18:r[n]<<=8;return next;case 0x28:r[n]<<=16;return next;case 0x09:r[n]>>=2;return next;case 0x19:r[n]>>=8;return next;case 0x29:r[n]>>=16;return next;
        case 0x10:t=--r[n]==0;return next;case 0x11:t=s32(r[n])>=0;return next;case 0x15:t=s32(r[n])>0;return next;
        case 0x02:push(mach);return next;case 0x12:push(macl);return next;case 0x22:push(pr);return next;case 0x52:push(fpul);return next;case 0x62:push(fpscr);return next;case 0x13:push(gbr);return next;
        case 0x06:mach=pop();return next;case 0x16:macl=pop();return next;case 0x26:pr=pop();return next;case 0x56:fpul=pop();return next;case 0x66:set_fpscr(pop());return next;case 0x17:gbr=pop();return next;
        case 0x0a:mach=r[n];return next;case 0x1a:macl=r[n];return next;case 0x2a:pr=r[n];return next;case 0x5a:fpul=r[n];return next;case 0x6a:if(own_registers)own_registers(4,r[n]);else set_fpscr(r[n]);return next;case 0x1e:gbr=r[n];return next;
        case 0x0e:if(!own_registers)break;own_registers(2,r[n]);return next;
        case 0x0b:{const u32 to=r[n];pr=pc+4;delay(next);if(on_call)on_call(pc,to);return to;}case 0x2b:{const u32 to=r[n];delay(next);if(on_call)on_call(pc,to);return to;}
        case 0x1b:{const u32 v=m.r8(r[n]);t=v==0;m.w8(r[n],v|0x80);return next;}
        }
        throw Fault("unsupported instruction "+hex(w)+" at "+hex(pc));
    }
    u32 fpu(u32 w,unsigned n,unsigned k,unsigned lo,u32 next,u32 pc){
        const bool dbl=fpscr&kPr;
        switch(lo){
        case 0:if(dbl)setd(n,d(n)+d(k));else setf(n,f(n)+f(k));return next;case 1:if(dbl)setd(n,d(n)-d(k));else setf(n,f(n)-f(k));return next;
        case 2:if(dbl)setd(n,d(n)*d(k));else setf(n,f(n)*f(k));return next;case 3:if(dbl)setd(n,d(n)/d(k));else setf(n,f(n)/f(k));return next;
        case 4:t=dbl?d(n)==d(k):f(n)==f(k);return next;case 5:t=dbl?d(n)>d(k):f(n)>f(k);return next;
        case 6:fload(n,r[k]+r[0]);return next;case 7:fstore(r[n]+r[0],k);return next;case 8:fload(n,r[k]);return next;case 9:fload(n,r[k]);r[k]+=fsize();return next;
        case 10:fstore(r[n],k);return next;case 11:r[n]-=fsize();fstore(r[n],k);return next;
        case 12:if(fpscr&kSz){u32*a=pair(n),*b=pair(k);a[0]=b[0];a[1]=b[1];}else fr[n]=fr[k];return next;
        case 14:setf(n,std::fmaf(f(0),f(k),f(n)));return next;
        case 13:
            switch(k){
            case 0:fr[n]=fpul;return next;case 1:fpul=fr[n];return next;
            case 2:if(dbl)setd(n,double(s32(fpul)));else setf(n,float(s32(fpul)));return next;case 3:fpul=truncate(dbl?d(n):double(f(n)));return next;
            case 4:fr[n]^=0x80000000u;return next;case 5:fr[n]&=0x7fffffffu;return next;case 6:if(dbl)setd(n,std::sqrt(d(n)));else setf(n,std::sqrt(f(n)));return next;
            case 7:setf(n,float(1.0/std::sqrt(double(f(n)))));return next;case 8:fr[n]=0;return next;case 9:fr[n]=0x3f800000;return next;
            case 10:setd(n,double(as_float(fpul)));return next;case 11:fpul=as_bits(float(d(n)));return next;
            case 14:{const unsigned a=n&12,b=(n&3)*4;double s=0;for(int i=0;i<4;++i)s+=double(f(a+i))*f(b+i);setf(a+3,float(s));return next;}
            case 15:
                if(w==0xfbfd){set_fpscr(fpscr^kFr);return next;}if(w==0xf3fd){fpscr^=kSz;return next;}
                if((n&3)==1){const unsigned a=n&12;float in[4],out[4];for(int i=0;i<4;++i)in[i]=f(a+i);
                    for(int i=0;i<4;++i){double s=0;for(int j=0;j<4;++j)s+=double(as_float(xf[j*4+i]))*in[j];out[i]=float(s);}for(int i=0;i<4;++i)setf(a+i,out[i]);return next;}
                if((n&1)==0){const double a=double(u16(fpul))*(6.283185307179586/65536.0);setf(n,float(std::sin(a)));setf(n+1,float(std::cos(a)));return next;}
            }
        }
        throw Fault("unsupported instruction "+hex(w)+" at "+hex(pc));
    }
};
// For a small program (not included): the addresses of all original instructions that ran.
inline void list_covered(const std::unordered_set<u32>& covered){
    const char* name=std::getenv("COVERED");if(!name)return;
    if(std::FILE* f=std::fopen(name,"w")){for(u32 pc:covered)std::fprintf(f,"%08X\n",pc);std::fclose(f);}
}
}   // namespace sh4
