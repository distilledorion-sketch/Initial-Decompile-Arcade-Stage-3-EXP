// The board's start-up program (the "BIOS") in my own words: what the three games use of it and nothing else. No part of Sega's rom is in here or needed.
// Start: takes the program from the game's own disc, as its header asks, fills the page 0C01F000 where the games look for settings, and jumps to it. Afterwards it only stays for:
// interrupts (start_irq.h), coins and credits, the disc board's messages, and the way into the test menu of the game and back.
// The games call these through a list of 27 addresses at 0C018000 and copy it anew from rom 060000. Each address holds "rts, nop"; hooked() in view.h hands the call to service().
#include "start_irq.h"
static void step(Cpu&c);
namespace own{
static void tryCoins(Cpu&c);
static void registers(Cpu&c);
enum{Base=0x0c018000,Size=0x7000,Calls=0x0c018100,Net=0x0c018300,NetBack=0x0c018310,Prices=0x0c018400,Idle=0x0c018500,Page=0x0c01f000,Boot=0x20000000};
struct Ask{u32 from,to,size;};
static u32 get(u32 a){return rd32(a);}static void put(Cpu&c,u32 a,u32 v){wr32(c,a,v);}
// What a coin is worth: first slot, second slot, coins for a credit, coins for a bonus. The usual list of this board's manual; the last but two is "free play", the last is set by hand
static const u8 prices[29][4]={{0,0,0,0},{1,1,1,0},{1,2,1,0},{1,3,1,0},{1,4,1,0},{1,5,1,0},{1,2,2,0},{1,5,2,0},{1,3,3,0},{1,4,4,0},{1,5,5,0},{1,6,6,0},{2,1,1,0},{2,2,1,0},{2,4,1,0},{1,1,1,2},{1,2,1,2},{3,1,1,0},{4,1,1,0},{1,1,1,4},{1,4,1,5},{5,1,1,0},{3,5,1,5},{2,1,1,5},{2,5,1,5},{1,1,1,5},{1,5,1,5},{1,1,1,0},{1,1,1,0}};
static void fill(u8*rom){ // the 2 MB of the rom as the processor sees them
  memset(rom,0,0x200000);auto w=[&](u32 at,u32 v){memcpy(rom+at,&v,4);};w(0,0x0009affe); // stays here: the hook at A0000000 does the work
  const u32 in=0x060000-Base;for(u32 a=Calls;a<Calls+27*16;a+=16)w(a+in,0x0009000b);
  for(int i:{0,2,3,4,5,6,7,8,9,10,11,13,16,17,18,20,21,22,23,24,25})w(Base+4*i+in,Calls+16*i);w(Base+4*25+in,Net);
  w(Net+in,0x0009000b);w(NetBack+in,0x0009000b);w(Idle+in,0xe001000b);memcpy(rom+(u32)(Prices+in),prices,sizeof prices);}
struct Coins{u32 most,players,individual,free,row,cost[8],worth[2],bonus,price;};static_assert(sizeof(Coins)==68);
template<class T>static T read(u32 a){T t;auto*p=(u32*)&t;for(u32 i=0;i<sizeof(T)/4;i++)p[i]=get(a+4*i);return t;}
template<class T>static void write(Cpu&c,u32 a,const T&t){auto*p=(const u32*)&t;for(u32 i=0;i<sizeof(T)/4;i++)if(get(a+4*i)!=p[i])put(c,a+4*i,p[i]);}
static const u32 mostFor[8]={9,24,24,9,9,9,9,9};
// Where the credits are kept, 220 bytes of the game's own. Names mine
struct Credits{u32 step[4],credits[4],part[4],towards[4],inserted[4],service,held[4],coins[4],event[16],to,from,signal[4],now,before,pressed,released;};static_assert(sizeof(Credits)==220);
struct Books{u32 credits[4],gained[4],perSlot[4],coins,bought,given,all;};static_assert(sizeof(Books)==64);
static u32 serviceFor[4];static bool serviceEach;
static void event(Credits&b,u32 kind){const u32 next=b.to+1&15;if(next!=b.from){b.event[b.to&15]=kind;b.to=next;}}
static u32 coin(const Coins&a,Credits&b,int player,int slot){
  const int pot=a.individual?player:0;if(a.individual&&serviceEach)serviceFor[player]=0;b.service=0;u32 n=0;
  if(b.credits[player]<a.most&&a.free!=1){
    b.part[player]+=a.worth[slot];if(a.bonus){b.towards[pot]+=a.worth[slot];while(b.towards[pot]>=a.bonus){b.towards[pot]-=a.bonus;b.part[player]++;}}
    const u32 price=std::max(1u,a.price);while(b.part[player]>=price){n++;if(++b.credits[player]==a.most){b.part[player]=b.towards[pot]=0;break;}b.part[player]-=price;}
    event(b,n?2:1);}
  b.coins[!a.individual&&a.worth[0]!=a.worth[1]?slot:0]++;return n;}
static bool service1(const Coins&a,Credits&b,int player){if(b.credits[player]>=a.most||a.free==1)return false;if(++b.credits[player]==a.most)b.part[player]=0;b.towards[player]=0;event(b,2);return true;}
static void show(Cpu&c,const Coins&a,const Credits&b,u32 to){ // four bytes for each player: credits, coins on the way, coins for a credit, 0 nothing 1 not enough 2 enough
  for(u32 j=0;j<=a.players&&j<4;j++){const int pot=a.individual?j:0;const u32 have=b.credits[pot],part=b.part[pot],enough=a.free==1?2:(have|part)==0?0:have<a.cost[b.step[j]&7]?1:2;
    if(a.individual||!j){wr8(c,to+4*j,have);wr8(c,to+4*j+1,part);wr8(c,to+4*j+2,a.price);}wr8(c,to+4*j+3,enough);}}
// Once for each picture as well: the disc board's interrupt is switched on. The original also starts the machine again when the board is silent for half a minute; here it never is
static void netInstall(Cpu&c,u32 what,u32 routine){if(what&2)put(c,0xa05f6914,get(0xa05f6914)|8);if(what&1){put(c,Page+0xf20,get(0x0c000234));put(c,0x0c000234,routine&0x1fffffff);u32 t=get(Page+0xf24);if(!t||t==~0u)t=0x1109;put(c,0xa05f74a4,t);put(c,0xa05f74a0,t);}}
static u32 netMissing(u32 routine){return(get(0xa05f6914)&8?0:2)|((routine&0x1fffffff)==(get(0x0c000234)&0x1fffffff)?0:1);}
static void netWatch(Cpu&c){if(get(0xa05f7418)||rd16(0xa05f703c)==0xffff)return;if(u32 m=netMissing(Net))if(!(get(Page+0xf0c)&8))netInstall(c,m,Net);}
static u32 creditStep(Cpu&c){netWatch(c); // once for each picture: r4 coin settings, r5 credits, r6 what the game shows, r7 buttons (bits 0-3 coin slots, 4-7 service), then coins counted by the control board, the books
  const u32 more=get(c.r[15]),books=get(c.r[15]+4),buttons=c.r[7];const Coins a=read<Coins>(c.r[4]);Credits b=read<Credits>(c.r[5]);Books k=read<Books>(books);const Credits was=b;
  b.before=b.now;b.now=buttons;b.pressed=~b.before&buttons;b.released=~buttons&b.before;u32 service=0;
  for(int i=0;i<4;i++){b.inserted[i]=0;b.signal[i]=get(more+4*i);const u32 bit=16u<<i;
    if(b.held[i]){if(buttons&bit)b.held[i]++;else b.held[i]=0;}else if(b.pressed&bit)b.held[i]=1;
    if(b.held[i]>=7){b.held[i]=0;service|=1u<<i;}}
  bool any=false;u32 bought=0,given=0;const int slots=a.individual?std::min(a.players,3u)+1:4;
  for(int i=0;i<slots;i++)b.inserted[i]+=(b.released>>i&1)+b.signal[i];
  for(int i=0;i<slots;i++)if(b.inserted[i]){b.inserted[i]--;bought+=coin(a,b,a.individual?i:0,a.individual?0:i&1);k.coins++;k.perSlot[i]++;any=true;}
  if(service){
    if(!a.individual){if(b.service<9){any=true;if(b.credits[0]<a.most)b.service++;given+=service1(a,b,0);}}
    else if(!serviceEach){if(b.service<9){any=true;for(int i=0;i<slots;i++)if(b.credits[i]<a.most){b.service++;break;}for(int i=0;i<slots;i++)given+=service1(a,b,i);}}
    else for(int i=0;i<slots;i++)if(service>>i&1&&serviceFor[i]<9){any=true;if(b.credits[i]<a.most)serviceFor[i]++;given+=service1(a,b,i);}}
  k.given+=given;k.bought+=bought;k.all+=bought+given;
  if(any){for(int i=0;i<4;i++){k.credits[i]=b.credits[i];k.gained[i]+=b.credits[i]-was.credits[i];}write(c,books,k);}
  for(auto&s:b.signal)s=0;
  show(c,a,b,c.r[6]);
  write(c,c.r[5],b);return any;}
static u32 check(Cpu&c,u32 at){ // 0 when every number is in range, otherwise the usual settings and one bit for each fault
  Coins a=read<Coins>(at);u32 bad=0;auto need=[&](bool ok,int bit){if(!ok)bad|=1u<<bit;};
  need(a.row<28,0);a.free=a.row==26;const u32 kind=get(Page+0x100);if(kind<8)a.most=mostFor[kind];
  need(a.most>=9&&a.most<=24,1);need(a.players<4,2);need(a.individual<2,3);need(a.worth[0]>=1&&a.worth[0]<=9,5);need(a.worth[1]>=1&&a.worth[1]<=9,6);need(a.bonus<=9,7);need(a.price>=1&&a.price<=9,8);for(int i=0;i<8;i++)need(a.cost[i]>=1&&a.cost[i]<=5,9+i);
  if(bad){a={9,1,0,0,0,{1,1,1,1,1,1,1,1},{1,1},0,1};}
  write(c,at,a);return bad;}
// The disc board: it asks for a look at the memory now and then, and says how large it is
static u32 netBase=0;
static void answer(Cpu&c,u32 kind,u32 state,u32 a,u32 b,u32 d){wr16(c,0xa05f703c,kind<<9|(state&255));wr16(c,0xa05f7040,a);wr16(c,0xa05f7044,b);wr16(c,0xa05f7048,d);}
static void seen(Cpu&c){put(c,Page+0xf10,get(Page+0xf10)+1);wr16(c,0xa05f704c,rd16(0xa05f704c)|0x100);wr16(c,0xa05f704c,rd16(0xa05f704c)&0xfefe);}
static void message(Cpu&c){
  put(c,Page+0xf14,get(Page+0xf14)+1);const u32 order=rd16(0xa05f703c);
  if(!(order&0x8000)){wr16(c,0xa05f704c,rd16(0xa05f704c)|0x100);c.pc=c.pr;return;}
  const u32 kind=(order&0x7e00)>>9,own=get(Base+4*26);
  if(kind>=16){ // the game's own orders: its routine answers
    if(own){static u32 back;back=c.pr;put(c,Page+0xf28,back);c.r[4]=order;c.r[5]=rd16(0xa05f7040);c.r[6]=rd16(0xa05f7044);c.r[7]=rd16(0xa05f7048);c.pr=NetBack;c.pc=own;return;}
    put(c,Page+0xf10,get(Page+0xf10)+1);wr16(c,0xa05f704c,rd16(0xa05f704c)|0x100);c.pc=c.pr;return;}
  const u32 state=get(Page+0xf00),low=order&0x1ff,at=netBase+(low<<16|rd16(0xa05f7040)),v=rd16(0xa05f7044)|rd16(0xa05f7048)<<16;u32 r=~0u,a=kind,b=low,d=order;
  switch(kind){case 0:a=b=d=0;r=state;break;case 1:if(!low){a=0;b=get(Page+0xf04);d=b>>16;r=state;}break;case 3:netBase=v;r=state;break;
    case 4:a=d=0;b=rd8(at);r=state;break;case 5:if(at&1)r=0;else{a=d=0;b=rd16(at);r=state;}break;case 6:if(at&3)r=0;else{a=0;b=get(at);d=b>>16;r=state;}break;
    case 8:wr8(c,at,v);r=state;break;case 9:if(at&1)r=0;else{wr16(c,at,v);r=state;}break;case 10:if(at&3)r=0;else{put(c,at,v);r=state;}break;}
  answer(c,kind,r,a,b,d);seen(c);c.pc=c.pr;}
static void load(Cpu&c,const u8*head,int list){
  auto L=[&](u32 at){u32 v;memcpy(&v,head+at,4);return v;};std::vector<u32>part;
  for(u32 at=0x360+(list?0x60:0),i=0;i<8;i++,at+=12){const u32 from=L(at),to=L(at+4),size=std::min(L(at+8),16u<<20);if(from==~0u)break;part.assign(size/4,0);CurrentCartridge->Read(from,size,part.data());for(u32 o=0;o<size/4;o++)put(c,to+4*o,part[o]);}}
static void start(Cpu&c,int list){ // list 0: the game, 1: its test menu
  u8 disc[0x500]={};CurrentCartridge->Read(0,sizeof disc,disc);
  auto*rom=nvmem::getBiosData();auto L=[&](u32 at){u32 v;memcpy(&v,disc+at,4);return v;};
  put(c,0xff00001c,0x808);registers(c);
  for(u32 a=0x0c000000;a<0x0c020000;a+=4)if(get(a))put(c,a,0);
  for(size_t i=0;i<sizeof irqFault/2;i++){wr16(c,0x0c000100+2*i,irqFault[i]);wr16(c,0x0c000400+2*i,irqFault[i]);}for(size_t i=0;i<sizeof irqInterrupt/2;i++)wr16(c,0x0c000600+2*i,irqInterrupt[i]);
  for(u32 a=0x0c0001c0+0x100;a<0x0c0002c8;a+=4)put(c,a,Idle);
  for(u32 i=0;i<Size;i+=4){u32 v;memcpy(&v,rom+0x60000+i,4);if(v)put(c,Base+i,v);}
  auto E=[](u32 a){return(u32)::read_naomi_eeprom(a);}; // the board's settings as the menu (F1) leaves them
  const u32 kind=E(8)>>4;Coins a{};a.most=mostFor[kind+1&7];a.individual=E(8)&1;a.players=a.individual?kind:0;a.row=E(9);a.free=a.row==26;a.price=E(10);a.worth[0]=E(11);a.worth[1]=E(12);a.bonus=E(13);for(int i=0;i<8;i++)a.cost[i]=E(14+i/2)>>(i&1?0:4)&15;
  write(c,Page,a);put(c,Page+0x100,kind+1);put(c,Page+0x104,E(2)>>4&1);put(c,Page+0x108,E(2)&1);put(c,Page+0x10c,1);put(c,Page+0x110,L(0x134));
  const u32 clock=(get(0xa0710000)&0xffff)<<16|(get(0xa0710004)&0xffff);put(c,Page+0x130,clock);
  for(int i=0;i<16;i+=4){put(c,Page+0x200+i,0x30303030);put(c,Page+0x220+i,0x30303030);}put(c,Page+0x288,1);put(c,Page+0x28c,1);
  for(u32 i=0;i<0x500;i+=4)put(c,Page+0x400+i,L(i));
  put(c,Page+0xf00,list?2:1);put(c,Page+0xf0c,4);put(c,Page+0xf20,Idle);put(c,Page+0xf24,0x1109);netBase=0;
  put(c,Page+0xc00,0x0c000000);put(c,Page+0xc04,0x60020100);put(c,Page+0xc0c,0x01020264);for(int i=0;i<16;i+=4)put(c,Page+0xc40+i,0x30303030);put(c,Page+0xf04,0x0c2a0000); // what the disc board says about itself: 256 MB, a disc drive, program 1.02
  load(c,disc,list);
  const u32 entry=L(0x420+(list?4:0));memset(c.r,0,sizeof c.r);memset(c.rb,0,sizeof c.rb);memset(c.fr,0,sizeof c.fr);memset(c.xf,0,sizeof c.xf);
  c.gbr=0;auto&x=*(Sh4Context*)&c;x.vbr=0x0c000000;x.dbr=0;c.r[15]=0x0cc00000;x.sr.setFull(0x60000000);B.srChanged();x.fpscr.full=0x00040001;B.fpscrChanged(&c);c.pr=Idle;c.pc=entry;
  if(getenv("IDAS_OWNMEM")){FILE*m=fopen(getenv("IDAS_OWNMEM"),"wb");fwrite(&mem_b[0],1,RAM_SIZE,m);fclose(m);}}
static void service(Cpu&c,int n){
  if(n==100){tryCoins(c);return;}
  c.cycles-=60;const u32 back=c.pr;u32&r=c.r[0];
  switch(n){
    case 0:r=0x3f800000;break;case 2:r=get(Page+0x120);break;case 3:put(c,Page+0x120,c.r[4]);break;
    case 4:r=check(c,c.r[4]);break;case 5:r=Prices+4*(c.r[4]<=28?c.r[4]:0);break;
    case 6:{Coins a=read<Coins>(c.r[4]);Credits b=read<Credits>(c.r[5]);b.service=b.to=b.from=0;b.now=b.before=b.pressed=b.released=0;for(int i=0;i<4;i++){b.credits[i]=get(c.r[6]+4*i);b.step[i]=b.part[i]=b.towards[i]=b.inserted[i]=b.held[i]=b.coins[i]=b.signal[i]=0;serviceFor[i]=0;}
      serviceEach=false;put(c,Page+0xf04,c.r[6]);write(c,c.r[5],b);wr8(c,c.r[7]+16,a.players|(a.individual?128:0));wr8(c,c.r[7]+17,a.free);wr8(c,c.r[7]+18,2);wr8(c,c.r[7]+19,1);r=1;break;}
    case 7:{r=0;for(int i=0;i<4;i++)if(get(c.r[5]+4*i)>c.r[4]){put(c,c.r[5]+4*i,c.r[4]);r++;}break;}
    case 8:show(c,read<Coins>(c.r[4]),read<Credits>(c.r[5]),c.r[6]);break;case 9:c.cycles-=600;r=creditStep(c);break;
    case 10:for(int i=0;i<20;i+=4)put(c,c.r[4]+i,get(Page+0x100+i));break;case 11:write(c,c.r[4],read<Coins>(Page));break;
    case 13:serviceEach=c.r[4]==1;r=c.r[4];break;
    case 16:start(c,0);return;case 17:start(c,get(Page+0xf00)==2?0:1);return;case 18:start(c,1);return; // 17: "back to the board's program", which would show its own menu; the game's test menu is the only one left
    case 20:r=c.r[4]&&get(0xa05f7418)?0:rd16(0xa05f703c)!=0xffff?1:~0u;break;
    case 21:r=netMissing(c.r[4]);break;case 22:netInstall(c,c.r[4],c.r[5]);break;
    case 23:put(c,0xa05f6914,get(0xa05f6914)&~8);put(c,0x0c000234,get(Page+0xf20));r=564;break;
    case 24:{static u32 waited=0;const u32 s=rd16(0xa05f704c);if(!(s&1)&&waited<c.r[4]*28500){waited+=20;c.cycles-=80;return;}waited=0;r=s&1;wr16(c,0xa05f704c,s&(get(Page+0xc04)&0x20000000?0xfefe:0xfffe));break;} // c.pc stays: asked again
    case 25:message(c);return;case 26:seen(c);c.pc=get(Page+0xf28);return;
    case 27:start(c,0);return;}
  c.pc=back;}
// 0: not mine. The boot place, the calls, the disc board's interrupt
static int kind(u32 at){if(!idasOwnStart){static const bool test=getenv("IDAS_TRYCOINS")!=nullptr;return test&&at==0x0c0183bc?300:0;}if(at==0xa0000000)return 200+27;const u32 a=at&0x1fffffff;if(a==Net)return 200+25;if(a==NetBack)return 200+26;if(a>=Calls&&a<Calls+27*16&&!(a&15))return 200+(a-Calls)/16;return 0;}
// The video circuit and the bus as a running board has them: 640 x 480, 60 pictures a second
static void quiet(Cpu&c){for(u32 a:{0xffa00040u,0xa05f6808u,0xa05f6820u,0xa05f6910u,0xa05f6914u,0xa05f6918u,0xa05f6920u,0xa05f6924u,0xa05f6928u,0xa05f6930u,0xa05f6934u,0xa05f6938u,0xa05f6940u,0xa05f6944u,0xa05f6950u,0xa05f6954u,0xa05f6c14u,0xa05f6c18u,0xa05f7414u,0xa05f7814u,0xa05f7834u,0xa05f7854u,0xa05f7874u,0xa05f7c14u})put(c,a,0);wr8(c,0xffd80004,0);}
static void registers(Cpu&c){quiet(c);put(c,0xa05f700c,0xc000);
  static const u32 video[][2]={{0x30,0x101},{0x44,0x800005},{0x48,0x9},{0x4c,0xa0},{0x50,0x800000},{0x54,0x800500},{0x5c,0x177d3f},{0x60,0xc00000},{0x64,0xc00000},{0x68,0x27f0000},{0x6c,0x1df0000},{0x74,0x1},{0x78,0x3e4ccccd},{0x7c,0x27df77},{0x80,0x7},{0x84,0x0},{0x88,0x3727c5a0},{0x8c,0x1000080},{0x98,0x800408},{0xa0,0x20},{0xa4,0x1f},{0xa8,0x15d1c955},{0xb0,0x808080},{0xb4,0x7f7f7f},{0xb8,0x8009},{0xbc,0xf000f0f0},{0xc8,0x3430000},{0xcc,0x150208},{0xd0,0x0},{0xd4,0x880343},{0xd8,0x2110353},{0xdc,0x240208},{0xe0,0x3f19351},{0xe8,0x160000},{0xec,0xa5},{0xf0,0x240024},{0xf4,0x400},{0x110,0x93f39},{0x118,0x8040}};
  for(auto&v:video)put(c,0xa05f8000+v[0],v[1]);}

// Test (IDAS_TRYCOINS, with the original rom): the original's coin routines and mine with the same made-up numbers
static void tryCoins(Cpu&c){
  const Cpu kept=c;std::vector<u8>was(0x8000);u32 seed=7;auto rnd=[&](u32 n){seed=seed*1103515245+12345;return n?(seed>>8)%n:0;};const u32 S=0x0c008000,R=S+0x100,O=S+0x200,M=S+0x300,K=S+0x400,T=S+0x800;
  static const struct{int n;u32 at;}all[]={{4,0x0c018436},{6,0x0c01862c},{7,0x0c0185dc},{8,0x0c01874e},{9,0x0c018e4c}};
  for(u32 i=0;i<0x20000;i+=4){u32 v=rd32(0x0c000000+i);if(i<0x8000)memcpy(&was[i],&v,4);}
  for(auto&t:all){int bad=0,n=6000;std::map<u32,int>where;for(int k=0;k<n;k++){
    std::vector<u32>in(0x200,0);auto f=[&](u32 a)->u32&{return in[(a-S)/4];};const bool wild=t.n==4&&k%2;
    Coins a;a.most=9+rnd(16);a.players=rnd(4);a.individual=rnd(2);a.free=rnd(5)==0;a.row=rnd(28);for(u32&v:a.cost)v=1+rnd(5);a.worth[0]=1+rnd(9);a.worth[1]=1+rnd(9);a.bonus=rnd(2)?0:rnd(10);a.price=1+rnd(9);if(wild){((u32*)&a)[rnd(17)]=rnd(30);}
    memcpy(&f(S),&a,68);u32*b=&f(R);for(int i=0;i<4;i++){b[i]=rnd(8);b[4+i]=rnd(a.most+1);b[8+i]=rnd(a.price);b[12+i]=a.bonus?rnd(a.bonus):0;b[16+i]=0;b[21+i]=rnd(8);b[25+i]=rnd(99);b[47+i]=0;}b[20]=rnd(10);b[45]=rnd(16);b[46]=rnd(16);for(int i=0;i<16;i++)b[29+i]=rnd(3);for(int i=51;i<55;i++)b[i]=rnd(256);
    for(int i=0;i<4;i++)f(M+4*i)=rnd(4)==0?rnd(3):0;for(int i=0;i<16;i++)f(K+4*i)=rnd(1000);if(t.n==7||t.n==6)for(int i=0;i<4;i++)f(M+4*i)=rnd(30);
    const u32 mode=t.n==9&&a.individual&&rnd(3)==0;u32 per[4];for(u32&v:per)v=rnd(11);const u32 buttons=rnd(256),kind=rnd(8);u32 r[2];std::vector<u32>out[2];
    for(int turn=0;turn<2;turn++){c=kept;for(u32 i=0;i<0x200;i++)wr32(c,S+4*i,in[i]);wr32(c,Page+0x100,kind);wr32(c,0x0c019e54,mode);serviceEach=mode;for(int i=0;i<4;i++)wr32(c,0x0c019e58+4*i,per[i]),serviceFor[i]=per[i];
      c.r[15]=T+0x400-0x100;wr32(c,c.r[15],M);wr32(c,c.r[15]+4,K);c.pr=0x0c007000;
      switch(t.n){case 4:c.r[4]=S;break;case 6:c.r[4]=S;c.r[5]=R;c.r[6]=M;c.r[7]=O;break;case 7:c.r[4]=1+rnd(1);c.r[4]=k%20;c.r[5]=M;break;case 8:c.r[4]=S;c.r[5]=R;c.r[6]=O;break;case 9:c.r[4]=S;c.r[5]=R;c.r[6]=O;c.r[7]=buttons;break;}
      if(!turn){c.pc=t.at;while(c.pc!=0x0c007000)step(c);}else service(c,t.n);
      r[turn]=c.r[0];for(u32 i=0;i<0x180;i++)out[turn].push_back(rd32(S+4*i));}
    bool same=true;if(t.n!=8&&r[0]!=r[1])same=false,where[0xffff]++;for(u32 i=0;i<0x180;i++)if(out[0][i]!=out[1][i])same=false,where[4*i]++;if(!same&&!bad++){fprintf(stderr,"");FILE*f=fopen(getenv("IDAS_TRYCOINS"),"a");fprintf(f,"%d case %d result %x %x buttons %x mode %d service %d most %u players %u ind %u free %u bonus %u price %u:",t.n,k,r[0],r[1],buttons,mode,in[(R-S)/4+20],a.most,a.players,a.individual,a.free,a.bonus,a.price);for(u32 i=0;i<0x180;i++)if(out[0][i]!=out[1][i])fprintf(f," %x was %x original %x mine %x;",4*i,in[i],out[0][i],out[1][i]);fprintf(f,"\n");fclose(f);}}
    FILE*f=fopen(getenv("IDAS_TRYCOINS"),"a");fprintf(f,"routine %d: %d of %d differ;",t.n,bad,n);for(auto&w:where)fprintf(f," %x:%d",w.first,w.second);fprintf(f,"\n");fclose(f);}
  ExitProcess(0);}
}
