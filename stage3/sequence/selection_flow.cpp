#include "selection_flow.h"

namespace idas3 {

// ---- Requests ------------------------------------------------------------------------------------------------------------------------

namespace {
Menu& current_menu(Step& s){return s.menus[s.current];}
Step& current_step(Selection& s){return s.steps[s.current];}

void close_menu(Step& s,SelectionHost& host){
    current_menu(s).requests=0;
    host.close_menu(s.number,current_menu(s).number);
}
void close_step(Selection& s,SelectionHost& host){
    current_step(s).requests=0;
    host.close_step(current_step(s).number);
}

// A menu that is not there changes nothing. Going to the menu that is already running closes it and opens it again.
void go_to_menu(Step& s,int number,SelectionHost& host){
    for(int i=0;i<s.count;++i)if(s.menus[i].number==number){close_menu(s,host);s.current=i;return;}
}
void go_to_step(Selection& s,int number,SelectionHost& host){
    for(int i=0;i<s.count;++i)if(s.steps[i].number==number){close_step(s,host);s.current=i;return;}
}

void open_step(Step& s,SelectionHost& host){
    host.open_step(s.number);
    s.current=0;
    if(!(s.requests&kMenuWanted))return;
    const int wanted=static_cast<int>(s.requests>>16&0xff);
    for(int i=0;i<s.count;++i)if(s.menus[i].number==wanted){
        s.current=i;
        s.requests&=0xffff&~kMenuWanted;
        return;
    }                                                       // "jumpCheck:error?": it stays with the first menu, and with the request
}

void run_menu(Step& s,SelectionHost& host){
    Menu& menu=current_menu(s);
    if(!(menu.requests&kIsOpen)){menu.requests|=kIsOpen;host.open_menu(s.number,menu.number);}
    host.run_menu(s.number,menu.number,menu.requests);
    if(menu.requests&kNextMenu){close_menu(s,host);s.current=(s.current+1)%s.count;}
}

void run_step(Step& s,SelectionHost& host){
    run_menu(s,host);
    const std::uint32_t requests=current_menu(s).requests;
    if(requests&kJumpToMenu){
        current_menu(s).requests=requests&(0xffff&~kJumpToMenu);
        // A slip: the wanted step is compared with the number of the running menu, not with that of this step. So a jump inside a step nearly
        // always goes the long way round: the step is closed, loaded again, and opened with the wanted menu.
        if(static_cast<int>(requests>>24)==current_menu(s).number)go_to_menu(s,static_cast<int>(requests>>16&0xff),host);
        else{
            close_menu(s,host);
            s.requests|=(requests&0xffff0000)|kJumpToMenu;
        }
    }
    if(requests&kSelectionDone){close_menu(s,host);s.requests|=kSelectionDone;}
    else if(requests&kNextStep){close_menu(s,host);s.requests|=kNextMenu;}                  // to the selection, a step is what a menu is to the step
}
}   // namespace

void run_selection(Selection& s,SelectionHost& host){
    Step& step=current_step(s);
    if(!(step.requests&kIsOpen)){step.requests|=kIsOpen;open_step(step,host);}
    run_step(step,host);
    if(step.requests&kNextMenu){close_step(s,host);s.current=(s.current+1)%s.count;}

    const std::uint32_t requests=current_step(s).requests;
    if(requests&kJumpToMenu){
        current_step(s).requests=requests&(0xffff&~kJumpToMenu);
        go_to_step(s,static_cast<int>(requests>>24),host);
        current_step(s).requests|=(requests&0xffff0000)|kMenuWanted;
    }
    if(requests&kSelectionDone){close_step(s,host);s.requests|=kSelectionDone;}
}

// ---- The map -------------------------------------------------------------------------------------------------------------------------

namespace {
using K=MenuKind;
constexpr MenuEntry kMenus[]={
    {0,0,K::Lobby,{0x100,0x200}},       // somebody to challenge; nobody
    {0,1,K::LobbyWait,{0x100,0x200}},   // 0x100 only leads back to the lobby, because of the slip in run_step(); the lobby then asks for it properly
    {1,0,K::Challenge,{0x300,0x200}},   // on to the card, or, if the other one has gone: accept challenges yourself?
    {2,1,K::AcceptChallenges,{0x300}},
    {4,0,K::Maker,{0x801}},             // it never uses this
    {5,0,K::Car,{0x400,0x801}},         // the brake leads back to the maker
    {6,0,K::Transmission,{0x602,0x802}},                    // an old card at the shop: the name; done
    {6,1,K::TuningCourse,{0x802,0x700}},                    // done; the car needs a colour first
    {6,2,K::Name,{0x801,0x802}},        // a new card; a renewed one
    {7,0,K::CardColour,{0x800,0x802}},
    {8,0,K::CardDetails,{}},{8,1,K::NewCardCheck,{}},{8,2,K::RenewedCardCheck,{}},
    {9,0,K::GameMode,{}},{9,3,K::End,{}},
    {12,0,K::CardInfo,{}},{12,1,K::BuyCard,{}},{12,2,K::Name,{0xc02,0xc04}},{12,4,K::SaveCard,{0xc02}},{12,5,K::End,{}}
};
// Step 3, the card reader. The menu decides by what is on the card: in order, its details; all 51 games used; an older version; a colour is missing.
constexpr MenuEntry kReader[]={{3,0,K::CardReader,{0x800,0x302,0x303,0x700}},{3,1,K::BuyCard,{}},{3,2,K::RenewCard,{0x600,0x600}},{3,3,K::OldCard,{0x801}}};
// With a second player waiting there is no time for new cards, and a renewed one is not asked for its transmission again.
constexpr MenuEntry kReaderForTwo[]={{3,0,K::CardReader,{0x800,0x302,0x303,0x700}},{3,2,K::RenewCard,{0x802,0x700}},{3,3,K::OldCard,{0x801}}};
constexpr MenuEntry kRivals[]={{10,0,K::Course,{}},{10,1,K::Opponent,{}},{10,3,K::End,{}}};
}   // namespace

int menus_of_step(int step,bool two_players,bool card_reader,MenuEntry (&out)[kMaxMenus]){
    int n=0;
    const auto add=[&](const MenuEntry& e){if(e.step==step)out[n++]=e;};
    if(step==3){if(two_players)for(const auto& e:kReaderForTwo)add(e);else for(const auto& e:kReader)add(e);}
    else if(step==10){if(two_players)add({10,0,K::End,{}});else for(const auto& e:kRivals)add(e);}
    else for(const auto& e:kMenus)add(e);
    if((step==1||step==2)&&!card_reader)out[0].to[0]=0x400;                                 // without a card reader it begins with the makers
    if(!two_players)return n;
    if(step==4)out[0].to[0]=0x803;                          // a menu that does not exist; harmless, because it is never used
    if(step==5)out[0].to[1]=0;
    if(step==6){n=1;out[0].to[0]=out[0].to[1]=0;}           // only the transmission
    if(step==9)n=0;
    return n;
}

int steps_of_selection(SelectionKind kind,bool linked_cabinet,bool card_reader,int (&out)[kMaxSteps]){
    int n=0;
    if(kind==SelectionKind::Mode)out[n++]=9;
    else if(kind==SelectionKind::Rival)out[n++]=10;
    else{
        const bool first=kind==SelectionKind::First;
        if(first&&linked_cabinet)for(int step=0;step<3;++step)out[n++]=step;
        if(card_reader)out[n++]=3;
        for(int step=4;step<9;++step)out[n++]=step;
        if(!first)out[n++]=10;
    }
    return n;
}
}   // namespace idas3
