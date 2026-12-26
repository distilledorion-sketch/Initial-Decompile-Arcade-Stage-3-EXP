// needs: panels3d/stage.cpp panels3d/choices.cpp
// Compares the pages with a few things to choose from with panels3d/choices.cpp: every model, its place, size and shade; also the clock, the marks and the camera.
//   panels3d_choices_test <idas3_main_0C020000.bin> [cases] [seed]
#include "menu_stage.h"
using namespace verify;using idas3::Shade;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels3d_choices_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kSelf=Stage3d::kSelf,kChosen=0x0d020000,kOther=0x0d020100,kBack=0x0d020200,kMaterial=0x0d020300,kChips=0x0d020400,kRecords=0x0d020500,kPlaces=0x0d020600,kCamera=0x0d020700;
    constexpr u32 kMaker=0x0c31c9c4,kCourse=0x0c31c9a0;
    t.regions={{kSelf,520,"page"},{kChips,32,"chips"},{0x0c340000,8,"breathing"},{kCamera,512,"camera"}};t.scratch.push_back({kMaterial,24,"material"});t.prepare();
    static Stage3d stage(t);const auto start=std::chrono::steady_clock::now();
    const auto draw=[&](const char* what,u64 i,u32 routine,const std::function<void()>& readable){
        return t.compare(what,i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;})&&stage.same(what,i);
    };
    const auto confirmed=[&]{return t.chance(40)?0.0f:t.chance(50)?t.real(0,1):t.pick({0.00999f,0.01f,0.5f,0.50001f,1.0f});};
    const auto tables=[&](u32 chosen,u32 other){m.w32(kSelf+chosen,kChosen);m.w32(kSelf+other,kOther);stage.shades({{Shade::Chosen,kChosen},{Shade::Other,kOther}});};
    const auto choices=[&](u32 at)->idas3::TwoChoices&{auto& p=overlay<idas3::TwoChoices>(m,kSelf+at);p={t.integer(0,1),confirmed(),t.integer(0,40)};return p;};
    auto& phases=overlay<int[2]>(m,0x0c340000);const auto* pictures=&overlay<idas3::CarPictures>(m,0x0c2a7e14);const auto* rivals=&overlay<idas3::RivalPictures>(m,0x0c2a8044);const auto* driver=&overlay<s32>(m,0x0c26b790);
    const s32* cars[7];for(u32 i=0;i<7;++i)cars[i]=&overlay<s32>(m,m.r32(0x0c31d88c+4*i));
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<520;o+=4)m.w32(kSelf+o,u32(t.rng()));
        for(u32 o=0;o<8;o+=4)m.w32(0x0c340000+o,u32(t.rng()));
        bool ok=true;
        switch(i%15){
        case 0:{
            auto& p=overlay<idas3::ModePage>(m,kSelf+432);p={t.integer(0,2),confirmed(),t.integer(0,30),{t.integer(0,25),t.integer(0,25),t.integer(0,25)},{0,0,0}};
            m.w32(kSelf+416,kChosen);m.w32(kSelf+420,kOther);m.w32(kSelf+424,kBack);m.w32(kSelf+428,kMaterial);stage.shades({{Shade::Chosen,kChosen},{Shade::Other,kOther},{Shade::OtherBack,kBack}});
            ok=draw("what to play",i,0x0c193740,[&]{idas3::draw_mode_page(p,stage);});
            if(ok){const int to=t.integer(0,2);ok=t.compare("selecting a mode",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(to);t.cpu.call(0x0c1934a0,kStack);return 0u;},[&]{idas3::select_mode_picture(p,to);return 0u;});}
        }break;
        case 1:{auto& p=choices(416);tables(428,432);const int course=t.integer(0,8);m.w32(kCourse,u32(course));ok=draw("direction",i,0x0c197e00,[&]{idas3::draw_direction_page(p,course,stage);});}break;
        case 2:{auto& p=choices(416);tables(428,432);ok=draw("weather",i,0x0c198880,[&]{idas3::draw_weather_page(p,stage);});}break;
        case 3:{auto& p=choices(416);tables(428,432);ok=draw("time of day",i,0x0c1992e0,[&]{idas3::draw_time_of_day_page(p,stage);});}break;
        case 4:{
            const idas3::BestTime* best[3];
            for(u32 k=0;k<3;++k){
                auto& b=overlay<idas3::BestTime>(m,kRecords+8*k);b={0,t.chance(20)?-1:t.integer(0,34)};if(!t.chance(20))for(int n=0;n<7;++n)b.time|=u32(t.integer(0,t.chance(10)?15:9))<<4*n;
                const bool there=!t.chance(20);best[k]=there?&b:nullptr;m.w32(kSelf+412+4*k,there?kRecords+8*k:0);
            }
            ok=draw("best times",i,0x0c199b20,[&]{idas3::draw_best_times_page(best,pictures,stage);});
        }break;
        case 5:{auto& p=choices(420);tables(432,436);const bool notice=t.chance(50);m.w32(kSelf+440,notice?kSelf+0x8000:0);ok=draw("mission",i,0x0c1b7cc0,[&]{idas3::draw_mission_page(p,notice,stage);});}break;
        case 6:ok=draw("maker, background",i,0x0c1b7100,[&]{idas3::draw_maker_background(stage);});break;
        case 7:{
            auto& p=overlay<idas3::MakerPage>(m,kSelf+412);p={t.integer(0,6),u8(t.integer(0,1)),{1,2,3},confirmed(),t.integer(0,40)};if(t.chance(20))p.selected=6;
            tables(432,436);ok=draw("maker",i,0x0c1b68e0,[&]{idas3::draw_maker_list(p,stage);});
        }break;
        case 8:case 9:{
            auto& p=overlay<idas3::CarPage>(m,kSelf+440);const int maker=t.integer(0,6),count=t.integer(1,9);m.w32(kMaker,u32(maker));
            // Lists of the original end with something that is not a car. For longer strips the other makers' cars that follow in memory are used.
            p={t.integer(0,6),0,count,0,confirmed(),t.integer(0,40),t.integer(-4,4),t.integer(-4,4),0};p.selected=t.integer(0,count-1);p.place=t.integer(0,std::min(p.selected,3));if(count>4)p.place=t.integer(0,3);p.car=t.integer(0,34);
            const idas3::CarPageData d{maker,pictures,rivals,driver,cars};
            m.w32(kSelf+420,kChips);auto& chips=overlay<idas3::ColourChips>(m,kChips+20);chips={1,2};
            if(i%15==8){tables(424,432);ok=draw("car",i,0x0c1b6020,[&]{idas3::draw_car_page(p,d,stage);});}
            else{
                const int to=t.chance(70)?((p.selected+t.pick({-1,1}))+count)%count:t.integer(0,count-1);
                ok=t.compare("moving on the strip",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(to);t.cpu.call(0x0c1b5880,kStack);return 0u;},[&]{idas3::move_on_car_strip(p,to,d);chips.car=p.car;return 0u;});
            }
        }break;
        case 10:ok=draw("car, front",i,0x0c1b49e0,[&]{idas3::draw_car_page_front(stage);});break;
        case 11:{const bool name=t.chance(50);ok=draw("background",i,name?0x0c1b1ca0:0x0c1b0760,[&]{idas3::draw_menu_background(stage);});}break;
        case 12:{
            auto& c=overlay<idas3::ColourChips>(m,kSelf+20);c={t.chance(30)?t.pick({3,22,30,34}):t.integer(0,34),0};const int count=s32(m.r32(0x0c30ecc0+u32(c.car)*32+20));c.selected=t.integer(0,count-1);m.w32(kSelf+28,kMaterial);
            const auto* paints=&overlay<idas3::Paint>(m,m.r32(0x0c33b1a0+4*u32(c.car)));ok=draw("colour chips",i,0x0c1b4660,[&]{idas3::draw_colour_chips(c,paints,count,stage);});
        }break;
        case 13:{
            const auto place=[&](auto& p){p.x=t.real(-1,7);p.y=t.real(-5,0);p.z=t.real(0,0.1f);p.width=t.real(0.2f,2);p.shown=t.real(0,1);};
            if(t.chance(50)){auto& g=overlay<idas3::GlidingMark>(m,kSelf+20);place(g);g.target=t.chance(20)?t.pick({0.0f,1.0f,0.5f}):t.real(0,1);if(g.target==0.5f)g.shown=0.5f;
                ok=draw("gliding mark",i,0x0c1b9940,[&]{stage.show(idas3::kMark,idas3::gliding_mark(g,phases[0]),Shade::AsPainted);});}
            else{auto& e=overlay<idas3::EntryMark>(m,kSelf+20);place(e);e.entries=t.integer(1,5);e.chosen=t.integer(0,e.entries-1);e.places=kPlaces;e.lean=t.real(0,1);for(u32 k=0;k<5;++k)m.wf(kPlaces+4*k,t.real(0,6));
                ok=draw("mark",i,0x0c1ba2a0,[&]{stage.show(idas3::kMark,idas3::entry_mark(e,&overlay<float>(m,kPlaces),phases[1]),Shade::AsPainted);});}
        }break;
        case 14:{
            if(t.chance(50)){auto& c=overlay<idas3::MenuClock>(m,kSelf+20);c={t.real(0,6),t.real(-5,0),t.real(0,0.1f),t.integer(-3,110)};ok=draw("clock",i,0x0c1babc0,[&]{idas3::draw_menu_clock(c,stage);});}
            else{
                auto& w=overlay<idas3::ScreenWindow>(m,kSelf+180);w={0,480,0,640};if(t.chance(50))w={t.real(0,100),t.real(200,600),t.real(0,100),t.real(200,700)};
                const int angle=t.chance(30)?t.pick({5461,0x4000,0x5555,0x7ffe,0xfffe,2}):t.integer(2,0xffff);m.w32(kSelf+396,kCamera);u32 from=0,to=0;
                for(u32 o=0;o<512;o+=4)m.w32(kCamera+o,0);
                stage.calls.allow(Stage3d::kProjection,true);
                ok=t.compare("camera",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(angle);t.cpu.call(Stage3d::kProjection,kStack);return 0u;},[&]{
                    m.w32(kSelf+204,u32(angle));const auto c=idas3::menu_camera(w,angle);from=132;to=144;for(u32 k=0;k<3;++k){m.wf(kCamera+from+4*k,c.from[k]);m.wf(kCamera+to+4*k,c.to[k]);}return 0u;});
                stage.calls.allow(Stage3d::kProjection,false);stage.angle=0;
            }
        }break;
        }
        if(!ok)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of menus",(unsigned long long)cases);t.report(0x0c193000,0x0c1bb000,summary,start);
}
