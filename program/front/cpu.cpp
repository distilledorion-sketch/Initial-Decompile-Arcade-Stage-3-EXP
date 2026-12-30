// Runs the translated programs. The board library decodes and keeps track of the pieces of code in memory as before (when a page changes, its pieces are dropped); what is run for each piece is the
// C++ made ahead of time by translate.cpp, looked up by address, mode and the exact instructions. A piece nobody translated is done step by step from ops.h and written to the log.
#include "types.h"
#include "hw/sh4/sh4_if.h"
#include "hw/sh4/sh4_mem.h"
#include "hw/sh4/sh4_core.h"
#include "hw/sh4/sh4_interrupts.h"
#include "hw/sh4/sh4_opcode_list.h"
#include "hw/sh4/sh4_sched.h"
#include "hw/sh4/sh4_rom.h"
#include "hw/sh4/modules/mmu.h"
#include "hw/sh4/dyna/blockmanager.h"
#include "hw/sh4/dyna/ngen.h"
#include "hw/pvr/pvr_mem.h"
#include "hw/aica/aica_if.h"
#include "hw/mem/addrspace.h"
#include <xxhash.h>
#include <windows.h>
#ifndef _WIN32
#include <dlfcn.h>
#define GetProcAddress(h,n) dlsym(h,n)
#endif
#include <unordered_map>
#include <map>
#include <algorithm>
#include <deque>
#include <filesystem>
#include "cpu.h"
#include "cfg/option.h"
#include "hw/flashrom/nvmem.h"
#include "hw/naomi/naomi_cart.h"
extern float idasWide;
void idasPhoto(u32 address);
int idasView,idasFov=100;bool idasWideView; // the menu's View Distance; a picture wider than 4:3
u64 idasMeaning(const RuntimeBlockInfo*b);
extern bool(*idasHookAt)(u32);extern void(*idasHookSet)(u32,u32,void(*)(void*));extern void(*idasHookRun)(void*);void*idasEnter(); // rec_x64.cpp
bool idasOwnStart;u8 read_naomi_eeprom(u32);
namespace run{
#include "ops.h"
Board B;
static_assert(sizeof(Cpu)<=sizeof(Sh4Context)&&offsetof(Cpu,xf)==offsetof(Sh4Context,xf)&&offsetof(Cpu,fr)==offsetof(Sh4Context,fr)&&offsetof(Cpu,r)==offsetof(Sh4Context,r)&&offsetof(Cpu,macl)==offsetof(Sh4Context,mac)&&offsetof(Cpu,rb)==offsetof(Sh4Context,r_bank)&&offsetof(Cpu,gbr)==offsetof(Sh4Context,gbr)
  &&offsetof(Cpu,pr)==offsetof(Sh4Context,pr)&&offsetof(Cpu,pc)==offsetof(Sh4Context,pc)&&offsetof(Cpu,jdyn)==offsetof(Sh4Context,jdyn)&&offsetof(Cpu,sr)==offsetof(Sh4Context,sr.status)&&offsetof(Cpu,T)==offsetof(Sh4Context,sr.T)&&offsetof(Cpu,fpscr)==offsetof(Sh4Context,fpscr)
  &&offsetof(Cpu,oldFpscr)==offsetof(Sh4Context,old_fpscr)&&offsetof(Cpu,running)==offsetof(Sh4Context,CpuRunning)&&offsetof(Cpu,temp)==offsetof(Sh4Context,temp_reg)&&offsetof(Cpu,cycles)==offsetof(Sh4Context,cycle_counter)&&offsetof(Cpu,doSq)==offsetof(Sh4Context,doSqWrite));
struct Piece{void(*run)(Cpu&);u32 at,size;const u8*memory;const u8*was;RuntimeBlockInfo*info;std::string kept;};   // was: the instructions it stands for, looked at each time when its page is not guarded
static std::unordered_multimap<u64,const Block*>known;static std::deque<Piece>pieces;static std::unordered_map<u64,u64>missing;static u64 found,stepsRun;static u32 firstMissing;static std::string about;
static u64 key(u32 at,u32 mode){return(u64)at<<2|mode;}

#include "view.h"

static void byStep(Cpu&c,RuntimeBlockInfo&b){
  stepsRun++;c.cycles-=b.guest_cycles;auto&x=*(Sh4Context*)&c;
  for(auto&o:b.oplist){
    u32*d=o.rd.is_reg()?o.rd.reg_ptr(x):nullptr,*d2=o.rd2.is_reg()?o.rd2.reg_ptr(x):nullptr;auto get=[&](const shil_param&p)->u32{return p.is_imm()?p._imm:p.is_reg()?*p.reg_ptr(x):0;};u32 p=get(o.rs1),q=get(o.rs2),s=get(o.rs3);
    auto two=[&](u64 v){*d=(u32)v;*d2=(u32)(v>>32);};
    switch(o.op){
      case shop_mov32:*d=p;break;case shop_mov64:set64(*d,get64(*o.rs1.reg_ptr(x)));break;case shop_jdyn:case shop_jcond:*d=p+(o.rs2.is_imm()?q:0);break;case shop_ifb:if(o.rs1._imm)c.pc=q;B.other(&c,s);break;
      case shop_readm:{u32 a=p+s;if(o.size==1)*d=rd8(a);else if(o.size==2)*d=rd16(a);else if(o.size==4)*d=rd32(a);else set64(*d,rd64(a));break;}
      case shop_writem:{u32 a=p+s;if(o.size==1)wr8(c,a,q);else if(o.size==2)wr16(c,a,q);else if(o.size==4)wr32(c,a,q);else wr64(c,a,get64(*o.rs2.reg_ptr(x)));break;}
      case shop_sync_sr:B.srChanged();break;case shop_sync_fpscr:B.fpscrChanged(&c);break;
      case shop_and:*d=p&q;break;case shop_or:*d=p|q;break;case shop_xor:*d=p^q;break;case shop_not:*d=~p;break;case shop_add:*d=p+q;break;case shop_sub:*d=p-q;break;case shop_neg:*d=0-p;break;case shop_shl:*d=p<<(q&31);break;case shop_shr:*d=p>>(q&31);break;case shop_sar:*d=(u32)((s32)p>>(q&31));break;
      case shop_ror:*d=ror(p,q);break;case shop_swaplb:*d=swaplb(p);break;case shop_shld:*d=shld(p,q);break;case shop_shad:*d=shad(p,q);break;case shop_adc:two(adc(p,q,s));break;case shop_sbc:two(sbc(p,q,s));break;case shop_negc:two(negc(p,q));break;case shop_rocl:two(rocl(p,q));break;case shop_rocr:two(rocr(p,q));break;
      case shop_mul_u64:two(mul_u64(p,q));break;case shop_mul_s64:two(mul_s64(p,q));break;case shop_div32u:two(div32u(p,q,s));break;case shop_div32s:two(div32s(p,q,s));break;case shop_div32p2:*d=div32p2(p,q,s);break;case shop_div1:two(div1(c,p,q,s));break;case shop_ext_s8:*d=(u32)(s32)(s8)p;break;case shop_ext_s16:*d=(u32)(s32)(s16)p;break;
      case shop_mul_u16:*d=(u32)(u16)p*(u16)q;break;case shop_mul_s16:*d=(u32)((s32)(s16)p*(s16)q);break;case shop_mul_i32:*d=p*q;break;case shop_test:*d=(p&q)==0;break;case shop_seteq:*d=p==q;break;case shop_setge:*d=(s32)p>=(s32)q;break;case shop_setgt:*d=(s32)p>(s32)q;break;case shop_setae:*d=p>=q;break;case shop_setab:*d=p>q;break;
      case shop_setpeq:*d=setpeq(p,q);break;case shop_xtrct:*d=p>>16|q<<16;break;case shop_pref:if(p>>26==0x38)c.doSq(p,&c);break;case shop_fadd:*d=fadd(p,q);break;case shop_fsub:*d=fsub(p,q);break;case shop_fmul:*d=fmul(p,q);break;case shop_fdiv:*d=fdiv(p,q);break;case shop_fabs:*d=p&0x7fffffff;break;case shop_fneg:*d=p^0x80000000u;break;
      case shop_fsqrt:*d=fsqrt(p);break;case shop_fsrra:*d=fsrra(p);break;case shop_fmac:*d=fmac(p,q,s);break;case shop_fseteq:*d=fseteq(p,q);break;case shop_fsetgt:*d=fsetgt(p,q);break;case shop_cvt_f2i_t:*d=f2i(p);break;case shop_cvt_i2f_n:case shop_cvt_i2f_z:*d=i2f(p);break;
      case shop_fipr:*d=fipr(o.rs1.reg_ptr(x),o.rs2.reg_ptr(x));break;case shop_ftrv:ftrv(d,o.rs1.reg_ptr(x),o.rs2.reg_ptr(x));break;case shop_fsca:fsca(d,p);break;case shop_frswap:frswap(c);break;case shop_illegal:B.illegal(p,q);break;
      default:die("step without meaning");}}
  switch(b.BlockType){
    case BET_StaticJump:case BET_StaticCall:c.pc=b.BranchBlock;break;case BET_Cond_0:case BET_Cond_1:c.pc=(b.has_jcond?c.jdyn:c.T)==(u32)(b.BlockType&1)?b.BranchBlock:b.NextBlock;break;
    case BET_DynamicIntr:c.pc=c.jdyn;B.interrupts();break;case BET_StaticIntr:c.pc=b.NextBlock;B.interrupts();break;default:c.pc=c.jdyn;}
}

static void board(){
    B={addrspace::ram_base,addrspace::read8,addrspace::read16,addrspace::read32,addrspace::read64,addrspace::write8,addrspace::write16,addrspace::write32,addrspace::write64,
      [](Cpu*c,u32 op){OpPtr[op]((Sh4Context*)c,op);},[]{UpdateSR();},[](Cpu*c){Sh4Context::UpdateFPSCR((Sh4Context*)c);},[]{UpdateINTC();},[](u32 a,u32 slot){if(slot==1)Do_Exception(a-2,Sh4Ex_SlotIllegalInstr);else Do_Exception(a,Sh4Ex_IllegalInstr);},(const u32(*)[2])sin_table};}

static __forceinline bool same(const u8*a,const u8*b,u32 n){for(;n>=8;n-=8,a+=8,b+=8)if(*(const u64*)a!=*(const u64*)b)return false;for(;n;n-=2,a+=2,b+=2)if(*(const u16*)a!=*(const u16*)b)return false;return true;}
struct Processor:Sh4Dynarec{
  Sh4Context*ctx=nullptr;Piece none{};std::vector<Piece*>freed;
  void init(Sh4Context&c,Sh4CodeBuffer&)override{ctx=&c;board();
    for(auto h:libraries){auto f=(const Block*const*(*)(const Board*))GetProcAddress(h,"translated");if(known.size()&&!fresh)f(&B);else for(auto p=f(&B);*p;p++)for(auto b=*p;b->run;b++)known.emplace(key(b->at,b->mode),b);}fresh=false;
    ngen_FailedToFindBlock=(void(*)())&none;none.at=~0u;}
  std::vector<HMODULE>libraries;bool fresh=true;
  void compile(RuntimeBlockInfo*b,bool check,bool)override{
    const u8*m=GetMemPtr(b->addr,b->sh4_code_size);u64 h=idasMeaning(b);u32 mode=b->fpu_cfg.full>>19&3;const Block*k=nullptr;auto r=known.equal_range(key(b->vaddr,mode));
    for(auto i=r.first;i!=r.second;++i)if(i->second->meaning==h){k=i->second;break;}
    pieces.emplace_back();Piece&p=pieces.back();p.at=b->vaddr;p.size=b->sh4_code_size;p.memory=m;p.info=b;
    if(check&&m){p.kept.assign((const char*)m,p.size);p.was=(const u8*)p.kept.data();}
    if(int w=own::kind(b->vaddr)){hooks[key(b->vaddr,mode)]={w,nullptr};p.run=hooked;}else if(k){p.run=k->run;found++;if(int w=hookKind(b->vaddr)){hooks[key(b->vaddr,mode)]={w,k->run};p.run=hooked;}}else{if(missing.empty())firstMissing=b->vaddr;if(!missing[key(b->vaddr,mode)]++){char t[120];sprintf(t,"\nNEAR %08x known %d guarded %d size %u cycles %u type %d next %08x branch %08x: ",b->vaddr,(int)std::distance(r.first,r.second),b->read_only,b->sh4_code_size,b->guest_cycles,b->BlockType,b->NextBlock,b->BranchBlock);about+=t;for(auto&o:b->oplist)about+=o.dissasm()+"; ";}}
    b->code=(DynarecCodeEntryPtr)&p;b->host_code_size=sizeof(Piece);}
  __forceinline void step(Cpu&c){
        Piece*p=(Piece*)(mmu_enabled()?bm_GetCodeByVAddr(c.pc):(DynarecCodeEntryPtr)p_sh4rcb->fpcb[c.pc>>1&FPCB_MASK]);
        if(p->at!=c.pc){if(p!=&none&&((p->at^c.pc)&0x1fffffff))bm_DiscardBlock(p->info);if(p==&none||((p->at^c.pc)&0x1fffffff))p=(Piece*)rdv_FailedToFindBlock(c.pc);}
        if(p->was&&!same(p->was,p->memory,p->size))p=(Piece*)rdv_BlockCheckFail(p->info->addr);
        if(p->run)p->run(c);else byStep(c,*p->info);}
  void mainloop(void*)override{
    Cpu&c=*(Cpu*)ctx;
    while(ctx->CpuRunning){
      do step(c);while(c.cycles>0);
      c.cycles+=SH4_TIMESLICE;UpdateSystem_INTC();}}
  void handleException(host_context_t&)override{}
  bool rewrite(host_context_t&,void*)override{return false;}
  void canonStart(const shil_opcode*)override{}void canonParam(const shil_opcode*,const shil_param*,CanonicalParamType)override{}void canonCall(const shil_opcode*,void*)override{}void canonFinish(const shil_opcode*)override{}
};
static Processor*mine;
// The board library's own processor, which translates while the game runs (nothing translated ahead of time is needed). The watched routines work the same
static void runPiece(void*code){static struct Go{u8*mem;Go(){mem=(u8*)VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE);
#ifdef _WIN32
  u8 c[]={0x48,0x89,0xc8,
#else
  u8 c[]={0x48,0x89,0xf8,
#endif
  0x49,0xba,0,0,0,0,0,0,0,0,0x41,0xff,0xe2};void*e=idasEnter();memcpy(c+5,&e,8);memcpy(mem,c,sizeof c);}}go;((void(*)(void*))go.mem)(code);} // mov rax,rcx; jmp idasEnter
static void step(Cpu&c){if(mine)mine->step(c);else runPiece((void*)bm_GetCodeByVAddr(c.pc));}
}
void useProcessor(const std::string&kind,const std::string&game,const std::string&folder){
  for(auto&g:run::games)if(game==g.name)run::game=&g;
  if(kind=="jit"){idasHookAt=[](u32 a){return run::hookKind(a)!=0;};idasHookSet=[](u32 a,u32 mode,void(*piece)(void*)){run::board();run::hooks[run::key(a,mode)]={run::hookKind(a),(void(*)(run::Cpu&))piece};};idasHookRun=[](void*c){run::hooked(*(run::Cpu*)c);};return;}
  run::mine=new run::Processor;
  if(kind!="steps")for(auto n:{std::string("bios"),game})
#ifdef _WIN32
    if(auto h=LoadLibraryA((folder+"/"+n+".dll").c_str()))
#else
    if(auto h=dlopen((folder+"/"+n+".so").c_str(),RTLD_NOW))
#endif
      run::mine->libraries.push_back(h);
  sh4Dynarec=run::mine;}
