#include "pages.h"
#include "../driving/game_math.h"
#include "../time_attack/course_choice.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
// ---- The other player's card ------------------------------------------------------------------------------------------------------------------
namespace {
constexpr int kSmallZero=36;                                // a digit of the sheet of numbers; everything on the card is placed from here
constexpr float kLetter=0.24f;
constexpr int kTimeRows=5;                                  // on the first page; the other four courses are on the second

// The card lies in the 3D menu, a good deal closer than the rest.
Placement card(float down){return Placement{}.moved(2.2059f,-1.651f,4.0f).sized(0.3105f).moved(0,down-0.32f);}
}

void look_at_other_player(OtherPlayer& p,int& car,const CabinetState& other,int last){
    if(other.mode<kKnowsHisCard){p.letters=5;for(int i=0;i<5;++i)p.letter[i]=kQuestionMarkLetter;}
    else{
        p.letters=static_cast<std::int8_t>(other.letters);
        if(p.letters>0)for(int i=0;i<5;++i)p.letter[i]=other.name[i];
        else{
            const int word[7]={177,173,162,186,166,179,last};
            p.letters=7;std::copy_n(word,7,p.letter);
        }
    }
    p.run=other.run;p.points=other.points;p.level=other.level;
    const int races=other.wins+other.losses;
    p.won_per_mille=races>0?other.wins*1000/races:races;
    car=other.car;
}

CardPlaces card_places(Spot zero,float down){
    CardPlaces p{};
    const auto row=[&](float right,float below){return Spot{zero.x+right,zero.y-(below-down),zero.z};};
    Spot at=row(3.8f,2.15f);at.y-=0.32f;
    for(int i=0;i<8;++i)p.run[i]={at.x-static_cast<float>(i)*0.16f,at.y,at.z};
    at=row(4.24f,3.17f);
    for(Spot& s:p.points){s=at;at.x-=0.16f;}
    at=row(3.52f,3.53f);
    p.won[0]=at;at.x-=0.22f;                                // room for the decimal point
    for(int i=1;i<4;++i,at.x-=0.14f)p.won[i]=at;
    at=row(4.15f,3.88f);
    p.level[0]=at;at.x-=0.18f;p.level[1]=at;
    p.name={3.36f,-(2.08f-down),0};
    return p;
}
TimePlaces card_time_places(Spot zero,float down,int row,bool backwards,bool wet){
    constexpr float kDigit=0.09f,kSecondsMark=0.09f,kMinutesMark=0.08f;
    const float below=std::fma(static_cast<float>(backwards),0.18f,std::fma(static_cast<float>(row%kTimeRows),0.45f,2.25f-down));
    Spot at{zero.x+(wet?5.12f:3.2f),zero.y-below,zero.z};
    TimePlaces p{};
    for(int i=0;i<7;++i,at.x-=kDigit){
        if(i==3)at.x-=kSecondsMark;
        if(i==5)at.x-=kMinutesMark;
        p.digit[i]=at;
    }
    return p;
}

void draw_other_player(const OtherPlayer& p,int car,int mode,float down,const CardSheets& s,CardStage& out){
    out.show({kWaitingParts,0},card(down));

    // The name, in the middle of the room for five letters.
    const Spot name{3.36f,-(2.08f-down),0};
    Spot at=name;
    at.x=std::fma(static_cast<float>(5-p.letters)*0.5f,kLetter,at.x);
    for(int i=0;i<p.letters;++i,at.x+=kLetter){
        const int letter=p.letter[i];
        if(letter<=80)s.letters_a.show_moved(letter,at);
        else if(letter<=161)s.letters_b.show_moved(letter-81,at);
        else s.letters_c.show_moved(letter-162,at);
    }

    if(mode<kKnowsHisCar)s.letters_c.show_moved(kQuestionMarkLetter-162,{name.x+0.48f,name.y-0.7f,name.z});
    else{
        const Spot place=s.cars.place_of(car);
        s.cars.put(car,{place.x,place.y-(0.78f-down),place.z});s.cars.show(car);s.cars.put(car,place);
    }

    if(mode<kKnowsHisCard){out.no_number(CardRow::Run,3);out.no_number(CardRow::Points,3);out.no_number(CardRow::Won,4);out.no_number(CardRow::Level,2);}
    else{
        const SplitDecimal run=split_decimal(static_cast<std::uint32_t>(p.run)),points=split_decimal(static_cast<std::uint32_t>(p.points));
        out.number(CardRow::Run,run.low,std::min(run.digits,8));
        out.number(CardRow::Points,points.low,std::min(points.digits,8));
        if(points.digits>8)out.number(CardRow::PointsAbove,points.high,points.digits-8);
        out.number(CardRow::Won,packed_decimal(p.won_per_mille),std::max(split_decimal(static_cast<std::uint32_t>(p.won_per_mille)).digits,2));      // "0.0" at least
        out.number(CardRow::Level,packed_decimal(p.level),split_decimal(static_cast<std::uint32_t>(p.level)).digits);
    }

    // The bar for the races he won: 21 pictures, one for every five percent.
    const int bar=66+clamp(p.won_per_mille/50,0,20);
    const Spot place=s.numbers.place_of(bar);
    s.numbers.put(bar,{place.x,(place.y+down)-1.46f,place.z});s.numbers.show(bar);s.numbers.put(bar,place);
}

