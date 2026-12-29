#include "title.h"
#include <algorithm>

namespace idas3 {
namespace {
constexpr int kSnow=8;                                      // the course that has its own word for the weather
constexpr float kRowAt[10]={0.41999996f,0,0.3599999f,0.32999992f,1.1899999f,0.89f,0.92999995f,1.14f,0.86f,-1};      // 0C2FCA18: the words begin where the course's name ends
constexpr int kAnchor=104;                                  // the word RACE, which stands before the numbers 1 to 5. Not before FINAL (110) and EXTRA (116)
constexpr float kRowUp=0.06f,kLine=0.67f;

// Directions are words, not arrows: a course on a ring goes left or right, a pass down or up, and two courses there and back.
struct Word {int picture;float next,shift=0;};              // next: how far it is from here to the next word
constexpr Word kDirection[7]={{111,2.08f},{115,1.24f},{109,1.25f},{113,0.89f},{114,1.28f,-0.92f},{107,1.11f,-0.92f},{108,1.08f,-0.04f}};
constexpr int kDirectionOf[9][2]={{0,1},{0,1},{2,3},{2,3},{4,5},{2,6},{4,5},{4,5},{2,3}};           // 0C2FC994
constexpr Word kTimeOfDay[2]={{105,0.58f},{112,0.79f}};
constexpr int kWeather[2]={106,118},kSnowWord=0;
constexpr int kBackground=120;
}

void draw_course_name(int course,Spot screen,TitleSheet& sheet){
    constexpr int kName[9]={72,73,74,75,77,76,78,79,80};
    if(course>=kAnyCourse)return;
    const Spot at=sheet.place_of(kName[course]);
    sheet.picture(kName[course],{-0.15f+at.x+screen.x,0.06f+at.y+screen.y,0.0f+at.z+screen.z},1,1);
}

void draw_which_rival(const RivalRace& r,TitleSheet& sheet){
    constexpr int kNumber[7]={94,95,96,97,71,110,116};
    const float x=kRowAt[r.course];
    if(r.number==5)sheet.show_beside(kNumber[r.number],kAnchor,x-0.8f,kRowUp+0.8f);
    else if(r.number==6)sheet.show_beside(kNumber[r.number],kAnchor,x+0.05f,kRowUp+0.8f);
    else{
        sheet.show_beside(kAnchor,kAnchor,x,kRowUp+0.8f);
        sheet.show_beside(kNumber[r.number],kAnchor,x+0.64f+-0.36f,kRowUp+0.8f);
    }
}

void draw_race_words(const CourseWords& w,const RivalRace* rivals,const TitleRace& race,TitleSheet& sheet){
    const bool rival=w.rival>=0;
    const Word &direction=kDirection[kDirectionOf[race.course][race.backwards]],&day=kTimeOfDay[race.night];
    float x=kRowAt[rival?rivals[w.rival].course:race.course]+(rival?0.0f:-0.8f)+-0.35f;             // without an opponent's number in front of it the row moves to the left
    const float y=kRowUp+0+kLine;
    x+=direction.shift;
    sheet.show_beside(direction.picture,kAnchor,x,y);
    x=x-direction.shift+direction.next+-0.85f;
    sheet.show_beside(day.picture,kAnchor,x,y);
    x=x+day.next+-0.48f;
    sheet.show_beside(race.course==kSnow?kSnowWord:kWeather[race.wet],kAnchor,x,y);
}

// ---- The page --------------------------------------------------------------------------------------------------------------------------------
void start_versus_numbers(TitleScreen& t,int wins,int losses,int other_races,int other_wins){
    const auto share=[](int won,int races){return races==0?0:static_cast<int>(static_cast<float>(won)/static_cast<float>(races)*1000.0f);};
    const int races=wins+losses;
    const int values[6]={races,wins,share(wins,races),other_races,other_wins,share(other_wins,other_races)};
    std::copy(values,values+6,t.value);
    t.digit_colour=0xffffff;t.digit_opacity=0;
}

void move_title(TitleScreen& t,const NamePlace* path){
    constexpr int kSteps=80,kOtherWaits=30,kEmblemAt=100,kFirstEmblem=41,kLastEmblem=70;
    const auto colour=[](float opacity){return 0xffffffu|static_cast<std::uint32_t>(static_cast<std::int32_t>(opacity*255.0f))<<24;};
    if(t.phase==0){
        if(t.updates>20){t.phase=1;t.updates=-1;}
    }else if(t.phase==1){
        if(t.own_step<kSteps){
            const NamePlace& p=path[t.own_step++];
            t.own={p.x*1.2f,p.y,0};t.own_colour=colour(p.opacity);
        }
        if(t.other_step<kSteps){                            // the same way, mirrored
            const NamePlace& p=path[t.other_step];
            t.other={-p.x*1.2f,-p.y,0};t.other_colour=colour(p.opacity);
        }
        if(t.updates>kOtherWaits)++t.other_step;
        ++t.shown_for;
        t.emblem=t.shown_for<=kEmblemAt?-1:std::min(t.shown_for-kEmblemAt+kFirstEmblem-1,kLastEmblem);
    }
    ++t.updates;
}

void update_title(TitleScreen& t,const NamePlace* path,TitleText& text){
    constexpr float kHalfLetter=32,kOwnMiddle=160,kOtherMiddle=480;                 // letters are 64 pixels wide, and each name is in the middle of its half
    enum {Own,Other,OtherSecondLine};
    move_title(t,path);
    const auto half=[&](int name){return static_cast<float>(t.letters_in[name]-1)*kHalfLetter;};
    const auto other_x=[&](int name){return kOtherMiddle-half(name)-64.0f-kHalfLetter+t.other.x;};
    text.write(0,Own,kOwnMiddle-half(Own)+kHalfLetter+t.own.x,t.own.y+104.0f,t.own_colour);
    if(t.letters_in[OtherSecondLine]>0){
        text.write(1,Other,other_x(Other),t.other.y+280.0f,t.other_colour);
        text.add(1,OtherSecondLine,other_x(OtherSecondLine),t.other.y+344.0f);
    }else text.write(1,Other,other_x(Other),t.other.y+312.0f,t.other_colour);
}

void update_versus_title(TitleScreen& t,const NamePlace* path,TitleText& text,DigitPictures& digits){
    update_title(t,path,text);
    if(t.shown_for>100)t.digit_opacity+=8;
    t.digit_opacity=std::min(t.digit_opacity,255);
    t.digit_colour=static_cast<std::uint32_t>(t.digit_opacity)<<24|0xffffff;
    for(int i=0;i<11;++i)digits.colour(i,t.digit_colour);
}

namespace {
void emblem_and_names(const TitleScreen& t,TitleSheet& sheet,TitleText& text){
    if(t.emblem>=0)sheet.show_moved(t.emblem,{2.89f,-2.14f,0});
    text.draw(0);text.draw(1);
}
Spot moved(const TitleScreen& t){return {t.x,t.y,0};}
}

void draw_rival_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,TitleSheet& sheet,TitleText& text){
    constexpr int kBunta=2;
    sheet.show(kBackground);
    if(race.mode!=kBunta){
        draw_course_name(rivals[w.rival].course,moved(t),sheet);
        draw_which_rival(rivals[w.rival],sheet);
    }else draw_course_name(race.course,moved(t),sheet);
    draw_race_words(w,rivals,race,sheet);
    emblem_and_names(t,sheet,text);
}

