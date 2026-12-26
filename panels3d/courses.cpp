#include "courses.h"
#include "../story/selection.h"
#include "../driving/game_math.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr MenuModel kStarMark{kCoursePictures,0x1b};
constexpr float kNearer=0.01f,kUnderName=-1.68f;

// The artist sorted the courses by the alphabet: Akagi, Akina in snow, Akina, Happogahara, Irohazaka, Myogi, ?, Shomaru, Tsuchisaka, Usui. The seventh has a
// picture and a name in the files, but no map and no line below the name, and nothing shows it.
struct CourseModels {int picture,name,below,map;};
constexpr CourseModels models_of(int course){
    constexpr int kPlace[9]={5,9,0,2,3,4,7,8,1};
    const int with_gap=kPlace[course],without=with_gap>6?with_gap-1:with_gap;
    return {0x0f+with_gap,0x14+with_gap,0x1f+without,1+without};
}
MenuModel words(int n){return {kCourseWords,n};}
MenuModel picture(int n){return {kCoursePictures,n};}

// Bunta on Akina, Keisuke's and Takumi's second race on Tsuchisaka: they only show a question mark until the story has got that far. The same flags decide how many the menu offers (opponents_on_offer).
bool still_secret(int course,int place,std::uint32_t flags){
    return (course==Akina&&place==5&&!(flags&kBeatRival29))||(course==Tsuchisaka&&place==4&&!(flags&kAllRivalsBeaten))||(course==Tsuchisaka&&place==5&&!(flags&kBeatRival28));
}
constexpr MenuModel kQuestionMark{kRivalFaces,0};
}

MenuModel course_name(int course){return words(models_of(course).name);}
MenuModel course_line_below(int course){return words(models_of(course).below);}

// ---- The row of courses -----------------------------------------------------------------------------------------------------------------------
void move_on_course_row(CourseRow& r,int selected,const CourseMenuList& menu){
    constexpr int kSlide=5,kLast=4;
    const int before=r.selected;
    if((before-selected+menu.count)%menu.count==1){
        if(r.place>0){--r.place;r.slide_mark=-kSlide;r.slide_row=0;}else{r.slide_row=-kSlide;r.slide_mark=0;}
    }else if((selected-before+menu.count)%menu.count==1){
        if(r.place<kLast){++r.place;r.slide_mark=kSlide;r.slide_row=0;}else{r.slide_row=kSlide;r.slide_mark=0;}
    }
    r.selected=selected;
}

void draw_course_row(CourseRow& r,const CourseMenuList& menu,MenuStage& out){
    const float others=(1.0f-r.confirmed)*0.9f,slid=static_cast<float>(r.slide_row)/5.0f;
    int number=r.selected-r.place;                          // the course on the far left
    while(number<0)number+=menu.count;
    int from=0,to=5;                                        // one more while the row slides, on the side where it comes in
    if(r.slide_row>0){--r.slide_row;from=-1;}
    if(r.slide_row<0){++r.slide_row;to=6;}
    for(int i=from;i<to;++i){
        const MenuModel m=picture(models_of(menu.courses[number]).picture);
        const Placement at=Placement{}.moved(1.2f,-1.28f,0.01f).moved(static_cast<float>(i)+slid,0);
        if(i==r.place){
            if(frame_is_on(r.confirmed,r.updates))out.show(picture(0x19),at.moved(0,0,-0.01f));
            out.show(m,at,Shade::Chosen);
        }else out.show(m,at.sized(others),Shade::Other);
        if(++number>=menu.count)number=0;
    }
    const CourseModels chosen=models_of(menu.courses[r.selected]);
    out.show(words(chosen.name));
    out.show(words(chosen.below),Placement{}.moved(0,kUnderName));
    out.show(picture(chosen.map));
    ++r.updates;
}

void draw_course_page_frame(MenuStage& out){
    Placement at;
    const auto nearer=[&](float z){at=at.moved(0,0,z);};
    out.show(words(0x53),at);
    nearer(0.01f);out.show(picture(0x1a),at);
    nearer(0.04f);out.show(words(0x50),at);out.show(words(0x51),at);
    nearer(0.01f);out.show(words(0x4e),at);out.show(words(0x4f),at);
    out.show(words(0x1e));
    out.show(picture(0x0e),Placement{}.moved(0,0,-0.05f));
}

