#include "ready.h"

namespace idas3 {

Loading finish_body(std::uint8_t& ready,CarFiles& f){
    if(ready)return Loading::Done;
    int done=0;
    for(int i=0;i<4;++i){                                   // the first error ends the round
        const Loading s=i==0?f.shape():i==1?f.parts():i==2?f.first_sheet():f.second_sheet();
        if(s==Loading::Failed||s==Loading::NotFound)return s;
        done+=s==Loading::Done;
    }
    if(done<4)return Loading::Waits;
    f.put_on_the_road();
    ready=1;
    return Loading::Done;
}

bool finish_car(std::uint8_t& body_ready,std::uint8_t& ready,const CarPaint& paint,CarFiles& f){
    if(ready)return true;
    if(f.own_sheet()!=Loading::Done||finish_body(body_ready,f)!=Loading::Done)return false;
    f.colour_first(paint.first[0],paint.first[1]);
    f.colour_second(paint.second[0],paint.second[1]);
    f.dress();
    ready=1;
    return true;
}
}   // namespace idas3
