// needs: panels/lesson.cpp
// Compares panels/lesson.cpp: the maps of the lesson, how a bend grows out of the course, and the line that runs along it.
//   panels_lesson_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/lesson.h"
using namespace verify;
namespace {
constexpr u32 kLesson=0x0d010000,kWords=0x0d042100,kPictures=0x0d042200,kSamplesAt=0x0c91fb7c,
    kMap=0x0c18e4e0,kPose=0x0c18fa00,kMarks=0x0c18eb00,kAlpha=0x0c1909e0,kFrame=0x0c18e560,kBetween=0x0c18e7a0,kPicture=0x0c18e9e0,kForget=0x0c190aa0,kWidth=0x0c1f44e0,kLine=0x0c1f43c0,
    kHits=0x0c18eca0,kGutter=0x0c18efa0,kToCanvas=0x0c190500,kToDepth=0x0c190940;
struct Screen final:idas3::LessonScreen{
    Drawing& d;CallLog& calls;RecordedSheet words;int course=0;float canvas=1;explicit Screen(Drawing& x):d(x),calls(x.calls),words(x,kWords){}
    void show(int n)override{words.show(n);}void show_moved(int n,idas3::Spot by)override{words.show_moved(n,by);}void put(int n,idas3::Spot a)override{words.put(n,a);}
    idas3::Spot place_of(int n)override{return words.place_of(n);}void set_size(float w,float h)override{words.set_size(w,h);}
    bool pose_first=false;                                  // the original is not consistent about this
    void course_map(float o)override{if(pose_first)calls.made(kPose,course);calls.made(kMap,course,as_bits(o));if(!pose_first&&!growing)calls.made(kPose,course);}
    bool growing=false;
    void course_marks(float o)override{calls.made(kMarks,as_bits(o));}
    void fade_arrow(float o)override{calls.made(kAlpha,kWords,41,as_bits(o));}
    void bend_frame(int b)override{calls.made(kFrame,course,b);}
    void corners(u32 routine,int b,const idas3::Vec3 (&c)[4],float o){CallLog::Call call{routine,u32(course),u32(b),as_bits(o)};for(const auto& v:c){call.push_back(as_bits(v.x));call.push_back(as_bits(v.y));}calls.readable.push_back(call);}
    void frame_between(int b,const idas3::Vec3 (&c)[4],float o)override{corners(kBetween,b,c,o);}
    void bend_picture(int b,const idas3::Vec3 (&c)[4],float o)override{corners(kPicture,b,c,o);}
    u32 number(int b){return d.word(0x0c3387bc+4*u32(course*3+b));}
    void large_bend(int b)override{RecordedSheet(d,kPictures).show_moved(int(number(b)),{0,-0.24f,0});}
    void forget_bend(int b)override{calls.made(kForget,kPictures,number(b));}
    void begin_line(float w)override{calls.made(kWidth,as_bits(w));}
    void line(const idas3::Vec3& a,const idas3::Vec3& b,u32 colour)override{calls.made(kLine,as_bits(a.x),as_bits(a.y),as_bits(b.x),as_bits(b.y),colour);}
    void end_line()override{}
    void mistakes(int b,bool g,float o,float size)override{for(u32 a:{kHits,kGutter})calls.made(a,b,g,as_bits(o),as_bits(size));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_lesson_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kLesson+120,36,"show"},{kLesson+110496,0x4000,"marks and views"}};t.scratch.push_back({kLesson+156,4,"drawn"});t.scratch.push_back({kStack,16,"arguments"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Screen screen{d};d.sheet(kWords);d.sheet(kPictures);
    auto& show=overlay<idas3::LessonShow>(m,kLesson+120);auto& views=overlay<idas3::BendViews>(m,kLesson+124524);auto& lines=overlay<idas3::DrivenLines>(m,kLesson+2476);auto& marks=overlay<idas3::MistakeMarks>(m,kLesson+110496);
    auto& table=overlay<idas3::LessonTable>(m,kLesson+412);
    calls.replace({kMap,kPose,kMarks,kAlpha,kFrame,kBetween,kPicture,kForget,kWidth,kLine,kHits,kGutter,kToCanvas,kToDepth},-1);
    d.on(kMap,[&](Cpu& c){d.note({kMap,c.r[5],c.fr[4]});});d.on(kPose,[&](Cpu& c){d.note({kPose,c.r[5]});});d.on(kMarks,[&](Cpu& c){d.note({kMarks,c.fr[4]});});d.on(kAlpha,[&](Cpu& c){d.note({kAlpha,c.r[5],c.r[6],c.fr[4]});});
    d.on(kFrame,[&](Cpu& c){d.note({kFrame,c.r[5],c.r[6]});});for(u32 a:{kBetween,kPicture})d.on(a,[&,a](Cpu& c){CallLog::Call call{a,c.r[5],c.r[6],c.fr[4]};for(u32 k=0;k<4;++k){call.push_back(d.word(c.r[7]+12*k));call.push_back(d.word(c.r[7]+12*k+4));}d.note(call);});
    d.on(kForget,[&](Cpu& c){d.note({kForget,c.r[5],c.r[6]});});d.on(kWidth,[&](Cpu& c){d.note({kWidth,c.fr[4]});});d.on(kLine,[&](Cpu& c){d.note({kLine,d.word(c.r[4]),d.word(c.r[4]+4),d.word(c.r[5]),d.word(c.r[5]+4),c.r[6]});});
    for(u32 a:{kHits,kGutter})d.on(a,[&,a](Cpu& c){d.note({a,c.r[5],c.r[6],c.fr[4],c.fr[5]});});
    for(u32 a:{kToCanvas,kToDepth})d.on(a,[&](Cpu& c){const u32 v[]={c.r[5],c.r[6],c.r[7]};for(u32 k=0;k<3;++k)m.w32(c.r[2]+4*k,v[k]);});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,9),course=t.integer(0,8),direction=t.integer(0,1);bool same;const char* what;
        m.w32(0x0c31c9a0,u32(course));m.w32(0x0c31c9a8,u32(direction));m.w32(kLesson+92,kWords);m.w32(kLesson+96,kPictures);m.w32(kLesson+408,as_bits(1.0f));
        s32 samples[3];for(int b=0;b<3;++b){samples[b]=t.integer(0,60);m.w32(kSamplesAt+4*u32(b),u32(samples[b]));lines.steps[b]=t.integer(0,4);}
        show={t.pick({0,1,1,1,1,2,2,3,-1}),{0,0,0,0},t.integer(0,40),t.integer(150,250),t.integer(0,2),t.integer(0,5)};if(t.chance(20))show.updates=t.pick({119,120,164,165,166,209,210});
        for(int b=0;b<3;++b){views.extent[b]=t.real(1,2);views.middle[b]={t.real(-1,1),t.real(-1,1),0};views.larger[b]=t.real(1,5);for(auto& c:views.corner[b])c={t.real(-1,1),t.real(-1,1),0};}
        views.smallest=0.9f;views.largest=2.1f;views.x=t.real(-1,1);views.y=t.real(-1,1);views.size=t.real(1,5);
        for(int b=0;b<3;++b){
            for(int p=0;p<64;++p)lines.point[b][p]={{t.real(-1,1),t.real(-1,1),0},u32(t.rng())&0xffffff,u8(t.chance(80)),{0,0,0}};
            for(auto* list:{&marks.hit[b],&marks.gutter_run[b]})for(int k=0;k<8;++k){(*list)[k]={lines.point[b][t.integer(0,63)].at,1,t.chance(20)};if(t.chance(20))(*list)[k].at.y=5;}
            marks.hits[b]=t.integer(0,8);marks.gutter_runs[b]=t.integer(0,8);
        }
        idas3::LessonMap map{show,views,lines,marks,course,direction,samples};screen.course=course;screen.growing=show.step==2&&show.bends!=0;screen.pose_first=show.step==4&&show.bends!=0;const bool view=t.chance(20);m.w8(0x0c92ed00,view?0x10:0x80);
        const auto call=[&](u32 routine){t.cpu.call(routine,kStack);return 0u;};
        if(which<6){
            // While the picture grows, the original turns the arrow first and fades it later.
            if(screen.growing)calls.made(kPose,course);
            const bool shown=show.bends>=0&&show.bends<=2;if(screen.growing&&!shown){calls.readable.clear();}
            if(screen.growing&&shown){auto pose=calls.readable.back();calls.readable.clear();screen.growing=true;same=t.compare(what="lesson",i,[&]{r[4]=kLesson;r[5]=u32(course);return call(0x0c18e160);},[&]{idas3::draw_lesson_map(map,view,screen);calls.readable.insert(calls.readable.begin()+1,pose);return 0u;});}
            else same=t.compare(what="lesson",i,[&]{r[4]=kLesson;r[5]=u32(course);return call(0x0c18e160);},[&]{idas3::draw_lesson_map(map,view,screen);return 0u;});
        }else if(which<8){const int bend=t.integer(0,2);const bool growing=t.chance(50);same=t.compare(what="bend",i,[&]{r[4]=kLesson;r[5]=u32(course);r[6]=u32(bend);r[7]=growing;return call(0x0c18f3c0);},[&]{idas3::draw_bend(map,bend,growing,screen);return 0u;});}
        else{
            auto* items=&table.a[0];for(u32 k=0;k<sizeof(table)/16;++k)items[k]={{t.real(-3,3),t.real(-2,2),t.real(-1,1)},t.chance(25)?-1:t.integer(0,60)};
            for(auto* list:{table.f,table.line,table.heading})for(int k=0;k<(list==table.f?8:list==table.line?10:5);++k)list[k].picture=t.integer(0,60);        // these are always there
            const int sections=s32(m.r32(0x0c339058+4*u32(course)));same=t.compare(what="table",i,[&]{r[4]=kLesson;return call(0x0c18dbc0);},[&]{idas3::draw_lesson_table(table,sections,screen.words);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of the lesson",(unsigned long long)cases);t.report(0x0c18dbc0,0x0c190b40,summary,start);
}
