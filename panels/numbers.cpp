#include "numbers.h"
#include <cmath>

namespace idas3 {
namespace {
constexpr std::uint32_t digit(std::uint32_t packed,int place){return packed>>4*place&15;}
}

std::uint32_t packed_decimal(std::int32_t value){
    std::uint32_t rest=value<0?0u-static_cast<std::uint32_t>(value):static_cast<std::uint32_t>(value),packed=0;
    for(int i=0;i<8;++i){packed|=rest%10<<4*i;rest/=10;}
    return value<0?packed|0x80000000u:packed;
}

std::uint32_t packed_time(std::uint32_t time){
    constexpr std::uint32_t kSecond=6000,kUnits[]={3600*kSecond,600*kSecond,60*kSecond,10*kSecond,kSecond,kSecond/10,kSecond/100};
    std::uint32_t packed=0;
    for(std::uint32_t unit:kUnits){packed=packed<<4|time/unit;time%=unit;}           // from 16 hours on, the hours are cut off
    return packed<<4|time/6;
}

void time_text(char text[12],std::uint32_t packed){
    const char pattern[]="0'00'00\"000";
    for(int i=0,place=7;i<12;++i){
        const bool number=pattern[i]=='0';const std::uint32_t d=number?digit(packed,place--):0;
        text[i]=!number?pattern[i]:static_cast<char>(d>9?'-':'0'+d);
    }
}

std::uint32_t packed_seconds(std::uint32_t time){
    const std::uint32_t seconds=time/6000%1000;
    return seconds/100<<8|seconds/10%10<<4|seconds%10;
}

SplitDecimal split_decimal(std::uint32_t value){
    SplitDecimal s{0,0,0};
    for(std::uint32_t v=value;v!=0;v/=10)++s.digits;
    for(int i=0;i<8;++i){s.low|=value%10<<4*i;value/=10;}
    for(int i=0;value!=0;++i){s.high|=value%10<<4*i;value/=10;}
    return s;
}

int digits_to_show(std::uint32_t packed,int places,int decimals,int before){
    if(places<=decimals)return before;
    int show=places;
    while(show-1>decimals&&digit(packed,show-1)==0)--show;
    return show;
}

void draw_number(const NumberRow& n,const Spot* places,std::uint32_t packed,DigitScreen& screen){
    for(int i=0;i<n.shown;++i,packed>>=4){                  // the ninth digit of a longer number is always 0: the word holds only eight
        const int d=static_cast<int>(packed&15);
        if(d<=9)screen.picture(n.zero+d,{places[i].x+n.right,places[i].y+n.up,places[i].z},n.width,n.height);
    }
    if(n.shown==0)screen.picture(n.zero,places[0],n.width,n.height);                 // nothing to show is a 0, and it does not follow when the row is moved
}

void draw_no_number(const NumberRow& n,const Spot* places,int digits,DigitScreen& screen){
    for(int i=0;i<digits;++i)screen.picture(n.zero+10,places[i],1,1);
}

void draw_real_number(const RealNumber& r,NumberRow& n,const Spot* places,std::uint32_t packed,DigitScreen& screen){
    n.shown=digits_to_show(packed,r.places,r.decimals,n.shown);
    draw_number(n,places,packed,screen);
}

void draw_time(TimeRow& t,const Spot* places,std::uint32_t packed,DigitScreen& screen){
    if(t.marks>=0)screen.picture(t.marks,t.marks_at,t.width*t.marks_width,t.height*t.marks_height);
    if(t.most>6)t.shown=packed>>24?t.most:6;
    draw_number(t,places,packed,screen);
}

void draw_no_time(const NoTimeRow& t,const Spot* places,DigitScreen& screen){
    for(int i=0;i<t.shown;++i)screen.picture(t.dash,places[i],t.dash_width,t.dash_height);
    if(t.marks>=0)screen.picture(t.marks,t.marks_at,t.width*t.marks_width,t.height*t.marks_height);
}

void draw_lead(Lead& l,const Spot* places,float metres,DigitScreen& digits,Sheet& sheet){
    constexpr int kBlink=60,kSeen=50;
    const std::uint32_t packed=packed_decimal(static_cast<std::int32_t>(10.0f*metres));
    const bool behind=metres<0,seen=!behind||l.updates%kBlink<kSeen;
    l.shown=digits_to_show(packed,l.places_used,l.decimals,l.shown);
    l.zero=behind?l.zero_behind:l.zero_ahead;
    l.width=1;l.height=1.2f;                                // these digits are a little taller than the sheet has them
    if(seen)draw_number(l,places,metres>0||behind?packed:0,digits);
    l.height=1;
    if(seen){
        const int sign=behind?l.minus:metres>0?l.plus:l.level;
        sheet.put(sign,{l.sign.x-std::fma(static_cast<float>(l.shown-1),0.18f,0.24f),l.sign.y,l.sign.z});             // directly in front of the first digit
        sheet.show(sign);
        sheet.show(behind?l.behind_label:l.ahead_label);
        sheet.show(behind?l.behind_unit:l.ahead_unit);
    }
    ++l.updates;
}

void draw_no_lead(const Lead& l,Sheet& sheet){
    Spot at{l.sign.x-std::fma(static_cast<float>(l.places_used-1),0.14f,0.22f),l.sign.y,l.sign.z};
    for(int i=l.places_used-1;i>=0;--i){
        at.x+=0.14f;
        if(i<l.decimals)at.x+=0.08f;                        // room for the point
        sheet.put(l.minus,at);
        sheet.show(l.minus);
        sheet.show(l.behind_label);
    }
}
}   // namespace idas3
