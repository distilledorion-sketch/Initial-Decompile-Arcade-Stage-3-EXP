// The outermost part of the game: it gets the card reader and the wheel ready, then runs whatever is on screen, 60 times a second.
#pragma once
#include <cstdint>

namespace idas3 {

struct MainLoop {                       // from 72 bytes into the object
    std::uint32_t owner;
    std::int32_t screenshot;            // 1 and 2: take a picture of the screen and throw it away. Nothing asks for it: it is set to 0 when made and only the main loop reads it
    std::int32_t wheel_ready;
    std::int32_t partner_updates;       // two cabinets: the other one's update counter, as last seen
    std::int32_t partner_silent;        // and for how many updates it has stood still
    std::int32_t card_reader;           // 0 starting, 1 done with, 2 broken and needed
    std::int32_t updates;
};
enum class ReaderState : std::int32_t {TakeCardOut=4,Failed=20};                // anything else: still busy
enum class StartupMessage {PleaseGetCard,CardReaderError,CardReaderStarting,WheelStarting};
struct Cabinet {
    virtual void collect_input()=0;                         // 0C057660, 0C055FA0
    virtual bool card_reader_ready()=0;                     // 0C0B2880
    virtual ReaderState card_reader_state()=0;              // 0C0B0BC0
    virtual bool card_reader_needed()=0;                    // a setting of the operator's
    virtual void show(StartupMessage m)=0;
    virtual bool move_wheel()=0;                            // 0C159FA0  swings the wheel once; true when finished
    virtual void run_screen()=0;                            // 0C023480
    virtual void update_sound()=0;
    virtual bool linked()=0;                                // plays with another cabinet
    virtual std::int32_t partner_updates()=0;
    virtual void start_over()=0;
    virtual void forget_input()=0;                          // 0C057880
protected:
    ~Cabinet()=default;
};
void update_main_loop(MainLoop& loop,Cabinet& cabinet);                                       // 0C056D80
}   // namespace idas3
