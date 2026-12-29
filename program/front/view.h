// "View Distance" and wide pictures: more of the course than Sega draws. Included by cpu.cpp, inside namespace run.
// A course is cut into sections, and draw_scenery of its class asks for the pieces near the car one number at a time. When it asks for the first one, the pieces of further sections are drawn as well, by calling Sega's own
// routine with their numbers. No time passes for the board meanwhile and all registers are put back, so the game itself goes on as if nothing had happened. Nothing of this runs while everything is set as in the cabinet.
// Addresses and numbers of the pieces: decompile, scenery/course_view.cpp (Stage 3) and draw_scenery of each class (Stage 1 and 2).
enum Way{Plain,Ring9,Ring8,Akagi,Iroha,Tsuchi};
struct Course{u32 at;Way way;int sections,a,b;};      // Plain: b = first number of the simple pieces shown far away, 0 none. Ring9: a, b = number of section 0, road and roadside, or where that number is kept. Ring8: a = section 0
struct Game{const char*name;u32 section;std::vector<Course>courses;std::vector<u32>draw,seen;u32 mapTrees,drawTrees,useView,race,cardMoved,invitation,flat,model,sprite,signal,sun,cover,bars,picture,talk,talkBars,photo,photoAt,reset,queued,done,film;};       // useView: the routine that switches a view on; race: where the race picture calls it; film: where the opening film and the replay call it
static const Game games[]={
 {"initdexp",0x30,{{0xc039aa0,Plain,30,0,60},{0xc03aba0,Plain,30,0,0},{0xc03c660,Ring9,9,0xc2079f4,0xc207a08},{0xc03d3e0,Ring9,9,0xc207a54,0xc207a68},{0xc03e380,Ring8,8,0,0},{0xc03f840,Ring8,8,3,0},{0xc0406c0,Plain,29,0,0}},
  {0xc038ae0,0xc038be0},{0xc038aa0,0xc038b80},0,0,0xc159380,0xc05aadc,0,0,0xc05ac00,0xc15fba0,0xc170900,0xc0bdae0,0,0xc0bac40,0xc13be00,0xc136600,0xc0e3360,13,0xc181840,0xc835180,0xc192060,0xc8493a4,0xc8493b0,0xc0d37ea},
 {"initdv2e",0x3c,{{0xc03e0e0,Plain,30,0,60},{0xc03f380,Plain,30,0,47},{0xc041220,Ring9,9,0xc29ef08,0xc29ef1c},{0xc042140,Ring9,9,0xc29ef68,0xc29ef7c},{0xc043720,Akagi,30,0,0},{0xc044b20,Akagi,30,0,0},{0xc045d60,Ring8,8,0,0},{0xc0467c0,Ring8,8,6,0},{0xc0489c0,Iroha,29,0,0},{0xc049f60,Iroha,29,0,0},{0xc04c720,Plain,29,0,0}},
  {0xc03d020,0xc03d160},{0xc03cfe0,0xc03d100},0xc08db20,0xc08d6c0,0xc1b4cc0,0xc065980,0xc162240,0xc186f00,0xc065ae0,0xc1bb560,0xc1cc2c0,0xc0d09e0,0xc19a400,0xc0cc9a0,0xc1672e0,0xc161ca0,0xc0fef80,16,0xc1dd200,0xc960960,0xc1eda20,0xc974b84,0xc974b90,0xc0e9062},
 {"initdv3e",0x48,{{0xc19d860,Plain,30,0,60},{0xc19e480,Plain,30,0,47},{0xc19eec0,Ring9,9,0,51},{0xc19f7a0,Ring9,9,11,67},{0xc1a0480,Akagi,30,0,0},{0xc1a1200,Akagi,30,0,0},{0xc1a1bc0,Ring8,8,0,0},{0xc1a2480,Ring8,8,6,0},{0xc1a4b20,Iroha,29,0,0},{0xc1a5aa0,Iroha,29,0,0},{0xc041700,Plain,29,0,0},{0xc1a3240,Plain,30,0,0},{0xc1a3e00,Plain,30,0,0},{0xc1a6880,Tsuchi,30,30,0},{0xc1a75e0,Tsuchi,30,34,0}},
  {0xc19cec0,0xc19d000,0xc03d740},{0xc19ce80,0xc19cfa0,0xc03d6e0},0xc084780,0xc084320,0xc1d0880,0xc05b420,0xc145ec0,0xc16bfa0,0xc05b580,0xc1d7120,0xc1e7e80,0xc0c8a80,0xc180c60,0xc0c5200,0xc14b860,0xc145920,0xc0fb0c0,18,0xc1f8dc0,0xc985e20,0xc2095e0,0xc99a044,0xc99a050,0xc0e3342}};
