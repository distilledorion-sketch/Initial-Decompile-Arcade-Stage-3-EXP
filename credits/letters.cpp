#include "letters.h"
#include <cmath>

namespace idas3 {

void update_letters(LetterFlight& f,const FlyingLetter* list,FlightScreen& out){
    out.background();
    float x=0;                                              // a letter that has arrived takes the place of the last one that was still moving before it in the list. As they arrive
                                                            // in the order of the list, there is none, and x is 0
    for(int i=0;i<f.shapes;++i){
        const FlyingLetter& l=list[i];
        if(f.updates<l.starts)continue;                     // still outside
        if(f.updates<=l.ends)x=std::fma((l.to-l.from)/static_cast<float>(l.ends-l.starts),static_cast<float>(f.updates-l.starts),l.from);
        out.shape(l.shape,x);
    }
    ++f.updates;
}
}   // namespace idas3
