// The developers' menu in a frame: "USER SEQUENCE" and the list of folders in the sprite viewer. A group can hold leaves and further groups. The frame grows to the
// right for eight updates, then downwards for eight, and vanishes at once.
#pragma once
#include "desk.h"
#include <vector>

namespace idas3 {

struct MenuGroup;
struct MenuEntry {
    std::int32_t name_length;
    MenuGroup* above;                   // the group it is in
    bool leaf;                          // groups are shown with a "/" behind the name
    std::int32_t number;                // the screen a leaf of the developer menu stands for
};
struct MenuGroup : MenuEntry {std::vector<MenuEntry*> entries;int chosen;};
void choose_next(MenuGroup& g);         // 0C0254C0  from the last one to the first
void choose_before(MenuGroup& g);       // 0C025520

enum class WindowState : std::int32_t {Closed,Open,Opening,Leaving};
enum class WindowNews : std::int32_t {Closed,Open,LeafChosen,BackFromRoot};
enum class Then : std::int32_t {Close,EnterGroup,GoUp};
struct MenuWindow {                     // 64 bytes in the original
    MenuGroup* root;
    MenuGroup* group;                   // the one that is shown
    struct {std::int32_t x,y,width,height;} frame;          // in characters
    std::int32_t steps,blank_lines;     // 8 updates; empty lines between the entries
    WindowState state;
    Then then;                          // after it has closed
    std::int32_t updates;
};
struct WindowHelp {
    virtual void tell(WindowNews n)=0;  // 0C0561E0  everybody who listens, the last one first
    virtual void draw_frame(const MenuWindow& w)=0;         // 0C02AA60  with the name of the group as title
    virtual void draw_entry(const MenuEntry& e,bool chosen)=0;
protected:
    ~WindowHelp()=default;
};
int width_of(const MenuWindow& w);      // 0C056140
int height_of(const MenuWindow& w);     // 0C0561A0
void open(MenuWindow& w);               // 0C056260
void close(MenuWindow& w);              // 0C0562A0
void activate(MenuWindow& w,WindowHelp& h);                 // 0C0562E0
void go_back(MenuWindow& w,WindowHelp& h);                  // 0C056340
void back_to_root(MenuWindow& w);       // 0C0563E0
void update(MenuWindow& w,WindowHelp& h);                   // 0C056400

// ---- The developer menu ----------------------------------------------------------------------------------------------------------------------------------
struct HomeScreen {std::int32_t may_leave,held,locked;};    // ATestMenu, from 168 bytes into the object. The window is at 104
void enter_home(HomeScreen& s,MenuWindow& w);               // 0C078F00
void update_home(HomeScreen& s,MenuWindow& w,DeskPanel k,WindowHelp& h);                    // 0C078F40
void hear(HomeScreen& s,MenuWindow& w,WindowNews n);        // 0C079100  a leaf closes the window, and only when it is gone the screen may start
constexpr int kNothingChosen=-1,kNotReady=-2;
int chosen_screen(const HomeScreen& s,const MenuWindow& w); // 0C079080

constexpr int kHomeScreen=0,kGameScreen=1;                  // numbers of the first two leaves; 2 is the Car Viewer, and so on in the order of startup/README.md
struct ScreenList {
    virtual void run()=0;               // the screen that is on
    virtual int on()=0;
    virtual void change_to(int number)=0;
    virtual void leave_for_the_game()=0;
protected:
    ~ScreenList()=default;
};
void update_developer_menu(const HomeScreen& s,const MenuWindow& w,const Desk& d,ScreenList& l);            // 0C087880
}   // namespace idas3
