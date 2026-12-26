// needs: panels3d/small_pages.cpp
// Compares the page on which a course is chosen, the waiting page and the two questions about the card with panels3d/small_pages.cpp.
//   panels3d_small_pages_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels3d/small_pages.h"
using namespace verify;
namespace {
constexpr u32 kPage=0x0d010000,kPanes=0x0d012000,kPaneTable=0x0d013000,kSheets=0x0d014000,kManager=0x0d015000,kBanks=0x0d016000,kMatrix=0x0d015800,kRace=0x0c31c99c,kDrawPane=0x0d0f0040,
    kCover=0x0c0c5200,kMenu=0x0c1bbcc0,kModel=0x0c1d7120,kSelect=0x0c05a8e0,kBank=0x0c1bb6e0,kCard=0x0c109300,kApply=0x0c1fc5a0,kMove=0x0c1fd060;
struct Screen final:idas3::CourseMenuScreen,idas3::WaitingScreen,idas3::CardQuestionScreen{
    Drawing& d;RecordedSheet *back,*message_,*common,*words;const idas3::PageFade* fade=nullptr;Screen(Drawing& dd,RecordedSheet* s):d(dd),back(s),message_(s+1),common(s+2),words(s+3){}
    void pane(int n,int which){d.t.m.w32(kPanes+0x400*u32(n)+416,u32(which));}
    void direction(int w)override{pane(1,w);}void weather(int w)override{pane(2,w);}void time_of_day(int w)override{pane(3,w);}void course(int w)override{d.calls.made(kDrawPane,kPanes,w);}
    void menu()override{d.calls.made(kMenu,0x3333);}void cover(u32 c)override{d.calls.made(kCover,0x4444,c,0);}
    void background(int n)override{back->show(n);}void message()override{message_->show(0);}void loading_picture(int n)override{common->show(n);}
    void start()override{d.calls.made(kApply,kMatrix+4);}void cover()override{if(fade->shown)cover(idas3::fade_colour(*fade));}void card(float down)override{d.calls.made(kCard,kPage,as_bits(down));}
    void model(idas3::MenuModel m,idas3::Placement p)override{d.calls.made(kModel,m.set,m.number,as_bits(p.x),as_bits(p.y),as_bits(p.z));}void page_name(int n,float down)override{words->show_moved(n,{0,down,0});}void inspection_done_sign()override{words->show(89);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels3d_small_pages_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kPage,1600,"page"},{kPanes,0x1000,"what is shown of each question"}};t.prepare();Drawing d{t};auto& calls=d.calls;auto& r=t.cpu.r;
    static RecordedSheet sheets[4]={{d,kSheets},{d,kSheets+0x100},{d,kSheets+0x200},{d,kSheets+0x300}};for(u32 k=0;k<4;++k)d.sheet(kSheets+0x100*k);Screen screen{d,sheets};
    calls.replace({kCover,kModel,kSelect,kBank,kCard,0x0c055d60,0x0c1458c0,0x0c114000,0x0c1fa9e0,0x0c1f6610,0x0c1bb460},-1);calls.replace(kMenu,1);calls.replace(kDrawPane,2);calls.replace(0x0c1baf40,-1,kManager);calls.replace(kApply,-1);
    d.on(kApply,[&](Cpu& c){if(c.r[4]>=kStack-0x2000){for(u32 k=0;k<64;k+=4)if(m.r32(c.r[4]+k)!=m.r32(kMatrix+4+k))throw Fault("another matrix");d.note({kApply,kMatrix+4});}});
    d.on(kCover,[&](Cpu& c){d.note({kCover,c.r[4],c.r[5],c.r[6]});});d.on(kCard,[&](Cpu& c){d.note({kCard,c.r[4],c.fr[4]});});d.on(0x0c1f6610,[&](Cpu&){d.at[0]=d.at[1]=d.at[2]=0;});d.on(0x0c1f65c0,[&](Cpu&){d.at[0]=d.at[1]=d.at[2]=0;});
    d.on(kBank,[&](Cpu& c){calls.returns(kBank,kBanks+c.r[5]);});d.on(kSelect,[&](Cpu& c){if(c.r[4]!=kBanks+(c.r[5]>>16))throw Fault("a model from the wrong set");calls.returns(kSelect,c.r[5]);});
    d.on(kModel,[&](Cpu& c){d.note({kModel,c.r[4]>>16,c.r[4]&0xffff,as_bits(d.at[0]),as_bits(d.at[1]),as_bits(d.at[2])});});
    m.w32(kManager+268,kMatrix);for(u32 k=0;k<72;k+=4)m.w32(kMatrix+k,t.rng());m.w16(kPaneTable+64,0);m.w32(kPaneTable+68,kDrawPane);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<1600;k+=4)m.w32(kPage+k,t.rng());for(u32 k=0;k<4;++k)m.w32(kPanes+0x400*k+336,kPaneTable);
        const idas3::PageFade fade{t.chance(50),t.integer(0,15)};screen.fade=&fade;const char* what="";bool same=true;
        if(i%4<2){
            idas3::CourseMenu menu{static_cast<idas3::CourseMenu::Question>(t.integer(0,3)),static_cast<idas3::CourseMenu::Question>(t.integer(0,3)),t.chance(30),t.integer(0,1)};const auto shown=menu.stays?menu.asked:menu.next;if(shown==idas3::CourseMenu::Course)menu.selected=t.integer(0,9);
            const idas3::ChosenRace race{t.integer(0,8),t.integer(0,1),t.integer(0,1)};m.w32(kRace+4,u32(race.course));m.w32(kRace+12,u32(race.backwards));m.w32(kRace+32,u32(race.wet));
            const u32 p=kPage;m.w32(p+440,u32(fade.updates));m.w32(p+444,fade.shown);m.w32(p+448,0x4444);m.w32(p+464,u32(menu.selected));m.w32(p+468,u32(menu.next));m.w32(p+472,u32(menu.asked));m.w8(p+476,menu.stays);m.w32(p+676,0x3333);for(u32 k=0;k<4;++k)m.w32(p+684+4*k,kPanes+0x400*k);
            const auto readable=[&]{idas3::draw_course_menu(menu,race,fade,screen);m.w32(p+472,u32(menu.asked));};
            if(i%4==0)same=t.compare(what="choosing a course",i,[&]{r[4]=kPage;t.cpu.call(0x0c138ae0,kStack);return 0u;},[&]{readable();return 0u;});
            else{
                m.w32(p+1584,kPage+1000);auto& all=overlay<idas3::BestTimes>(m,p+704);const bool none=t.chance(3);if(none)m.w32(kRace+4,~0u);
                same=t.compare(what="the three best times",i,[&]{r[4]=kPage;t.cpu.call(0x0c1356c0,kStack);return 0u;},[&]{idas3::ChosenRace now=race;if(none)now.course=-1;idas3::draw_course_menu(menu,now,fade,screen);m.w32(p+472,u32(menu.asked));
                    const idas3::BestTime* rows[3];if(idas3::best_times_for(menu,now,all,rows))for(u32 k=0;k<3;++k)m.w32(kPage+1000+412+4*k,p+704+u32(reinterpret_cast<const u8*>(rows[k])-reinterpret_cast<const u8*>(&all)));return 0u;});
            }
        }else if(i%4==2){
            const int picture=t.integer(0,12);m.w32(0x0c320034,u32(picture));m.w32(kPage+440,kSheets);m.w32(kPage+444,kSheets+0x100);m.w32(kPage+448,kSheets+0x200);m.w32(kPage+460,u32(fade.updates));m.w32(kPage+464,fade.shown);m.w32(kPage+472,0x4444);
            same=t.compare(what="waiting",i,[&]{r[4]=kPage;t.cpu.call(0x0c176940,kStack);return 0u;},[&]{idas3::draw_waiting_for_other(fade,picture,screen);return 0u;});
        }else{
            idas3::CardQuestion q{0,t.integer(1,9),t.chance(50),t.integer(0,2),u8(t.integer(0,2))};q.page=t.integer(0,q.pages-1);m.w32(kPage+436,kSheets+0x300);m.w32(kPage+472,u32(q.page));m.w32(kPage+528,u32(q.pages));m.w32(kPage+532,u32(q.step));m.w8(0x0c31ce44,q.new_card);
            m.w32(kPage+456,0x4444);m.w32(kPage+460,fade.shown);m.w32(kPage+464,u32(fade.updates));
            same=t.compare(what="a question about the card",i,[&]{r[4]=kPage;t.cpu.call(q.renewed?0x0c10ee60:0x0c10e800,kStack);return 0u;},[&]{idas3::draw_card_question(q,screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu small pages",(unsigned long long)cases);t.report(0x0c10e800,0x0c1997f0,summary,start);
}