static const Game*game;static const Course*here;static int section;static bool asked;static u64 extraPieces,longRuns;
static int reach(){return idasView==1?4:idasView==2?8:30;}
static void step(Cpu&c);
// Runs a routine from its first piece to its end, without time passing
static void whole(Cpu&c,void(*first)(Cpu&)){
  const u32 back=c.pr,stack=c.r[15];const s32 time=c.cycles;c.cycles=1<<30;first(c);u32 n=0;
  while(c.pc!=back||c.r[15]!=stack){step(c);if(++n>4000000){if(n==4000001)longRuns++;if(c.cycles>1<<20)c.cycles=0;if(c.cycles<=0){c.cycles+=SH4_TIMESLICE;UpdateSystem_INTC();}}} // it waits for the board: let time pass after all
  c.cycles=time;}
static std::vector<int> further(){
  std::vector<int>v;const int r=reach(),s=section,n=here->sections;auto number=[](int a){return(u32)a>>24==0x0c?(int)rd32(a):a;};
  if(here->way==Ring9||here->way==Ring8){static const char*test=getenv("IDAS_FAR_ONLY");const int nigh=test&&*test>'1'?*test-'2':here->way==Ring9?2:1;
    for(int d=nigh+1;d<=std::min(r==4?nigh+1:n,n/2);d++)for(int g:{-d,d}){int i=((s+g)%n+n)%n;if(g==d&&2*d==n)continue;if(here->way==Ring9?s==6&&i==3:(s==7&&i==1)||(s==1&&i==7))continue;
      if(here->way==Ring9){v.push_back(number(here->a)+i);v.push_back(number(here->b)+i);}else v.push_back(here->a+i);}
    return v;}
  for(int i=std::max(0,s-r);i<=std::min(n-1,s+r);i++){
    if(i>=s-2&&i<=s+(here->way==Akagi&&s==3?4:2))continue;
    if(here->way==Akagi)v.push_back(i==9?i:30+i);else if(here->way==Iroha){if((i>=4&&i<=8)||i==22){v.push_back(i);v.push_back(58+i);}else v.push_back(87+i);}else v.push_back(i);}
  if(here->way==Tsuchi){if(s-r>0)v.push_back(30+s-r-1);if(s+r<n-1)v.push_back(30+s+r+1);}
  return v;}
// Simple pieces that stand where a detailed one is drawn now
static bool replaced(int n){
  static const bool only=getenv("IDAS_FAR_ONLY");if(only&&n<60)return true; // test: shows the further pieces alone
  const int r=reach(),s=section;
  if(here->way==Plain&&here->b&&n>=here->b&&n<here->b+30){int i=n-here->b;return i>=s-r&&i<=s+r;}
  if(here->way==Tsuchi)return(s>2&&n==30+s-3)||(s+3<=28&&n==here->a+s+3&&n<60);
  return false;}
#include "start.h"
}
extern int idasRoad; // hardware/core/hw/pvr/Renderer_if.cpp
namespace run{
struct Hook{int kind;void(*was)(Cpu&);};static std::unordered_map<u64,Hook>hooks;
static u64 key(u32 at,u32 mode);
static float real(u32 a){return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)rd32(a))));}
// The race display in a wide picture: what Sega put at the left or right of the 4:3 picture goes to the edge of the wide one, what is in the middle stays there. Only what draw_flat_view draws: numbers, panels, dial, map, cup.
static bool flat;static u32 flatStack;static float viewTan;
// What stands still on the glass although the race's own view draws it: 3-2-1-GO and the sun in the lens are sized for Sega's angle, so they grow by as much as the view was widened (viewGrow).
// Covers (fades, white flashes) are as large as the 4:3 picture; they are stretched over the whole wide one.
static float viewGrow=1;static bool bars;     // bars: the black strips above and below the title before a race are being drawn
static bool from(u32 pr,u32 at,u32 size){return at&&pr>at&&pr<at+size;}
static bool film;                             // the opening film's view is on
static bool strip(Cpu&c){return film&&game->section==0x48&&c.pr==0xc145c92&&(c.r[13]>>2==41||c.r[13]>>2==42);} // Stage 3: the two black halves that open above and below the road in its film, pictures 41 and 42 of the film's sheet
static bool onGlass(Cpu&c,void(*was)(Cpu&)){
  const bool cover=bars||strip(c)||from(c.pr,game->cover,0x140);if(!cover&&!from(c.pr,game->signal,0x240)&&!from(c.pr,game->sun,0x240))return false;
  const float y=viewGrow,x=cover&&idasWideView?y*((config::SuperWidescreen?idasWide:16/9.f)*.75f+.01f):y;if(x==1&&y==1)return false;
  auto*m=(float*)c.xf;float kept[16];memcpy(kept,m,64);for(int i=0;i<16;i+=4)m[i]*=x,m[i+1]*=y;whole(c,was);memcpy(m,kept,64);return true;}
