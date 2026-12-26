#include "questions.h"

namespace idas3 {
namespace {
enum Words {
    No=0,Yes=1,MarkNo=2,MarkYes=3,Frame=4,ContinueText=5,
    ToAnotherArea=7,WhatWillYouDo=8,StartBattle=9,Refuse=10,Rematch=11,Accept=12,
    MarkRefuse=13,MarkRematch=14,MarkAccept=15,HowAboutARematch=16,AcceptHisChallenge=17
};                                                          // looked at: sheet v3sK17continue. A mark is the same word, glowing
enum Clock {FirstDigit=1,TopBar=11,DarkCover=13};
constexpr float kBack=0.005f,kMark=0.0055f,kFront=0.006f,kSmall=0.8f;

void draw_answers(int first,int second,const Question& q,QuestionScreen& out){
    const bool is_first=q.selected==0;
    out.answer(first,{3.2f,-1.28f,kFront},is_first?1:kSmall,is_first);
    out.answer(second,{3.2f,-1.28f,kFront},is_first?kSmall:1,!is_first);
}
bool mark_visible(const Question& q){return !q.confirmed||(q.confirmed_for&6)!=0;}
void draw_background(QuestionScreen& out){out.words(Frame,{0,0,kBack});out.clock(TopBar,{0,0,kBack});}
void draw_yes_or_no(const Question& q,QuestionScreen& out){
    draw_answers(Yes,No,q,out);
    if(mark_visible(q))out.words(q.selected==0?MarkYes:MarkNo,{0,0.02f,kMark});
}
}   // namespace

void draw_clock(int updates,QuestionScreen& out){
    constexpr float kHeight=-0.16f,kZ=0.01f;
    const int seconds=updates/60;
    out.clock(TopBar,{0,0,0.001f});
    if(seconds>9){
        out.clock(FirstDigit+seconds/10,{5.2f,kHeight,kZ});
        out.clock(FirstDigit+seconds%10,{5.68f,kHeight,kZ});
    }else out.clock(FirstDigit+seconds,{5.44f,kHeight,kZ});
}

void draw_continue_after_loss(const Question& q,QuestionScreen& out){
    out.dark_cover(DarkCover);
    out.words(ContinueText,{0,0,kBack});
    draw_clock(q.clock,out);
    draw_background(out);
    draw_yes_or_no(q,out);
}
void draw_continue_after_win(const Question& q,QuestionScreen& out){
    out.dark_cover(DarkCover);
    draw_clock(q.clock,out);
    draw_background(out);
    out.words(ContinueText,{0,0,kFront});
    draw_yes_or_no(q,out);
}

void draw_who_next(const Question& q,bool lost,std::int32_t& shown,QuestionScreen& out){
    constexpr int kPatience=240,kBlink=30;
    const Spot words{0,0,lost?kBack:kFront};
    out.dark_cover(DarkCover);
    out.words(lost?HowAboutARematch:AcceptHisChallenge,words);
    if(++shown>kPatience&&shown/kBlink%2)out.words(WhatWillYouDo,words);
    draw_background(out);
    draw_answers(lost?Rematch:Accept,Refuse,q,out);
    if(mark_visible(q))out.words(q.selected==0?(lost?MarkRematch:MarkAccept):MarkRefuse,{0,0,kMark});
    out.words(q.selected==0?StartBattle:ToAnotherArea,{0,0,kMark});
    draw_clock(q.clock,out);
}

void draw_continue_time_attack(const Question& q,QuestionScreen& out){
    out.words(Frame,{0,0,0.001f});out.words(ContinueText,{0,0,0.001f});
    draw_yes_or_no(q,out);
}

void draw_faces(const FaceRow& row,const std::int32_t* face_of,const std::int32_t* rivals,int course,int selected,
    std::uint32_t states,bool shifted,FaceScreen& out){
    constexpr int kFaces[]={3,3,3,5,3,1,3,3,4},kFirstSheet=15,kLastEarlyCourse=3;
    constexpr float kSlightlySmaller=0.97f,kSignGrows=1.4336f;
    const bool late=course>kLastEarlyCourse;
    float x=row.x-3.2f;
    if(shifted)x-=row.step;
    for(int i=0;i<kFaces[course];++i,states>>=2){
        const bool here=i==selected;const auto state=static_cast<FaceState>(states&3);
        const Spot at{x,row.y+2.4f,row.z};
        const float size=here?row.size*kSlightlySmaller:row.size;
        const int frame=here?row.frame_selected[late]:state==FaceState::Met?row.frame_met:row.frame[late];
        if(!here&&state==FaceState::Met)out.picture(row.over_met,at,size);
        // Meant for the selected opponent, but the comparison is of the frames, so equal frames have it too.
        const float sign_size=frame==row.frame_selected[late]?size*kSignGrows:size;
        if(state==FaceState::Beaten&&row.sign>=0)out.picture(row.sign,at,sign_size);
        if(state==FaceState::BeatenAgain&&row.second_sign>=0){out.picture(row.sign,at,sign_size);out.picture(row.second_sign,at,sign_size);}
        const int number=face_of[rivals[i]];const bool second_sheet=number>=kFirstSheet;
        out.face(second_sheet,here,number,here?row.frame_selected[second_sheet]:row.frame[second_sheet],at,size);
        x+=here?row.step_selected:row.step;
    }
}
}   // namespace idas3
