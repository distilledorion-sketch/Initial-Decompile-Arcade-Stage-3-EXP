// needs: devtools/window_menu.cpp
// The developer menu: its window opening, closing and changing groups under random input, what it draws, and which screen it starts.
//   devtools_window_menu_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../devtools/window_menu.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kHome=0x0d010000,kRoot=kHome+28,kWindow=kHome+104,kHeard=0x0d010200,kEntries=0x0d011000,kSeq=0x0d013000,kOn=0x0d013100,kNodes=0x0c2f4b98,kKeys=0x0c92ece0;
constexpr u32 kFrame=0x0c02aa60,kPrint=0x0c1faae0,kChange=0x0c023500,kRun=0x0c023480,kEntryText=0x0c2428c8,kEnding=0x0c2428d8;
Harness t;Memory& m=t.m;CallLog calls{t.cpu};
struct Tree{MenuGroup groups[4];MenuEntry leaves[24];std::vector<std::pair<u32,MenuEntry*>> all;
    u32 address(const MenuEntry* e)const{for(auto& p:all)if(p.second==e)return p.first;return 0;}
    MenuEntry* entry(u32 a)const{for(auto& p:all)if(p.first==a)return p.second;return nullptr;}
} tree;
struct Help final:WindowHelp{
    HomeScreen& s;MenuWindow& w;Help(HomeScreen& a,MenuWindow& b):s(a),w(b){}
    void tell(WindowNews n)override{hear(s,w,n);}
    void draw_frame(const MenuWindow& v)override{calls.made(kFrame,v.frame.x,v.frame.y,v.frame.width,v.frame.height,tree.address(v.group)+0x500000);}
    void draw_entry(const MenuEntry& e,bool c)override{calls.made(kPrint,kEntryText,c?0x0c2428d0:0x0c2428d4,tree.address(&e)+0x500000);calls.made(kPrint,kEnding,e.leaf?0x0c2428c4:0x0c2428dc);}
};
struct Screens final:ScreenList{
    void run()override{calls.made(kRun,kSeq+28);}int on()override{return int(m.r32(kOn+16));}void change_to(int n)override{calls.made(kChange,kSeq+28,n);}void leave_for_the_game()override{m.w32(kSeq+20,m.r32(kSeq+20)|1);}
};
void group_in_memory(u32 at){for(u32 o=0;o<76;o+=4)m.w32(at+o,0);m.w32(at+60,at+28);m.w8(at+72,1);}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_window_menu_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kSeq,80,"list of screens"}};t.prepare();c.stubs={{kFrame,0},{kPrint,0},{0x0c1fa9e0,0}};calls.replace(kChange,2);calls.replace(kRun,1);
    c.watches.push_back({kFrame,[&](Cpu& r){calls.original.push_back({kFrame,m.r32(r.r[4]),m.r32(r.r[4]+4),m.r32(r.r[4]+8),m.r32(r.r[4]+12),r.r[5]});}});
    c.watches.push_back({kPrint,[&](Cpu& r){if(r.r[4]==kEntryText)calls.original.push_back({kPrint,r.r[4],r.r[5],r.r[6]});else if(r.r[4]==kEnding)calls.original.push_back({kPrint,r.r[4],r.r[5]});}});
    MenuWindow w{};HomeScreen s{};Help help(s,w);Screens screens;std::uint16_t held=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%400==0){                                       // a new menu: a root and up to three groups below one another, leaves everywhere
            tree.all.clear();for(auto& g:tree.groups)g=MenuGroup{};u32 at=kEntries;int leaf=0;const int depth=t.integer(1,4);
            for(int g=0;g<depth;++g){const u32 a=g?at:kRoot;if(g)at+=0x100;group_in_memory(a);tree.all.push_back({a,&tree.groups[g]});}
            for(u32 o=104;o<180;o+=4)m.w32(kHome+o,0);
            for(int g=0;g<depth;++g){const u32 group=tree.all[u32(g)].first;const int count=t.integer(1,5),below=g+1<depth?t.integer(0,count-1):-1;
                for(int k=0;k<count;++k){u32 item;MenuEntry* e;if(k==below){item=tree.all[u32(g+1)].first;e=&tree.groups[g+1];e->leaf=false;}else{item=at;at+=0x40;e=&tree.leaves[leaf];e->leaf=true;e->number=leaf++;for(u32 o=0;o<32;o+=4)m.w32(item+o,0);m.w32(item+20,1);m.w32(item+28,u32(e->number));tree.all.push_back({item,e});}
                    e->above=&tree.groups[g];tree.groups[g].entries.push_back(e);c.r[4]=group;c.r[5]=item;c.call(0x0c025460,kStack);}}
            for(auto& p:tree.all){p.second->name_length=t.integer(0,30);m.w32(p.first,p.first+0x500000);m.w32(p.first+4,u32(p.second->name_length));}
            const int lines=t.chance(80)?0:t.integer(1,3);w=MenuWindow{&tree.groups[0],&tree.groups[0],{5,10,0,0},t.integer(1,8),lines,WindowState::Closed,Then::Close,0};s=HomeScreen{0,t.integer(0,30),0};
            m.w32(kHome+24,0x0c383fdc);m.w32(kWindow+4,1);m.w32(kWindow+8,4);m.w32(kWindow+12,kHeard);m.w32(kHeard,kHome+24);m.w32(kWindow+16,kRoot);m.w32(kWindow+20,kRoot);m.w32(kWindow+24,5);m.w32(kWindow+28,10);m.w32(kWindow+40,u32(w.steps));m.w32(kWindow+44,u32(lines));m.w32(kHome+172,u32(s.held));
        }
        if(t.chance(4))held=0;else if(t.chance(4))held=t.pick({kDown,kUp});DeskPanel k{held,u16(t.chance(4)?1<<t.integer(0,7):0)};if(t.chance(2))k.pressed=kStart;if(t.chance(1))k.pressed=kShot2;m.w8(kKeys,k.held&255);m.w8(kKeys+32,k.pressed&255);
        c.r[4]=kHome;const bool again=i%400==0||(w.state==WindowState::Closed&&t.chance(20));if(again){c.call(0x0c078f00,kStack);enter_home(s,w);}else if(t.chance(3)){c.r[4]=kWindow;c.call(0x0c0562a0,kStack);close(w);}
        c.r[4]=kHome;c.call(0x0c078f40,kStack);update_home(s,w,k,help);++t.compared;
        // The same window?
        bool same=calls.same("home",i)&&m.r32(kWindow+20)==tree.address(w.group)&&s32(m.r32(kWindow+48))==s32(w.state)&&(w.state!=WindowState::Leaving||s32(m.r32(kWindow+52))==s32(w.then))&&(w.state!=WindowState::Opening||s32(m.r32(kWindow+56))==w.updates)&&
            !std::memcmp(m.at(kWindow+24,4),&w.frame,16)&&!std::memcmp(m.at(kHome+168,4),&s,12)&&m.r32(m.r32(kWindow+20)+64)==tree.address(w.group->entries[u32(w.group->chosen)]);
        c.r[4]=kHome;const int choice=s32(c.call(0x0c079080,kStack));same=same&&choice==chosen_screen(s,w);
        if(!same){std::printf("the menus differ in case %llu: state %d, readable %d; choice %d, readable %d\n",(unsigned long long)i,int(m.r32(kWindow+48)),int(w.state),choice,chosen_screen(s,w));return 1;}
        Desk d{};d.second.pressed=u16(t.chance(20)?1<<t.integer(0,7):0);d.first.pressed=u16(t.rng());m.w8(kKeys+96,d.second.pressed&255);m.w32(kSeq+72,kHome);m.w32(kSeq+20,t.rng()&~1u);m.w32(kSeq+28+36,kOn);m.w32(kOn+16,u32(t.pick({0,0,0,1,5})));m.w32(kNodes,kNodes);m.w32(kNodes+4,kNodes);
        if(!t.compare("screens",i,[&]{c.r[4]=kSeq;c.call(0x0c087880,kStack);return 0u;},[&]{update_developer_menu(s,w,d,screens);return 0u;})||!calls.same("screens",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the developer menu",(unsigned long long)cases);t.report(0x0c056100,0x0c056800,summary,start);
}
