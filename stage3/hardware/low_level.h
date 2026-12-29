// What lies under everything else: how the program divides whole numbers, how an error finds the routine that catches it, and what happens around an interrupt.
// None of this is Initial D. The first two come from the compiler (GNU C++ for the SH-4), the third from Sega's library.
#pragma once
#include <cstdint>
namespace idas3 {
// ---- Dividing. The processor has no instruction that divides whole numbers, but it can divide fractions of 64 bits, which hold every whole number of 32 bits exactly.
std::int32_t divide(std::int32_t a,std::int32_t b);                       // 0C2223B8
std::uint32_t divide_unsigned(std::uint32_t a,std::uint32_t b);           // 0C2223E0

// ---- Errors (`throw`). Every routine that can catch one, or has something to clean up, puts a Catcher on its stack while it runs. They form a chain, the innermost first.
struct CleanUp{CleanUp* next;void (*destroy)(void* object,int how);void* object;};      // an object that must be destroyed if the routine ends by an error; the newest first
struct Catcher{Catcher* outer;CleanUp* clean_ups;std::uint32_t frame,place,stack;};       // place: where that routine goes on. frame (r14) and stack (r15): how it left them
struct Errors{std::uint32_t unknown;Catcher* catchers;void* thrown;};                    // one for the program; the routine at [0C3807A0] hands it out
struct ErrorHost{
    virtual ~ErrorHost()=default;
    virtual void end_the_program()=0;                                     // 0C221EE0, std::terminate. Never comes back
    virtual void go_on(std::uint32_t frame,std::uint32_t stack,std::uint32_t place)=0;      // sets r14 and r15 and jumps. Never comes back either
};
void throw_error(Errors& errors,ErrorHost& host);                         // 0C222080

// ---- One question about a sound (`which`), asked of the note that describes it. Nothing in the game calls it. It was compiled, but reads variables nobody set when the note says
// something the author did not expect; the reader refuses that, so it stands here.
struct SoundNote{                                                         // the first 52 bytes, as they lie in memory
    std::uint8_t unknown_00[8],format,channels;                           // format: 0 = 16 bits, 1 = 8 bits, 2 and 3 = 4 bits (ADPCM). channels: lowest two bits, 0 = one, 1 = two, 2 = four
    std::uint8_t unknown_0a[2];std::uint32_t bytes;std::uint8_t unknown_10[6];std::uint16_t word_16;std::uint8_t unknown_18[6],byte_1e,byte_1f,unknown_20[10];std::uint16_t rate;
    std::uint8_t unknown_2c[5],bytes_31[3];};                              // rate: samples in a second (?)
int about_sound(const SoundNote& note,unsigned which,int track);          // 0C1EE900

// ---- Calling a routine on a stack of its own. The picture's interrupt is dealt with this way (0C20C36C, set up by 0C219DA0), so that it cannot run over the stack of whatever it interrupted.
struct OwnStack{std::uint32_t end=0x0c20c2e0,kept=0x0c20c2e4,routine=0x0c20c368;};      // where it ends; where the old stack pointer waits; what 0C20C36C calls (0C21AF80)
struct OwnStackCall{std::uint32_t routine,stack,r4,r5,fpscr;};             // what the routine finds when it begins
OwnStackCall call_on_own_stack(std::uint32_t routine,std::uint32_t a,std::uint32_t b,std::uint32_t fpscr);      // 0C20C2E8, which nothing calls; 0C20C36C is the same without a and b
}
