#include "choices.h"
#include "../story/selection.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace idas3 {
namespace {
constexpr MenuModel kBackground{kSharedParts,0x36},kSecondBackground{kSharedParts,0x2e};
constexpr int kNarrowView=5461,kWideView=0x4000;            // 30 and 90 degrees

int whole(float v){return static_cast<int>(v);}
}

void draw_menu_background(MenuStage& out){out.start(kNarrowView);out.show(kBackground);out.show(kSecondBackground);}

// ---- What to play ------------------------------------------------------------------------------------------------------------------------------
namespace {
struct ModeEntry {Placement at;int back,face,frame,glow;};
constexpr ModeEntry kModeEntries[3]={                       // 0C2A1478
    {{3.9199998f,-1.4399999f,0.01f},0x10,7,0x0b,0x0c},{{2.8799999f,-2.3999999f,0.01f},0x11,8,0x0d,0x0e},{{4.0f,-3.36f,0.01f},0x0f,6,0x09,0x0a}
};
MenuModel mode_part(int number){return {kModeParts,number};}

// 0C193500
void mode_entry(const ModePage& p,const ModeEntry& e,bool selected,MenuStage& out){
    const float grown=std::min(std::fma(static_cast<float>(p.updates)/6.0f,0.02f,0.98f),1.0f);          // jumps to the front in six pictures
    // It flickers only in the first half of the way out; then frame and glow stay on.
    const auto on=[&]{return frame_is_on(p.confirmed,p.updates)||p.confirmed>0.5f;};
    out.show(mode_part(e.back),{},selected?Shade::Chosen:Shade::OtherBack);
    if(!selected){out.show(mode_part(e.face),e.at.sized(0.7f),Shade::Other);return;}
    const Placement front=e.at.sized(grown);
    if(on())out.show(mode_part(e.frame),front);
    out.show(mode_part(e.face),front.moved(0,0,0.01f),Shade::Chosen);
    if(p.confirmed>0&&on()){
        const int strength=whole(std::min(2.0f-(p.confirmed+p.confirmed),1.0f)*255.0f);
        out.show_glowing(mode_part(e.glow),e.at.moved(0,0,0.01f),strength);
    }
}
}

void select_mode_picture(ModePage& p,int mode){
    if(p.selected==mode)return;
    p.selected=mode;p.shown_for[mode]=0;p.level[mode]=0;p.updates=0;
}

void draw_mode_page(ModePage& p,MenuStage& out){
    out.start();
    int& shown=p.shown_for[p.selected];
    shown=std::min(shown+1,20);
    p.level[p.selected]=static_cast<float>(shown)*0.05f;
    out.show(kBackground);
    out.show(mode_part(0));
    out.show(mode_part(0x12));
    // The others are dark, and black once the page is half gone.
    const float light=1.0f-(p.confirmed+p.confirmed);
    out.grey(Shade::OtherBack,whole(255.0f*std::max(light*0.3f,0.0f)));
    out.grey(Shade::Other,whole(255.0f*std::max(light*0.5f,0.0f)));
    for(int i=0;i<3;++i)mode_entry(p,kModeEntries[i],p.selected==i,out);
    out.show(mode_part(4));
    out.show(mode_part(5),Placement{}.moved(0,0,0.02f));
    if(static_cast<unsigned>(p.selected)<3)out.show(mode_part(1+p.selected));       // what it is about
    ++p.updates;
}

// ---- Time attack: one of two -----------------------------------------------------------------------------------------------------------------
namespace {
struct ChoiceStyle {float z,frame_z;};
void choice(const TwoChoices& p,int which,MenuModel picture,MenuModel frame,ChoiceStyle style,MenuStage& out){
    const Placement at=at_pixel(320,128,style.z);               // both: the models are as far apart as they have to be
    if(p.selected==which){
        out.show(picture,at,Shade::Chosen);
        if(frame_is_on(p.confirmed,p.updates))out.show(frame,at.moved(0,0,style.frame_z));
    }else out.show(picture,at.sized(0.8f),Shade::Other);
}
}

