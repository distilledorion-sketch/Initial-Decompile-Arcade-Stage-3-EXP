// needs: panels/lesson_table.cpp panels/lesson.cpp panels/numbers.cpp display/advice_map.cpp
// Compares the numbers of the lesson after a time attack, its arrow, its ways of measuring and the course of the page with panels/lesson_table.cpp.
//   panels_lesson_table_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../panels/lesson_table.h"
using namespace verify;using idas3::LessonItem;
namespace {
constexpr u32 kLesson=0x0d010000,kSize=2476,kSheet=0x0d012000,kTable=0x0d012100,kOut=0x0d013000,kTexts=0x0d014000,kPlaceOf=0x0d0f0000,kPut=0x0d0f0010,kNext=0x0d0f0020,
    kArrowPlace=0x0c145a00,kArrowDraw=0x0c145ae0,kTurn=0x0c1f6790,kCover=0x0c0c5200,kFrame=0x0c18da60,kItems=0x0c18dbc0,kAdvice=0x0c18e0a0,kMap=0x0c18e160,kTime=0x0c134680,kPressed=0x0c0d4300,kText=0x0c1cb200;
float depth(int picture){return -0.1f-float(picture%11)*0.013f;}
struct Out final:idas3::LessonSheet,idas3::LessonPageOutput,idas3::AdviceOutput{
    CallLog& calls;bool up=false;explicit Out(CallLog& c):calls(c){}
    float depth_of(int p)override{return depth(p);}
    bool time_is_up()override{return up;}void next_screen()override{calls.made(kNext,kLesson);}void frame()override{calls.made(kFrame,kLesson);}void table()override{calls.made(kItems,kLesson);}
    void cover(u32 c)override{calls.made(kCover,0x4444,c,0);}void advice()override{calls.made(kAdvice,kLesson);}void map()override{calls.made(kMap,kLesson,5);}
    void line(int n,int letters,float x,float y)override{calls.made(kText,0x5555,kTexts+0x40*n,letters,as_bits(x),as_bits(y));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_lesson_table_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kLesson,kSize,"lesson"},{kOut,12,"place"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;auto& fr=t.cpu.fr;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    calls.replace({kPlaceOf,kTurn,kCover,kText,kTime,kPressed,0x0c0d42c0,0x0c1d0880,0x0c1f65c0},-1);calls.replace(kArrowPlace,2);calls.replace(kArrowDraw,2);calls.replace(kNext,1);calls.replace(kFrame,1);calls.replace(kItems,1);calls.replace(kPut,-1);
    on(kPlaceOf,[&](Cpu& c){m.wf(c.r[2],1);m.wf(c.r[2]+4,2);m.wf(c.r[2]+8,depth(s32(c.r[5])));});on(kPut,[&](Cpu& c){calls.original.push_back({kPut,c.r[5],m.r32(c.r[15]),m.r32(c.r[15]+4),m.r32(c.r[15]+8)});});
    on(kTurn,[&](Cpu& c){calls.original.push_back({kTurn,c.fr[4]});});on(kCover,[&](Cpu& c){calls.original.push_back({kCover,c.r[4],c.r[5],c.r[6]});});
    on(kText,[&](Cpu& c){calls.original.push_back({kText,c.r[4],c.r[6],m.r32(c.r[15]+8),c.fr[4],c.fr[5]});});
    m.w16(kTable+72,0);m.w32(kTable+76,kPlaceOf);m.w16(kTable+80,0);m.w32(kTable+84,kPut);m.w16(kTable+40,0);m.w32(kTable+44,kNext);
    Out out{calls};auto& table=overlay<idas3::LessonTable>(m,kLesson+412);auto& times=overlay<LessonItem[5][8]>(m,kLesson+1116);(void)times;auto& page=overlay<idas3::LessonPage>(m,kLesson+120);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<kSize;k+=4)m.w32(kLesson+k,u32(t.integer(-1,200)));m.w32(kLesson+92,kSheet);m.w32(kSheet,kTable);for(u32 k=0;k<12;k+=4)m.w32(kOut+k,0);
        const char* what="";bool same=true;const u32 kind=u32(i%13);const int course=t.integer(0,8);m.w32(0x0c31c9a0,u32(course));
        const float value=t.chance(20)?t.pick({0.0f,9.0f,9.99f,10.0f,99.99f,100.0f,0.001f,99.995f,120.0f}):t.real(0,t.pick({1.0f,12.0f,101.0f}));const int count=t.chance(20)?t.pick({0,9,10,99,100,101}):t.integer(0,120);
        const auto with_value=[&](u32 routine){return [&,routine]{r[4]=kLesson;fr[4]=as_bits(value);r[5]=u32(count);t.cpu.call(routine,kStack);return 0u;};};
        const float x=t.real(-2,640),y=t.real(-2,480),z=t.real(-1,1);const auto coordinates=[&](u32 routine){return [&,routine]{r[2]=kOut;r[4]=0;r[5]=as_bits(x);r[6]=as_bits(y);r[7]=as_bits(z);t.cpu.call(routine,kStack);return 0u;};};const auto place=[&](float a,float b,float c){m.wf(kOut,a);m.wf(kOut+4,b);m.wf(kOut+8,c);return 0u;};
        if(kind==0)same=t.compare(what="value",i,with_value(0x0c18bbe0),[&]{idas3::lay_out_value(table.a,value,out);return 0u;});
        else if(kind==1)same=t.compare(what="first share",i,with_value(0x0c18bd80),[&]{idas3::lay_out_share(table.b,value,idas3::kFirstShareAt,out);return 0u;});
        else if(kind==2)same=t.compare(what="second share",i,with_value(0x0c18bdc0),[&]{idas3::lay_out_share(table.c,value,idas3::kSecondShareAt,out);return 0u;});
        else if(kind==3)same=t.compare(what="first count",i,with_value(0x0c18bfe0),[&]{idas3::lay_out_count(table.d,count,idas3::kFirstCountAt,out);return 0u;});
        else if(kind==4)same=t.compare(what="second count",i,with_value(0x0c18c020),[&]{idas3::lay_out_count(table.e,count,idas3::kSecondCountAt,out);return 0u;});
        else if(kind==5){
            idas3::LessonTimes& now=overlay<idas3::LessonTimes>(m,0x0c91fb54);idas3::LessonTimes& best=overlay<idas3::LessonTimes>(m,0x0c91fb68);
            for(auto* l:{&now,&best}){l->total=t.chance(10)?0:u32(t.integer(1,3000000));for(auto& s:l->section)s=t.chance(10)?0:u32(t.integer(1,900000));}
            const bool has=t.chance(70);m.w8(kLesson+400,has);const int sections=s32(m.r32(0x0c339058+4*u32(course)));
            same=t.compare(what="times",i,[&]{for(u32 k=0;k<0x400;k+=4)m.w32(kStack-0x800+k,0);r[4]=kLesson;t.cpu.call(0x0c18c940,kStack);return 0u;},[&]{idas3::lay_out_times(table,best,has,now,sections,out);return 0u;});
        }else if(kind==6){
            const u32 time=t.chance(20)?t.pick({0u,0x80000000u,1u}):u32(t.integer(1,3000000));m.w32(0x0c91fb50,time);
            same=t.compare(what="one time",i,with_value(0x0c18c560),[&]{idas3::lay_out_time(table.f,time,s32(time)>0,613,272,out);return 0u;});
        }else if(kind==7){
            const u32 direction=u32(t.integer(0,1)),row=(u32(course)*2+direction)*12;m.w32(0x0c31c9a8,direction);const auto& arrow=overlay<idas3::StartArrow>(m,0x0c290560+row);const float base=m.rf(0x0c3386a0+row);
            same=t.compare(what="arrow",i,[&]{r[4]=kLesson;r[5]=u32(course);t.cpu.call(0x0c18fa00,kStack);return 0u;},[&]{calls.made(kPut,idas3::kArrow,as_bits(arrow.x),as_bits(arrow.y-0.24f),as_bits(-0.14f));calls.made(kArrowPlace,kSheet,idas3::kArrow);
                calls.made(kTurn,as_bits(idas3::arrow_angle(arrow,base)));calls.made(kArrowDraw,kSheet,idas3::kArrow);return 0u;});
        }else if(kind==8)same=t.compare(what="map to pixel",i,coordinates(0x0c190500),[&]{const auto p=idas3::map_to_pixel({x,y,z});return place(p.x,p.y,p.z);});
        else if(kind==9)same=t.compare(what="map pixel to sheet",i,coordinates(0x0c190940),[&]{const auto p=idas3::map_pixel_to_sheet(x,y);return place(p.x,p.y,p.z);});
        else if(kind==10){
            if(t.chance(50))same=t.compare(what="pixel to sheet",i,coordinates(0x0c1908c0),[&]{const auto p=idas3::pixel_to_sheet(x,y,-0.14f);return place(p.x,p.y,p.z);});
            else{
                const float extent=t.real(100,3000);m.wf(kLesson+0x1e66c,extent);const idas3::Vec3 p{t.real(-2000,2000),t.real(-100,100),t.real(-2000,2000)};m.wf(kStack,p.x);m.wf(kStack+4,p.y);m.wf(kStack+8,p.z);
                idas3::Turned turned;const u32 matrix=m.r32(0x0c338158+4*u32(course));for(u32 k=0;k<4;++k)std::memcpy(&turned.right+k,m.at(matrix+16*k,4),12);
                same=t.compare(what="course to map",i,[&]{r[2]=kOut;r[4]=kLesson;r[5]=u32(course);calls.allow(0x0c1f65c0,true);t.cpu.call(0x0c190460,kStack);calls.allow(0x0c1f65c0,false);return 0u;},[&]{const auto q=idas3::course_to_map(turned,extent,p);return place(q.x,q.y,q.z);});
            }
        }else if(kind==11){
            m.w32(0x0c31ce38,0);page.phase=t.integer(0,5);page.darkness=t.integer(0,15);if(t.chance(20))page.darkness=t.pick({0,15});page.updates=t.integer(0,6);page.cover_shown=t.chance(60);m.w32(kLesson+128,0x4444);m.w32(kLesson+12,kTable);m.w32(0x0c31c9a0,5);
            const bool latch=t.chance(15),button=t.chance(15);out.up=t.chance(20);calls.returns(kPressed,latch);calls.returns(kTime,out.up?0:t.integer(1,99));m.w8(0x0c92ed00,(button?0x80:0)|(t.rng()&0x7f));
            for(u32 a:{kAdvice,kMap}){calls.replace(a,a==kMap?2:1);}
            same=t.compare(what="the page",i,[&]{r[4]=kLesson;t.cpu.call(0x0c18d880,kStack);return 0u;},[&]{idas3::update_lesson_page(page,latch||button,out);return 0u;});
            for(int k=0;k<2;++k){t.cpu.stubs.pop_back();t.cpu.watches.pop_back();}
        }else{
            int letters[3];for(u32 k=0;k<3;++k){letters[k]=t.chance(40)?0:t.integer(1,40);for(u32 j=0;j<0x30;++j)m.w8(kTexts+0x40*k+j,int(j)<letters[k]?'a':0);m.w32(kLesson+108+4*k,kTexts+0x40*k);}m.w32(kLesson+104,0x5555);
            same=t.compare(what="advice",i,[&]{r[4]=kLesson;t.cpu.call(kAdvice,kStack);return 0u;},[&]{idas3::draw_advice(letters,out);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu numbers and pages of the lesson",(unsigned long long)cases);t.report(0x0c18bbe0,0x0c190a00,summary,start);
}
