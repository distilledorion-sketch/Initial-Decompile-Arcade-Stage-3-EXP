// What each step of a translated SH-4 program does. The translated files and the fallback in cpu.cpp both use exactly this.
#pragma once
#include <stdint.h>
#include <string.h>
#include <immintrin.h>
typedef uint8_t u8;typedef uint16_t u16;typedef uint32_t u32;typedef uint64_t u64;typedef int8_t s8;typedef int16_t s16;typedef int32_t s32;typedef int64_t s64;
#define IN static __forceinline
// The processor's registers. Same layout as the board library's (checked in cpu.cpp). Floating point registers are held as their bits.
struct alignas(64) Cpu{
  u32 sq[16];u32 xf[16];u32 fr[16];u32 r[16];u32 macl,mach;u32 rb[8];u32 gbr,ssr,spc,sgr,dbr,vbr,pr,fpul,pc,jdyn,sr,T,fpscr,oldSr,oldFpscr,running;s32 schedNext;u32 interruptPending,temp;s32 cycles;void(*doSq)(u32,Cpu*);
};
struct Board{                                   // what the translated program needs from the board
  u8*ram;                                       // address 0 of the 512 MB map; only area 3 (work memory) is used directly
  u8(*read8)(u32);u16(*read16)(u32);u32(*read32)(u32);u64(*read64)(u32);
  void(*write8)(u32,u8);void(*write16)(u32,u16);void(*write32)(u32,u32);void(*write64)(u32,u64);
  void(*other)(Cpu*,u32 op);                    // rare instructions, done by the board library
  void(*srChanged)();void(*fpscrChanged)(Cpu*);void(*interrupts)();void(*illegal)(u32,u32);const u32(*sines)[2];
};
extern Board B;
struct Block{u32 at,mode;u64 meaning;void(*run)(Cpu&);};     // meaning: one number for all steps, the time and where it goes on

IN bool work(u32 a){return(a&0x1c000000)==0x0c000000;}
IN u8*mem(u32 a){return B.ram+(a&0x1fffffff);}
IN u32 rd8(u32 a){return(u32)(s32)(s8)(work(a)?*mem(a):B.read8(a));}
IN u32 rd16(u32 a){return(u32)(s32)(s16)(work(a)?*(u16*)mem(a):B.read16(a));}
IN u32 rd32(u32 a){return work(a)?*(u32*)mem(a):B.read32(a);}
IN u64 rd64(u32 a){return work(a)?*(u64*)mem(a):B.read64(a);}
IN void wr8(Cpu&,u32 a,u32 v){if(work(a))*mem(a)=(u8)v;else B.write8(a,(u8)v);}
IN void wr16(Cpu&,u32 a,u32 v){if(work(a))*(u16*)mem(a)=(u16)v;else B.write16(a,(u16)v);}
IN void wr32(Cpu&c,u32 a,u32 v){if(work(a))*(u32*)mem(a)=v;else if(a>>26==0x38)*(u32*)((u8*)c.sq+(a&0x3f))=v;else B.write32(a,v);}
IN void wr64(Cpu&c,u32 a,u64 v){if(work(a))*(u64*)mem(a)=v;else if(a>>26==0x38)*(u64*)((u8*)c.sq+(a&0x3f))=v;else B.write64(a,v);}
IN u64 get64(const u32&x){return *(const u64*)&x;}
IN void set64(u32&x,u64 v){*(u64*)&x=v;}

