#include "talk.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

void read_out(TalkText& t,bool view_held){
    t.updates+=view_held?7:1;
    if(t.pause<t.pauses&&t.pause_after[t.pause]==t.shown){
        if(t.updates>t.pause_for[t.pause]){t.updates=0;++t.pause;}
    }else if(t.updates>t.updates_per_letter){
        t.updates=0;
        if(t.shown<t.letters)++t.shown;
    }
}

bool still_reading(TalkText& t,bool view_held){
    read_out(t,view_held);
    return t.shown<t.letters||t.pause<t.pauses;
}

TalkEvent update_talk(Talk& t,TalkOut& out){
    enum Phase {ReadScript,MoveBoxes,ReadOut,Finish};
    constexpr int kEmpty=60,kOver=120;
    t.picture_changed=t.next_picture=0;
    for(auto& m:t.moving)m=0;                               // nothing ever sets one of these, so no box is ever unrolled
    switch(t.phase){
    case ReadScript:
        out.run_script();
        t.boxes_showing=0;
        for(int i=0;i<10;++i)if(t.showing[i]==1)++t.boxes_showing;else out.put_box_away(i);
        ++t.phase;
        break;
    case MoveBoxes:{
        int moving=0;
        for(int i=0;i<10;++i)moving+=out.box_still_moves(i);
        if(!moving)++t.phase;
        break;}
    case ReadOut:
        if(!out.still_reading()){
            if(t.ended){t.updates=0;++t.phase;}else t.phase=ReadScript;
        }
        if(t.name_sign&&out.letters_shown()>=t.letters_first)++t.name_sign;
        break;
    case Finish:                                            // a second with the last words, a second without
        if(t.updates==kEmpty){
            for(auto& s:t.showing)s=0;
            out.empty_text();out.empty_name();
        }
        if(t.updates>kOver)return TalkEvent::Over;
        break;
    }
    ++t.updates;++t.all_updates;
    if(t.next_picture==1)return TalkEvent::NextPicture;
    if(t.picture_changed==1)return TalkEvent::NewPicture;
    return t.name_sign>1?TalkEvent::NameSign:TalkEvent::None;
}

namespace {
bool sideways(Movement m){return m==Movement::Sideways||m==Movement::EndlessSideways;}
bool endless(Movement m){return m==Movement::EndlessSideways||m==Movement::EndlessUpAndDown;}
bool moves(Movement m){return m>=Movement::Sideways&&m<=Movement::EndlessUpAndDown;}
float& part_that_moves(Spot& s,Movement m){return sideways(m)?s.x:s.y;}

void move(ShownPicture& s,Sheet& drivers,Sheet& views){
    if(moves(s.movement)){part_that_moves(s.driver_at,s.movement)+=s.driver_step;part_that_moves(s.view_at,s.movement)+=s.view_step;}
    // An endless view is a picture twice as wide or high as the screen. When half of it has gone past, it jumps back.
    if(s.movement==Movement::EndlessSideways){
        if(s.view_at.x>=3.2f)s.view_at.x-=6.4f;
        if(s.view_at.x<-3.2f)s.view_at.x+=6.4f;
    }else if(s.movement==Movement::EndlessUpAndDown){
        if(s.view_at.y>=7.2000003f)s.view_at.y-=4.8f;
        if(s.view_at.y<2.4f)s.view_at.y+=4.8f;
    }
    drivers.put(s.driver,s.driver_at);
    views.put(s.view,s.view_at);
}
}   // namespace

void prepare_picture(ShownPicture& s,const TalkPicture& p,const PictureLists& lists,Sheet& drivers,Sheet& views){
    constexpr float kPixel=0.01f;
    constexpr int kSecondSheet=12;
    s.updates=s.phase=0;
    s.view=std::max(p.view,0);
    s.rain=lists.rain_in_view?lists.rain_in_view[s.view]:0;
    s.driver_sheet=lists.more_drivers&&p.driver>kSecondSheet?lists.more_drivers:lists.drivers;s.view_sheet=lists.views;
    s.driver=std::max(lists.driver_numbers[p.driver],0);
    if(lists.view_numbers)s.view=std::max(lists.view_numbers[s.view],0);
    s.driver_usual=drivers.place_of(s.driver);s.view_usual=views.place_of(s.view);
    s.driver_at=s.driver_usual;s.view_at=s.view_usual;
    if(moves(p.movement)){
        float &driver=part_that_moves(s.driver_at,p.movement),&view=part_that_moves(s.view_at,p.movement);
        driver=std::fma(p.driver_from,kPixel,driver);view=std::fma(p.view_from,kPixel,view);
    }
    s.start=p.start;s.end=p.end;s.movement=p.movement;s.driver_step=s.view_step=0;
    const int updates=p.end-p.start;
    if(updates>0){
        s.driver_step=(p.driver_to-p.driver_from)/static_cast<float>(updates)*kPixel;
        s.view_step=(p.view_to-p.view_from)/static_cast<float>(updates)*kPixel;
    }
}