static int side(float x){return x<-.38f?-1:x>.38f?1:0;}         // x: -1 to 1 across the 4:3 picture
static float wider(){return(config::SuperWidescreen?idasWide:16/9.f)*.75f-1;}
static void hudSay(const char*what,u32 id,u32 from,float x,float y){static FILE*say=getenv("IDAS_HUD")?fopen(getenv("IDAS_HUD"),"w"):nullptr;if(!say)return;static std::unordered_map<u64,int>n;if(!n[(u64)id<<32|(u32)(int)(x*20+100)]++)fprintf(say,"%s %08x from %08x at %.3f %.3f side %d\n",what,id,from,x,y,side(x)),fflush(say);}
// Test: which models are fixed to the screen instead of the road (their axes are exactly those of the camera), and who draws them
static void fixedSay(Cpu&c){static FILE*say=getenv("IDAS_FIXED")?fopen(getenv("IDAS_FIXED"),"w"):nullptr;if(!say||!c.r[4])return;const float*m=(const float*)c.xf;int n=0;for(int i:{0,1,2,4,5,6,8,9,10})n+=std::fabs(m[i])>1e-6f;if(n>3)return;
  static std::unordered_map<u64,int>k;int&t=k[(u64)c.pr<<32|(flat?1:0)];if(t++%300==0)fprintf(say,"%s from %08x model %08x at %.3f %.3f %.3f scale %.4f %.4f tan %.4f times %d frame %u\n",flat?"flat":"race",c.pr,c.r[4],m[12],m[13],m[14],std::max({std::fabs(m[0]),std::fabs(m[4]),std::fabs(m[8])}),std::max({std::fabs(m[1]),std::fabs(m[5]),std::fabs(m[9])}),viewTan,t,(u32)(sh4_sched_now64()*60/200000000)),fflush(say);}