void draw_other_times(const CabinetState& other,int page,float down,const CardSheets& s,CardStage& out){
    constexpr int kMoon=65,kSun=64;                         // (?)
    constexpr float kWidth=0.625f,kHeight=0.6f;
    out.show({kWaitingParts,1+page},card(down));
    s.numbers.set_size(0.62f,0.6f);
    const float top=4.67f-down;
    for(int row=page?kTimeRows:0;row<(page?9:kTimeRows);++row){
        const int course=kCourseMenu[row];
        for(int direction=0;direction<2;++direction)for(int wet=0;wet<2;++wet){
            if(course==AkinaSnow&&!wet)continue;            // never dry
            const int number=4*course+2*direction+wet;
            const std::int32_t time=other.best[course][direction][wet];
            if(time==0){out.no_time(number,kWidth,kHeight);continue;}
            out.time(number,packed_time(static_cast<std::uint32_t>(time)),kWidth,kHeight);
            const Spot zero=s.numbers.place_of(kSmallZero);
            const float below=std::fma(static_cast<float>(direction),0.18f,std::fma(static_cast<float>(row%kTimeRows),0.449999988f,top));
            // A mistake of the original: the bits are sorted by the number of the course (share_player in link.cpp), but looked up by the row on this page.
            // From Irohazaka on the mark belongs to another course.
            const bool night=(other.best_at_night[wet]>>(2*row+direction)&1)!=0;
            s.numbers.show_moved(night?kMoon:kSun,{(wet?6.5f+1.92f:6.5f)+zero.x,zero.y-below,zero.z});
        }
    }
    s.numbers.set_size(1,1);
}

// ---- Two questions ----------------------------------------------------------------------------------------------------------------------------
namespace {
constexpr MenuModel kBackground{kSharedParts,0x36};
MenuModel part(int n){return {kQuestionParts,n};}
bool steady_or_flickering(const Question& q){return !q.confirmed||(q.updates&6)!=0;}
struct Answers {int picture[2],frame[2];};
void draw_answers(const Question& q,const Answers& a,MenuStage& out){
    const int chosen=q.choice!=0;
    const Placement at=Placement{}.moved(3.2f,-1.28f,0.01f),front=at.moved(0,0,0.01f);
    if(steady_or_flickering(q))out.show(part(a.frame[chosen]),at);
    out.show(part(a.picture[chosen]),front,Shade::Chosen);
    out.show(part(a.picture[1-chosen]),front.sized(0.8f),Shade::Other);
}
}
void draw_accept_question(const Question& q,int setting,Sheet& words,MenuStage& out){
    constexpr int kAlways=1;
    out.show(kBackground);out.show(part(9));out.show(part(8));
    draw_answers(q,{{3,0},{7,4}},out);
    if(setting!=kAlways)words.show_moved(0,{0,-1.28f,0});
}
void draw_challenge_question(const Question& q,MenuStage& out){
    out.show(kBackground);out.show(part(0x0a));out.show(part(8));
    draw_answers(q,{{2,1},{6,5}},out);
}
int next_card_page(int page,bool view_button){return !view_button?page:page+1>2?0:page+1;}

// ---- The race that is coming ------------------------------------------------------------------------------------------------------------------
void draw_coming_race(const ComingRace& r,MenuStage& out){
    // The words for the two directions (0C26C338).
    static constexpr int kDirection[9][2]={{0x08,0x0c},{0x08,0x0c},{0x06,0x02},{0x06,0x02},{0x0e,0x01},{0x06,0x0b},{0x0e,0x01},{0x0e,0x01},{0x06,0x02}};
    constexpr int kDay=4,kNight=9;
    out.show({kSharedParts,0x14});
    out.show(course_name(r.course));out.show({kCourseWords,0x1e});out.show(course_line_below(r.course),Placement{}.moved(0,-1.68f,0.001f));
    const Placement front=Placement{}.moved(0,0,0.001f);
    out.show({kBoostParts,0x0b});out.show({kBoostParts,0});
    out.show({kBoostParts,1},front);out.show({kBoostParts,3},front);out.show({kBoostParts,0x0a},front);
    const Weather weather=!r.wet?Weather::Dry:r.course==AkinaSnow?Weather::Snow:Weather::Wet;
    show_conditions({r.course,kDirection[r.course][r.backwards],r.backwards,r.night?kNight:kDay,r.night,weather},Placement{}.moved(2.1599998f,-3.11f,0.01f),out);
}

// ---- Waiting ----------------------------------------------------------------------------------------------------------------------------------
void move_waiting_car(WaitingCar& c,const WaitingControls& in){
    const auto pedal=[](std::uint8_t raw){return static_cast<float>(raw)/255.0f;};
    c.depth_wanted=-4.5f-(1.0f-pedal(in.accelerator))*1.5f;
    c.depth=std::fma(c.depth_wanted-c.depth,0.001f,c.depth);                        // very slowly: a second brings it 6 percent of the way
    c.tilt_wanted=in.lever&16?0.392699093f:in.lever&32?0.0f:0.0981747732f;          // 22.5, 0 or 5.6 degrees
    c.tilt=std::fma(c.tilt_wanted-c.tilt,0.05f,c.tilt);
    float turn=(pedal(in.wheel)-0.5f)*kPi;turn+=turn;turn+=turn;
    c.turn_wanted=turn;
    c.turn=std::fma(turn-c.turn,0.05f,c.turn);
}
void slide_words(SlidingWord& w,int updates){
    constexpr int kLastPlace=13;
    if(updates%5!=0)return;
    for(int i=0;i<2;++i){
        int& at=w.place[i];
        at+=w.going_back[i]?-1:1;
        if(w.going_back[i]&&at<0){at=0;w.going_back[i]=0;}
        else if(!w.going_back[i]&&at>kLastPlace){at=kLastPlace;w.going_back[i]=1;}
    }
}
}   // namespace idas3