void draw_direction_page(TwoChoices& p,int course,MenuStage& out){
    // The words for the two directions, by course: a circuit is driven to the left or to the right, a pass down or up, and the roads that lead from one place to
    // another there and back. Irohazaka is one way, so its other direction is "backwards".
    enum Words {Up=0x10+1,Down=0x12,Left=0x13,Backwards=0x14,Right=0x15,There=0x16,Back=0x10};
    static constexpr int kWords[9][2]={                     // 0C2A2358
        {Left,Right},{Left,Right},{Down,Up},{Down,Up},{There,Back},{Down,Backwards},{There,Back},{There,Back},{Down,Up}
    };
    constexpr int kFrameOf=7;                               // the frame around a word comes seven models later
    out.start();
    out.show(kBackground);out.show({kRouteParts,0x1f});out.show({kRouteParts,0x1e});
    for(int i=0;i<2;++i)choice(p,i,{kRouteParts,kWords[course][i]},{kRouteParts,kWords[course][i]+kFrameOf},{0.02f,-0.01f},out);
    ++p.updates;
}
void draw_weather_page(TwoChoices& p,MenuStage& out){
    out.start();
    out.show(kBackground);out.show({kWeatherParts,0});out.show({kWeatherParts,1});
    for(int i=0;i<2;++i)choice(p,i,{kWeatherParts,2+i},{kWeatherParts,4+i},{0.05f,-0.02f},out);
    ++p.updates;
}
void draw_time_of_day_page(TwoChoices& p,MenuStage& out){
    out.start();
    out.show(kBackground);out.show({kTimeOfDayParts,5});
    out.show({kTimeOfDayParts,0},p.selected==1?Placement{}.moved(-1.28f,0):Placement{});
    for(int i=0;i<2;++i)choice(p,i,{kTimeOfDayParts,1+i},{kTimeOfDayParts,3+i},{0.05f,-0.02f},out);
    ++p.updates;
}

namespace {
enum TimeGlyph {Minutes=1,Dash=2,Seconds=3,Zero=4};        // ' - " and the digits
void time_glyph(int number,Placement& at,MenuStage& out){
    out.show({kRouteParts,number},at);
    at=at.moved(number==Minutes||number==Seconds?0.08f:0.099999994f,0);
}
// 0C199960
void best_time_row(const BestTime* best,float y,const CarPictures* cars,MenuStage& out){
    const bool known=best&&best->car>=0&&best->time!=0;
    const auto digit=[&](int place){
        if(!known)return int(Dash);
        const int d=static_cast<int>(best->time>>4*place&15);
        return d>9?int(Dash):Zero+d;
    };
    Placement at=Placement{}.moved(0.65999997f,y,0.01f);
    for(int glyph:{digit(5),int(Minutes),digit(4),digit(3),int(Seconds),digit(2),digit(1),digit(0)})time_glyph(glyph,at,out);
    if(known)out.show({kTimeAttackParts,cars[best->car].small_name&0xffff},Placement{}.moved(1.4399999f,y,0.01f).sized(cars[best->car].name_width,1));
}
}

void draw_best_times_page(const BestTime* const best[3],const CarPictures* cars,MenuStage& out){
    out.start();
    out.show({kRouteParts,0});out.show({kRouteParts,0x0f},Placement{}.moved(0,0,0.05f));
    best_time_row(best[0],-3.6f,cars,out);best_time_row(best[1],-3.8f,cars,out);best_time_row(best[2],-4.0f,cars,out);
    // Six more ' and " that nobody ever sees: the steps from one to the next are given in pixels but used as hundreds of pixels, so all of them land far outside
    // the screen. (Left from an earlier version of the rows above, it seems.)
    static constexpr float kColumns[8]={0,10,8,10,10,8,10,10},kRows[3]={0,20,20};
    Placement row=at_pixel(66,360,0.04f);
    for(float down:kRows){
        row=row.moved(0,down);
        Placement at=row;
        for(int c=0;c<8;++c){
            at=at.moved(kColumns[c],0);
            if(c==1)out.show({kRouteParts,Minutes},at);
            else if(c==4)out.show({kRouteParts,Seconds},at);
        }
    }
}

