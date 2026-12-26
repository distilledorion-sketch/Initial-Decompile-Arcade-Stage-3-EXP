#include "petrol_station.h"
#include <cstring>

namespace idas3 {

// The topics take turns. A cabinet without a card reader never talks about the card, one without a partner never about a linked race.
void open_station(PetrolStation& s){
    if(++s.topic>InternetRanking)s.topic=TheCard;
    if(s.no_card&&s.topic==TheCard)s.topic=LinkedRace;
    if(s.no_link&&s.topic==LinkedRace)s.topic=InternetRanking;
    s.phase=PetrolStation::FadingIn;s.shown_for=0;s.line=0;
    s.speech_bubble=s.makers_scroll_past=s.web_address=false;
    s.fading=true;s.darkness=15;
}

bool update_station(PetrolStation& s,const StationTalk (&talks)[3]){
    const StationTalk& talk=talks[s.topic];
    switch(s.phase){
    case PetrolStation::FadingIn:
        if(--s.darkness<0){s.darkness=0;s.fading=false;s.phase=PetrolStation::NextLine;}
        break;
    case PetrolStation::NextLine:
        s.speaker=talk.line[s.line].speaker;s.speech_bubble=true;
        if(s.topic==TheCard&&s.line==6)s.makers_scroll_past=true;           // "parts from 41 different manufacturers"
        if(s.topic==InternetRanking&&s.line==7)s.web_address=true;          // "visit the official web site"
        s.phase=PetrolStation::Talking;
        break;
    case PetrolStation::Talking:{
        // Long lines stay longer: two thirds of a second, and a twentieth for every letter
        std::uint32_t letters=0;for(const char* t:talk.line[s.line].text)letters+=static_cast<std::uint32_t>(std::strlen(t));
        if(++s.shown_for<=static_cast<std::int32_t>(letters*3+40))break;
        s.shown_for=0;s.speech_bubble=false;
        if(++s.line<talk.count)s.phase=PetrolStation::NextLine;
        else{s.phase=PetrolStation::FadingOut;s.fading=true;}
        break;}
    case PetrolStation::FadingOut:
        if(++s.darkness>15){s.darkness=15;return true;}
    }
    return false;
}
}   // namespace idas3
