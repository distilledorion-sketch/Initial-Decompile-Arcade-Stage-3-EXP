#include "lesson.h"
#include <cmath>

namespace idas3 {
namespace {
enum Pictures {LapWord=26,KeyOfCircuit=33,KeyOfCourse=35,KeyOfBend=36,LapNumber=44};              // the Keys explain the colours: start and goal, section, contact; for a bend braking, engine braking, accelerating, contact, ditch
enum Step {WholeCourse,ShowWhere,Grow,Large,NextBend};
constexpr Spot kDown{0,-0.24f,0};                           // everything of the lesson stands 24 pixels lower than drawn
constexpr int kShowWhere=119,kGrow=164,kLarge=209,kGrowing=45;

void draw_whole_course(LessonScreen& out){out.course_map(1);out.course_marks(1);}

// On the two circuits the bends were recorded in different laps. The picture says which.
void draw_lap(const LessonMap& m,int bend,LessonScreen& out){
    if(m.course!=Myogi&&m.course!=Usui)return;
    const int lap=m.course==Usui?1:m.direction?2-bend:bend;
    out.show_moved(LapWord,kDown);
    out.show_moved(LapNumber+lap,kDown);
}

void grow(LessonMap& m,int bend,LessonScreen& out){
    const int updates=m.show.updates-kGrow-1;
    Vec3 corner[4];
    for(int i=0;i<4;++i)corner[i]=growing_corner(m.views,bend,updates,m.views.corner[bend][i]);
    const float done=std::fmin(static_cast<float>(updates)/static_cast<float>(kGrowing),1.0f),left=1.0f-done;
    out.frame_between(bend,corner,left);
    out.bend_picture(bend,corner,done);
    out.course_map(left);
    out.fade_arrow(left);
    out.course_marks(left);
    out.mistakes(m.show.bend,true,done,m.views.size/m.views.larger[bend]);
}

// A mark becomes visible in the update in which the line runs through its place.
void show_marks(MapMark (&mark)[100],int count,const LinePoint* point,int updates,int per_update){
    if(updates==0)return;
    for(int i=0;i<count;++i)
        for(int p=per_update*(updates-1);p<per_update*updates&&!mark[i].active;++p)mark[i].active=point[p].at.x==mark[i].at.x&&point[p].at.y==mark[i].at.y;
}
}   // namespace

Vec3 growing_corner(BendViews& v,int bend,int updates,const Vec3& corner){
    constexpr float kSteps=kGrowing;
    const float t=static_cast<float>(updates);const Vec3& middle=v.middle[bend];
    v.size=std::fma((v.larger[bend]-1.0f)/kSteps,t,1.0f);
    v.x=middle.x-middle.x/kSteps*t;v.y=middle.y-middle.y/kSteps*t;                   // towards the middle of the picture
    return {std::fma(corner.x-middle.x,v.size,v.x),std::fma(corner.y-middle.y,v.size,v.y),0};
}

float line_width(const BendViews& v,int bend){              // 1 for the largest bend, 3 for the smallest
    const float narrower=1.0f-(v.extent[bend]-v.smallest)/(v.largest-v.smallest);
    return narrower+narrower+1.0f;
}

void draw_bend(LessonMap& m,int bend,bool growing,LessonScreen& out){
    const int updates=m.show.updates-kGrow-1,step=m.course==Akagi&&bend==0?3:2;     // not every sample: they are close together
    const LinePoint* point=m.lines.point[bend];
    const int samples=m.samples[bend],per_update=m.lines.steps[bend];
    out.large_bend(bend);
    const float size=m.views.size/m.views.larger[bend];
    out.begin_line(line_width(m.views,bend));
    const auto place=[&](const Vec3& p){return growing?Vec3{std::fma(p.x,size,m.views.x),std::fma(p.y,size,m.views.y),0}:p;};
    for(int i=0;i<samples-1;i+=step){
        if(point[i].visible==1)out.line(place(point[i].at),place(point[i+1].at),point[i].colour);
        if(i>per_update*updates)break;
    }
    out.end_line();
    show_marks(m.marks.hit[bend],m.marks.hits[bend],point,updates,per_update);
    show_marks(m.marks.gutter_run[bend],m.marks.gutter_runs[bend],point,updates,per_update);
}

void start_bend_again(LessonMap& m,int bend,LessonScreen& out){
    out.forget_bend(bend);
    for(int i=0;i<m.marks.hits[bend];++i)m.marks.hit[bend][i].active=0;
    for(int i=0;i<m.marks.gutter_runs[bend];++i)m.marks.gutter_run[bend][i].active=0;
}

void draw_lesson_map(LessonMap& m,bool view_pressed,LessonScreen& out){
    LessonShow& s=m.show;
    const auto after=[&](int updates){if(s.updates>updates)++s.step;};
    if(s.bends==0){out.show_moved(m.course==Myogi?KeyOfCircuit:KeyOfCourse,kDown);draw_whole_course(out);return;}
    if(s.bends<0||s.bends>2)return;
    const int bend=s.bend;
    out.show_moved(KeyOfBend,kDown);
    switch(s.step){
    case WholeCourse:draw_whole_course(out);after(kShowWhere);break;
    case ShowWhere:
        draw_whole_course(out);
        if(s.blink%15<=6)out.bend_frame(bend);
        after(kGrow);draw_lap(m,bend,out);
        break;
    case Grow:grow(m,bend,out);draw_bend(m,bend,true,out);after(kLarge);draw_lap(m,bend,out);break;
    case Large:draw_bend(m,bend,false,out);out.mistakes(bend,false,1,0);draw_lap(m,bend,out);break;
    case NextBend:
        out.fade_arrow(1);draw_whole_course(out);
        start_bend_again(m,bend,out);
        s.bend=m.direction==0?(bend>=2?0:bend+1):(bend<=0?2:bend-1);
        s.step=ShowWhere;s.updates=kShowWhere+1;
        break;
    }
    if(view_pressed)s.step=NextBend;
    ++s.updates;
}

void draw_lesson_table(const LessonTable& t,int sections,Sheet& out){
    const auto item=[&](const LessonItem& i){if(i.picture<0)return;out.put(i.picture,i.at);out.show_moved(i.picture,kDown);};
    for(int i=0;i<3;++i){item(t.a[i]);item(t.d[i]);item(t.e[i]);}
    for(int i=0;i<6;++i){item(t.b[i]);item(t.c[i]);}
    for(int i=0;i<=sections;++i){item(t.heading[i]);item(t.faster[i]);}
    for(const LessonItem& i:t.f)item(i);
    for(int i=0;i<=2*sections;++i)item(t.line[i]);
    for(const auto& times:t.time)for(int row=0;row<=sections;++row)for(const LessonItem& digit:times[row])item(digit);
}
}   // namespace idas3