void draw_versus_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,bool boost_off,TitleSheet& sheet,VersusNumbers& numbers,TitleText& text){
    constexpr int kRecordWords=83,kNoBoost=81,kNoBoostLight=82;   // "battles, wins, . %": all the words of one player's record. "Boost off": both players voted against it
    constexpr float kRecordLeft=-0.289063f;
    sheet.show(kBackground);
    draw_course_name(race.course,moved(t),sheet);
    draw_race_words(w,rivals,race,sheet);
    for(int i=0;i<6;++i)numbers.draw(i,packed_decimal(t.value[i]));
    sheet.show_moved(kRecordWords,{0.96f+kRecordLeft,-1.68f,0});
    sheet.show_moved(kRecordWords,{2.8799999f+kRecordLeft,-3.76f,0});
    emblem_and_names(t,sheet,text);
    if(boost_off){
        sheet.show_moved(kNoBoost,{0,-0.48f,0});
        if(t.updates%30<10)sheet.show_moved(kNoBoostLight,{0,-0.48f,0});            // flashes twice a second
    }
}

void draw_time_attack_title(const TitleScreen& t,const CourseWords& w,const RivalRace* rivals,const TitleRace& race,int course_model,TitleSheet& sheet){
    TitleRace r=race;r.course=static_cast<int>(static_cast<float>(course_model)*0.5f);              // course * 2 + night
    sheet.show(kBackground);
    draw_course_name(r.course,moved(t),sheet);
    draw_race_words(w,rivals,r,sheet);
}
}   // namespace idas3
