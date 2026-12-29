// Translates Sega's programs to C++ ahead of time.  IDAS_PC GAME --translate LIST OUT
// LIST has one line for each program: name, file ("rom" = the BIOS chip as loaded, "-" = memory as it is), address, first and last code address, files with addresses to start from
#include "types.h"
#include "hw/sh4/sh4_if.h"
#include "hw/sh4/sh4_mem.h"
#include "hw/sh4/sh4_opcode_list.h"
#include "hw/sh4/dyna/blockmanager.h"
#include "hw/sh4/dyna/shil.h"
#include <xxhash.h>
#include <set>
#include <map>
#include <deque>
#include <fstream>
#include <sstream>
#include <iterator>
#include <filesystem>
#include "translate.h"
bool idasDecode(RuntimeBlockInfo*b,u32 pc,u32 mode,bool guarded);u64 idasMeaning(const RuntimeBlockInfo*b);
static std::string hex(u32 v){char t[16];sprintf(t,"0x%xu",v);return t;}
static std::string reg(u32 r){
  char t[24];auto n=[&](const char*a,u32 i){sprintf(t,"c.%s[%u]",a,i);return std::string(t);};
  if(r<=reg_r15)return n("r",r);if(r>=reg_fr_0&&r<=reg_fr_15)return n("fr",r-reg_fr_0);if(r>=reg_xf_0&&r<=reg_xf_15)return n("xf",r-reg_xf_0);if(r>=reg_r0_Bank&&r<=reg_r7_Bank)return n("rb",r-reg_r0_Bank);
  switch(r){case reg_gbr:return"c.gbr";case reg_ssr:return"c.ssr";case reg_spc:return"c.spc";case reg_sgr:return"c.sgr";case reg_dbr:return"c.dbr";case reg_vbr:return"c.vbr";case reg_mach:return"c.mach";case reg_macl:return"c.macl";case reg_pr:return"c.pr";
    case reg_fpul:return"c.fpul";case reg_nextpc:return"c.pc";case reg_sr_status:return"c.sr";case reg_sr_T:return"c.T";case reg_old_fpscr:return"c.oldFpscr";case reg_fpscr:return"c.fpscr";case reg_pc_dyn:return"c.jdyn";case reg_temp:return"c.temp";}
  return"";}
