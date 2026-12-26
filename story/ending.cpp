#include "ending.h"
#include <algorithm>

namespace idas3 {
namespace {
constexpr float kThreeSeconds=255.0f/180.0f,kTwoSeconds=255.0f/120.0f;      // from clear to black
void clear(Ending& e,float step){e.black=std::max(e.black-step,0.0f);}
void darken(Ending& e,float step){e.black=std::min(e.black+step,255.0f);}

void play(Ending& e,EndingOutput& out){
    if(e.recording==0){
        const Playback p=out.advance(0);
        if(p==Playback::NextPart)out.next_part();
        else if(p==Playback::Over){out.load_second();e.recording=1;}
    }else if(e.recording==1&&out.advance(1)!=Playback::Running)e.recording=2;
}
}   // namespace

// 79 seconds of driving with the credits, the picture, and out after 91. START jumps to the picture, and from there out.
void update_ending(Ending& e,bool start_pressed,EndingOutput& out){
    enum {FadeIn=0,Driving=5,FadeOut=6,PictureIn=7,Picture=8,PictureOut=9,Leaving=10};
    constexpr int kDrivingEnds=4737,kDark=4857,kPictureClear=4977,kPictureEnds=5337,kEnd=5457;
    if(e.elapsed==1)out.full_volume();
    if(e.phase>FadeOut){
        out.last_picture();
        if(start_pressed)e.phase=Leaving;
    }else{
        play(e,out);
        if(start_pressed){out.fade_music();e.phase=FadeOut;e.elapsed=kDrivingEnds;}
    }
    switch(e.phase){
    case FadeIn:
        out.cover(e.black);clear(e,kThreeSeconds);
        if(e.elapsed>180){e.phase=Driving;++e.changes;e.black=0;}
        break;
    case Driving:
        if(e.elapsed>kDrivingEnds)++e.phase;
        break;
    case FadeOut:
        out.cover(e.black);darken(e,kTwoSeconds);
        if(e.elapsed>kDark){++e.phase;e.black=255;}
        break;
    case PictureIn:                                         // the sheet is not drawn here, so the picture appears at once
        clear(e,kTwoSeconds);
        if(e.elapsed>kPictureClear){++e.phase;e.black=0;}
        break;
    case Picture:
        if(e.elapsed>kPictureEnds)++e.phase;
        break;
    case PictureOut:
        out.cover(e.black);darken(e,kThreeSeconds);
        if(e.elapsed%3==0)darken(e,1);
        if(e.elapsed>kEnd)++e.phase;
        break;
    case Leaving:
        out.cover(255);out.leave();
        break;
    }
    ++e.elapsed;++e.updates;
}
}   // namespace idas3