static void hooked(Cpu&c){
  const Hook h=hooks[key(c.pc,c.fpscr>>19&3)];if(h.kind>=200){own::service(c,h.kind-200);return;}
  if(h.kind>=100)idasRoad=3;
  if(h.kind==8){fixedSay(c);if(c.r[4]&&onGlass(c,h.was))return;}
  if(h.kind>=100&&idasView){here=&game->courses[h.kind-100];section=(int)rd32(c.r[4]+game->section);asked=section<0||section>=here->sections;}
  else if(h.kind==1&&idasView&&here&&c.pr>here->at&&c.pr<here->at+0x600){
    if(!asked){asked=true;const Cpu kept=c;for(int n:further()){c.r[4]=kept.r[4];c.r[5]=(u32)n;c.pr=kept.pr;extraPieces++;whole(c,h.was);
        const s32 next=c.schedNext;const u32 waiting=c.interruptPending;memcpy(c.r,kept.r,sizeof c.r);memcpy(c.fr,kept.fr,sizeof c.fr);c.macl=kept.macl;c.mach=kept.mach;c.fpul=kept.fpul;c.T=kept.T;c.jdyn=kept.jdyn;c.pr=kept.pr;c.schedNext=next;c.interruptPending=waiting;c.pc=kept.pc;}}
    if(replaced((int)c.r[5])){c.pc=c.pr;return;}}
  else if(h.kind==2&&idasWideView){c.r[0]=1;c.pc=c.pr;return;} // people and trees at the sides: Sega asks whether they are in the 4:3 picture
  else if(h.kind==3&&idasView){const u32 land=c.r[5]+88;const u32 a=rd32(land),b=rd32(land+4),f=U(_mm_set_ss(idasView==1?1.6f:2.5f));wr32(c,land,fmul(a,f));wr32(c,land+4,fmul(b,f));whole(c,h.was);wr32(c,land,a);wr32(c,land+4,b);return;}
  else if(h.kind==4&&idasView){whole(c,h.was);return;}
  else if(h.kind==6&&idasWideView&&c.pr>game->invitation&&c.pr<game->invitation+0xe0){ // draw_invitation: "Accepting challengers" waits to the right of the 4:3 picture until a linked cabinet invites; then it slides in
    if(real(rd32(c.r[4]+56)+12*c.r[5])+real(c.r[6])>=3.2f){c.pc=c.pr;return;}}
  else if(h.kind==10&&idasWideView){bars=true;whole(c,h.was);bars=false;return;}
  else if(h.kind==11&&idasWideView&&from(c.pr,game->talk,0x1a0)){bars=c.r[5]==game->talkBars;whole(c,h.was);bars=false;return;} // iRivalScene::Draw shows two pictures by itself: the black strips above and below the drivers (talkBars), and "press the start button to skip"
  else if(h.kind==12)idasPhoto(rd32(game->photoAt)); // the game reads its last picture for the page of "Game Over"
  // Sega's drawing library starts the graphics chip again when a scene is still waiting as the next picture begins, and throws away the textures that are queued before it.
  // The game then waits for them forever: a black picture with sound. The library's other restart asks first whether textures are queued (cycle_service); here that question was forgotten.
  else if(h.kind==13&&rd32(game->queued)>rd32(game->done)){static int n=0;n++;if(getenv("IDAS_STAT"))fprintf(stderr,"RESTART put off %d: %u textures waiting\n",n,rd32(game->queued)-rd32(game->done));c.r[0]=1;c.pc=c.pr;return;}
  else if(h.kind==7){flat=idasWideView&&idasRoad>0;flatStack=c.r[15];}
  else if((h.kind==8||h.kind==9)&&flat&&c.r[15]<flatStack&&c.r[4]){
    if(h.kind==9){const float x=(real(c.r[4]+4)-320)/320;const int to=side(x);hudSay("sprite",rd32(c.r[4]),c.pr,x,real(c.r[4]+8));if(to){const u32 at=c.r[4]+4,was=rd32(at);wr32(c,at,U(_mm_set_ss(real(at)+to*wider()*320)));whole(c,h.was);wr32(c,at,was);return;}}
    else{const float a=real(c.r[4]+8),b=real(c.r[4]+12),d=real(c.r[4]+16);auto*m=(float*)c.xf;const float vx=m[0]*a+m[4]*b+m[8]*d+m[12],vy=m[1]*a+m[5]*b+m[9]*d+m[13],vz=m[2]*a+m[6]*b+m[10]*d+m[14],half=-vz*viewTan*4/3;
      if(half>0){const int to=side(vx/half);hudSay("model",c.r[4],c.pr,vx/half,vy/half);if(to){const float was=m[12];m[12]=was+to*wider()*-m[14]*viewTan*4/3;whole(c,h.was);m[12]=was;return;}}}}
  else if(h.kind==5){film=c.pr==game->film;if(film)idasRoad=3;flat=false;viewGrow=1;viewTan=(float)std::tan((rd32(c.r[4]+152)&0xffff)*3.14159265358979/65536);
    static FILE*say=getenv("IDAS_VIEWS")?fopen(getenv("IDAS_VIEWS"),"w"):nullptr;if(say){static std::unordered_map<u64,int>n;int&k=n[(u64)c.pr<<32|c.r[4]];if(k++%600==0)fprintf(say,"view %08x from %08x angle %u shape %.3f times %d frame %u\n",c.r[4],c.pr,rd32(c.r[4]+152),_mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)rd32(c.r[4]+184)))),k,(u32)(sh4_sched_now64()*60/200000000)),fflush(say);}
    if(idasFov!=100&&c.pr==game->race){ // the race: Sega's tests of what is visible use the numbers this routine works out, so they follow
      const u32 at=c.r[4]+152,a=rd32(at);const double half=(a&0xffff)*3.14159265358979/65536;
      if(half>0&&half<1.5){const double wide=std::min(std::atan(std::tan(half)*idasFov/100),1.2);viewGrow=(float)(std::tan(wide)/std::tan(half));wr32(c,at,(u32)(wide*65536/3.14159265358979));whole(c,h.was);wr32(c,at,a);return;}}}
  h.was(c);}
static int hookKind(u32 at){
  if(int k=own::kind(at))return k;
  if(!game)return 0;for(size_t i=0;i<game->courses.size();i++)if(game->courses[i].at==at)return 100+(int)i;for(u32 a:game->draw)if(a==at)return 1;for(u32 a:game->seen)if(a==at)return 2;return!at?0:at==game->mapTrees?3:at==game->drawTrees?4:at==game->useView?5:at==game->cardMoved?6:at==game->flat?7:at==game->model?8:at==game->sprite?9:at==game->bars?10:at==game->picture?11:at==game->photo?12:at==game->reset?13:0;}
