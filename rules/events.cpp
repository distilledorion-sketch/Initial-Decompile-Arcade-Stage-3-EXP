#include "events.h"

namespace idas3 {

bool update_time_extension(std::int32_t& updates_left,std::int32_t& sign){
    if(--updates_left==0)return true;
    if(sign<kCheckpointSign)sign=kCheckpointSign;
    return false;
}

bool update_difference(std::int32_t& updates_left,std::uint32_t& show){
    --updates_left;
    const bool on=updates_left==0||updates_left%14>5;
    show=on?show|kShowDifference:show&~std::uint32_t(kShowDifference);
    return updates_left==0;
}
}   // namespace idas3
