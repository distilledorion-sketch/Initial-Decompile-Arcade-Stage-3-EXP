#include "station_page.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace idas3 {
namespace {
constexpr int kStandingPeople=13,kPointer=2,kWebAddress=56,kFirstMaker=14;           // pictures of the first sheet

void talk_text(const PetrolStation& s,const StationLine& line,int lines,StationScreen& screen){
    constexpr struct {float x,y;} kAt[3]={{180,200},{268,170},{100,200}};           // 0C2FBF70, by speaker
    constexpr float kDown[3][3]={{-10},{-36,-10},{-36,-10,16}};               // the lines stay around the middle of the bubble
    for(int i=0;i<lines;++i)screen.write(line.text[i],static_cast<int>(std::strlen(line.text[i])),kAt[s.speaker].x,kAt[s.speaker].y+kDown[lines-1][i]);
}

void speech_bubble(const PetrolStation& s,const StationLine& line,int lines,Spot at,StationScreen& screen){
    struct Bubble {int left,middle,right;};
    constexpr Bubble kBubble[3]={{0,1,5},{3,4,6},{7,8,9}};
    constexpr float kSize=0.75f;
    const Bubble& b=kBubble[lines-1];
    Spot place{at.x,at.y-(lines==1?0.26f:0.0f),at.z};
    screen.people.set_size(kSize,kSize);
    screen.people.show_moved(b.left,place);

    // The tip points at the one who speaks. For the tall one on the right it sits further to the right.
    float x=at.x+0.32f,y=at.y-0.27f;
    if(lines==1)y+=0.0075f;else if(lines==3)y-=0.26999998f;
    if(s.speaker==1)x+=0.48f;
    screen.people.set_size(-kSize,kSize);                   // mirrored
    screen.people.show_moved(kPointer,{x,y,at.z});

    place.x+=0.06f;
    const float width=std::max({screen.text_width(line.text[0]),screen.text_width(line.text[1]),screen.text_width(line.text[2])});
    screen.people.set_size(0.03125f*width,kSize);           // the middle is a picture 32 pixels wide
    screen.people.show_moved(b.middle,place);
    place.x=std::fma(0.01f*width,1.02f,place.x);
    screen.people.set_size(kSize,kSize);
    screen.people.show_moved(b.right,place);
    screen.people.set_size(1,1);
}

void makers_go_by(float& scroll,const std::int32_t (&makers)[kMakersOfParts],StationScreen& screen){
    scroll-=0.029749999f;                                   // three pixels per update
    for(int i=0;i<kMakersOfParts;++i){
        const int column=i/2,upper=i%2;
        screen.people.show_moved(makers[i]+kFirstMaker,{std::fma(static_cast<float>(column),1.275f,scroll),static_cast<float>(-upper)*0.33f-0.8f,0});
    }
}
}

void draw_station(const PetrolStation& s,const StationTalk& talk,Spot bubble,float& scroll,const std::int32_t (&makers)[kMakersOfParts],StationScreen& screen){
    const StationLine& line=talk.line[s.line];
    const int lines=*line.text[2]?3:*line.text[1]?2:1;
    if(s.fading)screen.cover(static_cast<std::uint32_t>(static_cast<float>(s.darkness)/15.0f*255.0f)<<24);
    screen.place_drawing();
    screen.people.show_moved(kStandingPeople,{0,-0.02f,0});
    if(s.phase==PetrolStation::Talking)talk_text(s,line,lines,screen);
    if(s.speech_bubble)speech_bubble(s,line,lines,bubble,screen);
    screen.subject.show(0);
    screen.subject.show_moved(1,{0,-0.64f,0});
    switch(s.topic){
    case LinkedRace:screen.subject.show(3);break;
    case TheCard:
        if(s.makers_scroll_past)makers_go_by(scroll,makers,screen);
        screen.subject.show(2);
        break;
    case InternetRanking:
        if(s.web_address)screen.people.show(kWebAddress);
        screen.subject.show(4);
        break;
    }
}
}   // namespace idas3
