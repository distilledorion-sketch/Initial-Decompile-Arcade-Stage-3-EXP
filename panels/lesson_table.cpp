#include "lesson_table.h"
#include "numbers.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

// ---- From one way of measuring to another ----------------------------------------------------------------------------------------------------
Spot pixel_to_sheet(float x,float y,float z){return {(x-320.0f)*0.01f,(y-240.0f)*-0.01f,z};}
Vec3 map_to_pixel(const Vec3& p){return {p.x*256.0f+315.0f,p.y*256.0f+291.0f,p.z*256.0f};}
Spot map_pixel_to_sheet(float x,float y){return {(x-320.0f)*-0.01f,std::fma(y-240.0f,0.01f,0.24f),-0.14f};}
Vec3 course_to_map(const Turned& t,float extent,const Vec3& p){
    const auto part=[&](float r,float u,float a,float o){return static_cast<float>(double(p.x)*r+double(p.y)*u+double(p.z)*a+double(o))/extent;};
    return {part(t.right.x,t.up.x,t.ahead.x,t.origin.x),part(t.right.y,t.up.y,t.ahead.y,t.origin.y),part(t.right.z,t.up.z,t.ahead.z,t.origin.z)};
}

// ---- Numbers in the table --------------------------------------------------------------------------------------------------------------------
namespace {
constexpr int kNothing=-1,kPoint=23,kDash=28,kMinutes=29,kSeconds=38;
constexpr float kDigitWidth=8;
LessonItem item(int picture,float x,float y,LessonSheet& sheet){return {pixel_to_sheet(x,y,sheet.depth_of(picture)),picture};}
void nothing(LessonItem& i){i.picture=kNothing;}            // where it would be stays as it was
}
int lesson_digit(int digit){return digit<0?kDash:3+digit;}

void lay_out_value(LessonItem (&items)[3],float value,LessonSheet& sheet){
    const int whole=static_cast<int>(value);
    float x=582;
    for(int i=0,place=1;i<3;++i,place*=10,x-=kDigitWidth)
        if(i==0||whole>=place)items[i]=item(lesson_digit(whole/place%10),x,197,sheet);else nothing(items[i]);
}

void lay_out_share(LessonItem (&items)[6],float share,float y,LessonSheet& sheet){
    const float hundredths=share*100.0f;
    int rest=std::min(static_cast<int>(std::ceil(hundredths)),10000);
    float x=600;
    for(int i=0;i<6;++i){
        if(i==2)items[i]=item(kPoint,x,y,sheet);
        else{
            const int digit=rest%10;const bool shown=rest>0||i<4;                   // "0.00" at the least
            rest/=10;
            if(shown)items[i]=item(lesson_digit(digit),x,y,sheet);else nothing(items[i]);
        }
        x-=i==1?3.0f:kDigitWidth;                           // the point needs less room
    }
}

void lay_out_count(LessonItem (&items)[3],int count,float y,LessonSheet& sheet){
    const float x=600;
    if(count>99){
        const int digits[3]={0,0,1};
        for(int i=0;i<3;++i)items[i]=item(lesson_digit(digits[i]),x-static_cast<float>(i)*kDigitWidth,y,sheet);
        return;
    }
    items[0]=item(lesson_digit(count%10),x,y,sheet);
    if(count>9)items[1]=item(lesson_digit(count/10),x-kDigitWidth,y,sheet);else nothing(items[1]);
    nothing(items[2]);
}

void lay_out_time(LessonItem (&items)[8],std::uint32_t time,bool known,float x,float y,LessonSheet& sheet){
    const std::uint32_t packed=packed_time(time);
    for(int i=0,place=0;i<8;++i){
        int picture=i==3?kSeconds:i==6?kMinutes:0;          // m ' ss " ttt, from right to left
        if(!picture){picture=lesson_digit(known?static_cast<int>(packed>>4*place&15):-1);++place;}
        items[i]=item(picture,x,y,sheet);
        x-=i==2?5.5f:i==5?4.0f:kDigitWidth;                 // the marks are narrow and stand closer
    }
}

void lay_out_times(LessonTable& t,const LessonTimes& best,bool has_best,const LessonTimes& now,int sections,LessonSheet& sheet){
    const auto row=[&](int column,int number,std::uint32_t time,bool known){
        lay_out_time(t.time[column][number],time,known,column?580.0f:512.0f,std::fma(static_cast<float>(number),26.0f,298.0f),sheet);
    };
    for(int i=0;i<sections;++i)row(0,i,has_best?best.section[i]:0,static_cast<std::int32_t>(best.section[i])>0);
    row(0,sections,best.total,has_best);
    for(int i=0;i<sections;++i)row(1,i,now.section[i],now.section[i]!=0);
    row(1,sections,now.total,now.total!=0);
}

// ---- The arrow -------------------------------------------------------------------------------------------------------------------------------
// Meant were degrees, but only one of the two angles is multiplied by pi; the other one is added as it is. So 270 "degrees" are 86. The first table was
// evidently tuned by hand until every arrow looked right, as its crooked numbers show.
float arrow_angle(const StartArrow& a,float base){return std::fma(a.turn,3.1415927f,base)/180.0f;}

// ---- The page --------------------------------------------------------------------------------------------------------------------------------
void update_lesson_page(LessonPage& p,bool start_pressed,LessonPageOutput& out){
    enum {FadingIn,Reading,FadingOut,Waiting,Leaving};
    constexpr int kDark=15;
    switch(p.phase){
    case FadingIn:
        if(--p.darkness<0){p.darkness=0;p.cover_shown=0;++p.phase;}
        break;
    case Reading:
        if(out.time_is_up()||start_pressed){++p.phase;p.cover_shown=1;}
        break;
    case FadingOut:
        if(++p.darkness>kDark){p.darkness=kDark;++p.phase;p.updates=0;}
        break;
    case Waiting:
        if(p.updates++>3)++p.phase;                         // counted twice, here and below: three updates instead of five
        break;
    case Leaving:out.next_screen();break;
    }
    out.frame();
    out.table();
    if(p.cover_shown)out.cover(static_cast<std::uint32_t>(static_cast<float>(p.darkness)/15.0f*255.0f)<<24);
    out.advice();
    out.map();
    ++p.updates;
}

void draw_advice(const int (&letters)[3],AdviceOutput& out){
    for(int i=0;i<3;++i)if(letters[i])out.line(i,letters[i],172,std::fma(static_cast<float>(i),23.0f,82.0f)-36.0f+24.0f);
}
}   // namespace idas3
