#include "starts.h"
#include "../story/selection.h"

namespace idas3 {

namespace {
constexpr std::int8_t kKeep=-1,kMenu=80,kReal=60;
constexpr std::int8_t kMenuSet=static_cast<std::int8_t>(Sounds::Menus),kResultSet=static_cast<std::int8_t>(Sounds::Result);
constexpr std::int16_t kNoClock=0;
constexpr std::int16_t shown(int seconds){return static_cast<std::int16_t>(menu_time(seconds));}
constexpr std::int16_t kFourteen=shown(10);                                 // the same 879 updates are 10 in a menu and 14 after a race
}   // namespace

const ScreenStart kScreenStarts[]={
    // Before the race                              clock         second sounds      tune           cursor
    {0x0c12c800,"maker",                             kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::List,7,kDepends,nullptr},     // its 30 are set once for maker and car, see selection_flow.h
    {0x0c12dc60,"car",                               kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::List,kDepends,kDepends,nullptr},
    {0x0c124440,"transmission",                      shown(10),  kMenu,kKeep,     kSameTune,     Cursor::List,2,kDepends,nullptr},
    {0x0c129cc0,"tuning course",                     shown(20),  kMenu,kKeep,     kSameTune,     Cursor::List,kDepends,kDepends,nullptr},
    {0x0c1703c0,"D2S_SelColor",                      shown(40),  kMenu,kKeep,     kSameTune,     Cursor::Dial,2,0,nullptr},
    {0x0c126c20,"name",                              shown(60),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c100420,"buying a card",                     shown(20),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c1037e0,"replacing a used-up card",          shown(20),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c105f20,"replacing an old version's card",   shown(20),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c109a40,"what is on the card",               shown(30),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c10e700,"the same after saving",             shown(10),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c10ebc0,"the same after replacing",          shown(10),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c1259c0,"game mode",                         shown(15),  kMenu,kKeep,     kSameTune,     Cursor::Dial,3,0,nullptr},
    // Story
    {0x0c114b20,"course",                            shown(20),  kMenu,kKeep,     kSameTune,     Cursor::List,kDepends,0,nullptr},             // 9; see open_course_menu()
    {0x0c131ae0,"opponent",                          shown(15),  kMenu,kKeep,     kSameTune,     Cursor::List,kDepends,kDepends,nullptr},
    {0x0c08fe00,"COURSE LOAD (VISIT)",               kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c0ef620,"after a race: \"Continue?\"",       kFourteen,  kReal,kResultSet,kSameTune,     Cursor::Dial,2,0,nullptr},             // both win and lose screens begin with it
    {0x0c0955e0,"game over",                         kNoClock,   kReal,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    // Time attack
    {0x0c07b7e0,"SELECT COURSE (TA)",                kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},             // contains the next one
    {0x0c1375e0,"course, direction, weather",        shown(20),  kMenu,kKeep,     kTuneSelect,   Cursor::List,9,kDepends,nullptr},      // also for two players
    {0x0c07c0a0,"COURSE LOAD (TA)",                  kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c18ace0,"LECTURE",                           kDepends,   kMenu,kMenuSet,  kTuneResult,   Cursor::None,0,0,nullptr},             // 15 or 20
    {0x0c059240,"NENTRYTA",                          kNoClock,   kMenu,kMenuSet,  kTuneResult,   Cursor::None,0,0,nullptr},             // a name for a record without a card. It can never appear
    {0x0c07ee00,"RANKING (TA)",                      kNoClock,   kMenu,kMenuSet,  kTuneResult,   Cursor::None,0,0,nullptr},
    {0x0c12f560,"PASSWORD (TA)",                     shown(30),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c07fda0,"CONTINUE (TA)",                     kFourteen,  kReal,kKeep,     kSameTune,     Cursor::Dial,2,0,nullptr},
    {0x0c081d60,"GAMEOVER (TA)",                     kNoClock,   kReal,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    // Bunta Challenge. The loading screen, the special result, "Continue?" and game over are left over: classes that nothing creates. The challenge uses those of the story
    {0x0c183ce0,"HBuntaSelCrs",                      shown(20),  kMenu,kMenuSet,  kTuneSelect,   Cursor::List,8,0,nullptr},
    {0x0c1869c0,"COURSE LOAD (BUNTA)",               kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c182c00,"what Bunta says before",            kNoClock,   kMenu,kResultSet,kTuneBunta,    Cursor::None,0,0,nullptr},
    {0x0c182760,"what Bunta says after his defeat",  kNoClock,   kReal,kKeep,     kTuneAfterLoss,Cursor::None,0,0,nullptr},
    {0x0c182a60,"what Bunta says after his win",     kNoClock,   kReal,kKeep,     kTuneAfterWin, Cursor::None,0,0,nullptr},
    {0x0c189f80,"RESULT SP (BUNTA)",                 kNoClock,   kReal,kMenuSet,  kTuneResult,   Cursor::None,0,0,nullptr},
    {0x0c1884c0,"CONTINUE (BUNTA)",                  kFourteen,  kReal,kKeep,     kSameTune,     Cursor::Dial,2,0,nullptr},
    {0x0c189a40,"GAMEOVER (BUNTA)",                  kNoClock,   kReal,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    // Two cabinets
    {0x0c16f2e0,"D2S: challenge him?",               kDepends,   kMenu,kKeep,     kSameTune,     Cursor::Dial,2,0,nullptr},             // 15, or 3 with one setting of the test menu
    {0x0c171e20,"D2S: accept challenges?",           kDepends,   kMenu,kKeep,     kSameTune,     Cursor::Dial,2,0,nullptr},             // the same
    {0x0c1763a0,"D2S_SelWait",                       kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c030920,"awaiting",                          kNoClock,   kReal,kMenuSet,  kTuneType,     Cursor::None,0,0,nullptr},             // ten seconds on a clock of their own
    {0x0c0899a0,"SELECT COURSE (VERSUS)",            kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"SLCT"},
    {0x0c089e40,"WAITING (VERSUS)",                  kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"WAIT"},
    {0x0c08a380,"ENEMY INFO (VERSUS)",               kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"ENIN"},
    {0x0c139e80,"iSelVsWait",                        shown(15),  kMenu,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},             // the page inside the two above
    {0x0c08a8a0,"CONFIRM (VERSUS)",                  kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"CNFM"},
    {0x0c08b0e0,"COURSE LOAD (VERSUS)",              kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"LD01"},
    {0x0c08c280,"SESSION CLOSE (VERSUS)",            kNoClock,   kMenu,kKeep,     kSameTune,     Cursor::None,0,0,"SSNC"},
    {0x0c17a1a0,"LOSER WAIT",                        kNoClock,   kReal,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
    {0x0c178360,"CONTINUE (VERSUS)",                 kFourteen,  kReal,kKeep,     kSameTune,     Cursor::List,2,0,nullptr},             // the only question after a race with a list
    {0x0c08c980,"game over (VERSUS)",                kNoClock,   kReal,kKeep,     kSameTune,     Cursor::None,0,0,nullptr},
};
const int kScreenStartCount=sizeof(kScreenStarts)/sizeof(kScreenStarts[0]);
}   // namespace idas3
