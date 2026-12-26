#include "crows.h"

namespace idas3 {
namespace {constexpr int kModels=30;}

void start_crows(CrowFlock& c,const std::int32_t* random){
    for(int i=0;i<c.flock->count;++i)c.wings[i]=random[i]%kModels;
    c.at=0;
}

void move_crows(CrowFlock& c){
    for(int i=0;i<c.flock->count;++i)if(++c.wings[i]>=kModels)c.wings[i]=0;             // the thirty models once round in thirty updates, half a second
    if(++c.at>=c.way->count)c.at=0;
}

void draw_crows(const CrowFlock& c,CrowOutput& out){
    out.flock(c.way->point[c.at],c.way->point[(c.at+1)%c.way->count]);
    for(int i=0;i<c.flock->count;++i)out.crow(c.flock->point[i],c.wings[i]);
}
}   // namespace idas3
