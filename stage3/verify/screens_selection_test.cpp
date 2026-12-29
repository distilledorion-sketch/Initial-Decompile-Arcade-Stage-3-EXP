// needs: story/selection.cpp
// Compares the menus before a race with story/selection.cpp: each menu is opened and played with random input until it closes.
//   screens_selection_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/selection.h"
using namespace verify;
namespace {
constexpr u32 kSetup=0x0c31c99c,kSession=0x0c31ce18,kParts=0x0c31ca34,kPedals=0x0c2fc494,kSamples=0x0c92f0e0,kCentre=0x0c9015e8,kStart=0x0c92ed00,kLever=0x0c92ed40;
constexpr u32 kSound=0x0c141f80,kReady=0x0c16d440,kAway=0x0c16de80,kPublish=0x0c133ca0,kSuggest=0x0c114020,kMusicOf=0x0c191da0,kSettle=0x0c1140a0,kAllocate=0x0c021960;
constexpr u32 kShown=0x0d200000,kList=0x0d210000,kDialUp=0x0d211000,kDialDown=0x0d211040,kDial=0x0d211080,kColourOf=0x0d212000,kColours=0x0d212080,kScreens=0x0d100000;
constexpr u32 screen(int menu){return kScreens+u32(menu)*0x1000;}          // each menu has its own object
struct Output final:idas3::OpponentMenuOutput{
    CallLog& calls;explicit Output(CallLog& c):calls(c){}
    void sound(int s)override{calls.made(kSound,s);}
    void ready_for_a_challenge()override{calls.made(kReady,1);}
    void opponent(int r)override{calls.made(kPublish,r);}
    void play_music_of(int r)override{calls.made(kMusicOf,r);}
    void settle_music()override{calls.made(kSettle);}
};
struct Colours final:idas3::ColourCount{int colours_of(int car)override{return car%5+1;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: screens_selection_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    enum {Mode,Maker,Car,Transmission,Tuning,Course,Opponent};
    t.regions={{kSetup,0x60,"race setup"},{kSession,0x3c,"session"},{kParts,16,"parts"},{kPedals,12,"pedals"},{0x0c31c634,4,"code a"},{0x0c31c688,4,"code b"},{kList,24,"list"},{kDialUp,0x100,"dial"},{kColourOf,0x100,"colours"}};
    for(int k=0;k<7;++k)t.regions.push_back({screen(k)+64,4,"route"});
    t.regions.push_back({screen(Mode)+444,132,"mode menu"});t.regions.push_back({screen(Maker)+440,56,"maker menu"});t.regions.push_back({screen(Car)+452,44,"car menu"});t.regions.push_back({screen(Car)+672,16,"car menu, end"});
    t.regions.push_back({screen(Transmission)+452,68,"transmission menu"});t.regions.push_back({screen(Tuning)+456,52,"tuning course menu"});t.regions.push_back({screen(Tuning)+636,4,"tuning course menu, end"});
    t.regions.push_back({screen(Course)+444,32,"course menu"});t.regions.push_back({screen(Course)+492,4,"course menu, end"});t.regions.push_back({screen(Opponent)+444,52,"opponent menu"});t.regions.push_back({screen(Opponent)+512,4,"opponent menu, end"});
    t.scratch={{kScreens,0x8000,"menus"},{kShown,0x2000,"what is shown"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"}};t.prepare();
    CallLog calls{t.cpu};calls.replace(kSound,1);calls.replace(kReady,1);calls.replace(kAway,-1);calls.replace(kPublish,1);calls.replace(kSuggest,-1);calls.replace(kMusicOf,1);calls.replace(kSettle,0);calls.replace(kShown,-1);
    // drawing, cameras, car models, packets to the other cabinet, tuning part lists and memory
    calls.replace({0x0c1934a0,0x0c1934e0,0x0c1bbc60,0x0c1fa9e0,0x0c1b68a0,0x0c1b68c0,0x0c1ba260,0x0c0a9da0,0x0c0a9e40,0x0c12e4a0,0x0c0a94c0,0x0c16db80,0x0c0a9880,0x0c1b5880,0x0c1b59c0,0x0c10f420,0x0c10f460,0x0c1fcc60,0x0c1fd060,0x0c1f69d0,0x0c1fbd60,0x0c1f65c0,
        0x0c1b7ca0,0x0c0ddaa0,0x0c0ddac0,0x0c12a820,0x0c12b440,0x0c12b520,0x0c1458c0,0x0c055d60,0x0c030760,0x0c1af540,0x0c1af560,0x0c1af5a0,0x0c1af640,0x0c1af660,0x0c114040,0x0c1431e0,0x0c196b80,0x0c196bc0,0x0c194ac0,
        0x0c0c4f60,0x0c112ba0,0x0c1bbc00,0x0c1b59a0,0x0c0a8240,0x0c0a7d00,0x0c05a8e0,0x0c10f040,0x0c131ac0,0x0c113f60,0x0c021ee0},-1);
    calls.replace(kAllocate,-1);calls.replace(0x0c133b00,-1);calls.replace(0x0c1b3800,-1,kList);
    int colour_lists=0;Colours colours;
    t.cpu.watches.push_back({kAllocate,[&](Cpu&){calls.returns(kAllocate,colour_lists==0?kColourOf:colour_lists==1?kColours:kShown);}});          // set below
    t.cpu.watches.push_back({0x0c133b00,[&](Cpu& c){calls.returns(0x0c133b00,u32(colours.colours_of(int(c.r[4]))));}});
    Output out{calls};const auto words=[&](u32 a){return reinterpret_cast<const s32*>(m.at(a,4));};const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};const auto flags=[&](u32 a)->std::uint32_t&{return overlay<std::uint32_t>(m,a);};
    const auto byte=[&](u32 a)->std::uint8_t&{return *m.at(a,1);};
    const auto* repeat=reinterpret_cast<const idas3::WheelRepeat*>(m.at(0x0c2a7aa4,4));const s32* cars[7];for(u32 k=0;k<7;++k)cars[k]=words(m.r32(0x0c31d88c+4*k));
    auto& list=overlay<idas3::WheelList>(m,kList);auto& pedals=overlay<idas3::Pedals>(m,kPedals);
    idas3::ChosenCar car{word(kSetup+16),word(kSetup+40),word(kSetup+64),word(kSetup+68),word(kSession+20),word(kSession+16),word(kSession+24)};
    // the times the menus set: the constants 0C1926C0 (15), 0C192700 (20), 0C192780 (30), 0C192760 (10) and 0C1927E0 (60)
    for(const auto& c:std::initializer_list<std::pair<u32,int>>{{0x0c1926c0,15},{0x0c192820,15},{0x0c192880,15},{0x0c192700,20},{0x0c192780,30},{0x0c192760,10},{0x0c1927a0,10},{0x0c1927e0,60}})if(t.cpu.call(c.first,kStack)!=u32(idas3::menu_time(c.second))){std::printf("other menu time at %08X\n",c.first);return 1;}
    if(t.cpu.call(0x0c1926a0,kStack)!=u32(idas3::kMenuSecond)||t.cpu.call(0x0c192560,kStack)!=u32(idas3::kFade)){std::puts("other menu second");return 1;}
    static constexpr u32 kUpdate[7]={0x0c125f40,0x0c12ccc0,0x0c12e520,0x0c1249a0,0x0c12ad80,0x0c114ee0,0x0c1320c0};static const char* kNames[7]={"mode","maker","car","transmission","tuning course","course","opponent"};
    u64 done[7]={},updates=0,codes=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int menu=int(i%7);const u32 at=screen(menu);
        for(u32 o=0;o<1100;o+=4)m.w32(at+o,kShown);for(u32 o=0;o<0x1000;o+=4)m.w32(kShown+o,kShown);
        auto& front=overlay<idas3::MenuScreenInMemory>(m,at);front.route=u32(t.pick({0,0,0,int(t.integer(0,255))<<3&~5}));const u32 other=u32(t.integer(0,7)),here=u32(t.integer(0,7));front.done_menu=other;front.other_menu=here;
        for(u32 o=0;o<0x60;o+=4)m.w32(kSetup+o,u32(t.integer(0,40)));for(u32 o=0;o<0x3c;o+=4)m.w32(kSession+o,0);for(u32 k=0;k<16;++k)m.w8(kParts+k,u8(t.integer(0,6)));
        m.w32(kSession+28,u32(t.pick({t.integer(0,30),t.integer(0,300),t.integer(300,1500)})));m.w32(kSession+32,u32(t.integer(0,15))|(t.chance(50)?0u:t.rng()&0x0840cc00));m.w8(kSession+44,u8(t.integer(0,2)));m.w32(kSession+52,u32(t.chance(30)));
        m.w32(kSetup+72,u32(t.pick({0,3999,4000,t.integer(0,20000)})));const int maker=t.integer(0,6);m.w32(kSetup+40,u32(maker));m.w32(kSetup+16,u32(cars[maker][0]+0*maker));for(u32 k=0;k<9;++k)m.w32(0x0c31c9ec+4*k,u32(t.integer(0,6)));
        list={0,0,t.integer(1,9),t.integer(0,30),t.integer(0,1),0};list.selected=t.integer(0,list.count-1);pedals={};m.w32(kCentre,u32(t.pick({128,128,128,100,140})));
        const auto fade=[&](u32 o){m.w32(at+o,u32(t.integer(0,4)));};
        float* up=reinterpret_cast<float*>(m.at(kDialUp,4));float* down=reinterpret_cast<float*>(m.at(kDialDown,4));
        std::int32_t dummy=0;
        switch(menu){
        case Mode:{
            for(u32 o=444;o<576;o+=4)m.w32(at+o,0);fade(448);m.w32(at+520,u32(t.chance(30)));m.w32(at+524,u32(t.integer(100,122)));m.w32(at+528,u32(t.chance(30)));m.w32(at+532,u32(t.integer(100,122)));m.w32(at+548,kDial);
            for(u32 o=0;o<36;o+=4)m.w32(kDial+o,0);const int count=t.integer(2,6),middle=t.integer(0,count-1);
            if(!t.compare("dial",i,[&]{colour_lists=9;std::vector<u32> blocks{kDialDown,kDialUp};int n=0;calls.returns(kAllocate,kDialDown);t.cpu.watches.push_back({kAllocate,[&](Cpu&){calls.returns(kAllocate,n==0?kDialDown:kDialUp);++n;}});
                    auto& r=t.cpu.r;r[4]=kShown+0x1000;r[5]=u32(count);r[6]=u32(middle);t.cpu.call(0x0c09c200,kStack);t.cpu.watches.pop_back();
                    const auto& made=overlay<idas3::DialInMemory>(m,kShown+0x1000);return u32(made.selected!=middle||made.middle!=middle||made.count!=count||made.leave_up.at!=kDialUp||made.leave_down.at!=kDialDown);},
                [&]{idas3::WheelDial d{dummy,count,up,down};idas3::lay_out_dial(d,middle);return 0u;}))return 1;
            idas3::WheelDial d{dummy,3,up,down};idas3::lay_out_dial(d,0);
            auto& dial=overlay<idas3::DialInMemory>(m,kDial);dial.count=3;dial.leave_up.at=kDialUp;dial.leave_down.at=kDialDown;break;}
        case Maker:for(u32 o=440;o<496;o+=4)m.w32(at+o,0);m.w32(at+440,u32(list.selected=t.integer(0,6)));list.count=7;fade(456);m.w32(at+464,kList);m.w32(at+488,1);m.w32(at+492,u32(t.pick({0,0,7,8})));break;
        case Car:{
            car.car=t.chance(70)?cars[maker][t.integer(0,1)%idas3::cars_on_offer(maker,maker==6?1:3,true)]:t.integer(0,34);
            t.cpu.r[4]=0;m.w32(kSession+16,u32(maker==0?7:maker==1?9:maker==2?4:maker==3?5:maker==4?6:maker==5?3:1));
            for(u32 o=444;o<500;o+=4)m.w32(at+o,kList);colour_lists=9;
            auto& c=overlay<idas3::CarMenu>(m,at+444);const bool found=m.r32(kSession+52)!=0;std::uint32_t model=c.model;
            if(!t.compare("open car",i,[&]{
                    int n=0;t.cpu.watches.push_back({kAllocate,[&](Cpu&){++n;calls.returns(kAllocate,n<4?kShown:n==4?kColourOf:kColours);}});
                    t.cpu.r[4]=at;t.cpu.call(0x0c12dc60,kStack);t.cpu.watches.pop_back();m.w32(at+444,model);m.w32(at+460,kShown);m.w32(at+468,0);m.w32(at+500,kList);return 0u;},
                [&]{idas3::CarMenuWork w{c,flags(at+64),word(kSession+28),list,byte(at+672),&word(kColourOf),&word(kColours),word(at+684),car,0,0,repeat,cars,out};
                    m.w32(at+676,kColourOf);m.w32(at+680,kColours);idas3::open_car_menu(w,found,colours);m.w8(at+672,0);m.w32(at+460,kShown);m.w32(at+468,0);c.model=model;return 0u;}))return 1;
            calls.original.clear();calls.readable.clear();fade(464);list.count=c.cars;list.selected=c.selected;break;}
        case Transmission:for(u32 o=452;o<520;o+=4)m.w32(at+o,0);fade(460);list.count=2;list.selected=t.integer(0,1);m.w32(at+512,u32(list.selected));m.w32(at+484,kList);m.w32(kSetup+16,u32(t.pick({29,t.integer(0,34)})));break;
        case Tuning:for(u32 o=456;o<640;o+=4)m.w32(at+o,0);fade(472);m.w32(at+600,kList);m.w32(at+496,u32(list.selected));m.w32(at+500,u32(t.pick({-1,t.integer(0,list.count-1),t.integer(0,4)})));m.w32(at+504,u32(list.count));m.w32(at+464,u32(t.chance(10)?4:0));break;
        case Course:for(u32 o=444;o<496;o+=4)m.w32(at+o,0);fade(464);m.w32(at+444,u32(list.selected));m.w32(at+472,kList);break;
        case Opponent:{
            for(u32 o=444;o<516;o+=4)m.w32(at+o,0);const int course=t.integer(0,8);m.w32(kSetup+4,u32(course));auto& o=overlay<idas3::OpponentMenu>(m,at+444);colour_lists=9;
            idas3::OpponentMenuWork w{o,flags(at+64),word(kSession+28),list,byte(at+512),byte(kSession+43),repeat,out};
            if(!t.compare("open opponent",i,[&]{calls.returns(kAllocate,kShown);t.cpu.r[4]=at;t.cpu.call(0x0c131ae0,kStack);m.w32(at+468,0);m.w32(at+480,0);m.w32(at+492,0);return 0u;},
                [&]{idas3::open_opponent_menu(w,course,&word(0x0c31c9ec),m.r32(kSession+32));return 0u;}))return 1;
            for(auto* l:{&calls.original,&calls.readable})l->erase(std::remove_if(l->begin(),l->end(),[](const CallLog::Call& c){return c[0]==kMusicOf;}),l->end());
            if(!calls.same("open opponent",i))return 1;
            m.w32(at+468,kShown);m.w32(at+492,kList);fade(484);m.w32(kSession+28,u32(t.integer(0,300)));list.count=o.count;list.selected=o.selected;break;}
        }
        m.w16(kSamples,u32(t.integer(0,255))<<8);
        if(!t.compare("wheel",i,[&]{t.cpu.call(0x0c0d43a0,kStack);return t.cpu.fr[0];},[&]{return as_bits(idas3::wheel_position(u8(m.r8(kSamples+1)),word(kCentre)));}))return 1;
        const float bias=t.real(0,1);const int hurry=t.pick({0,2,30}),stray=t.pick({0,3,30});
        for(int n=0;n<900;++n){
            // input: a wheel that wanders, pedals and buttons, and in the maker menu mostly the code
            const int wheel=t.integer(0,255);m.w16(kSamples,t.chance(80)?u32(int(bias*255))<<8:u32(wheel)<<8);
            m.w8(kPedals,m.r8(kSamples+1));m.w8(kPedals+1,u8(t.chance(hurry)?t.integer(60,255):t.integer(0,90)));m.w8(kPedals+2,u8(t.chance(hurry)?t.integer(60,255):t.integer(0,60)));
            m.w16(kSamples+4,t.rng()&0xffff);for(u32 k=0;k<4;++k)m.w8(kStart+k,0);for(u32 k=0;k<4;++k)m.w8(kLever+k,0);
            if(menu==Maker&&!stray){const int step=int(m.r32(at+492));if(step<8)m.w8(kLever,u8(t.chance(30)?(step<6?0x20:0x10):0));else if(t.chance(30))m.w8(kStart,0x10);}
            else{if(t.chance(stray))m.w8(kLever,u8(t.pick({0x10,0x20,0x20,0x30})));if(t.chance(hurry))m.w8(kStart,u8(t.pick({0x80,0x10,1,0x90})));if(t.chance(1)&&stray)m.w8(kStart+1,1);if(t.chance(1)&&stray)m.w8(kLever+1,1);}
            const bool away=menu==Mode&&t.chance(1)&&t.chance(20);calls.returns(kAway,away);
            if(t.chance(15)){static constexpr u32 kShownAt[7]={452,444,452,452,460,452,472};const u32 o=at+kShownAt[menu];if(int(m.r32(o))<100)m.w32(o,m.r32(o)+u32(t.integer(0,60)));}      // hurry through the two seconds
            std::uint8_t* start_b=m.at(kStart,1);std::uint8_t* lever_b=m.at(kLever,1);
            const auto input=[&]{idas3::MenuInput in;in.wheel=idas3::wheel_position(m.r8(kSamples+1),word(kCentre));in.confirm=idas3::pressed(pedals,1)||(start_b[0]&0x80);in.back=menu==Car&&(idas3::pressed(pedals,2)||(start_b[0]&0x10));in.shift=lever_b[0]&0x20?1:lever_b[0]&0x10?-1:0;return in;};
            if(!t.compare(kNames[menu],i*1000+u64(n),[&]{t.cpu.r[4]=at;t.cpu.call(kUpdate[menu],kStack);return 0u;},[&]{
                const idas3::MenuInput in=input();overlay<idas3::MenuScreenInMemory>(m,at);auto& route=front.route;auto& clock=word(kSession+28);
                switch(menu){
                case Mode:{idas3::WheelDial d{overlay<idas3::DialInMemory>(m,kDial).selected,3,up,down};idas3::ModeMenuWork w{overlay<idas3::ModeScreenInMemory>(m,at).menu,route,clock,d,word(kSetup),byte(kSession+43),word(kSetup+72),m.r32(kSession+32),away,out};idas3::update_mode_menu(w,in);break;}
                case Maker:{idas3::MakerMenuWork w{overlay<idas3::MakerScreenInMemory>(m,at).menu,route,clock,list,car,{word(kSession+52),word(0x0c31c634),word(0x0c31c688)},flags(kSession+32),repeat,words(0x0c26a710),cars,out};
                    idas3::update_maker_menu(w,in,{lever_b[0],start_b[0],start_b[1],lever_b[1],u8(m.r8(kSamples+5))});break;}
                case Car:{auto& s=overlay<idas3::CarScreenInMemory>(m,at);if(s.list.at!=kList||s.colour_of.at!=kColourOf||s.colours.at!=kColours)throw Fault("the car screen lost its lists");idas3::CarMenuWork w{s.menu,route,clock,list,s.out_of_time,&word(kColourOf),&word(kColours),s.colour,car,m.r32(kSession+32),other,repeat,cars,out};idas3::update_car_menu(w,in);break;}
                case Transmission:{idas3::TransmissionMenuWork w{overlay<idas3::TransmissionMenu>(m,at+452),route,clock,list,word(kSetup+68),byte(kParts),m.r32(kSession+32),word(kSetup+16),m.r8(kSession+44)==1,other,here,repeat,out};idas3::update_transmission_menu(w,in);break;}
                case Tuning:{auto& s=overlay<idas3::TuningCourseScreenInMemory>(m,at);if(s.list.at!=kList)throw Fault("the tuning screen lost its list");idas3::TuningCourseMenuWork w{s.menu,route,clock,list,s.out_of_time,*reinterpret_cast<idas3::Parts*>(m.at(kParts,1)),flags(kSession+32),m.r8(kSession+44)==1,other,here,repeat,out};idas3::update_tuning_course_menu(w,in);break;}
                case Course:{idas3::CourseMenuWork w{overlay<idas3::CourseMenu>(m,at+444),route,clock,list,byte(at+494),word(kSetup+4),byte(kSession+43),words(0x0c26bbb0),repeat,out};idas3::update_course_menu(w,in);break;}
                case Opponent:{idas3::OpponentMenuWork w{overlay<idas3::OpponentMenu>(m,at+444),route,clock,list,byte(at+512),byte(kSession+43),repeat,out};idas3::update_opponent_menu(w,in);break;}
                }
                return 0u;})||!calls.same(kNames[menu],i*1000+u64(n)))return 1;
            ++updates;
            const u32 route=m.r32(at+64);if(route&(idas3::kNextMenu|idas3::kJumpToMenu)||route==idas3::kSelectionDone||route==idas3::kNextStep){++done[menu];codes+=menu==Maker&&m.r32(at+488)==0;break;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("menus finished:");for(int k=0;k<7;++k)std::printf(" %s %llu",kNames[k],(unsigned long long)done[k]);std::printf(", secret code entered %llu times\n",(unsigned long long)codes);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu menus played over %llu updates",(unsigned long long)cases,(unsigned long long)updates);t.report(0x0c114b20,0x0c132380,summary,start);
}
