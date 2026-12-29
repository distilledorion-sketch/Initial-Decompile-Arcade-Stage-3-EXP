#include "demo.h"
#include <algorithm>

namespace idas3 {
namespace {int share_of_255(int part,int whole){return static_cast<int>(static_cast<float>(part)/static_cast<float>(whole)*255.0f);}}

NoticePicture update_notice(NoticeScreen& n,const NoticeTiming& t){
    NoticePicture p{true,0,false};const int now=n.updates;
    const auto next=[&](NoticeScreen::Phase phase){n.phase=phase;n.updates=0;};
    switch(n.phase){
    case NoticeScreen::FadingIn:p.darkness=255-share_of_255(now,t.fade_in);if(now==t.fade_in)next(NoticeScreen::Staying);break;
    case NoticeScreen::Staying:if(now==t.stay)next(NoticeScreen::FadingOut);break;
    case NoticeScreen::FadingOut:
        if(now<=t.fade_out)p.darkness=share_of_255(now,t.fade_out);
        if(t.black&&now>=t.fade_out)p.shown=false;
        p.finished=now>=t.fade_out+t.black;
        break;
    }
    ++n.updates;
    return p;
}

TitlePicture update_title(std::int32_t& updates){
    const int now=updates++;
    return {now<=870?0:255-share_of_255(900-now,30),now==900};
}

RossoPicture update_rosso_logo(std::int32_t& updates){
    const int now=updates++;
    RossoPicture p{0,false,-1,-1,now==31,updates==390};
    if(now<=169){
        p.model=now;                                        // the animation
        if(now>=140)p.white=share_of_255(now-140,30);
    }else if(now<=354){
        p.model=169;p.logo=true;                            // the logo
        if(now<=174)p.white=share_of_255(175-now,5);
    }else if(now<=389){
        p.model=now-180;                                    // it goes away again
        p.background=(390-now)*255/40;
    }
    return p;
}

void update_sega_logo(SegaLogo& s,SegaLogoHost& host){
    const auto next=[&]{s.phase=static_cast<SegaLogo::Phase>(s.phase+1);s.updates=0;};
    const int faded=std::min(s.updates,30);
    switch(s.phase){
    case SegaLogo::FadingIn:host.tell_partner(2);s.darkness=255-share_of_255(faded,30);s.colour=0;if(s.updates==33)next();break;
    case SegaLogo::Loading:if(host.next_screen_loaded())next();s.darkness=0;s.colour=0;break;
    case SegaLogo::WaitingForPartner:s.darkness=0;s.colour=0;host.tell_partner(3);if(!host.partner_is_behind())next();break;
    case SegaLogo::Staying:s.darkness=0;s.colour=0;if(s.updates==180)next();host.tell_partner(4);break;
    case SegaLogo::FadingOut:s.darkness=255-share_of_255(30-faded,30);s.colour=0xffffff;if(s.updates==33){next();host.begin_card_cleaning();}break;
    case SegaLogo::CleaningCard:if(!host.card_reader_present()||host.card_reader_ready())next();break;
    case SegaLogo::Finished:host.finish();break;
    }
    ++s.updates;
}
}   // namespace idas3
