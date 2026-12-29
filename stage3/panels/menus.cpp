#include "menus.h"
#include "numbers.h"

namespace idas3 {
namespace {
void draw_fade(const MenuFade& f,MenuScreen& out){
    if(f.on)out.black(static_cast<int>(static_cast<float>(f.updates)/static_cast<float>(f.length)*255.0f));
}
}

void draw_maker_menu(const MenuFade& f,bool old_version,int updates,MenuScreen& out){
    constexpr int kSign=22,kBlinking=23,kBlink=20;          // "being taken over", in Japanese, and its glow: the data comes from a card of the version before
    constexpr Spot kBeside{5.4f,-0.9f,0};
    draw_fade(f,out);
    if(old_version){
        out.sign(kSign,kBeside);
        if(updates%kBlink<kBlink/2)out.sign(kBlinking,kBeside);
    }
    out.standing();
    out.menu();
}

void draw_mode_menu(const MenuFade& f,ModeNotice notice,bool needs_card,MenuScreen& out){
    constexpr int kNeedsCard=100;                           // a sheet of its own with one picture
    if(notice!=ModeNotice::None)out.sign(static_cast<int>(notice)-1);
    if(needs_card)out.sign(kNeedsCard);
    draw_fade(f,out);
    out.standing();
    out.menu();
}

void draw_course_sign(bool renewed_card,int course,int course_before,MenuScreen& out){
    if(renewed_card)out.sign(course==course_before?0:1,{0,-1.28f,0});
}

void draw_menu_clock(int updates,SmallNumber& out){
    constexpr int kMenuSecond=80;
    const int seconds=updates/kMenuSecond;
    out.number(seconds>=10,packed_decimal(seconds));
}

void draw_credits(int credits,int unit,int unit_two_digits,SmallNumber& out){
    if(credits<=0)return;
    const bool two=credits>9;
    out.number(two,packed_decimal(credits));
    if(const int picture=two?unit_two_digits:unit;picture>=0)out.unit(picture);
}

std::uint32_t beaten_signs(const Opponents& rivals,int course,int selected,const std::uint8_t* wins_and_losses){
    constexpr int kLookedAt[]={3,3,3,6,3,3,3,6,1};          // draw_faces() has 3,3,3,5,3,1,3,3,4
    std::uint32_t signs=0;
    for(int i=0;i<kLookedAt[course];++i){
        const int rival=rivals.of_course(course,i),wins=wins_and_losses[rival]>>4;
        if(rival!=selected&&wins>0)signs|=(wins==1?2u:3u)<<2*i;
    }
    return signs;
}
}   // namespace idas3