IN __m128 F(u32 b){return _mm_castsi128_ps(_mm_cvtsi32_si128((int)b));}
IN u32 U(__m128 f){return(u32)_mm_cvtsi128_si32(_mm_castps_si128(f));}
IN u32 fadd(u32 a,u32 b){return U(_mm_add_ss(F(a),F(b)));}
IN u32 fsub(u32 a,u32 b){return U(_mm_sub_ss(F(a),F(b)));}
IN u32 fmul(u32 a,u32 b){return U(_mm_mul_ss(F(a),F(b)));}
IN u32 fdiv(u32 a,u32 b){return U(_mm_div_ss(F(a),F(b)));}
IN u32 fsqrt(u32 a){__m128 f=F(a);return U(_mm_sqrt_ss(f));}
IN u32 fsrra(u32 a){__m128 f=F(a);return U(_mm_div_ss(F(0x3f800000),_mm_sqrt_ss(f)));}
IN u32 fmac(u32 add,u32 a,u32 b){return U(_mm_fmadd_ss(F(a),F(b),F(add)));}
IN u32 fsetgt(u32 a,u32 b){return _mm_comigt_ss(F(a),F(b));}
IN u32 fseteq(u32 a,u32 b){float x,y;memcpy(&x,&a,4);memcpy(&y,&b,4);return x==y;}
IN u32 i2f(u32 a){return U(_mm_cvtsi32_ss(_mm_setzero_ps(),(int)a));}
IN u32 f2i(u32 a){s32 r=_mm_cvttss_si32(F(a));if(r>(s32)0x7fffff80)return 0x7fffffff;if((u32)r!=0x80000000u)return(u32)r;float x;memcpy(&x,&a,4);return!(x>=0)?0x80000000u:0x7fffffffu;}   // too big, too small, no number
IN float inner(const u32*a,const float*b,int step){float f[4];memcpy(f,a,16);double d=(double)f[0]*b[0]+(double)f[1]*b[step]+(double)f[2]*b[2*step]+(double)f[3]*b[3*step];return(float)d;}
IN u32 fipr(const u32*a,const u32*b){float r=inner(a,(const float*)b,1);u32 u;memcpy(&u,&r,4);return u;}
IN void ftrv(u32*d,const u32*v,const u32*m){float f[4];for(int i=0;i<4;i++)f[i]=inner(v,(const float*)m+i,4);memcpy(d,f,16);}
IN void fsca(u32*d,u32 a){d[0]=B.sines[a&0xffff][0];d[1]=B.sines[a&0xffff][1];}
IN void frswap(Cpu&c){for(int i=0;i<16;i++){u32 t=c.fr[i];c.fr[i]=c.xf[i];c.xf[i]=t;}}

IN u32 ror(u32 a,u32 n){n&=31;return n?a>>n|a<<(32-n):a;}
IN u32 swaplb(u32 a){return(a&0xffff0000)|(a&0xff)<<8|(a>>8&0xff);}
IN u32 shld(u32 a,u32 n){return!(n>>31)?a<<(n&31):n&31?a>>((0-n)&31):0;}
IN u32 shad(u32 a,u32 n){return!(n>>31)?a<<(n&31):(u32)(n&31?(s32)a>>((0-n)&31):(s32)a>>31);}
IN u32 setpeq(u32 a,u32 b){u32 t=a^b;return!((t&0xff000000)&&(t&0xff0000)&&(t&0xff00)&&(t&0xff));}
IN u64 pair(u32 lo,u32 hi){return lo|(u64)hi<<32;}
IN u64 adc(u32 a,u32 b,u32 t){return(u64)a+b+(t!=0);}
IN u64 sbc(u32 a,u32 b,u32 t){u64 r=(u64)a-b-t;return pair((u32)r,(u32)(r>>32)&1);}
IN u64 negc(u32 a,u32 t){u64 r=0-(u64)a-t;return pair((u32)r,(u32)(r>>63));}
IN u64 rocl(u32 a,u32 t){return pair(a<<1|(t!=0),a>>31);}
IN u64 rocr(u32 a,u32 t){return pair(a>>1|(u32)(t!=0)<<31,a&1);}
IN u64 mul_u64(u32 a,u32 b){return(u64)a*b;}
IN u64 mul_s64(u32 a,u32 b){return(u64)((s64)(s32)a*(s32)b);}
IN u64 div32u(u32 lo,u32 d,u32 hi){u64 n=pair(lo,hi);return d?pair((u32)(n/d),(u32)(n%d)):pair(0,(u32)n);}
IN u64 div32s(u32 lo,u32 d_,u32 hi_){s32 d=(s32)d_,hi=(s32)hi_;s64 n=(s64)pair(lo,hi_);if(n<0)n++;s32 q=(s32)(d?n/d:0),m=(s32)(n-(s64)(s32)((u32)q*(u32)d));if((hi^d)<0)q=(s32)((u32)q-1);else if(hi<0)m=(s32)((u32)m-1);return pair((u32)q,(u32)m);}
IN u32 div32p2(u32 a,u32 b,u32 t){if(!(t>>31)){if(!(t&1))a-=b;}else{if((s32)b>0)a--;if(t&1)a+=b;}return a;}
IN u64 div1(Cpu&c,u32 a,u32 b,u32 t){u32 q=c.sr>>8&1,m=c.sr>>9&1;bool plus=q^m;q=a>>31;a=a<<1|t;u32 was=a;a+=plus?b:0-b;q^=m^(u32)(plus?a<was:a>was);c.sr=(c.sr&~0x100u)|q<<8;return pair(a,!(q^m));}
