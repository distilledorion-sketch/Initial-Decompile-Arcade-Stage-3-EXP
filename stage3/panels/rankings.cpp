#include "rankings.h"
#include "numbers.h"
#include <initializer_list>

namespace idas3 {
namespace {
enum Pictures {
    Shade=0,Automatic=2,TopTenTable=3,MakersTable=4,Day=17,Digits=18,ClockMarks=29,Manual=30,Night=31,Letters=40,
    Dry=42,Wet=43,OwnBar=44,ByModelTitle=46,TotalTitle=47,TopBand=48,KeysToTotal=49,KeysToModel=50
};  // the four MakersTables have the makers' names and the columns; the last two say what the gear lever and VIEW CHANGE do
constexpr int kSnowyAkina=8;
constexpr float kFar=6.4f;                                  // a row starts a whole screen to the right
constexpr int kUpdates=10,kBetweenRows=8;
}

std::uint32_t row_glow(float still_to_go){
    const int step=kUpdates-static_cast<int>(still_to_go/0.64f);
    std::uint32_t red=255,green=0,blue=0;
    if(step>4){const auto late=static_cast<std::uint32_t>(step-5);green=late*5+230;blue=late*51;}
    else{red=static_cast<std::uint32_t>(step*20+153);green=static_cast<std::uint32_t>(step*15+76);}
    return 0xff000000u+(red<<16)+(green<<8)+blue;
}

void draw_ranking_heading(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,RankingScreen& out){
    ++updates;
    out.show(TopBand);
    out.show(l.course_title[course]);
    out.show(l.direction_name[direction+(course==kSnowyAkina?16:course*2)]);
    if(course!=kSnowyAkina)out.show(wet?Wet:Dry);
}

void draw_ranking_row(const RankedTime& r,const RankingLists& l,int updates,float y,RankingScreen& out){
    constexpr std::uint8_t kEnd=0xdd,kUpsideDown=0xd2;
    constexpr float kLetter=0.0625f;                        // 16 letters in every row of the texture, 16 rows
    if(updates<0)return;
    const float to_go=updates<=kUpdates?kFar-static_cast<float>(updates)*0.64f:0;
    const std::uint32_t glow=to_go==0?0:row_glow(to_go);
    Spot at{0.64f+to_go,y,0.01f};
    for(int i=0;i<5&&r.name[i]!=kEnd;++i){
        const std::uint8_t code=r.name[i];
        const bool upside_down=code==kUpsideDown;
        const float left=static_cast<float>(code%16)*kLetter,right=left+kLetter;
        const float top=upside_down?0.1875f-0.015625f:static_cast<float>(16-code/16)*kLetter,bottom=top-kLetter;
        const float a=upside_down?bottom:top,b=upside_down?top:bottom;
        const LetterBox box{{right,right,left,left},{a,b,a,b}};
        out.piece(Letters,at,row_glow(to_go),&box);
        at.x+=0.18f;
    }
    at.x=1.72f+to_go;out.piece(ClockMarks,at,glow,nullptr);
    char text[12];time_text(text,packed_time(r.time));      // the tens of minutes are never shown
    struct Digit {int in_text;float x;};
    for(const Digit& d:{Digit{10,2.34f},Digit{9,2.22f},Digit{8,2.1f},Digit{6,1.91f},Digit{5,1.79f},Digit{3,1.64f}}){
        at.x=d.x+to_go;out.piece(Digits+text[d.in_text]-'0',at,glow,nullptr);
    }
    at.x=2.6f+to_go;out.car_name(l.car_picture[r.car/4],at,glow);
    at.x=5.32f+to_go;out.piece(r.kind&1?Manual:Automatic,at,glow,nullptr);
    at.x=6.4f+to_go;out.piece(r.kind&2?Night:Day,at,glow,nullptr);
}

void draw_top_ten(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,int own_place,bool own_lit,RankingScreen& out){
    draw_ranking_heading(updates,l,course,direction,wet,out);
    out.show(TotalTitle);out.show(TopTenTable);
    if(own_place<0)out.show(KeysToModel);
    float y=-1.26f;
    for(int place=0;place<10;++place,y-=0.28f){
        RankedTime r=l.of_place(course,direction,wet,place);
        if(course==kSnowyAkina)r.kind|=2;
        const int since=updates-place*kBetweenRows;
        const Spot bar{0,y+0.06f,0};
        if(place!=own_place){
            if(place%2)out.show_moved(Shade,{bar.x,bar.y,-0.01f});
            draw_ranking_row(r,l,since,y,out);
        }else if(since>0){
            out.show_moved(OwnBar,{bar.x,bar.y,0.02f});
            if(own_lit)draw_ranking_row(r,l,since,y,out);
        }
    }
}

void draw_best_by_car(std::int32_t& updates,const RankingLists& l,int course,int direction,int wet,int page,RankingScreen& out){
    struct Page {int first,second;float second_y;};         // which makers
    constexpr Page kPages[]={{0,6,-3.7f},{1,-1,0},{3,2,-3.3f},{4,5,-3.5f}};
    const auto maker=[&](int m,float y){
        int since=updates;
        for(int i=l.makers[m][0];i<=l.makers[m][1];++i,y-=0.2f,since-=kBetweenRows){
            RankedTime r=l.of_car(course,direction,wet,l.car_order[i]);
            if(course==kSnowyAkina)r.kind|=2;
            draw_ranking_row(r,l,since,y,out);
        }
    };
    draw_ranking_heading(updates,l,course,direction,wet,out);
    if(page<0||page>3)return;
    maker(kPages[page].first,-1.54f);
    if(kPages[page].second>=0)maker(kPages[page].second,kPages[page].second_y);
}

void draw_page_marks(int page,bool shown,RankingScreen& out){
    if(!shown)return;
    out.show(ByModelTitle);
    out.show(MakersTable+page);
    out.show(page==3?KeysToTotal:KeysToModel);
}
}   // namespace idas3