// ---- Mission -----------------------------------------------------------------------------------------------------------------------------------
void draw_mission_page(TwoChoices& p,bool notice,MenuPages& out){
    const auto part=[](int n){return MenuModel{kMissionParts,n};};
    const int selected=p.selected!=0;
    out.start(kNarrowView);
    out.show(kBackground);out.show(kSecondBackground);out.show(part(5));out.show(part(4));
    const Placement at=Placement{}.moved(3.1999998f,-1.28f,0.01f),front=at.moved(0,0,0.01f);
    if(frame_is_on(p.confirmed,p.updates))out.show(part(2+selected),at);
    out.show(part(selected),front,Shade::Chosen);
    out.show(part(1-selected),front.sized(0.8f),Shade::Other);
    if(notice)out.notice();
    ++p.updates;
}

// ---- The maker ---------------------------------------------------------------------------------------------------------------------------------
namespace {
constexpr int kEmblemOf[kMakers]={6,3,0,2,1,4,5};           // the artist sorted them by the alphabet: Honda, Mazda, Mitsubishi, Nissan, Subaru, Suzuki, Toyota
constexpr int kEmblemFrame=7;                               // the light behind an emblem comes seven models after it
constexpr std::int32_t kMakerAt[kMakers]={Suzuki,Mazda,Honda,Toyota,Nissan,Mitsubishi,Subaru};      // 0C2A83FC, from left to right
}

void draw_maker_background(MenuStage& out){
    out.start();
    out.show(kBackground);out.show(kSecondBackground);out.show({kMakerWords,0x11});out.show({kMakerWords,0x10});
}

void draw_maker_list(MakerPage& p,MenuStage& out){
    out.start();
    float x=0.32f;
    for(int i=0;i<kMakers;++i){
        const int emblem=kEmblemOf[kMakerAt[i]];
        const bool selected=p.selected==i;
        const float half=selected?0.48f:0.39999998f;       // the selected one gets more room, so the others move aside
        x+=half;
        if(selected){
            const Placement at=Placement{}.moved(x,-1.28f,0.0001f);
            out.show({kEmblems,emblem},at,Shade::Chosen);
            if(frame_is_on(p.confirmed,p.updates))out.show({kEmblems,emblem+kEmblemFrame},at.moved(0,0,-0.0001f));
        }else out.show({kEmblems,emblem},Placement{}.moved(x,-1.28f,0.00029999999f).sized((1.0f-p.confirmed)*0.8f),Shade::Other);
        x+=half;
    }
    const int maker=kMakerAt[p.selected],number=kEmblemOf[maker];
    const bool extra=p.extra_for_subaru&&maker==Subaru;
    const Placement front=Placement{}.moved(0,0,0.001f);
    out.show({kMakerWords,7});
    out.show({kMakerWords,number},front);
    out.show({kSmallCars,1+number});                        // all his cars in one model
    if(extra)out.show({kSmallCars,0});
    out.show({kMakerWords,9+number},front);
    if(extra)out.show({kMakerWords,8},front);
    ++p.updates;
}

// ---- The car -----------------------------------------------------------------------------------------------------------------------------------
namespace {
constexpr int kRoom=4;                                      // cars side by side

// 0C1B5B40
void car_strip(CarPage& p,const CarPageData& d,MenuStage& out){
    const int shown=std::min(p.cars,kRoom),slide=p.slide_strip;
    int number=p.selected-p.place;                          // the car on the far left
    if(number<0)number+=p.cars;
    if(p.slide_strip>0)--p.slide_strip;
    if(p.slide_strip<0)++p.slide_strip;
    Placement at=Placement{}.moved(1.12f,-1.28f,0.001f).moved(static_cast<float>(slide)*0.25f,0);
    for(int i=0;i<shown;++i){
        const int car=d.cars[p.maker][number];
        if(static_cast<unsigned>(car)>=kCarModels)continue;                         // leaves no gap, but tries the same one again
        const MenuModel picture{kSmallCars,d.pictures[car].small_car&0xffff};
        if(i==p.place){
            at=at.moved(0.64f,0);
            if(frame_is_on(p.confirmed,p.updates)){
                const Placement frame=at.moved(0,0.02f,0.001f);
                out.show({kCarWords,0x24},frame);
                if(p.confirmed>0)out.show({kCarWords,0x24},frame);                  // twice is brighter
            }
            out.show(picture,at.moved(0,0,0.02f),Shade::Chosen);
            at=at.moved(0.64f,0);
        }else{
            at=at.moved(0.576f,0);
            out.show(picture,at.sized((1.0f-p.confirmed)*0.7f),Shade::Other);
            at=at.moved(0.576f,0);
        }
        if(++number>=p.cars)number=0;
    }
    if(p.cars>kRoom){                                       // the arrows: there is more
        out.show({kSharedParts,0x30});
        out.show({kSharedParts,0x32},Placement{}.moved(-0.03f,0,0.03f));
    }
}
// Whose car is it? 0C1B5E20
void famous_driver(const CarPage& p,const CarPageData& d,MenuStage& out){
    const int rival=d.driver_of[p.car];
    if(rival<0)return;
    out.show({kRivalFaces,d.rivals[rival].face&0xffff},Placement{}.moved(1.27f,-2.23f,0.001f).sized(0.8f),Shade::Chosen);
    out.show({kRivalFaces,d.rivals[rival].name&0xffff},Placement{}.moved(0.69f,0,0.001f));
    out.show({kRivalFaces,1});
    out.show({kRivalFaces,2},Placement{}.moved(-1.21f,0,0.001f));
}
}

