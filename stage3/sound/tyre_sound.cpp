#include "tyre_sound.h"
#include <cmath>

namespace idas3 {

void update_tyre_sound(TyreSound& s,TyreSquealRequest& request,TyreOutput& out){
    enum {Silent,Squealing,DyingAway};
    constexpr float kFull=127;
    if(request.muted){out.stop();request.requested=0;s.phase=Silent;return;}

    // Loudness. Slip above 0.5 is full volume. Below 0.33 (0.3 on snow) it only sets how fast an ending squeal is, because the request
    // is dropped here: tyres that slip less than that never start a squeal.
    const float slip=request.strength,starts=request.surface==4?0.3f:0.33f;
    s.loudness=kFull;
    if(starts>slip){
        const float part=slip/starts;
        if(starts*0.08f>part){out.stop();return;}           // hardly any slip: silence at once. The request stays set for the next update.
        s.loudness=std::fma(std::sqrt(part),0.4f,0.6f)*kFull;
        request.requested=0;s.phase=Silent;
    }else if(slip<0.5f){
        float part=(slip-starts)/(0.5f-starts);
        if(part<0)part=0;
        s.loudness=std::fma(part,0.08f,0.92f)*kFull;
    }

    const auto send=[&]{out.loudness(static_cast<std::int16_t>(static_cast<std::int32_t>(s.loudness)));};
    switch(s.phase){
    case Silent:
        if(request.requested!=1)break;
        s.phase=Squealing;
        out.start(request.surface+out.random()%2);          // two recordings per surface
        send();
        s.updates=0;
        break;
    case Squealing:
        send();
        if(!request.requested){s.updates=0;s.phase=DyingAway;}
        else if(++s.updates>198)s.phase=Silent;             // after 3.3 seconds start again, perhaps with the other recording
        break;
    case DyingAway:
        if(request.requested==1){
            if(s.updates>0)out.stop();
            s.phase=Silent;
            break;
        }
        ++s.updates;
        s.loudness-=127.0f/30.0f;                           // loudness starts from full each update, so this never gets further than one step
        send();
        if(s.loudness<0){s.loudness=0;out.stop();s.phase=Silent;}
        break;
    }
    request.requested=0;
}
}   // namespace idas3
