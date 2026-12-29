// Small services between the game and the cabinet: memory, routines called by a timer, the line to the motor of the wheel, collecting the buttons, and
// noticing that the board with the buttons is gone.
#pragma once
#include <cstdint>

namespace idas3 {

// ---- Memory -------------------------------------------------------------------------------------------------------------------------------
// Two heaps (LHeap, KLHeap): one behind the program, one of 16 MB from 0D000000 on, which only takes what is needed for a moment, and the sound driver.
// Every piece has 32 bytes in front of it, and all sizes are multiples of 32.
struct HeapPiece {
    std::int32_t bytes;                 // with these 32. Negative: in use
    std::uint32_t free_before,free_after;                   // the list of free pieces, in no particular order
    std::uint32_t before,after;         // the neighbours in memory
    std::uint32_t unused[3];
};
struct Heap {
    std::uint32_t first,last;           // two pieces of no size at both ends, never free
    std::int32_t room;
    std::uint32_t methods;
};
struct HeapMemory {                     // turns an address into a piece, and clears memory
    virtual HeapPiece& at(std::uint32_t address)=0;
    virtual void clear(std::uint32_t address,std::uint32_t bytes)=0;
protected:
    ~HeapMemory()=default;
};
void begin_heap(Heap& h,std::uint32_t from,std::uint32_t bytes,HeapMemory& m);  // 0C020200, 0C020240
std::uint32_t allocate(Heap& h,std::uint32_t bytes,HeapMemory& m);              // 0C0202C0  0: no room
void release(Heap& h,std::uint32_t address,HeapMemory& m);  // 0C0203C0
std::uint32_t free_bytes(const Heap& h,HeapMemory& m);      // 0C020460  as many pieces

// ---- Routines called by the timer -----------------------------------------------------------------------------------------------------------
struct TimerList {                      // 0C31EE40
    std::int32_t milliseconds,rounds,count;                 // milliseconds: 3
    std::uint32_t routines[8],arguments[8],timer_ticks;     // 781 ticks of the timer are a millisecond
};
bool add_routine(TimerList& t,std::uint32_t routine,std::uint32_t argument);    // 0C14A9C0
bool remove_routine(TimerList& t,std::uint32_t routine);    // 0C14AA40
struct TimerHelp {
    virtual void call(std::uint32_t routine,std::uint32_t argument)=0;
    virtual void start(std::uint32_t ticks)=0;              // 0C1F0000  timer 2, once
protected:
    ~TimerHelp()=default;
};
void timer_round(TimerList& t,TimerHelp& help);             // 0C14A8A0

// ---- The motor of the wheel ------------------------------------------------------------------------------------------------------------------
struct MotorLine {std::uint8_t bytes[64];std::uint32_t next,waiting;};          // what is still to be sent
void send_to_motor(MotorLine& l,int command,int first,int second);              // 0C15AC80
int wheel_position(const std::uint8_t (&reply)[3]);         // part of 0C15AB40: 14 bits
int steer_target(std::uint16_t wheel,int middle);           // part of 0C15A520, 80 to 176. The motor is told where the wheel is; only a routine that never runs does this (0C15A520)

// ---- Buttons -------------------------------------------------------------------------------------------------------------------------------
// The buttons are read once per picture, the game may take longer. What was pressed in between is kept until the game has seen it.
struct Presses {std::uint8_t bytes[16],unknown_16[48];};
struct PressedNow {Presses all,board[16];std::uint8_t unknown_1088[2],system;};     // 0C92ECC0, 0C92ED00, 0C92F102. `board` is really a player's panel: 0 has START and VIEW CHANGE, 1 the gear lever (devtools/desk.h)
struct PressedSince {std::uint8_t board[16][16],all[16],unknown_272[3],system;};                                            // 0C400670
void collect_presses(PressedSince& kept,const PressedNow& now);                 // part of 0C057720
bool buttons_lost(std::int32_t& updates,const std::int32_t (&silent)[8]);       // 0C057660  true: "COM. ERROR OCCURED BETWEEN NAOMI BD AND I/O BD.", until the power is switched off
}   // namespace idas3