void move_on_car_strip(CarPage& p,int selected,const CarPageData& d){
    const auto next_to=[&](int difference){const int n=difference+p.cars;return n-n/p.cars*p.cars==1;};
    constexpr int kSlide=4;
    const int before=p.selected;
    if(p.cars>kRoom){                                       // more than fit: at the ends the strip moves instead of the mark
        if(next_to(before-selected)){
            if(p.place>0){--p.place;p.slide_mark=-kSlide;p.slide_strip=0;}else{p.slide_strip=-kSlide;p.slide_mark=0;}
        }else if(next_to(selected-before)){
            if(p.place<kRoom-1){++p.place;p.slide_mark=kSlide;p.slide_strip=0;}else{p.slide_strip=kSlide;p.slide_mark=0;}
        }
    }else if(selected<before){if(p.place>0)--p.place;}
    else if(selected>before){if(p.place<kRoom-1)++p.place;}
    p.selected=selected;
    p.car=d.cars[p.maker][selected];
}

void draw_car_page_front(MenuStage& out){out.start(kNarrowView);out.show(kSecondBackground);}

void draw_car_page(CarPage& p,const CarPageData& d,MenuStage& out){
    p.maker=d.maker;
    out.start(kWideView);
    car_strip(p,d,out);
    out.show(kBackground);out.show({kCarWords,0x2b});out.show({kCarWords,0x2a});
    const Placement corner=Placement{}.moved(0.59f,-1.28f,0.03f).sized(0.9f);               // the maker's emblem stays on the page
    out.show({kEmblems,kEmblemOf[p.maker]+kEmblemFrame},corner);
    out.show({kEmblems,kEmblemOf[p.maker]},corner.moved(0,0,0.001f),Shade::Chosen);
    famous_driver(p,d,out);
    if(d.pictures[p.car].name>0)out.show({kCarWords,d.pictures[p.car].name&0xffff},Placement{}.moved(0,0,0.001f));
    out.show({kCarWords,0});
    ++p.updates;
}

void draw_colour_chips(const ColourChips& c,const Paint* paints,int count,MenuStage& out){
    // Nearly black paints are shown three times as bright, or nobody could tell them apart. Which ones is a list by hand.
    const auto too_dark=[&](int i){return (c.car==30&&(i==3||i==4))||(c.car==34&&i==7)||(c.car==22&&i==4)||(c.car==3&&i==3);};
    out.show({kCarWords,0x25});
    for(int i=0;i<count;++i){
        std::uint32_t rgb=std::uint32_t(paints[i].red)<<16|std::uint32_t(paints[i].green)<<8|paints[i].blue;
        if(too_dark(i))rgb=(rgb&0x3f3f3f)*3;
        const bool selected=c.selected==i;
        const Placement at=Placement{}.moved(0.34f,-(std::fma(static_cast<float>(i),20.0f,180.0f)*0.01f),0.001f);
        out.show_coloured({kCarWords,selected?0x26:0x27},at,rgb);
        if(selected)out.show({kCarWords,0x28},at.moved(0,0,-0.001f));
    }
}
}   // namespace idas3
