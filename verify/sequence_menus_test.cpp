// needs: sequence/selection_flow.cpp
// Compares how the menus follow each other, and which menus there are, with sequence/selection_flow.cpp.
//   sequence_menus_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../sequence/selection_flow.h"
#include <algorithm>
using namespace verify;
using idas3::MenuKind;using idas3::SelectionKind;
namespace {
constexpr u32 kSelection=0x0d010000,kSteps=0x0d011000,kMenus=0x0d018000,kStepTable=0x0d01f000,kMenuTable=0x0d01f100,kEnd=0x0d01f200,
    kOpenStep=0x0c11bb20,kCloseStep=0x0c0ff000,kOpenMenu=0x0c0ff100,kRunMenu=0x0c0ff200,kCloseMenu=0x0c0ff300;
constexpr int kMostSteps=5,kMostMenus=5;
u32 step_at(int s){return kSteps+0x200*u32(s);}
u32 menu_at(int s,int k){return kMenus+0x400*u32(s)+0x40*u32(k);}

struct Flow final:idas3::SelectionHost{
    Memory& m;CallLog& calls;int steps=0,menus[kMostSteps]{},step_number[kMostSteps]{},menu_number[kMostSteps][kMostMenus]{};u32 wants=0;
    Flow(Memory& a,CallLog& c):m(a),calls(c){}
    int at(int step)const{for(int s=0;s<steps;++s)if(step_number[s]==step)return s;return -1;}
    u32 menu(int step,int menu)const{const int s=at(step);for(int k=0;k<menus[s];++k)if(menu_number[s][k]==menu)return menu_at(s,k);return 0;}
    void open_step(int s)override{calls.made(kOpenStep,step_at(at(s)));}
    void close_step(int s)override{calls.made(kCloseStep,step_at(at(s)));}
    void open_menu(int s,int k)override{calls.made(kOpenMenu,menu(s,k));}
    void run_menu(int s,int k,u32& r)override{calls.made(kRunMenu,menu(s,k));r|=wants;}
    void close_menu(int s,int k)override{calls.made(kCloseMenu,menu(s,k));}
};

// ---- Which menus a step has: run the original routine that opens it, with everything it calls replaced ------------------------------------
struct Opening {int step;bool two_players;u32 from,to;};
constexpr Opening kOpenings[]={{0,false,0x0c1735e0,0x0c173940},{1,false,0x0c173d20,0x0c1744e0},{2,false,0x0c1749a0,0x0c174ce0},{3,false,0x0c11bf20,0x0c11cbc0},{4,false,0x0c11cfe0,0x0c11d360},{5,false,0x0c11d720,0x0c11ddc0},
    {6,false,0x0c11e260,0x0c11ef00},{7,false,0x0c11f400,0x0c11fb80},{8,false,0x0c120080,0x0c120c00},{9,false,0x0c121040,0x0c121500},{10,false,0x0c121900,0x0c121fa0},{12,false,0x0c122360,0x0c1231e0},
    {3,true,0x0c11bf20,0x0c11cbc0},{4,true,0x0c11cfe0,0x0c11d360},{5,true,0x0c11d720,0x0c11ddc0},{6,true,0x0c11e260,0x0c11ef00},{7,true,0x0c11f400,0x0c11fb80},{8,true,0x0c120080,0x0c120c00},{9,true,0x0c121040,0x0c121500},{10,true,0x0c136600,0x0c1367e0}};
struct Constructor {u32 routine;MenuKind kind;};
constexpr Constructor kConstructors[]={{0x0c175580,MenuKind::Lobby},{0x0c175dc0,MenuKind::LobbyWait},{0x0c16ec80,MenuKind::Challenge},{0x0c171460,MenuKind::AcceptChallenges},{0x0c0fbb20,MenuKind::CardReader},{0x0c0ffde0,MenuKind::BuyCard},
    {0x0c1031c0,MenuKind::RenewCard},{0x0c105900,MenuKind::OldCard},{0x0c12bda0,MenuKind::Maker},{0x0c12d1e0,MenuKind::Car},{0x0c123b60,MenuKind::Transmission},{0x0c129240,MenuKind::TuningCourse},{0x0c1263e0,MenuKind::Name},{0x0c16fd80,MenuKind::CardColour},{0x0c124fa0,MenuKind::GameMode},
    {0x0c114200,MenuKind::Course},{0x0c131020,MenuKind::Opponent},{0x0c0ff120,MenuKind::CardInfo},{0x0c132600,MenuKind::SaveCard},{0x0c1097e0,MenuKind::CardDetails},{0x0c10e500,MenuKind::NewCardCheck},{0x0c10e9c0,MenuKind::RenewedCardCheck},{0x0c1235a0,MenuKind::End}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: sequence_menus_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelection,128,"selection"},{kSteps,0x200*kMostSteps,"steps"},{kMenus,0x400*kMostSteps,"menus"}};t.prepare();CallLog calls{t.cpu};Flow flow{m,calls};
    for(u32 r:{0x0c0d42c0u,0x0c055d60u,0x0c1baf40u,0x0c1bb460u})calls.replace(r,-1);calls.replace({kCloseStep,kOpenMenu,kRunMenu,kCloseMenu},1);
    for(u32 at=0;at<64;at+=8){m.w32(kStepTable+at,0xffd4);m.w32(kMenuTable+at,0);}
    m.w32(kStepTable+20,kOpenStep);m.w32(kStepTable+28,0x0c11b900);m.w32(kStepTable+36,kCloseStep);m.w32(kMenuTable+20,kOpenMenu);m.w32(kMenuTable+28,kRunMenu);m.w32(kMenuTable+36,kCloseMenu);
    // opening a step really creates its menus anew; here they are only reset, and the original then looks for the wanted one
    t.cpu.watches.push_back({kOpenStep,[&](Cpu& c){calls.original.push_back({kOpenStep,c.r[4]});++calls.seen[kOpenStep];const int s=int(c.r[4]-kSteps)/0x200;m.w32(c.r[4]+36,menu_at(s,0));for(int k=0;k<flow.menus[s];++k)m.w32(menu_at(s,k)+20,0);}});
    t.cpu.watches.push_back({kRunMenu,[&](Cpu& c){m.w32(c.r[4]+20,m.r32(c.r[4]+20)|flow.wants);}});
    static Harness h;bool mapping=false;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%60==0){
            flow.steps=t.integer(1,kMostSteps);int number=t.integer(0,2);
            for(int s=0;s<flow.steps;++s){
                flow.step_number[s]=number;number+=t.integer(1,2);flow.menus[s]=t.integer(1,kMostMenus);int k_number=t.integer(0,1);const u32 at=step_at(s);
                m.w32(at,kEnd+16*u32(s));m.w32(at+4,menu_at(s,0));m.w32(at+36,menu_at(s,t.integer(0,flow.menus[s]-1)));m.w32(at+48,s+1<flow.steps?step_at(s+1)+44:kEnd+0x80);m.w32(at+56,kStepTable);m.w32(at+60,u32(flow.step_number[s]));m.w32(at+64,0);
                for(int k=0;k<flow.menus[s];++k){const u32 n=menu_at(s,k);flow.menu_number[s][k]=k_number;m.w32(n+4,k+1<flow.menus[s]?menu_at(s,k+1):kEnd+16*u32(s));m.w32(n+12,kMenuTable);m.w32(n+16,u32(k_number));m.w32(n+20,0);k_number+=t.integer(1,2);}
            }
            m.w32(kSelection,kEnd+0x80);m.w32(kSelection+4,step_at(0)+44);m.w32(kSelection+36,step_at(t.integer(0,flow.steps-1))+44);m.w32(kSelection+64,0);
        }
        const u32 to=u32(t.chance(85)?flow.step_number[t.integer(0,flow.steps-1)]:t.integer(0,12))<<24|u32(t.integer(0,6))<<16;
        flow.wants=t.chance(45)?0:t.chance(80)?t.pick({1u,8u,32u,to|4u,to|4u,to|4u}):to|(t.rng()&(1u|4u|8u|32u|64u));
        if(!t.compare("menus",i,[&]{t.cpu.r[4]=kSelection;return t.cpu.call(0x0c118f60,kStack)*0;},[&]{
            idas3::Menu menus[kMostSteps][kMostMenus];idas3::Step steps[kMostSteps];
            for(int s=0;s<flow.steps;++s){for(int k=0;k<flow.menus[s];++k)menus[s][k]={flow.menu_number[s][k],m.r32(menu_at(s,k)+20)};steps[s]={flow.step_number[s],m.r32(step_at(s)+64),menus[s],flow.menus[s],int(m.r32(step_at(s)+36)-menu_at(s,0))/0x40};}
            idas3::Selection selection{steps,flow.steps,int(m.r32(kSelection+36)-kSteps)/0x200,m.r32(kSelection+64)};
            idas3::run_selection(selection,flow);
            for(int s=0;s<flow.steps;++s){for(int k=0;k<flow.menus[s];++k)m.w32(menu_at(s,k)+20,menus[s][k].requests);m.w32(step_at(s)+64,steps[s].requests);m.w32(step_at(s)+36,menu_at(s,steps[s].current));}
            m.w32(kSelection+36,step_at(selection.current)+44);m.w32(kSelection+64,selection.requests);return 0u;
        })||!calls.same("menus",i))return 1;
    }
    // the map
    mapping=true;Memory& n=h.m;n.load_image(argv[1]);h.cpu.coverage=&t.covered;
    u32 room=0;std::vector<std::pair<int,u32>> made;std::vector<u32> list;const u32 object=0x0d100000,table=0x0d101000,append=0x0c0ff000;
    std::unordered_set<u32> code;const auto replace_calls=[&](u32 from,u32 to){for(u32 a=from;a<to;a+=4){const u32 v=n.r32(a);if(v>=0x0c020000&&v<0x0c230000&&!(v&1)&&(v<from||v>=to)&&v!=0x0c221fc0)code.insert(v);}};
    for(const auto& o:kOpenings)replace_calls(o.from,o.to);replace_calls(0x0c1192e0,0x0c11a0c0);replace_calls(0x0c11a140,0x0c11a2c0);replace_calls(0x0c135a00,0x0c136480);replace_calls(0x0c11a4a0,0x0c11a620);code.erase(append);
    bool linked=false,reader=false;
    for(u32 r:code){h.cpu.stubs.push_back({r,0});const std::size_t at=h.cpu.stubs.size()-1;h.cpu.watches.push_back({r,[&,r,at](Cpu& c){u32 result=c.r[4];
        if(r==0x0c021960||r==0x0c021ee0||(result>>24)!=0x0d){result=0x0d110000+(room+=0x1000);}
        else if(r==0x0c160160)result=linked;else if(r==0x0c0b0ae0)result=reader;else if(r==0x0c141ec0)result=0;
        else for(const auto& k:kConstructors)if(k.routine==r){made.push_back({int(k.kind)<<8|int(c.r[5]),result});}
        for(u32 k:{0x0c173400u,0x0c173b20u,0x0c1747a0u,0x0c11bd20u,0x0c11cde0u,0x0c11d520u,0x0c11e060u,0x0c11f200u,0x0c11fe80u,0x0c1364a0u,0x0c120e40u,0x0c121700u})if(r==k)made.push_back({100<<8|int(c.r[5]),result});
        h.cpu.stubs[at].second=result;}});}
    h.cpu.stubs.push_back({append,0});h.cpu.watches.push_back({append,[&](Cpu& c){list.push_back(c.r[5]);}});
    n.w32(object+32,table);n.w32(table+24,0);n.w32(table+28,append);
    for(const auto& o:kOpenings)for(int again=0;again<4;++again){
        linked=again&1;reader=again&2;for(u32 a=0;a<0x1000;a+=4)n.w32(object+256+a%0x300,object+0x400);n.w32(object+76,object+0x600);n.w32(object+64+40,object+0x600);n.w32(object+0x600+44,object+0x700);n.w32(object+64,0);n.w8(object+108,1);
        for(u32 a=0x0d110000;a<0x0d140000;a+=4)n.w32(a,0);room=0;made.clear();list.clear();n.w32(0x0c31c99c,o.two_players?3:u32(t.integer(0,2)));n.w32(0x0c31ce18+16,1);n.w32(0x0c31ce18+20,0);n.w8(0x0c31ce44,u32(t.integer(0,2)));
        h.cpu.r[4]=object;h.cpu.call(o.from,kStack);
        idas3::MenuEntry e[idas3::kMaxMenus]{};const int count=idas3::menus_of_step(o.step,o.two_players,reader,e);bool same=count==int(list.size());
        for(int k=0;same&&k<count;++k){
            same=e[k].step==o.step;for(u32 j=0;j<4;++j)same&=n.r32(list[u32(k)]+32+4*j)==e[k].to[j];
            const auto by=std::find_if(made.begin(),made.end(),[&](const auto& x){return x.second+44==list[u32(k)];});same&=by!=made.end()&&by->first==(int(e[k].kind)<<8|e[k].number);
        }
        if(!same){std::printf("MISMATCH in the menus of step %d%s\n",o.step,o.two_players?" for two players":"");return 1;}
    }
    // and the steps of every selection
    struct Kind {SelectionKind kind;u32 from;};
    for(const Kind& k:{Kind{SelectionKind::First,0x0c1192e0},Kind{SelectionKind::Mode,0x0c11a140},Kind{SelectionKind::Rival,0x0c11a4a0},Kind{SelectionKind::TwoPlayers,0x0c135a00}})for(int again=0;again<4;++again){
        linked=again&1;reader=again&2;made.clear();list.clear();h.cpu.r[4]=object;h.cpu.call(k.from,kStack);
        int steps[idas3::kMaxSteps]{};const int count=idas3::steps_of_selection(k.kind,linked,reader,steps);bool same=count==int(list.size());
        for(int j=0;same&&j<count;++j){const auto by=std::find_if(made.begin(),made.end(),[&](const auto& x){return x.second+44==list[u32(j)];});same&=by!=made.end()&&by->first==(100<<8|steps[j]);}
        if(!same){std::printf("MISMATCH in the steps of selection %d\n",int(k.kind));return 1;}
    }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",mapping?h.cpu.where:t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of made-up selections",(unsigned long long)cases);t.report(0x0c118f60,0x0c119040,summary,start);
}
