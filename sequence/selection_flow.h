// The way through the menus before a race. The menus themselves are in story/selection.h and in cards/; this is what connects them.
//
// A selection is a list of steps, and a step is a list of menus that share their pictures. One menu runs at a time. When it is finished it leaves
// a request, and whoever is above it carries it out: the step if the next menu is its own, the selection if it is in another step.
#pragma once
#include "../story/selection.h"

namespace idas3 {

// ---- Requests ------------------------------------------------------------------------------------------------------------------------
// kNextMenu, kJumpToMenu, kNextStep and kSelectionDone are in story/selection.h. Two more bits are used between the levels:
constexpr std::uint32_t kIsOpen=2;      // this menu or step has been opened
constexpr std::uint32_t kMenuWanted=16; // to a step: open with the menu named in the upper half, not with the first one

struct Menu {std::int32_t number;std::uint32_t requests;};
struct Step {
    std::int32_t number;std::uint32_t requests;
    Menu* menus;int count,current;
};
struct Selection {
    Step* steps;int count,current;
    std::uint32_t requests;             // kSelectionDone once everything has been chosen
};
struct SelectionHost {
    virtual void open_step(int step)=0;                                     // loads the pictures of all its menus
    virtual void close_step(int step)=0;
    virtual void open_menu(int step,int menu)=0;
    virtual void run_menu(int step,int menu,std::uint32_t& requests)=0;     // one update
    virtual void close_menu(int step,int menu)=0;
protected:
    ~SelectionHost()=default;
};
void run_selection(Selection& s,SelectionHost& host);                       // 0C118F60, once per update; 0C11B900, 0C11BB20, 0C023480

// ---- The map -------------------------------------------------------------------------------------------------------------------------
// A menu is known by its step and its number in it: 0x302 is menu 2 of step 3. The class names of the steps are the original's.

enum class MenuKind {
    Lobby,LobbyWait,                    // two cabinets: is somebody there?
    Challenge,                          // do you want to challenge him?
    AcceptChallenges,                   // or be challenged later?
    CardReader,BuyCard,RenewCard,OldCard,                                   // OldCard: from an earlier version of the game
    Maker,Car,Transmission,TuningCourse,Name,
    CardColour,                         // (?) the colour of a car that has several paints in the new version
    CardDetails,NewCardCheck,RenewedCardCheck,                              // what is on the card
    GameMode,Course,Opponent,
    CardInfo,SaveCard,                  // left over: a card after the race. The step that holds them (iSelMainAfter) is made at 0C11A620, and no call or pointer in the program leads there
    End                                 // no menu at all: it reports that the selection is done
};
struct MenuEntry {
    std::uint8_t step,number;
    MenuKind kind;
    std::uint16_t to[4];                // where it can lead other than to the next one; what decides is in the menu
};
constexpr int kMaxMenus=5;
int menus_of_step(int step,bool two_players,bool card_reader,MenuEntry (&out)[kMaxMenus]);

enum class SelectionKind {
    First,                              // 0C1192E0 iSelMain01: from the card to the transmission
    Mode,                               // 0C11A140 iSelMain0102: story, time attack or Bunta
    Rival,                              // 0C11A4A0: story: course and opponent
    TwoPlayers                          // 0C135A00 iSelVsMain: the host of a race between two players. A challenger is asked before he has a car
};
constexpr int kMaxSteps=9;
int steps_of_selection(SelectionKind kind,bool linked_cabinet,bool card_reader,int (&out)[kMaxSteps]);
}   // namespace idas3