void update_movement(ShownPicture& s,Sheet& drivers,Sheet& views){
    enum Phase {Waits,Moves,Done,ViewOnly};
    switch(s.phase){
    case Waits:
        if(s.updates>=s.start){move(s,drivers,views);++s.phase;}
        break;
    case Moves:
        move(s,drivers,views);
        if(s.updates>s.end)s.phase=endless(s.movement)?ViewOnly:Done;
        break;
    case ViewOnly:move(s,drivers,views);break;       // the original asks for the driver to stand still here, but move() does not listen
    }
    ++s.updates;
}

void update_rival_scene(RivalScene& s,PictureMemory& memory,SceneOut& out){
    enum Phase {FadeIn,Talking,TalkOver,FadeOut};
    constexpr int kFadeOut=20,kLoad=2;                      // fading in takes 20 updates too
    switch(s.phase){
    case FadeIn:
        if(--s.fade<0){s.fade=s.black=0;++s.phase;}
        break;
    case Talking:{
        const TalkEvent event=out.update_talk();
        if(memory.delay<=0)memory.delay=0;
        else if(--memory.delay==0)out.load_picture();
        bool over=false;
        switch(event){
        case TalkEvent::NameSign:s.name_sign_on=1;break;
        case TalkEvent::NewPicture:case TalkEvent::NextPicture:
            if(const int wanted=out.wanted_picture();wanted!=memory.picture){out.choose_picture(wanted);memory={kLoad,wanted};}
            break;
        case TalkEvent::Over:over=true;break;
        default:break;
        }
        out.move_picture();
        if(over||s.hurry)++s.phase;
        else if(s.name_sign_on==1&&s.name_step>0){          // flies in from the right and brakes when it is near its place
            s.name_x-=s.name_step;
            if(s.name_x<s.name_brake)s.name_step-=0.04f;
        }
        break;}
    case TalkOver:
        if(s.name_step>0){
            s.name_x-=s.name_step;
            if(s.name_x<0)s.name_step-=0.02f;
        }
        break;
    case FadeOut:
        if(++s.fade>kFadeOut)out.leave();
        break;
    }
}

void scatter_snow(Spot flakes[kFlakes],RandomUnit& random){
    for(int i=0;i<kFlakes;++i){
        const float x=(random.unit()-0.5f)*15.0f,y=(random.unit()-0.5f)*10.0f;
        flakes[i]={x,y,i%2?0.00045f:0.0005f};
    }
}

namespace {
void draw_rain(RandomUnit& random,SceneScreen& out){
    Spot streaks[10];
    for(Spot& s:streaks){
        s.x=(random.unit()-0.5f)*15.0f;s.y=(random.unit()-0.5f)*10.0f;s.z=0.00015f;
        random.angle();                                     // has no effect on the picture, but takes a random number
    }
    for(const Spot& s:streaks)out.rain(s);
}

// Seven sizes, five ways of drifting and six speeds of falling, so that no pattern shows.
void draw_snow(Spot flakes[kFlakes],RandomUnit& random,SceneScreen& out){
    constexpr float kSize[]={4,5,10,4,10,5,4},kDrift[]={-0.0096f,-0.0056f,0,0.0056f,0.0096f},kFall[]={0.017f,0.008f,0.005f,0.027f,0.01f,0.027f};
    for(int i=0;i<kFlakes;++i){
        Spot& f=flakes[i];
        out.snow(f,kSize[i%7]);
        f.x+=kDrift[i%5];f.y-=kFall[i%6];
        if(f.y<-4.5f){f.x=(random.unit()-0.5f)*15.0f;f.y=2.5f;}                      // a new one at the top
    }
}
}   // namespace

void draw_rival_scene(const RivalScene& s,bool snowy_akina,bool raining,Spot flakes[kFlakes],RandomUnit& random,SceneScreen& out){
    constexpr int kBlack=15;                                // completely black for the last five of the 20 updates
    out.picture();
    if(snowy_akina)draw_snow(flakes,random,out);else if(raining)draw_rain(random,out);
    if(s.phase==1)out.text();
    if(s.name_sign_on==1)out.name_sign(std::fma(s.name_x,100.0f,320.0f),15);
    out.frame();
    if(s.black)out.black(static_cast<int>(static_cast<float>(std::min(s.fade,kBlack))/static_cast<float>(kBlack)*255.0f));
}
}   // namespace idas3
