#include "course_view.h"
#include <algorithm>

namespace idas3 {
namespace {
int wrapped(int section,int sections){return (section%sections+sections)%sections;}
struct Window {int from,end;};
Window around(int section,int before,int after,int sections){return {std::max(section-before,0),std::min(section+after+1,sections)};}

// Spectators: only those of this section and its two neighbours. They are flat pictures that turn to the camera, `kinds` of them in turn.
struct Crowd {
    int sections,first,kinds;
    bool start_with_section=false;      // else every section begins with the first picture
    int nobody_in[2]={-1,-1};
};
void draw_spectators(const Crowd& c,const CourseState& s,const CourseFiles& f,CourseOutput& out){
    for(int n=-1;n<=1;++n){
        const int section=wrapped(s.section+n,c.sections);const Places* const p=f.spectators[section];
        if(!p||section==c.nobody_in[0]||section==c.nobody_in[1])continue;
        for(int i=0;i<p->count;++i){
            const int figure=c.first+(c.start_with_section?section+i:i)%c.kinds;
            out.stand_at(p->place[i],c.start_with_section);
            if(out.can_see(figure))out.piece(figure);
        }
    }
}
void draw_lamps(const Places* p,int number,CourseOutput& out){
    if(p)for(int i=0;i<p->count;++i){out.stand_at(p->place[i],false);if(out.can_see(number))out.piece(number);}
}

// Two courses are rings: Myogi with 9 sections and Usui with 8.
void draw_myogi(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const bool dark=s.model==MyogiDark;
    constexpr int kSections=9;
    const auto road=[&](int away){return dark?(away==2?11:2):0;};const auto side=[&](int away){return (away==2?51:42)+(dark?16:0);};
    for(int d=-2;d<=2;++d){const int n=wrapped(s.section+d,kSections),away=std::abs(d);out.piece(road(away)+n);out.piece(side(away)+n);}
    if(s.section==6){out.piece(road(2)+3);out.piece(side(2)+3);}            // from section 6 you look across at section 3
    draw_spectators({kSections,dark?20:18,12},s,f,out);
    if(dark){out.piece(35);out.piece(36);out.piece(s.night?0:1);}
    else{out.piece(33);out.piece(38);out.piece(39);out.crows();}
}
void draw_usui(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const bool dark=s.model==UsuiDark;const int first=dark?6:0;
    constexpr int kSections=8;
    out.piece(first+wrapped(s.section-1,kSections));out.piece(first+s.section);out.piece(first+wrapped(s.section+1,kSections));
    if(s.section==7)out.piece(first+1);                     // sections 7 and 1 are close to each other as well
    else if(s.section==1)out.piece(first+7);
    draw_spectators({kSections,dark?14:11,8},s,f,out);
    if(dark&&s.night)draw_lamps(f.lamps,4,out);
    if(s.section==6)out.piece(dark?32:29);
    out.piece(dark?22:19);
    if(dark)out.piece(s.night?5:3);
}

// The others are roads up a mountain with a lower and an upper end.
void draw_akagi(const CourseState& s,const CourseFiles& f,std::int32_t& turning,CourseOutput& out){
    const bool dark=s.model==AkagiDark;
    constexpr int kSections=30;
    for(int i=0;i<kSections;++i){
        if(i>=s.section-1&&i<=s.section+1)out.piece(i);
        else if(i>=s.section-2&&i<=s.section+(s.section==3?4:2))out.piece(i==9?i:30+i);      // simple ones
    }
    draw_spectators({kSections,dark?85:61,10,true},s,f,out);
    out.piece(dark?98:74);
    out.turning_piece(dark?84:60,-turning);
    turning+=dark?1:273;                                    // four seconds a turn by day, and as good as standing still in the dark
    if(turning>65535)turning-=65536;
    const int from=std::max(s.section-1,0),to=std::min(s.section+2,kSections-1);
    const TreeRange range{from,from,to,to};
    const int model[2]={dark?70:85,dark?60:75};             // large trees, medium trees; the left and the right side of the road
    for(int i=0;i<4;++i)out.trees(i,&range,model[i/2]);
}
void draw_akina(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const bool dark=s.model==AkinaDark;
    constexpr int kSections=30;
    const Window w=around(s.section,2,2,kSections);
    for(int i=w.from;i<w.end;++i)out.piece(i);
    if(!dark||!s.night)for(int i=0;i<kSections;++i)if(i<w.from||i>=w.end)out.piece((dark?47:60)+i);         // the rest of the mountain, except at night
    draw_spectators({kSections,dark?92:90,10,false,{29,-1}},s,f,out);
    out.piece(dark?102:100);
    if(dark)out.piece(s.night?45:46);
    for(int i=0;i<4;++i)out.trees(i,nullptr,(i<2?102:112)+(dark?2:0));
}
void draw_happogahara(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    constexpr int kSections=29;
    const Window w=around(s.section,2,2,kSections);
    for(int i=w.from;i<w.end;++i)out.piece(i);
    out.piece(61);out.piece(73);
    out.sky(0);
    draw_spectators({kSections,64,8},s,f,out);
    draw_lamps(f.lamps,72,out);
}
void draw_irohazaka(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const bool dark=s.model==IrohazakaDark;
    constexpr int kSections=29;
    for(int i=0;i<kSections;++i){
        if(i>=s.section-1&&i<=s.section+1){
            out.piece(i);out.piece(58+i);
            out.piece((dark&&!s.night?116:29)+i);out.piece((dark?145:116)+i);
        }else if(i>=s.section-2&&i<=s.section+2){
            if((i>=4&&i<=8)||i==22){out.piece(i);out.piece(58+i);}          // these have no simple version
            else out.piece(87+i);
        }
    }
    draw_spectators({kSections,dark?179:150,10,true,{14,24}},s,f,out);
    if(dark&&s.night)draw_lamps(f.lamps,189,out);
    out.piece(dark?190:169);
}
void draw_shomaru(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    constexpr int kSections=30;
    const Window w=around(s.section,2,2,kSections);
    for(int i=w.from;i<w.end;++i)out.piece(i);
    draw_spectators({kSections,s.model==ShomaruDark&&s.night?121:82,9},s,f,out);
    for(int i=0;i<6;++i)out.trees(i,nullptr,-1);
}
void draw_tsuchisaka(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const int dark=s.model==TsuchisakaDark?1:0;
    constexpr int kSections=30;
    const auto lone_tree=[&]{if(s.section>=4&&s.section<=8)out.lone_tree(76+dark);};
    const Window w=around(s.section,2,2,kSections);
    for(int i=w.from;i<w.end;++i)out.piece(i);
    if(w.from>0)out.piece(30+w.from-1);                     // one simple piece at each end
    // A slip in the dark version: not the next section but the one four further on. Near the end of the course that is no road at all but a spectator.
    if(w.end<=28)out.piece((dark?34:30)+w.end);
    if(!dark)lone_tree();
    draw_spectators({kSections,60,10},s,f,out);
    out.piece(70+dark);out.piece(95+dark);
    if(!s.rain&&f.no_special_rival)out.piece(104+dark);
    if(dark)lone_tree();
    for(int i=0;i<2;++i)out.trees(i,nullptr,72+dark);
}

}   // namespace

// There is no model of a course in the rain by day: the one for the night is used, under a grey sky. Happogahara has one model for everything.
CourseModels course_models(int course,bool night,bool rain){
    if(course==AkinaSnow)return {AkinaDark,true};           // the same class with its own files
    if(course==Happogahara)return {HappogaharaAlways,false};
    constexpr CourseModel kDay[8]={MyogiDay,UsuiDay,AkagiDay,AkinaDay,HappogaharaAlways,IrohazakaDay,ShomaruDay,TsuchisakaDay};
    return {static_cast<CourseModel>(kDay[course]+(night||rain?1:0)),false};
}

SectionOfCourse section_at(int point,const std::int32_t* cuts,bool other_direction,int points_on_course){
    if(!cuts)return {0,0};
    if(other_direction)point=points_on_course-(point+1);    // the sections are numbered in one direction only
    int section=0;
    for(;;++section){
        if(point<cuts[section])break;
        if(cuts[section]==-2){section=0;break;}             // a ring: behind the last cut comes the first section again
        if(cuts[section]==-1)break;
    }
    int percent=0;
    if(section>0&&cuts[section]>=0&&cuts[section+1]>=0){
        const int length=cuts[section]-cuts[section-1];
        if(length>0)percent=(point-cuts[section-1])*100/length;
    }
    return {section,percent};
}

void draw_course(const CourseState& s,const CourseFiles& f,std::int32_t& turning,CourseOutput& out){
    switch(s.model){
    case MyogiDay:case MyogiDark:draw_myogi(s,f,out);break;
    case UsuiDay:case UsuiDark:draw_usui(s,f,out);break;
    case AkagiDay:case AkagiDark:draw_akagi(s,f,turning,out);break;
    case AkinaDay:case AkinaDark:draw_akina(s,f,out);break;
    case HappogaharaAlways:draw_happogahara(s,f,out);return;                // it has drawn its sky already
    case IrohazakaDay:case IrohazakaDark:draw_irohazaka(s,f,out);break;
    case ShomaruDay:case ShomaruDark:draw_shomaru(s,f,out);break;
    case TsuchisakaDay:case TsuchisakaDark:draw_tsuchisaka(s,f,out);break;
    }
    out.sky(0);
}

// Simple pieces only, without spectators, lamps and trees.
void draw_course_in_mirror(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const auto simple=[&](int first,int sections){const Window w=around(s.section,2,2,sections);for(int i=w.from;i<w.end;++i)out.piece(first+i);};
    int sky=0;
    switch(s.model){
    case MyogiDay:
        for(int d=-2;d<=2;++d){const int n=wrapped(s.section+d,9);out.piece(9+n);out.piece(51+n);}
        out.piece(40);out.piece(41);break;
    case MyogiDark:
        for(int d=-1;d<=1;++d){const int n=wrapped(s.section+d,9);out.piece(11+n);out.piece(67+n);}
        out.piece(37);out.piece(38);sky=s.rain?0:1;break;
    case UsuiDay:case UsuiDark:{
        const bool dark=s.model==UsuiDark;const int first=dark?24:21;
        out.piece(first+wrapped(s.section-1,8));out.piece(first+s.section);out.piece(first+wrapped(s.section+1,8));
        if(s.section==7)out.piece(first+1);
        else if(s.section==1)out.piece(dark?31:22);         // a slip in the day version: section 1 a second time instead of section 7
        if(s.section==6)out.piece(dark?32:29);
        out.piece(dark?23:20);
        if(dark)out.piece(s.night?5:3);
        break;}
    case AkagiDay:case AkagiDark:simple(30,30);out.piece(s.model==AkagiDark?98:74);break;
    case AkinaDay:{
        simple(30,30);
        const Window w=around(s.section,2,2,30);
        for(int i=0;i<30;++i)if(i<w.from||i>=w.end)out.piece(60+i);
        out.piece(101);break;}
    case AkinaDark:{
        const Window w=around(s.section,2,2,30);
        for(int i=w.from;i<w.end;++i)out.piece(i<15?30+i:62+i);
        out.piece(103);out.piece(s.night?45:46);break;}
    case HappogaharaAlways:simple(29,29);out.piece(61);out.piece(58);sky=s.rain?0:1;break;
    case IrohazakaDay:case IrohazakaDark:simple(87,29);out.piece(s.model==IrohazakaDark?190:169);break;
    case ShomaruDay:case ShomaruDark:simple(31,30);break;
    case TsuchisakaDay:case TsuchisakaDark:{
        const int dark=s.model==TsuchisakaDark?1:0;
        simple(30,30);out.piece(71+dark);out.piece(95+dark);
        if(!s.rain&&f.no_special_rival)out.raised_piece(104+dark);
        break;}
    }
    out.sky(sky);
}

// Lines and signs at the start and the goal. On the two rings start and goal are in the same place, so the piece changes on the way. Elsewhere they depend on
// the direction only.
void draw_start_and_goal(const CourseState& s,const CourseFiles& f,CourseOutput& out){
    const auto pieces=[&](std::initializer_list<int> numbers){for(int n:numbers)out.piece(n);};
    const bool d=s.other_direction;
    switch(s.model){
    case MyogiDay:case MyogiDark:case UsuiDay:case UsuiDark:{
        const int first=s.model==MyogiDay?30:s.model==MyogiDark?32:s.model==UsuiDay?8:0,quarter=f.points_on_course/4;
        out.piece(first+(f.point<f.start_point+quarter?2:f.point>f.goal_point-quarter?1:0));break;}
    case AkagiDay:out.piece(d?73:72);break;
    case AkagiDark:out.piece(d?97:96);break;
    case AkinaDay:case AkinaDark:{const int n=s.model==AkinaDark?2:0;if(d)pieces({129+n,133+n});else pieces({134+n,128+n});pieces({130+n,131+n,132+n});break;}
    case HappogaharaAlways:pieces({d?62:63,d?59:60});break;
    case IrohazakaDay:case IrohazakaDark:{const int n=s.model==IrohazakaDark?29:0;pieces({147+n,(d?149:148)+n,(d?146:145)+n});break;}
    case ShomaruDay:case ShomaruDark:{const int n=s.model==ShomaruDark?39:0;if(d)pieces({95+n,94+n});else pieces({97+n,96+n});pieces({91+n,92+n,93+n});break;}
    case TsuchisakaDay:case TsuchisakaDark:{const int n=s.model==TsuchisakaDark?1:0;pieces({(d?103:97)+n,(d?96:102)+n,99+n,100+n,101+n});break;}
    }
}

void light_two_nearest(CourseLamp* const (&lamps)[10],const Vec3& car){
    float best=3.40282347e+38f,next=best;int nearest=-1,second=-1;
    for(int i=0;i<10;++i){
        const Vec3 d{car.x-lamps[i]->position.x,car.y-lamps[i]->position.y,car.z-lamps[i]->position.z};
        const float distance=dot(d,d);
        if(best>distance){next=best;second=nearest;best=distance;nearest=i;}
        else if(next>distance){next=distance;second=i;}
        lamps[i]->on=0;
    }
    lamps[nearest]->on=1;lamps[second]->on=1;
}
}   // namespace idas3
