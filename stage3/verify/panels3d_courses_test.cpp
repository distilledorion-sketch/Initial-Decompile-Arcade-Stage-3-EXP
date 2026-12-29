// needs: panels3d/stage.cpp panels3d/courses.cpp story/selection.cpp
// Compares the pages about courses and opponents with panels3d/courses.cpp: every model, its place, size and shade.
//   panels3d_courses_test <idas3_main_0C020000.bin> [cases] [seed]
#include "menu_stage.h"
#include "../panels3d/courses.h"
using namespace verify;using idas3::Shade;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels3d_courses_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kSelf=Stage3d::kSelf,kChosen=0x0d020000,kOther=0x0d020100,kPicture=0x0d020200,kTable=0x0d020300,kMenu=0x0d020500,kRow=0x0d020600,kCount=0x0d0f0000,kCourseAt=0x0d0f0010;
    constexpr u32 kSetup=0x0c31c99c,kRecords=0x0c31ca10,kRound=0x0c31ca30,kFlags=0x0c31ce38;
    t.regions={{kSelf,520,"page"},{kRow,60,"row"}};t.prepare();
    static Stage3d stage(t);const auto start=std::chrono::steady_clock::now();
    struct Bunta final:idas3::BuntaStage{
        Stage3d& s;explicit Bunta(Stage3d& r):s(r){}
        void start(int v)override{s.start(v);}void show(idas3::MenuModel m,idas3::Placement p,Shade h)override{s.show(m,p,h);}void grey(Shade h,int l)override{s.grey(h,l);}
        void show_glowing(idas3::MenuModel m,idas3::Placement p,int v)override{s.show_glowing(m,p,v);}void show_coloured(idas3::MenuModel m,idas3::Placement p,u32 c)override{s.show_coloured(m,p,c);}
        void light_corner(int corner,int level)override{s.calls.made(Stage3d::kSetCorner,kPicture,corner,0xff000000|u32(level)*0x010101);}
    }bunta(stage);
    // Glowing text is drawn by one routine that also changes the material.
    stage.calls.replace(0x0c1be600,-1);stage.on(0x0c1be600,[&](Cpu& c){const u32 n=c.r[4]-Stage3d::kModels;stage.calls.original.push_back(Stage3d::shown(n>>12,n>>4&0xff,Stage3d::kGlow|(c.r[5]&255),stage.matrix.back()));if(c.r[5]!=(c.r[5]&255)*0x01010101)throw Fault("unknown colour");});
    // The menu's own object says which courses there are. Its table has an adjustment of 8, so that a routine called with the wrong object shows.
    int count=9;stage.calls.replace({kCount,kCourseAt},-1);
    stage.on(kCount,[&](Cpu& c){if(c.r[4]!=kSelf+8)throw Fault("wrong menu");stage.calls.returns(kCount,u32(count));});stage.on(kCourseAt,[&](Cpu& c){if(c.r[4]!=kSelf+8||c.r[5]>=u32(count))throw Fault("no such course");stage.calls.returns(kCourseAt,m.r32(kMenu+4*c.r[5]));});
    m.w16(kTable+72,8);m.w32(kTable+76,kCount);m.w16(kTable+80,8);m.w32(kTable+84,kCourseAt);
    const auto draw=[&](const char* what,u64 i,u32 object,u32 routine,const std::function<void()>& readable){
        return t.compare(what,i,[&]{t.cpu.r[4]=object;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;})&&stage.same(what,i);
    };
    const auto confirmed=[&]{return t.chance(40)?0.0f:t.chance(50)?t.real(0,1):t.pick({0.00999f,0.01f,1.0f});};
    const idas3::RivalRecords records{m.at(kRecords,1)};const auto* rivals=&overlay<idas3::RivalEntry>(m,0x0c31d8a8);
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<520;o+=4)m.w32(kSelf+o,u32(t.rng()));
        const u32 flags=u32(t.rng());m.w32(kFlags,flags);const int round=t.integer(0,7);m.w32(kRound,u32(round));for(u32 r=0;r<32;++r)m.w8(kRecords+r,u8(t.pick({0,0,1,15})<<4|t.pick({0,0,1,3})));
        static const s32 story[9]={0,1,2,3,5,8,4,6,7};
        const bool page=i%8==1||i%8==2;count=page?9:t.integer(2,9);for(int k=0;k<9;++k)m.w32(kMenu+4*u32(k),u32(page?story[k]:t.integer(0,8)));
        const idas3::CourseMenuList menu{&overlay<s32>(m,kMenu),count};
        auto& row=overlay<idas3::CourseRow>(m,kRow+20);row={t.integer(0,count-1),0,t.integer(0,4),confirmed(),t.integer(0,40),t.integer(-5,5),t.integer(-5,5)};
        const int to=t.chance(70)?(row.selected+t.pick({-1,1})+count)%count:t.integer(0,count-1);
        m.w32(kRow+48,kChosen);m.w32(kRow+52,kOther);m.w32(kRow+56,kSelf);m.w32(kSelf+336,kTable);m.w32(kSelf+420,kRow);m.w32(kSelf+424,u32(to));
        stage.shades({{Shade::Chosen,kChosen},{Shade::Other,kOther}});
        bool ok=true;
        switch(i%8){
        case 0:
            ok=draw("row of courses",i,kRow,0x0c194c60,[&]{idas3::draw_course_row(row,menu,stage);})
                &&t.compare("moving on the row",i,[&]{t.cpu.r[4]=kRow;t.cpu.r[5]=u32(to);t.cpu.call(0x0c194a00,kStack);return 0u;},[&]{idas3::move_on_course_row(row,to,menu);return 0u;});break;
        case 1:case 2:{const idas3::StoryProgress s{flags,round,records};m.w32(kSelf+428,kChosen);m.w32(kSelf+432,kOther);ok=draw("a course of the story",i,kSelf,0x0c195780,[&]{idas3::draw_story_course_page(row,to,menu,s,stage);});}break;
        case 3:ok=draw("frame, courses",i,kSelf,0x0c194b20,[&]{idas3::draw_course_page_frame(stage);})&&draw("frame, opponents",i,kSelf,0x0c196c00,[&]{idas3::draw_opponent_page_frame(stage);});break;
        case 4:{const int course=t.integer(0,8);m.w32(kSetup+4,u32(course));ok=draw("name of the course",i,kSelf,0x0c199f60,[&]{idas3::draw_course_name(course,stage);});}break;
        case 5:{const int music=t.integer(-1,13);const u32 set=u32(t.integer(0,2));m.w32(kSelf+412,u32(music));m.w8(0x0c31ce3c,u8(set));ok=draw("music",i,kSelf,0x0c19a220,[&]{idas3::draw_music_title(music,set==1,stage);});}break;
        case 6:{
            const int course=t.integer(0,8);const bool night=t.chance(50),backwards=t.chance(50);m.w32(kSetup+4,u32(course));m.w32(kSetup+8,night);m.w32(kSetup+12,backwards);
            auto& p=overlay<idas3::OpponentPage>(m,kSelf+28);p={t.integer(0,course==8?0:course==3||course==7?5:2),confirmed(),t.integer(0,40)};m.w32(kSelf+20,kChosen);m.w32(kSelf+24,kOther);
            const idas3::StoryProgress s{flags,round,records};const idas3::OpponentPageData d{course,backwards,night,s,rivals,&overlay<idas3::OpponentRow>(m,m.r32(0x0c33bd50+4*u32(course)))};
            ok=draw("opponents",i,kSelf,0x0c196ce0,[&]{idas3::draw_opponent_list(p,d,stage);});
        }break;
        case 7:{
            auto& p=overlay<idas3::BuntaPage>(m,kSelf+424);p={to,kPicture,0,t.integer(0,15),t.integer(0,60)};stage.shades({{Shade::Chosen,kPicture}});
            ok=draw("Bunta",i,kSelf,0x0c19a980,[&]{idas3::draw_bunta_page(row,to,menu,p,bunta);})
                &&t.compare("choosing Bunta's course",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(i>>3&7);t.cpu.call(0x0c19a940,kStack);return 0u;},[&]{idas3::select_bunta_course(p,int(i>>3&7));return 0u;});
        }break;
        }
        if(!ok)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pages about courses and opponents",(unsigned long long)cases);t.report(0x0c193000,0x0c1bb000,summary,start);
}