void draw_course_name(int course,MenuStage& out){
    const CourseModels m=models_of(course);
    out.start();
    out.show(words(0x1e));
    out.show(words(m.name));out.show(words(m.below),Placement{}.moved(0,kUnderName,kNearer));
    out.show(picture(m.map));
}
void draw_music_title(int music,bool other_set,MenuStage& out){
    constexpr int kNoTitle=0x2b,kFirstTitle=0x2c,kPieces=11;
    out.start();
    Placement at=Placement{}.moved(0,0,0.03f);
    out.show(words(0x29),at);
    at=at.moved(0,0,0.01f);
    if(other_set){out.show_glowing(words(kNoTitle),at.moved(0,-0.04f),0xaa);return;}
    out.show(words(0x2a),at);
    out.show(words(static_cast<unsigned>(music)<kPieces?kFirstTitle+music:kNoTitle),at);
}

// ---- The story --------------------------------------------------------------------------------------------------------------------------------
void draw_story_course_page(CourseRow& r,int selected,const CourseMenuList& menu,const StoryProgress& s,MenuStage& out){
    // Who waits there: faces from the left, three above three. By place in the menu (0C2A1AAC), in the order of opponent_at.
    static constexpr int kFaces[9][6]={
        {0x0a,0x0e,0x19},{0x21,0x04,0x11},{0x1f,0x0f,0x0d},{0x09,0x13,0x1c,0x16,0x1e,0x05},{0x18,0x1b,0x0b},{0x12},{0x06,0x1a,0x20},{0x14,0x17,0x22},{0x10,0x15,0x07,0x08,0x0c,0x1d}
    };
    static constexpr float kAt[6][2]={{93,334},{158,334},{223,334},{125,422},{190,422},{255,422}};
    move_on_course_row(r,selected,menu);
    out.start();
    out.show(picture(0));
    const int course=menu.courses[selected];
    const auto place=[&](int i){return at_pixel(kAt[i][0],kAt[i][1],0.05f).sized(0.75f);};
    for(int i=0;i<6;++i){
        if(kFaces[selected][i]==0)continue;
        const bool beaten=s.records.wins(opponent_at(course,i))!=0;
        out.show({kRivalFaces,kFaces[selected][i]},place(i),beaten?Shade::Other:Shade::Chosen);
    }
    for(int i=0;i<6;++i)if(still_secret(course,i,s.flags))out.show(kQuestionMark,place(i));         // on top of the face
    float x=256;
    for(int i=0;i<s.round;++i,x+=16)out.show(kStarMark,at_pixel(x,280,0));
}

void draw_opponent_page_frame(MenuStage& out){
    out.show(words(0x53));
    for(int n:{0x2f,0x2e,0,0x26,0x2b,0x29})out.show({kRivalWords,n});
}

namespace {
enum RivalWord {CloseBracket=3,Slash=5,OpenBracket=0x0a,Dry=7,Snow=0x0d,Wet=0x0f,FirstOpponent=0x10,LightBehind=0x28,Star=0x2a,BeatenOnce=0x2c,BeatenOften=0x2d,NoTeam=0x6c};
MenuModel word(int n){return {kRivalWords,n&0xffff};}

// How wide the word for the direction is drawn; the next word follows it.
float direction_width(int course,bool backwards){
    switch(course){
    case Myogi:case Usui:return 1.28f;                      // counterclockwise, clockwise
    case Happogahara:case Shomaru:case Tsuchisaka:return backwards?1.04f:1.28f;     // there, back
    case Irohazaka:return backwards?1.0799999f:1.16f;       // down, backwards
    default:return backwards?0.91999996f:1.16f;             // down, up
    }
}

// He is met in the weather his table has for the first race, after losing to him or after beating him.
Weather weather_against(const OpponentPageData& d,int rival){
    const RivalEntry& r=d.rivals[rival];
    const RivalRecords& records=d.story.records;
    const bool wet=(records.wins(rival)>0?r.wet_after_winning:records.losses(rival)>0?r.wet_after_losing:r.wet_first_time)!=0;
    return d.course==AkinaSnow?Weather::Snow:wet?Weather::Wet:Weather::Dry;
}
}

void show_conditions(const RaceConditions& c,Placement at,MenuStage& out){
    constexpr float kAfterSlash=0.19999999f;
    const auto then=[&](float width){at=at.moved(width,0);};
    out.show(word(OpenBracket),at);then(0.24f);
    out.show(word(c.direction_word),at);then(direction_width(c.course,c.backwards));
    out.show(word(Slash),at);then(kAfterSlash);
    out.show(word(c.time_word),at);then(c.night?0.96f:0.68f);
    out.show(word(Slash),at);then(kAfterSlash);
    switch(c.weather){
    case Weather::Snow:out.show(word(Snow),at);then(0.96f);break;
    case Weather::Wet:out.show(word(Wet),at);then(0.71f);break;
    case Weather::Dry:out.show(word(Dry),at);then(0.68f);break;
    }
    out.show(word(CloseBracket),at);
}

