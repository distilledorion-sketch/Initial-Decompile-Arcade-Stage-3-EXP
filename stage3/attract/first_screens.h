// Two screens at the beginning of the show: the notice that the machine is for Japan only, and the first title, on which two linked cabinets wait for each other.
#pragma once
#include "../versus/link.h"

namespace idas3 {

// ---- WARNING. 0C095D80 ----------------------------------------------------------------------------------------------------------------------------------
// Plain text on black, 11 lines. It comes once: when it has been shown, a mark is left behind that survives a restart of the program from the test menu (?).
constexpr std::uint32_t kWarningShown=0x12345678;           // at 0CBFBF00, shortly before the end of the memory
struct Warning {std::int32_t updates,length;};
// `country`: what the board says it is made for, 0 = Japan. Any other: no notice. Returns true when the screen is over.
bool update_warning(Warning& w,std::uint32_t country,std::uint32_t& mark);

// ---- FIRST TITLE. 0C083340 --------------------------------------------------------------------------------------------------------------------------------
// The title comes out of the dark, stays until the next screen has been loaded, waits for the other cabinet and goes dark again. The two cabinets tell each other two steps:
// "TL1D" (loaded) and "TL1G" (go). The film after it then starts on both at the same time.
constexpr std::int32_t kTitleFade=30;                       // 0C2F4F64, 0C2F4F68
constexpr std::uint32_t kTitleLoaded=step_name("TL1D"),kTitleGo=step_name("TL1G"),kOnFirstTitle=kTitleGo>>8;
struct FirstTitle {
    enum Phase : std::int32_t {FadingIn,Loading,Meeting,Leaving,FadingOut};
    std::int32_t updates;               // in this phase
    Phase phase;
};
struct FirstTitleLink {                 // the first other cabinet that is not absent. A cabinet that is alone finds none
    const CabinetState* other;
    bool master;
    virtual void tell(std::uint32_t step)=0;                // 0C05A600
    virtual std::uint32_t step_of_other()=0;                // 0C05A640
    virtual std::uint32_t step_of_master()=0;               // as sent over the cable: the master reads its own step an update late as well
protected:
    ~FirstTitleLink()=default;
};
struct FirstTitlePicture {std::int32_t darkness;bool finished;};            // 0 to 255
// `loaded`: the next screen's files are there
FirstTitlePicture update_first_title(FirstTitle& t,bool loaded,FirstTitleLink& link);
}   // namespace idas3
