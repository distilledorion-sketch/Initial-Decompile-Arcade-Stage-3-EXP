#include "password.h"
#include "../camera/turns.h"
#include <cmath>

namespace idas3 {

int password_picture(const PasswordLetters& l,int letter){
    constexpr int kPictures=64;
    for(int i=0;i<kPictures;++i)if(l.pictures[i]==l.codes[letter])return i;
    return 0;
}

void draw_password(PasswordPanel& p,const PasswordLetters& l,PasswordScreen& out){
    constexpr float kLetter=0.25f,kGap=0.2f;                // XXX XXXX XXXX XXX
    out.background();
    Spot at{kLetter,0,0};
    for(int i=0;i<14;++i,at.x+=kLetter){
        if(i==3||i==7||i==11)at.x+=kGap;
        out.letter(password_picture(l,p.letters[i]),at);
    }
    out.clock();
    out.car_and_floor();
    const float breath=sine_of_turns(static_cast<int>(p.updates*728&0xffff));
    const auto brightness=static_cast<std::uint32_t>(static_cast<std::int32_t>(std::fma(breath,0.4f,0.5f)*255.0f));
    out.light({-3.2f,2.4f,-0.1499f},std::fma(breath,0.2f,1.0f),brightness*0x01010101u);
    if(p.black)out.black(static_cast<int>(static_cast<float>(p.fade)/15.0f*255.0f));
    ++p.updates;
}
}   // namespace idas3