void machineParts(FILE*f){ // tests: where two runs differ
  auto&c=p_sh4rcb->cntx;fprintf(f,"PARTS registers %016llx %016llx %016llx ram",XXH3_64bits(&c,offsetof(Sh4Context,jdyn)),XXH3_64bits(&c.sr,sizeof c.sr),XXH3_64bits(&c.cycle_counter,4));
  for(u32 i=0;i<RAM_SIZE;i+=RAM_SIZE/16)fprintf(f," %08x",(u32)XXH3_64bits(&mem_b[i],RAM_SIZE/16));fprintf(f," picture %016llx sound %016llx\n",XXH3_64bits(&vram[0],VRAM_SIZE),XXH3_64bits(&aica::aica_ram[0],ARAM_SIZE));}
void machineDump(const char*file){if(FILE*o=fopen(file,"wb")){{char c[1024]{};memcpy(c,&p_sh4rcb->cntx,std::min(sizeof c,sizeof p_sh4rcb->cntx));fwrite(c,1,1024,o);}fwrite(&mem_b[0],1,RAM_SIZE,o);fclose(o);}} // tests: IDAS_DUMP=step:file
void idasFillStart(u8*rom){run::own::fill(rom);}
unsigned long long machineState(){
  XXH3_state_t*s=XXH3_createState();XXH3_64bits_reset(s);auto&c=p_sh4rcb->cntx;XXH3_64bits_update(s,&c,offsetof(Sh4Context,jdyn));XXH3_64bits_update(s,&c.sr,sizeof c.sr);XXH3_64bits_update(s,&c.cycle_counter,4);
  XXH3_64bits_update(s,&mem_b[0],RAM_SIZE);XXH3_64bits_update(s,&vram[0],VRAM_SIZE);XXH3_64bits_update(s,&aica::aica_ram[0],ARAM_SIZE);auto h=XXH3_64bits_digest(s);XXH3_freeState(s);return h;}
void processorReport(FILE*f){if(!f||!run::mine)return;fprintf(f,"PROCESSOR %zu translated pieces known, %llu taken, %zu places not translated, done step by step %llu times\n",run::known.size(),run::found,run::missing.size(),run::stepsRun);if(run::extraPieces)fprintf(f,"VIEW %llu further pieces drawn, waited for the board %llu times\n",run::extraPieces,run::longRuns);fputs(run::about.c_str(),f);fputs("\n",f);for(auto&m:run::missing)fprintf(f,"MISSING %08x %x\n",(unsigned)(m.first>>2),(unsigned)(m.first&3));}
