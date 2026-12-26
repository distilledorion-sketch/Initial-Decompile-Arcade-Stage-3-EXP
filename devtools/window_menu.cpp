#include "window_menu.h"
#include <algorithm>

namespace idas3 {
namespace {
constexpr int kMargin=2,kMark=4;        // a frame of one character on each side; ">" and "/" beside a name
void change_state(MenuWindow& w,WindowState s){w.state=s;if(s==WindowState::Opening)w.updates=0;}
MenuEntry& chosen(const MenuWindow& w){return *w.group->entries[static_cast<std::size_t>(w.group->chosen)];}
}   // namespace

void choose_next(MenuGroup& g){if(++g.chosen>=static_cast<int>(g.entries.size()))g.chosen=0;}
void choose_before(MenuGroup& g){if(--g.chosen<0)g.chosen=static_cast<int>(g.entries.size())-1;}

int width_of(const MenuWindow& w){
    int width=0;
    for(const MenuEntry* e:w.group->entries)width=std::max(width,e->name_length+kMark);
    return std::max(width,w.group->name_length+kMargin);
}
int height_of(const MenuWindow& w){
    return static_cast<int>(w.group->entries.size())*(w.blank_lines+1)+kMargin+(w.blank_lines==0?2:w.blank_lines);
}

void open(MenuWindow& w){if(w.root&&w.state==WindowState::Closed)change_state(w,WindowState::Opening);}
void close(MenuWindow& w){if(w.root&&w.state==WindowState::Open){change_state(w,WindowState::Leaving);w.then=Then::Close;}}
void activate(MenuWindow& w,WindowHelp& h){
    if(!w.root||w.state!=WindowState::Open)return;
    if(chosen(w).leaf)h.tell(WindowNews::LeafChosen);
    else{change_state(w,WindowState::Leaving);w.then=Then::EnterGroup;}
}
void go_back(MenuWindow& w,WindowHelp& h){
    if(!w.root||w.state!=WindowState::Open)return;
    if(!w.group->above)h.tell(WindowNews::BackFromRoot);
    else{change_state(w,WindowState::Leaving);w.then=Then::GoUp;}
}
void back_to_root(MenuWindow& w){if(w.root){w.group=w.root;w.root->chosen=0;}}

void update(MenuWindow& w,WindowHelp& h){
    if(!w.root)return;
    switch(w.state){
    case WindowState::Closed:break;
    case WindowState::Open:
        w.frame.width=width_of(w);
        w.frame.height=static_cast<int>(w.group->entries.size())+4;         // a slip: empty lines between the entries are not counted here. No menu has any
        h.draw_frame(w);
        for(std::size_t i=0;i<w.group->entries.size();++i)h.draw_entry(*w.group->entries[i],static_cast<int>(i)==w.group->chosen);
        break;
    case WindowState::Opening:
        if(w.updates<w.steps){w.frame.width=(width_of(w)-kMargin)*w.updates/w.steps+kMargin;w.frame.height=kMargin;}
        else{w.frame.height=(height_of(w)-kMargin)*(w.updates-w.steps)/w.steps+kMargin;w.frame.width=width_of(w);}
        h.draw_frame(w);
        if(w.updates>2*w.steps){change_state(w,WindowState::Open);h.tell(WindowNews::Open);}
        ++w.updates;
        break;
    case WindowState::Leaving:
        if(w.then==Then::Close){h.tell(WindowNews::Closed);change_state(w,WindowState::Closed);break;}
        if(w.then==Then::EnterGroup){w.group=static_cast<MenuGroup*>(&chosen(w));w.group->chosen=0;}
        else if(w.then==Then::GoUp)w.group=w.group->above;
        change_state(w,WindowState::Opening);
        break;
    }
}

// ---- The developer menu ---------------------------------------------------------------------------------------------------------------------------------

void enter_home(HomeScreen& s,MenuWindow& w){back_to_root(w);s.may_leave=0;open(w);s.locked=0;}

void update_home(HomeScreen& s,MenuWindow& w,DeskPanel k,WindowHelp& h){
    constexpr int kPatience=20,kPause=10;
    update(w,h);
    if(s.locked)return;
    const auto move=[&](DeskKey key,void (*choose)(MenuGroup&)){
        const auto step=[&]{if(w.root)choose(*w.group);};
        if(k.hits(key)){step();s.held=0;}
        if(k.holds(key)&&++s.held>=kPatience&&(s.held-kPatience)%kPause==0)step();
    };
    move(kDown,choose_next);
    move(kUp,choose_before);
    if(k.hits(kStart))activate(w,h);
    if(k.hits(kShot2))go_back(w,h);
}

void hear(HomeScreen& s,MenuWindow& w,WindowNews n){
    if(n==WindowNews::Closed)s.may_leave=1;
    else if(n==WindowNews::LeafChosen){close(w);s.locked=1;}
}

int chosen_screen(const HomeScreen& s,const MenuWindow& w){
    if(s.may_leave!=1)return kNothingChosen;
    if(!w.root||!chosen(w).leaf)return kNotReady;
    return chosen(w).number;
}

void update_developer_menu(const HomeScreen& s,const MenuWindow& w,const Desk& d,ScreenList& l){
    l.run();
    if(l.on()!=kHomeScreen){                                // START of the SECOND joystick leaves a test screen: "2P Start to Exit"
        if(d.second.hits(kStart))l.change_to(kHomeScreen);
        return;
    }
    const int choice=chosen_screen(s,w);
    if(choice==kGameScreen)l.leave_for_the_game();
    else if(choice>=0)l.change_to(choice);
}
}   // namespace idas3
