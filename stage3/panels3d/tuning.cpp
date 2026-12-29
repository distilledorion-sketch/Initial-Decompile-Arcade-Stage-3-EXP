#include "tuning.h"
#include "../cars/street_lights.h"
#include "../driving/game_math.h"
#include <algorithm>

namespace idas3 {
// ---- The tuning course ------------------------------------------------------------------------------------------------------------------------
namespace {
enum TuningWord {Background1=0,Background2=1,FirstLetter=2,LastLetter=6,PartsWords=7,FirstLogo=8,NoParts=0x32,PlainCar=0x33,FirstLitPart=0x34,CarDrawing=0x43,LetterGlow=0x44};        // Background2 is the title
constexpr int kLogos=42,kRivals=31;
constexpr float kRow=-1.3199999f;
MenuModel word(int n){return {kTuningWords,n};}
}

void select_tuning_course(TuningPage& p,int course){p.selected=course>p.courses-1?course%p.courses:course;}
void set_tuning_makers(TuningPage& p,int first,int second,int third){
    if(first<-1)first=-1;
    if(second<-1)first=-1;                                  // a slip of the original: the first one is corrected instead of the second and the third
    if(third<-1)first=-1;
    const auto known=[](int maker){return maker>=kLogos?maker%kLogos:maker;};
    p.makers[0]=known(first);p.makers[1]=known(second);p.makers[2]=known(third);
}
void set_tuning_rival(TuningPage& p,int rival){p.rival=clamp(rival,-1,kRivals-1);}
void set_tuning_confirmed(TuningPage& p,float confirmed){p.confirmed=clamp(confirmed,0.0f,1.0f);}

void draw_tuning_page(TuningPage& p,const TuningPageData& d,MenuPages& out){
    out.start(0x5555);                                      // 120 degrees
    if(p.notice)out.notice();
    out.show(word(Background2));out.show(word(Background1));out.show(word(PartsWords));

    // The letters of the courses. The last course of every car is the same one and has a letter of its own.
    const auto letter=[&](int course,int number,Placement at){
        const bool selected=p.selected==course;
        if(!selected)at=at.sized(0.8f);
        else if(frame_is_on(p.confirmed,p.updates))out.show(word(LetterGlow+number),at);
        out.show(word(FirstLetter+number),at,selected?Shade::Chosen:Shade::Other);
    };
    const float first=p.courses==3?1.8f:p.courses==4?1.4f:1.0f,step=p.courses==3?1.4f:p.courses==4?1.1999999f:1.1f;
    Placement at=Placement{}.moved(first,kRow);
    // The Impreza V has just the last course. Its letter is bright but small, because the page looks for number 4 of 1.
    if(p.courses<3)out.show(word(LastLetter),Placement{}.moved(1.8f,kRow).sized(0.8f),Shade::Chosen);
    else for(int i=0;i<p.courses;++i,at=at.moved(step,0))letter(i,i==p.courses-1?LastLetter-FirstLetter:i,at);

    if(p.rival>=0&&d.names[p.rival]>=0){
        out.show({kRivalFaces,1});out.show({kRivalFaces,3},Placement{}.moved(-1.21f,0,0.001f));
        const Placement name=Placement{}.moved(0.42f,0,0.001f);
        out.show({kRivalFaces,d.names[p.rival]&0xffff},name);
        out.show({kRivalFaces,d.faces[p.rival]&0xffff},name.moved(-0.42f,0).moved(1.27f,-2.23f).sized(0.8f),Shade::Chosen);
    }

    const bool ordinary=p.makers[0]==-1&&p.makers[1]==-1&&p.makers[2]==-1;          // nobody's parts in particular
    Placement logo=Placement{}.moved(1.1999999f,-4.2799997f);
    if(ordinary)out.show(word(NoParts),logo);
    else for(int maker:p.makers){
        if(maker>=0)out.show(word(FirstLogo+maker),logo);
        logo=logo.moved(1.3199999f,0);
    }
    const Placement kinds=Placement{}.moved(4.4f,-3.6399999f);
    if(ordinary)out.show(word(PlainCar),kinds);
    else{
        out.show(word(CarDrawing),kinds);
        for(int i=0;i<15;++i)if(i<14?p.kinds[i]:p.last_kind)out.show(word(FirstLitPart+i),kinds);
    }

    static constexpr float kMarks[3][5]={{180,320,480},{140,260,380,500},{100,210,320,430,540}};    // 0C33FCA4
    // For the car with one course the page reads in front of this table and finds 0: its mark shines at the left edge of the screen.
    out.show({kSharedParts,0x34},Placement{}.moved(p.courses<3?0:kMarks[p.courses-3][p.selected]*0.01f,kRow,-0.1f).sized(1.5f,1));
    ++p.updates;
}
void place_tuning_marks(int courses,float places[5]){
    static constexpr float kPlaces[3][5]={{176,312,456},{136,256,376,496},{96,200,312,424,536}};    // 0C2A6FB4, which also has a line for one and one for two courses, all zero
    for(int i=0;i<5;++i)places[i]=courses<3?0:kPlaces[courses-3][i]*0.01f;
}

// ---- The name ---------------------------------------------------------------------------------------------------------------------------------
namespace {
float follow(Fader& f,float wanted){                        // 0C1AE560
    f.value=((f.wanted_before+wanted)-f.keep*f.value)*f.weight;f.wanted_before=wanted;
    return f.value;
}
}

LetterPicture letter_picture(int letter){
    // The letters are painted on five pictures: three with eight by eight, two with four by four.
    const int which=letter<64?0:letter<128?1:letter<192?2:letter<208?3:4,side=which>2?4:8;
    const float size=1.0f/static_cast<float>(side);
    const float left=static_cast<float>(letter%side)*size,top=1.0f-static_cast<float>(letter/side)*size;
    return {which,left,top,left+size,top-size};
}

void draw_name_page(NamePage& p,Fader& x,Fader& y,float& pulse,const KeyPlace* keys,NameStage& out){
    enum Part {NextPlace=0,Typed=1,Empty=2,Paper=3,Cursor=4,Background1=5,Background2=6};       // Paper: white, behind the keys. Background2: the title
    constexpr int kKeys=63,kLetters=5;
    const auto part=[](int n){return MenuModel{kNameParts,n};};
    out.start(0x5555);
    out.show(part(Background2));out.show(part(Background1));
    static constexpr int kKeyboards[3]={6,9,0x0b};
    if(static_cast<unsigned>(p.letters_shown)<3)out.show({idas3::kLetters,kKeyboards[p.letters_shown]},Placement{}.moved(0.206f,2.0f,0.1f).sized(0.92f));

    // The cursor glides to its key.
    if(p.key<0)p.key=kKeys-1;
    if(p.key>=kKeys)p.key=0;
    const float to_x=follow(x,keys[p.key].x),to_y=follow(y,keys[p.key].y);
    out.show(part(Cursor),Placement{}.moved(std::max(to_x,0.34f),std::min(to_y,-1.08f)).moved(0.19999999f,-0.19999999f,0.11f));

    Placement at=Placement{}.moved(0.06f,-3.8799999f);
    for(int i=0;i<kLetters;++i){
        at=at.moved(1.05f,0);
        if(i==p.count){                                     // here the next letter goes
            out.show_transparent(part(NextPlace),at,static_cast<int>((1.0f+game_cos(pulse))*0.5f*255.0f));
            pulse+=0.1f;
        }else out.show(part(i<p.count?Typed:Empty),at);
    }
    at=Placement{}.moved(-1.74f,-1.5999999f);
    for(int i=0;i<kLetters;++i){
        at=at.moved(1.05f,0);
        if(i<p.count)out.letter(letter_picture(p.letters[i]),at);
    }
    out.show(part(Paper),Placement{}.moved(0,0,-0.01f));
}
}   // namespace idas3