void draw_opponent_list(OpponentPage& p,const OpponentPageData& d,MenuStage& out){
    const CourseModels course=models_of(d.course);
    const Placement below=Placement{}.moved(0,-2.18f);
    out.show(words(course.below),below);
    out.show(words(course.name),below.moved(0,2.18f));out.show(word(0x25),below.moved(0,2.18f));

    // The faces, in the middle of the page; the fewer there are, the more room each gets.
    const int count=d.course==AkinaSnow?1:d.course==Akina||d.course==Tsuchisaka?6:3;
    const float room=std::fma(static_cast<float>(6-count),12.0f,8.0f);
    const float half=std::fma(60.0f+room,static_cast<float>(count-1),80.0f)*0.5f;
    Placement at=Placement{}.moved((320.0f-half)*0.01f,-1.52f,0.02f);
    for(int i=0;i<count;++i){
        const MenuModel face{kRivalFaces,d.rows[i].face&0xffff};
        if(i==p.selected){
            at=at.moved(0.39999998f,0,0.02f);
            out.show(face,at,Shade::Chosen);
            if(frame_is_on(p.confirmed,p.updates))out.show(word(LightBehind),at.moved(0,0,-0.01f));
            at=at.moved((40.0f+room)*0.01f,0);
        }else{
            at=at.moved(0.29999998f,0);
            const Placement small=at.sized(0.75f);
            if(still_secret(d.course,i,d.story.flags))out.show(kQuestionMark,small);
            else out.show(face,small,Shade::Other);
            const int wins=d.story.records.wins(opponent_at(d.course,i));
            if(wins==1)out.show(word(BeatenOnce),small);
            if(wins>1)out.show(word(BeatenOften),small);
            at=at.moved((30.0f+room)*0.01f,0);
        }
    }

    // About the chosen one.
    const OpponentRow& row=d.rows[p.selected];
    Placement star=Placement{}.moved(4.3399997f,-2.3999999f,0.01f);
    for(int i=0;i<row.stars;++i,star=star.moved(0.16f,0))out.show(word(Star),star);
    out.show(word(row.name));
    Placement text;
    if(row.team!=-1){text=text.moved(0,0,0.01f);out.show(word(row.team),text);}else out.show(word(NoTeam));
    out.show(word(row.car),text);
    out.show(word(row.number));
    show_conditions({d.course,row.direction,d.backwards,row.time_of_day,d.night,weather_against(d,opponent_at(d.course,p.selected))},Placement{}.moved(2.1599998f,-3.75f,0.01f),out);
    ++p.updates;
}

// ---- Bunta Challenge --------------------------------------------------------------------------------------------------------------------------
void select_bunta_course(BuntaPage& p,int course){if(p.course!=course){p.course=course;p.updates=0;}}

void draw_bunta_page(CourseRow& r,int selected,const CourseMenuList& menu,BuntaPage& p,BuntaStage& out){
    move_on_course_row(r,selected,menu);
    out.start();
    // Three parts of his picture come out of the dark one after the other: one for every five levels you have beaten.
    const float level=static_cast<float>(p.level);
    const auto light=[](float levels){return idas3::clamp(levels*0.8f/5.0f+0.2f,0.2f,1.0f);};
    const float parts[3]={light(level),light(level-5.0f),light(level-10.0f)};
    for(int i=0;i<3;++i)for(int corner=8+2*i;corner<10+2*i;++corner)out.light_corner(corner,static_cast<int>(parts[i]*255.0f));
    out.show({kBuntaSet,p.level>10?0:p.level>5?2:1},Placement{}.moved(0,0,0.01f),Shade::Chosen);

    // A star for every level, in three groups. They drop in one after the other, two pictures apart; those of the later groups from higher up.
    static constexpr float kStars[15][2]={                  // 0C2A3324
        {1.62f,-3.34f},{1.62f,-3.52f},{1.78f,-3.34f},{1.78f,-3.52f},{1.9399999f,-3.34f},{2.26f,-3.34f},{2.26f,-3.52f},{2.4199998f,-3.34f},{2.4199998f,-3.52f},{2.58f,-3.34f},
        {2.8999999f,-3.34f},{2.8999999f,-3.52f},{3.06f,-3.34f},{3.06f,-3.52f},{3.22f,-3.34f}
    };
    for(int i=0;i<p.level;++i){
        const int since=p.updates-2*i;
        if(since<0)continue;
        const float landed=std::min(static_cast<float>(since),6.0f)/6.0f,extra=i>10?1.0f:i>5?0.75f:0.5f;
        out.show(kStarMark,Placement{}.moved(kStars[i][0],kStars[i][1],0.02f).sized(1.0f+extra-landed*extra));
    }
    ++p.updates;
}
}   // namespace idas3
