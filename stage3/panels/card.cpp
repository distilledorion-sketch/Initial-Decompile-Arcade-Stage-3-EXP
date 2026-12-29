#include "card.h"
#include "../camera/turns.h"
#include <algorithm>

namespace idas3 {
namespace {
// Sheet select01. A used-up card is a car that is due for its inspection; a card of the version before has its data transferred.
enum Own {
    RenewStripes=0,RenewText=1,TransferStripes=2,TransferText=3,NoNewCard=45,
    HandTakesCard=8,PleaseTakeCard=33,
    TopBar=10,RenewTitle=13,RenewTitleWithKey=14,TransferTitle=15,BuyTitle=16,InspectionStarts=17,TransferOrNot=18,
    MustTransfer=20,NotTransferred=21,Transferred=22,
    HandPaysCoin=25,HandOnStart=26,HandOnView=27,PressView=41,
    CardComesOut=32,MustBeInspected=34,InspectionCancelled=63,CardComesOut2=64,OldCardIsVoid=65
};
constexpr Spot kNone{0,0,0},kUp{0,-0.16f,0};
int opacity(int fade){return static_cast<int>(static_cast<float>(fade)/15.0f*255.0f);}

void add_background(StandingPictures& out){for(int i=0;i<4;++i)out.shared_background(i);out.shared(26);out.shared(27);}

void draw_price(const CounterPicture& p,Spot at,CounterScreenOut& out){
    out.credits(p.coins_missing);
    if(p.coins_missing>0)out.show_moved(HandPaysCoin,at);
}

// The card sticks out of the machine. After five seconds it beeps three times a second until the card is taken.
void draw_card_is_out(Spot at,std::int32_t& waited,CounterScreenOut& out){
    constexpr int kPatience=300,kBeep=20;
    at.z=0.01f;
    out.show(PleaseTakeCard);out.show_moved(HandTakesCard,at);
    if(++waited>kPatience&&waited%kBeep==0)out.beep();
}
void draw_both_halves(CounterScreenOut& out){out.background(0);out.background(1);}

void draw_renew_question(const CounterPicture& p,CounterScreenOut& out){
    out.show(TopBar);out.show(p.step>1?RenewTitle:RenewTitleWithKey);
    out.standing(kUp);
    if(p.free_play){out.show_moved(PressView,kUp);out.show_moved(HandOnView,kUp);}else draw_price(p,kUp,out);
    out.show_moved(HandOnStart,kUp);out.show_moved(60,kUp);
    out.clock();
}
void draw_old_card_question(const CounterPicture& p,CounterScreenOut& out){
    out.show(TopBar);out.show(TransferTitle);
    out.standing(kUp);
    if(p.free_play){out.show_moved(PressView,kUp);out.show_moved(HandOnView,kUp);}else draw_price(p,kUp,out);
    out.show_moved(HandOnStart,kUp);
    out.clock();
}
}   // namespace

void open_buy_screen(bool free_play,StandingPictures& out){
    out.own(56);                                            // 56 yes, 59 no, 60 "press the start button", 61 "card purchased"
    if(free_play){out.own(PressView);out.own(HandOnView);}          // no price then
    for(int p:{59,60,static_cast<int>(HandOnStart)})out.own(p);
    add_background(out);
    out.shared(0);                                          // hidden until the box of new cards is found empty, like the next one
    out.own(61);
}
void open_renew_screen(StandingPictures& out){add_background(out);out.own(62);}        // "inspect car" or "cancel"
void open_old_card_screen(StandingPictures& out){add_background(out);for(int p:{static_cast<int>(TransferOrNot),static_cast<int>(HandOnStart),60})out.own(p);}

void draw_buy_screen(const CounterPicture& p,bool sold_out,CounterScreenOut& out){
    if(!p.free_play)draw_price(p,kUp,out);
    if(sold_out)out.show(NoNewCard);
    out.reader_message();
    out.clock();
    if(p.fading)out.black(opacity(p.fade));
    out.standing(kUp);
    out.show(TopBar);out.show(BuyTitle);
}

void draw_renew_screen(const CounterPicture& p,std::int32_t& waited,CounterScreenOut& out){
    enum Step {FadeIn=0,Message=1,Asking=2,Paid=3,Making=4,GiveBack=5,GaveOldBack=9,SoldOut=11};
    switch(p.step){
    case FadeIn:case Message:out.show(TopBar);out.show(RenewTitleWithKey);out.show(RenewStripes);out.show(RenewText);break;
    case Asking:draw_renew_question(p,out);break;
    case Paid:draw_renew_question(p,out);out.show(InspectionStarts);break;
    case Making:case GiveBack:
        draw_both_halves(out);
        out.show(p.step==Making?CardComesOut2:CardComesOut);out.show(p.step==Making?OldCardIsVoid:MustBeInspected);
        if(p.reader==kReaderPutsOut)draw_card_is_out(kNone,waited,out);
        break;
    case GaveOldBack:draw_both_halves(out);for(int n:{CardComesOut,MustBeInspected,InspectionCancelled})out.show(n);break;
    case SoldOut:out.show(NoNewCard);break;
    }
    if(p.fading)out.black(opacity(p.fade));
    out.reader_message();
}

void draw_old_card_screen(const CounterPicture& p,std::int32_t& waited,CounterScreenOut& out){
    enum Step {FadeIn=0,Message=1,Asking=2,Paid=3,Making=4,GiveBack=5,GaveOldBack=9,SoldOut=11};
    switch(p.step){
    case FadeIn:case Message:for(int n:{TransferTitle,TopBar,TransferStripes,TransferText})out.show(n);break;
    case Asking:case Paid:out.show(TransferTitle);draw_old_card_question(p,out);break;      // the first picture twice
    case Making:
        draw_both_halves(out);out.show(CardComesOut2);out.show(OldCardIsVoid);
        if(p.reader==kReaderPutsOut)draw_card_is_out(kNone,waited,out);
        if(p.reader==kReaderDone)out.show(Transferred);      // "card data transferred"
        break;
    case GiveBack:
        draw_both_halves(out);out.show(CardComesOut);out.show(MustTransfer);
        if(p.reader==kReaderPutsOut)draw_card_is_out(kNone,waited,out);
        break;
    case GaveOldBack:draw_both_halves(out);for(int n:{CardComesOut,NotTransferred,MustTransfer})out.show(n);break;
    case SoldOut:out.show(NoNewCard);break;
    }
    if(p.fading)out.black(opacity(p.fade));
    out.reader_message();
}

// ---- The pages -----------------------------------------------------------------------------------------------------------------------------------------
namespace {
constexpr Spot kPage{0,-0.32f,0};
constexpr int kZero=36;                                     // the times are measured from the place of this picture
void show_higher(int picture,float higher,CardPagesOut& out){                        // 0C109240
    const Spot usual=out.place_of(picture);
    out.put(picture,{usual.x,usual.y+higher,usual.z});
    out.show(picture);
    out.put(picture,usual);
}
}

void draw_name_and_car(const NameAndCar& n,float higher,CardPagesOut& out){
    constexpr int kLettersPerSheet=81;
    constexpr int kMaker[]={28,29,31,32,33,34,35};
    constexpr int kColour=7,kTransmission=48;
    constexpr float kLetter=0.24f;
    Spot at{3.86f-static_cast<float>(n.letters-1)*0.5f*kLetter,-1.24f+higher,0};     // centred
    for(int i=0;i<n.letters;++i){
        const int sheet=std::min(n.name[i]/kLettersPerSheet,2);
        out.name_letter(sheet,n.name[i]-sheet*kLettersPerSheet,at);
        at.x+=kLetter;
    }
    show_higher(kMaker[n.maker],higher,out);
    out.car_name(n.car,higher);
    show_higher(kColour+n.colour,higher,out);
    show_higher(kTransmission+(n.manual?1:0),higher,out);
}

void draw_summary_page(const NameAndCar& n,std::uint32_t points,int uses_left,CardPagesOut& out){
    out.model(kPageModels,14,kPage);
    draw_name_and_car(n,-0.16f,out);
    out.points(points);
    out.uses_left(uses_left);
}

void light_part(bool (&lit)[kPartsShown],PartKind part,int fitted,int car,int tuning_course){
    switch(part){
    case FrontSpoiler:lit[(car==TruenoAE86||car==Nissan180SX)&&tuning_course==0?kFogLamps:kFrontSpoiler]=true;break;
    case Bonnet:lit[car==RoadsterNA&&fitted>0?kHardTop:kBonnet]=true;break;
    case Mirrors:lit[kMirrors]=true;break;
    case SideSkirts:lit[kSideSkirts]=true;break;
    case RearBumper:lit[(car==EvoV&&fitted==3)||(car==EvoVI&&fitted==2)||(car==EvoVII&&fitted==3)?kCarbonTrunk:kRearBumper]=true;break;
    case RearWing:lit[car==EvoVI&&fitted==1?kNoRearWing:kRearWing]=true;break;
    case Muffler:lit[kMuffler]=true;break;
    case Wheels:lit[kWheels]=true;break;
    case Sticker:lit[kSticker]=true;lit[kSecondSticker]=(fitted&2)!=0;break;
    default:break;                                          // engine and extra
    }
}

void draw_tuning_page(const bool (&lit)[kPartsShown],int tuning_course,int courses,int engine_level,CardPagesOut& out){
    constexpr int kBackground=15,kCourse=50,kLastCourse=54,kEngine=55,kMostLevels=5,kCarDrawing=0x43;
    struct Lit {int part,on_car,name;};
    constexpr Lit kList[]={
        {kWheels,0x42,13},{kMuffler,0x3a,12},{kFogLamps,0x36,11},{kFrontSpoiler,0x36,7},{kSideSkirts,0x3f,8},
        {kRearWing,0x3d,6},{kNoRearWing,0x3d,5},
        {kRearBumper,0x3b,4},{kMirrors,0x39,1},{kCarbonTrunk,0x35,2},{kHardTop,0x38,3},{kBonnet,0x34,10},{kSticker,0x41,9},{kSecondSticker,0x41,9}};
    constexpr Spot kCar{kPage.x+3.6799998f,kPage.y-1.91f,kPage.z+0.01f};
    out.model(kPageModels,kBackground,kPage);
    out.show_moved(tuning_course==courses-1?kLastCourse:kCourse+tuning_course,kPage);
    out.show_moved(kEngine+std::min(engine_level,kMostLevels),{0,-0.16f,0});
    out.model(kCarOutline,kCarDrawing,kCar);
    int names=0;
    for(const Lit& d:kList){
        if(!lit[d.part])continue;
        out.model(kCarOutline,d.on_car,{kCar.x,kCar.y,kCar.z+0.01f});
        const int column=names/4,row=names%4;               // four below each other, 27 pixels apart, columns 148 pixels apart
        const float x=std::fma(static_cast<float>(column),148.0f,108.0f)*0.01f,down=std::fma(static_cast<float>(row),27.0f,294.0f)*0.01f;
        out.model(kPageModels,d.name,{kPage.x+x,kPage.y-down,kPage.z+0.01f+0.1f});
        ++names;
    }
}

namespace {
constexpr int kFirstPage=5,kCourses=9,kSnowyAkina=8;
struct CellGrid {float left,top,column,row,line;};          // wet is a column to the right, the other direction a line below
template<class F>void for_cells(int page,F f){              // five courses, then four
    for(int row=page==0?0:kFirstPage;row<(page==0?kFirstPage:kCourses);++row)
        for(int direction=0;direction<2;++direction)for(int wet=0;wet<2;++wet)f(row,direction,wet,row*4+direction*2+wet);
}
Spot cell_place(const CellGrid& g,Spot from,int row,int direction,int wet){
    const float down=std::fma(g.line,static_cast<float>(direction),std::fma(g.row,static_cast<float>(row%kFirstPage),g.top));
    return {(wet?g.left+g.column:g.left)+from.x,from.y-down,from.z};
}
constexpr int variant(int course,int direction,int wet){return course*2+direction+wet*18;}
}

void draw_times_page(const TimesPage& p,int page,CardPagesOut& out){
    constexpr int kBackground=16,kDay=64;                   // 65 = night
    constexpr float kWidth=0.625f,kHeight=0.6f;
    constexpr CellGrid kGrid{5.45f,3.98f,1.92f,0.45f,0.18f};
    out.model(kPageModels,kBackground+page,kPage);
    out.set_size(0.62f,kHeight);
    for_cells(page,[&](int row,int direction,int wet,int cell){
        if(p.no_times[cell]){out.no_time(cell,kWidth,kHeight);return;}
        if(!p.times[cell])return;                           // snowy Akina is never dry
        out.time(cell,packed_time(static_cast<std::uint32_t>(p.best_time[variant(p.course_order[row],direction,wet)])),kWidth,kHeight);
        Spot at=cell_place(kGrid,out.place_of(kZero),row,direction,wet);
        at.x+=1.05f;at.y-=0.01f;
        out.show_moved(kDay+p.at_night[cell],at);
    });
    out.set_size(1,1);
}

VersusStatistics versus_statistics(int wins,int losses,int level,int run){
    constexpr int kMost=9999;
    const int races=wins+losses;
    const int share=races?static_cast<int>(static_cast<float>(wins)/static_cast<float>(races)*1000.0f):0;
    return {std::min(races,kMost),std::min(wins,kMost),std::min(losses,kMost),share,level,run};
}

void draw_versus_page(const VersusStatistics& s,CardPagesOut& out){
    constexpr int kBackground=18,kGauge=66;
    out.model(kPageModels,kBackground,kPage);
    out.statistic(0,s.races);out.statistic(1,s.wins);out.statistic(2,s.losses);out.statistic(3,s.share);
    if(s.races>0)show_higher(kGauge+static_cast<int>(static_cast<float>(s.share)/50.0f),-0.16999999f,out);
    out.statistic(4,s.level);out.statistic(5,s.run);
}

void draw_passwords_page(const PasswordsPage& p,int page,CardPagesOut& out){
    constexpr int kBackground=19,kLetters=14,kPictures=64;
    constexpr CellGrid kGrid{5.44f,4,1.92f,0.43f,0.17f};
    out.model(kPageModels,kBackground+page,kPage);
    out.password_size(1.3f,1);
    for_cells(page,[&](int row,int direction,int wet,int cell){
        if((p.course_order[row]==kSnowyAkina&&!wet)||!p.there[cell])return;
        Spot at=cell_place(kGrid,out.place_of(0),row,direction,wet);
        for(int i=0;i<kLetters;++i){
            const std::int32_t* found=std::find(p.pictures,p.pictures+kPictures,p.letters[p.password[cell][i]]);
            out.password_letter(found==p.pictures+kPictures?0:static_cast<int>(found-p.pictures),at);
            at.x+=0.08f;
            if(i==2||i==6||i==10)at.x+=0.06f;
        }
    });
    out.password_size(1,1);
}

int lever_angle(int updates){
    constexpr float kSpeed=1.7f,kFar=35;                    // degrees
    const int t=updates%100;
    const auto since=[&](int start){return static_cast<float>(t-start);};
    float degrees=0;
    if(t<20)degrees=since(0)*-kSpeed;
    else if(t<40)degrees=std::fma(since(20),kSpeed,-kFar);
    else if(t>=50&&t<70)degrees=since(50)*kSpeed;
    else if(t>=70&&t<90)degrees=kFar-since(70)*kSpeed;
    return static_cast<int>(degrees*65536.0f/360.0f+0.5f)&0xffff;
}

void draw_settings_page(const SettingsPicture& s,CardPagesOut& out){
    enum {Off,ChoosingLine,ChoosingValue};
    constexpr int kLineCursor=88,kArrow=90,kFront=24,kFrontNoLever=25,kFrontLever=26,kBackground=21;
    struct Line {int choices,usual,selected;float narrowest,by;int help,help_lines,value_help,value_help_lines;};
    constexpr Line kLines[]={
        {3,92,96,1.25f,0.25f,1,1,10,4},{3,105,109,1.25f,0.25f,2,3,14,4},{9,112,121,0.75f,0.25f,5,1,18,2},
        {2,131,135,1.95f,0.45f,6,1,20,2},{2,99,102,1.35f,0.35f,7,3,22,4}};
    const Line& line=kLines[s.line];
    const auto text=[&](int first,int lines,float x){for(int i=0;i<lines;++i)out.text(first+i,x,i==0);out.end_of_text();};
    const auto cursor=[&]{out.put(kLineCursor,s.line_at[s.line]);out.show(kLineCursor);};
    if(s.editing==Off){out.lever();text(0,1,200);out.model(kPageModels,kFrontLever,{0,0,0});}
    else if(s.editing==ChoosingLine){text(line.help,line.help_lines,120);cursor();out.model(kPageModels,kFrontNoLever,{0,0,0});}
    else if(s.editing==ChoosingValue){
        text(line.value_help,line.value_help_lines,s.line==0||s.line==2?100.0f:120.0f);
        cursor();
        out.model(kPageModels,kFront,{0,0,0.0001f});
        // The mark around the value breathes twice a second.
        const Spot usual=out.place_of(kArrow),&choice=s.choice_at[9*s.line+s.chosen[s.line]];
        out.arrow({choice.x+usual.x,choice.y+usual.y,choice.z+usual.z},std::fma(cosine_of_turns(s.updates*2184),line.by,line.narrowest));
    }
    out.model(kPageModels,kBackground,kPage);
    for(int l=0;l<5;++l)for(int i=0;i<kLines[l].choices;++i)out.show_moved((s.chosen[l]==i?kLines[l].selected:kLines[l].usual)+i,kPage);
}
}   // namespace idas3
