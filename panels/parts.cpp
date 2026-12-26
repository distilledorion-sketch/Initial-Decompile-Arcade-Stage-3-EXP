#include "parts.h"

namespace idas3 {
namespace {
enum Words {
    EngineBackground=0,EngineWords=1,NextLevel=2,EngineFrame=3,ShopFrame=4,ShopBackground=5,Price=6,Zero=7,           // the ten digits are 7 to 16
    CourseComplete=17,LastCourseComplete=21,ShopClock=22,EngineName=23,ShopPartName=24,PartName=25,SpecialPartName=26,
    EnginePointsEnd=28,Points=29,PointsEnd=30,Money=31,PriceEnd=32,StepBackground=33,CourseLetter=34,LastCourseLetter=38,NextStep=39,StepWords=40
};
constexpr float kDigit=0.13f,kFront=0.02f,kMiddle=0.01f;
constexpr int kMakers=42;
constexpr int kNoWing=27;                                   // Evo6 in story/rivals.h, the rival in the Evo VI: his rear wing has its own wording
constexpr int kLongNameStep=6;                              // of the Evo III, where the words before the engine's name stand six pixels to the left

void digit(Sheet& s,int value,Spot at){s.show_moved(Zero+value%10,at);}

// From the left, at least four digits, and nothing for the missing ones. Returns the place behind the number.
Spot left_aligned(Sheet& s,int value,int largest_unit,Spot at){
    for(int unit=largest_unit;unit>=1;unit/=10)if(unit<=1000||value>=unit){digit(s,value/unit,at);at.x+=kDigit;}
    return at;
}
// With empty room for the missing digits, down to `always` digits' worth of zeros.
void right_aligned(Sheet& s,int value,int largest_unit,int always,Spot at){
    for(int unit=largest_unit;unit>=1;unit/=10,at.x+=kDigit)if(unit<=always||value>=unit)digit(s,value/unit,at);
}
void rival_name(PartsSheets& out,int rival,Spot at){if(out.rival_names[rival]>=0)out.words.show_moved(out.rival_names[rival],at);}
void maker_logo(PartsSheets& out,int maker,Spot at){if(maker>=0&&maker<kMakers)out.logos.show_moved(out.maker_logos[maker],at);}

// "At so many points". On a bottom line 3.55 below the middle of the sheet's own places.
void reached_points(PartsSheets& out,int points,int end){
    Spot at{0.2f,-3.55f,kFront};
    out.words.show_moved(Points,at);at.x+=1.2f;
    out.words.show_moved(end,left_aligned(out.words,points,100000,at));
}
}

void draw_step_page(const StepPage& p,std::uint32_t colour,PartsSheets& out){
    const bool last_course=p.course==p.courses-1;           // it has a letter of its own, however many there are before it
    const auto shown=[&](StepLines line){return (p.show&line)!=0;};
    Sheet& words=out.words;
    out.colour(colour);
    words.show(StepBackground);
    words.show_moved(StepWords,{0,0,kMiddle});
    words.show_moved(last_course?LastCourseLetter:CourseLetter+p.course,{0,0,kMiddle});
    if(shown(kStepPoints))reached_points(out,p.now->points,PointsEnd);
    if(shown(kStepRival))rival_name(out,p.rival,{2.4f,-3.72f,kFront});
    if(shown(kStepMaker)&&p.now)maker_logo(out,p.now->number,{1.7f,-3.92f,kFront});
    if(shown(kStepName)){
        Spot at{0.2f,-3.96f,kFront};
        int wording=PartName;
        if(p.rival==kNoWing&&p.course==0&&p.now->part==RearWing)wording=SpecialPartName;
        else if(p.now->part==Engine){
            wording=EngineName;
            if(p.car==EvoIII&&p.course==0&&p.step==kLongNameStep)at.x-=0.06f;
        }
        words.show_moved(wording,at);
        out.part_name(colour);
    }
    if(shown(kStepNextGoal)){
        words.show_moved(NextStep,{0,0,kFront});
        if(p.goal>0)right_aligned(words,p.goal,100000,1000,{4.97f,-3.56f,kFront});
        words.show_moved(NextStep,{0,0,kFront});            // twice in the original too
    }
    if(shown(kStepListComplete))words.show_moved(last_course?LastCourseComplete:CourseComplete+p.course,p.list_complete);
}

void draw_engine_page(const EnginePage& p,std::uint32_t colour,PartsSheets& out){
    const auto shown=[&](StepLines line){return (p.show&line)!=0;};
    Sheet& words=out.words;
    out.colour(colour);
    words.show(EngineBackground);
    words.show_moved(EngineWords,{0,0,kMiddle});
    words.show_moved(EngineFrame,{0,0,kMiddle});
    if(shown(kStepPoints))reached_points(out,p.now->points,EnginePointsEnd);
    if(shown(kStepName)){
        out.part_name(colour);
        words.show_moved(EngineName,{0,-3.96f,shown(kStepPoints)?kFront:kMiddle});
    }
    if(shown(kStepNextGoal)){
        words.show_moved(NextLevel,{0,0,kFront});
        if(p.next->points>0)right_aligned(words,p.next->points,100000,1000,{4.97f,-3.56f,kFront});
    }
}

void draw_shop_page(const ShopPage& p,std::uint32_t colour,PartsShopSheets& out){
    Sheet& words=out.words;const DressUp& part=*p.part;
    out.colour(colour);
    words.show_moved(ShopBackground,{0,-0.4f,0});
    words.show_moved(ShopFrame,{0,-0.4f,0});
    words.show_moved(ShopClock,{0,-0.41f,kMiddle});
    const int seconds=p.clock/60;
    if(seconds>9){
        out.clock_digit(seconds/10%10,{5.1f,-3.3000002f,kFront});
        out.clock_digit(seconds%10,{5.1f+0.34f,-3.3000002f,kFront});
    }else out.clock_digit(seconds,{5.27f,-3.3000002f,kFront});

    words.show_moved(Money,{0,-0.4f,kMiddle});
    if(p.money>=0)right_aligned(words,p.money,100000000,1,{4.65f,-0.4f-4.12f,kMiddle});

    words.show_moved(Price,{4,-4.2f,kFront});
    if(part.cost!=0)words.show_moved(PriceEnd,left_aligned(words,part.cost,10000,{5,-4.2f,kFront}));
    out.part_name(colour);
    words.show_moved(part.rival==kNoWing&&part.part==RearWing?SpecialPartName:ShopPartName,{0.2f,-3.98f,kFront});
    maker_logo(out,part.maker,{1.7f,-4,kFront});
    if(part.rival>=0)rival_name(out,part.rival,{2.4f,-3.74f,kFront});

    constexpr float kLarge=0.4f,kSmall=0.32f;
    const bool yes=p.selected==Buy::Yes;
    out.choice(Buy::Yes,{2.72f,-4.4f,kFront},yes?kLarge:kSmall,yes);
    if(yes)out.cursor(Buy::Yes,{1.44f,-3.88f,kFront});
    out.choice(Buy::No,{2.52f,-4.4f,kFront},yes?kSmall:kLarge,!yes);
    if(!yes)out.cursor(Buy::No,{1.24f,-3.88f,kFront});
}
}   // namespace idas3