static std::string v(const shil_param&p){return p.is_imm()?hex(p._imm):reg(p._reg);}
// One step as C++. Empty: not known.
static std::string step(const shil_opcode&o){
  std::string d=o.rd.is_reg()?reg(o.rd._reg):"",d2=o.rd2.is_reg()?reg(o.rd2._reg):"",a=o.rs1.is_null()?"":v(o.rs1),b=o.rs2.is_null()?"":v(o.rs2),e=o.rs3.is_null()?"":v(o.rs3);
  auto bin=[&](const char*x){return d+"="+a+x+b+";";};auto fn=[&](const char*f){return d+"="+f+"("+a+(b.empty()?"":","+b)+(e.empty()?"":","+e)+");";};
  auto two=[&](const char*f){return"{u64 x="+std::string(f)+"("+a+(b.empty()?"":","+b)+(e.empty()?"":","+e)+");"+d+"=(u32)x;"+d2+"=(u32)(x>>32);}";};auto cmp=[&](const char*x){return d+"=(s32)"+a+x+"(s32)"+b+";";};
  std::string at=e.empty()?a:a+"+"+e;
  switch(o.op){
    case shop_mov32:return d+"="+a+";";case shop_mov64:return"set64("+d+",get64("+a+"));";
    case shop_jdyn:case shop_jcond:return d+"="+a+(o.rs2.is_imm()?"+"+b:"")+";";
    case shop_ifb:return(o.rs1._imm?"c.pc="+b+";":"")+std::string("B.other(&c,")+e+");";
    case shop_readm:return o.size==8?"set64("+d+",rd64("+at+"));":d+"=rd"+std::to_string(o.size*8)+"("+at+");";
    case shop_writem:return"wr"+std::to_string(o.size*8)+"(c,"+at+","+(o.size==8?"get64("+b+")":b)+");";
    case shop_sync_sr:return"B.srChanged();";case shop_sync_fpscr:return"B.fpscrChanged(&c);";
    case shop_and:return bin("&");case shop_or:return bin("|");case shop_xor:return bin("^");case shop_add:return bin("+");case shop_sub:return bin("-");case shop_not:return d+"=~"+a+";";case shop_neg:return d+"=0u-"+a+";";
    case shop_shl:return d+"="+a+"<<"+std::to_string(o.rs2._imm&31)+";";case shop_shr:return d+"="+a+">>"+std::to_string(o.rs2._imm&31)+";";case shop_sar:return d+"=(u32)((s32)"+a+">>"+std::to_string(o.rs2._imm&31)+");";
    case shop_ror:return fn("ror");case shop_swaplb:return fn("swaplb");case shop_shld:return fn("shld");case shop_shad:return fn("shad");
    case shop_adc:return two("adc");case shop_sbc:return two("sbc");case shop_negc:return two("negc");case shop_rocl:return two("rocl");case shop_rocr:return two("rocr");case shop_mul_u64:return two("mul_u64");case shop_mul_s64:return two("mul_s64");
    case shop_div32u:return two("div32u");case shop_div32s:return two("div32s");case shop_div32p2:return fn("div32p2");case shop_div1:return"{u64 x=div1(c,"+a+","+b+","+e+");"+d+"=(u32)x;"+d2+"=(u32)(x>>32);}";
    case shop_ext_s8:return d+"=(u32)(s32)(s8)"+a+";";case shop_ext_s16:return d+"=(u32)(s32)(s16)"+a+";";
    case shop_mul_u16:return d+"=(u32)(u16)"+a+"*(u16)"+b+";";case shop_mul_s16:return d+"=(u32)((s32)(s16)"+a+"*(s16)"+b+");";case shop_mul_i32:return bin("*");
    case shop_test:return d+"=("+a+"&"+b+")==0;";case shop_seteq:return d+"="+a+"=="+b+";";case shop_setge:return cmp(">=");case shop_setgt:return cmp(">");case shop_setae:return d+"="+a+">="+b+";";case shop_setab:return d+"="+a+">"+b+";";case shop_setpeq:return fn("setpeq");
    case shop_xtrct:return d+"="+a+">>16|"+b+"<<16;";
    case shop_pref:return"if("+a+">>26==0x38)c.doSq("+a+",&c);";
    case shop_fadd:return fn("fadd");case shop_fsub:return fn("fsub");case shop_fmul:return fn("fmul");case shop_fdiv:return fn("fdiv");case shop_fabs:return d+"="+a+"&0x7fffffffu;";case shop_fneg:return d+"="+a+"^0x80000000u;";
    case shop_fsqrt:return fn("fsqrt");case shop_fsrra:return fn("fsrra");case shop_fmac:return fn("fmac");case shop_fseteq:return fn("fseteq");case shop_fsetgt:return fn("fsetgt");case shop_cvt_f2i_t:return fn("f2i");case shop_cvt_i2f_n:case shop_cvt_i2f_z:return fn("i2f");
    case shop_fipr:return d+"=fipr(&"+a+",&"+b+");";case shop_ftrv:return"ftrv(&"+d+",&"+a+",&"+b+");";case shop_fsca:return"fsca(&"+d+","+a+");";case shop_frswap:return"frswap(c);";
    case shop_illegal:return"B.illegal("+a+","+b+");";
  }
  return"";}
static std::string ending(const RuntimeBlockInfo&b){
  switch(b.BlockType){
    case BET_StaticJump:case BET_StaticCall:return"c.pc="+hex(b.BranchBlock)+";";
    case BET_Cond_0:case BET_Cond_1:return std::string("c.pc=")+(b.has_jcond?"c.jdyn":"c.T")+"=="+std::to_string(b.BlockType&1)+"?"+hex(b.BranchBlock)+":"+hex(b.NextBlock)+";";
    case BET_DynamicJump:case BET_DynamicCall:case BET_DynamicRet:return"c.pc=c.jdyn;";
    case BET_DynamicIntr:return"c.pc=c.jdyn;B.interrupts();";case BET_StaticIntr:return"c.pc="+hex(b.NextBlock)+";B.interrupts();";
    default:return"";}}
