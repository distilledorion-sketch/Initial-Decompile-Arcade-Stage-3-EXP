// A car whose files are still being loaded is not there yet. Whoever builds a scene asks it once per update, and the car finishes itself as soon as everything has arrived.
#pragma once
#include <cstdint>

namespace idas3 {

enum class Loading : std::int32_t {Waits=0,Done=1,NotFound=2,Failed=3};     // the states of a file job (hardware/files.h); the model's own messages say "POL NOTFOUND" for 2 and "POL LD ERROR" for 3 (0C058D20)
struct CarFiles {
    virtual Loading shape()=0;                              // 0C058D20  the body and its paint
    virtual Loading parts()=0;                              // the list of which part is what, asked for by 0C0257A0
    virtual Loading first_sheet()=0;                        // +812, +816: two more pictures
    virtual Loading second_sheet()=0;
    virtual Loading own_sheet()=0;                          // +2788
    virtual void put_on_the_road()=0;                       // 0C026200  every part in its normal place, all angles 0; it also finds the two special entries of the list (0C025F60)
    virtual void colour_first(float all,float windows)=0;   // 0C034DA0  strength of the reflections (0C028B80): one for all parts and one for part 81
    virtual void colour_second(float all,float glass)=0;    // 0C034E00  the same for the tunnel light (0C028C80) and part 141; 81 and 141 are the windows of the two layers (assembly.h)
    virtual void dress()=0;                                 // 0C034FA0
protected:
    ~CarFiles()=default;
};
Loading finish_body(std::uint8_t& ready,CarFiles& f);       // 0C029BC0
struct CarPaint {float first[2],second[2];};                // from +2684
bool finish_car(std::uint8_t& body_ready,std::uint8_t& ready,const CarPaint& paint,CarFiles& f);            // 0C034EE0  an error looks like waiting, so it is waited for ever
}   // namespace idas3
