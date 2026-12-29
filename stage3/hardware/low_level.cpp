#include "low_level.h"
namespace idas3 {
// 0C2223B8. The fraction is cut off, not rounded. A division by 0 gives infinity, which the processor turns into the largest or smallest whole number instead of stopping: 5 / 0 = 2147483647, -5 / 0 = -2147483648.
std::int32_t divide(std::int32_t a,std::int32_t b){
    const double q=double(a)/double(b);
    if(!(q<2147483648.0))return q!=q?INT32_MIN:INT32_MAX;                // q != q: 0 / 0
    return q<-2147483648.0?INT32_MIN:std::int32_t(q);
}
// 0C2223E0. By 0 and by 1 it does not divide at all: the answer is the number itself.
std::uint32_t divide_unsigned(std::uint32_t a,std::uint32_t b){
    if(b<=1)return a;
    return std::uint32_t(double(a)/double(b));                            // the original turns the top bit round and adds 2147483648.0 afterwards, for the processor only knows numbers with a sign
}
// 0C222080. Only the innermost Catcher is dealt with here. If that routine does not want the error, it throws it once more, and so on outwards.
void throw_error(Errors& errors,ErrorHost& host){
    Catcher* const catcher=errors.catchers;
    if(catcher->clean_ups){
        Catcher guard{catcher,nullptr,0,0x0c2220e0,0};                    // for the time of the cleaning up a Catcher of its own: an error now, while another one is on its way, leads to 0C2220E0, which ends the program
        errors.catchers=&guard;
        while(CleanUp* const c=catcher->clean_ups){
            catcher->clean_ups=c->next;                                   // taken off first, so that nothing is destroyed twice
            c->destroy(c->object,2);                                      // 2: destroy it, but do not release its memory: it lies on the stack
        }
        errors.catchers=catcher;
    }
    if(!errors.thrown||!errors.catchers->outer)return host.end_the_program();       // nothing was thrown, or nobody is left to catch it: the outermost Catcher only marks the end
    Catcher* const to=errors.catchers;errors.catchers=to->outer;
    host.go_on(to->frame,to->stack,to->place);
}
// 0C1EE900
int about_sound(const SoundNote& n,unsigned which,int track){
    const int channels=(n.channels&3)==0?1:(n.channels&3)==1?2:4;         // 3: whatever stood in r8. The original goes on with it
    const int bits=n.format==0?16:n.format==1?8:4;                        // above 3: whatever stood in r7
    const auto* p=reinterpret_cast<const std::uint8_t*>(&n)+track*4;
    switch(which){
        case 0:return n.rate;
        case 1:return bits;
        case 2:return divide(divide(std::int32_t(n.bytes*8),bits),channels);      // how many samples
        case 3:return int(n.bytes);
        case 4:return channels;
        case 5:return p[0x31];
        case 6:return p[0x32];
        case 7:return n.bytes_31[2]&15;
        case 8:return n.bytes_31[2]>>4;
        case 9:if(n.byte_1f)return 0;return n.word_16>>6?n.word_16>>6:1;
        case 10:return n.byte_1e;}
    return -1;
}
// 0C20C2E8 and 0C20C36C. All sixteen fractions, macl, mach, pr and fpscr are put on the new stack and brought back afterwards; r8 to r14 are the routine's own duty.
OwnStackCall call_on_own_stack(std::uint32_t routine,std::uint32_t a,std::uint32_t b,std::uint32_t fpscr){
    return {routine,OwnStack().end-21*4,a,b,fpscr&~0x00180000u};           // bits 19 and 20 cleared: fractions of 32 bits, moved one at a time
}
}
// ---- Interrupts: 0C1F17F8 (and its return 0C1F1AE0). Read only, not compared: it is made of instructions that only make sense on a running board.
//
// The processor comes here when the hardware calls: the picture has been drawn, a timer has run out, something was plugged in. Whatever ran is stopped between two instructions and must not notice.
//
//   keep every register on the stack: ssr, spc (where it was stopped), pr, gbr, macl, mach, r14 to r0, sr, fpul, fpscr, both banks of 16 fractions
//   clear the lock against further exceptions, but keep all ordinary interrupts off (priority 15)
//   handler = table[(offset - 0x200) / 8] at the vector address + 0x200           offset: which of the processor's entries it came through, noted at 0C1F1AF8
//   if (handler) handler()
//   lock again, bring every register back
//   if (offset >= 0x200) jump to what lies at the vector address itself           the code that was there before goes on with it (?)
//   else return to where the program was stopped (`rte`)
//
// Three short entries lead there; 0C1F1410 and its neighbours copy them to the vector address. All note at 0C1F1AF8 which one it was:
//   0C1F174A  offset 0x100, an exception
//   0C1F1780  offset 0x400 (?); 0C1F1784 first calls the BIOS at AC004000 with r4 = 0x200, r5 = 2
//   0C1F17D4  only calls the BIOS there with r5 = 3 and returns with `rte`
// 0C1F1648: the "address checker", a help for Sega's own programmers. The routine around 0C1F1540 puts it into the table for the exceptions it is asked to watch. It adds what is missing to the
//   registers on the stack, sends them all out as text (0C1F34A0, "--- ADDRESS CHECKER TRAP ---"), brings them back and jumps to AC000010, where a development board has its monitor program (?).
// 0C1F1982 to 0C1F1AE0 is the same once more for the case that interrupts come while one is being dealt with: it counts how deep they are, and only the outermost one changes to a stack of its own.