static u16 half(u32 a){return IReadMem16(a);}
static std::vector<u32> table(u32 braf,u32 lo,u32 hi){       // the places a jump through a table of distances can go to
  std::vector<u32>r;u32 at=0;int kind=0;bool zero=false;
  for(u32 a=braf-2;a>braf-24&&a>=lo;a-=2){u16 o=half(a);if(o>>12==0&&(o&15)>=12&&(o&15)<=14&&!kind)kind=(o&15)-11;if((o&0xf00f)==0x600c)zero=true;if(o>>8==0xc7){at=(a&~3u)+4+(o&255)*4;break;}}
  if(!at||!kind)return r;
  u32 first=hi;for(u32 i=0;i<1024;i++){u32 p=at+(i<<(kind-1));if(p>=first||p>=hi)break;s32 d=kind==1?zero?(s32)(ReadMem8_nommu(p)):(s32)(s8)ReadMem8_nommu(p):kind==2?(s32)(s16)half(p):(s32)ReadMem32_nommu(p);u32 t=braf+4+d;if(t&1||t<lo||t>=hi)break;r.push_back(t);if(t>p)first=std::min(first,t);}
  return r;}
struct Program{std::string name,file;u32 at,lo,hi;std::vector<std::string>starts;};
static void one(const Program&p,const std::string&out,void(*say)(const std::string&)){
  if(p.file!="rom"&&p.file!="-"&&p.file!="recorded"){std::ifstream f(p.file,std::ios::binary);std::string d((std::istreambuf_iterator<char>(f)),{});if(d.empty()){say("missing "+p.file);return;}memcpy(GetMemPtr(p.at,(u32)d.size()),d.data(),d.size());}
  std::map<u64,int>seen;std::deque<u64>todo;auto add=[&](u32 a,u32 m){u32 x=a&0x1fffffff;if(a&1||x<(p.lo&0x1fffffff)||x>=(p.hi&0x1fffffff))return;u64 k=(u64)a<<8|m;if(seen.emplace(k,0).second)todo.push_back(k);};
  for(auto&s:p.starts){std::ifstream f(s);std::string l;while(std::getline(f,l)){u32 a=0,m=0;if(sscanf(l.c_str(),"%x %x",&a,&m)>=1)add(a,m);}}
  size_t given=seen.size();const bool alone=p.file=="recorded";std::map<u64,std::string>bytes;if(alone){seen.clear();todo.clear();for(auto&s:p.starts){std::ifstream f(s);std::string l;while(std::getline(f,l)){u32 a,m,n;int r;char h[24],b[4096]="";if(sscanf(l.c_str(),"%x %x %x %d %20s %4095s",&a,&m,&n,&r,h,b)<6)continue;std::string d;for(char*q=b;*q&&q[1];q+=2){char t[3]{q[0],q[1],0};d+=(char)strtoul(t,0,16);}u64 k=(u64)a<<8|m;int same=0;while(bytes.count(k|(u64)same<<40)&&bytes[k|(u64)same<<40]!=d)same++;k|=(u64)same<<40;if(bytes.emplace(k,d).second)todo.push_back(k);}}}
  if(p.file!="-"&&p.file!="rom"&&!alone){u32 n=(u32)std::filesystem::file_size(p.file);for(u32 i=0;i+4<=n;i+=4){u32 w=ReadMem32_nommu(p.at+i);if((w>>29==0||w>>29==4||w>>29==5)&&(w&0x1fffffff)>=(p.lo&0x1fffffff))add(w,0);}}
  // Small programs (board rom, test menus): also everything that begins right after the end of another routine. Reached only through addresses worked out while running
  if(!alone&&p.hi-p.lo<=0x100000)for(u32 a=p.lo;a+8<p.hi;a+=2){u16 o=half(a);if(o==0x000b||o==0x002b||(o&0xf0ff)==0x402b||(o&0xf0ff)==0x0023||o>>12==10){u32 t=a+4;while(t+2<p.hi&&half(t)==9)t+=2;add(t,0);}}
  size_t roots=seen.size();std::map<u64,std::string>code;size_t bad=0,count=0;
  while(!todo.empty()){
    u64 k=todo.front();todo.pop_front();u32 a=(u32)(k>>8),m=(u32)(k&255),nth=(u32)(k>>40);if(alone&&IsOnRam(a))memcpy(GetMemPtr(a,4),bytes[k].data(),bytes[k].size());RuntimeBlockInfo b;std::set<u64>done;std::string all;
    // The board library shortens a block a little when its memory page is guarded against changes, so there can be two versions
    for(int guarded=IsOnRam(a)?1:0;guarded>=0;guarded--){
      if(!idasDecode(&b,a,m&3,guarded)){bad++;continue;}u64 what=idasMeaning(&b);if(!done.insert(what).second)continue;
      std::string t;bool ok=true;for(auto&o:b.oplist){std::string s=step(o);if(s.empty()||s.find("=;")!=s.npos){ok=false;say("unknown step "+o.dissasm());break;}if(o.op==shop_illegal)ok=false;t+=s;}std::string e=ending(b);if(!ok||e.empty()){bad++;continue;}
      char h[200];sprintf(h,"static void b%08x_%x_%u%s(Cpu&c){c.cycles-=%u;",a,m&3,nth,guarded?"g":"",b.guest_cycles);all+=h+t+e+"}\n\t";sprintf(h,"{0x%x,%u,0x%llxull,b%08x_%x_%u%s},\n\t",a,m&3,(unsigned long long)what,a,m&3,nth,guarded?"g":"");all+=h;count++;}
    if(all.empty())continue;code[k]=all;if(alone)continue;
    // which mode goes on, and where to
    u32 mm=m;bool any=false,braf=false,call=false;u32 last=0;for(u32 x=a;x<a+b.sh4_code_size;x+=2){u16 o=half(x);if(o==0xf3fd)mm^=2;if((o&0xf0ff)==0x406a||(o&0xf0ff)==0x4066)any=true;if((o&0xf0ff)==0x0023){braf=true;last=x;}if((o&0xf0ff)==0x400b||(o&0xf0ff)==0x0003||o>>12==0xb)call=true;}
    auto go=[&](u32 to){if(to==NullAddress)return;if(any){add(to,0);add(to,1);add(to,2);}else add(to,mm);};
    if(call){if(b.BranchBlock!=NullAddress)add(b.BranchBlock,0);go(a+b.sh4_code_size);if(b.NextBlock!=NullAddress)go(b.NextBlock);}else{go(b.BranchBlock);go(b.NextBlock);}
    if(braf)for(u32 t:table(last,p.lo|(a&0xe0000000),p.hi|(a&0xe0000000)))go(t);
  }
  std::filesystem::create_directories(out);int part=0,n=0;std::string body,list;
  auto flush=[&]{if(body.empty())return;char t[32];sprintf(t,"part_%03d",part++);std::ofstream f(out+"/"+t+".cpp",std::ios::binary);f<<"#include \"../../../native/ops.h\"\n"<<body<<"extern const Block "<<p.name<<"_"<<t<<"[]={\n"<<list<<"{0,0,0,nullptr}};\n";body.clear();list.clear();n=0;};
  for(auto&[k,c]:code){std::istringstream in(c);std::string x;bool first=true;while(std::getline(in,x,'\t')){(first?body:list)+=x;first=!first;}if(++n==2500)flush();}flush();
  char t[256];sprintf(t,"%s: %zu given starts, %zu starts, %zu blocks, %zu without code",p.name.c_str(),given,roots,count,bad);say(t);}
void translate(const std::string&list,const std::string&out,void(*say)(const std::string&)){
  std::ifstream f(list);std::string l;while(std::getline(f,l)){if(l.empty()||l[0]=='#')continue;std::istringstream s(l);Program p;std::string a,b,c,x;s>>p.name>>p.file>>a>>b>>c;p.at=std::stoul(a,0,16);p.lo=std::stoul(b,0,16);p.hi=std::stoul(c,0,16);while(s>>x)p.starts.push_back(x);one(p,out+"/"+p.name,say);}}
