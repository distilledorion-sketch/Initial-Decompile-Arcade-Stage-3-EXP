// needs: display/race_display.cpp
// Compares the race display with display/race_display.cpp: which pictures, times and numbers appear, in which order.
//   display_race_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../display/race_display.h"
#include "../rules/finish.h"
using namespace verify;
namespace {
constexpr u32 kObject=0x0d010000,kData=0x0d011000,kEvents=0x0d012000,kMain=0x0d013000,kTimeSheet=0x0d014000,kDial=0x0d015000,kNumber=0x0d016000,kView=0x0d017000,kFace=0x0d018000,
    kTimes=0x0d020000,kTable=0x0d030000,kResultSheets=0x0d040000,kMode=0x0c31c99c,kFlags=0x0c31ce38,kBlink=0x0ca9b548,kStreak=0x0c31cb88;
constexpr u32 kPicture=0x0c145ae0,kRotate=0x0c1f6790,kPacked=0x0c0dcb80,kDashes=0x0c0dd540,kFirstName=0x0c0cf800,kSecondName=0x0c0cfb60,kEventCall=0x0c16c080,kInvitationCall=0x0c16bf40,
    kSelect=0x0d0f0000,kDraw=0x0d0f0010,kNumberSet=0x0d0f0020,kPlace=0x0d0f0030,
    kModel=0x0c1d5400,kScale=0x0c1f69d0,kNextShape=0x0c1d4c40,kShape=0x0d050000;
u32 packed(int time){const auto d=idas3::clock_digits(time);u32 p=0;for(s32 v:{d.tens_of_minutes,d.minutes,d.tens,d.seconds,d.tenths,d.hundredths,d.thousandths})p=p<<4|u32(v);return p;}
u32 decimal(int v){u32 p=0;for(int i=0;i<8;++i){p|=u32(v%10)<<4*i;v/=10;}return p;}

// The numbers of the pictures are here, so that the readable source does not need them.
struct Screen final:idas3::RaceScreen,idas3::EventScreen{
    using ShownTime=idas3::ShownTime;using Label=idas3::Label;using Compared=idas3::Compared;using Verdict=idas3::Verdict;
    CallLog& calls;s32& moved;bool small=false,time_attack=false;Screen(CallLog& c,s32& place_to_be_set):calls(c),moved(place_to_be_set){}
    void picture(u32 sheet,u32 n){calls.made(kPicture,sheet,n);}
    void main(std::initializer_list<u32> list){for(u32 n:list)picture(kMain,n);}
    void digits(u32 sheet,u32 marks,u32 zero,int time){picture(sheet,marks);const u32 p=packed(time);if(p>>24)picture(sheet,zero+(p>>24));for(int s=20;s>=0;s-=4)picture(sheet,zero+(p>>s&15));}
    void dashes(){main({75,76,76,76,76,76,76});}
    static u32 widget(u32 offset){return kTimes+offset*16;}
    void times_panel()override{main({136,123});}
    void small_panel()override{main({7});}
    void sections_heading(bool l)override{main({l?101u:91u});}
    void section_label(int i)override{main({87u+u32(i)});}
    void time_left_panel(bool last)override{main({last?135u:134u,137u});}
    void sections_heading_right()override{main({92});}
    void time(ShownTime w,int t)override{
        const u32 i=u32(w);
        if(i>=u32(ShownTime::CourseRecord)&&small)calls.made(kPacked,widget(224+4*(i-u32(ShownTime::CourseRecord))),packed(t));
        else if(i>0&&i<=4&&small)calls.made(kPacked,widget(8+4*(i-1)),packed(t));
        else digits(kMain,75,77,t);
    }
    void no_time(ShownTime)override{if(small)calls.made(kDashes,widget(240));else dashes();}
    void difference(Compared w,Verdict v,int t)override{
        const bool faster=v==Verdict::Faster;const u32 sheet=faster?kTimeSheet:kMain,sign=faster?0:v==Verdict::Slower?73:74;
        if(small){calls.made(kPacked,widget((w==Compared::ToCourseRecord?244u:260u)+(faster?4:0)),packed(t));calls.made(kDraw,sheet+8,sign);}
        else{picture(sheet,sign);digits(sheet,faster?3:75,faster?5:77,t);}
    }
    void no_difference(Compared w)override{if(small)calls.made(kDashes,widget(w==Compared::ToCourseRecord?256:272));else dashes();}
    void time_left(int s,bool last)override{if(s>9)main({113u+u32(s/10)});main({(last?124u:113u)+u32(s%10)});}
    void tachometer(int dial,float needle)override{main({187u+u32(dial)});calls.made(kRotate,as_bits(needle));main({191});}
    void transmission(bool manual)override{calls.made(kSelect,kDial+8,manual?8:7);}
    void gear(int g)override{calls.made(kSelect,kDial+8,u32(g)+8);}
    void speed(int v)override{main({203});calls.made(kSelect,kDial+8,0);calls.made(kNumberSet,kNumber+8,decimal(v));if(v<=99)calls.made(kSelect,kDial+8,6);if(v<=9)calls.made(kSelect,kDial+8,5);}
    void sign(idas3::Sign s)override{static const u32 n[]={0,9,4,182,184,185,183,20};picture(s==idas3::kRecordSign?kTimeSheet:kMain,n[s]);}
    void notice(idas3::Notice n)override{picture(kTimeSheet,n==idas3::kCourseRecord?21:n==idas3::kCarRecord?23:22);}
    void events()override{calls.made(kEventCall,kEvents);}
    void invitation()override{calls.made(kInvitationCall,kEvents);}
    void rival_view_frame()override{main({186});}
    void drivers(bool face)override{main({60});if(face)picture(kFace,0);main({61});}
    void names()override{if(time_attack)calls.made(kFirstName,widget(276));else{calls.made(kFirstName,widget(232));calls.made(kSecondName,widget(236));}}
    void advantage(bool front,bool face)override{main({98});if(face)main({99});main({front?58u:59u,10,96});}
    void gap(idas3::Side s,int tenths)override{
        const bool behind=s==idas3::Side::Behind;const u32 zero=behind?47:37;main({behind?25u:23u,behind?22u:21u,behind?24u:s==idas3::Side::Level?57u:26u});
        for(int unit=10000;unit>1;unit/=10)if(tenths>=unit||unit==10)main({zero+u32(tenths/unit%10)});
        main({zero+u32(tenths%10)});
    }
    void no_gap()override{main({25,22,24,24,24,24,24});}
    void time_attack_panels(bool personal)override{
        main({142,138,140});picture(kTimeSheet,15);picture(kTimeSheet,16);if(personal)picture(kTimeSheet,17);picture(kTimeSheet,18);if(personal)picture(kTimeSheet,19);main({58,139,141});
    }
    void label(Label l)override{picture(kTimeSheet,15+u32(l));}
    void move_invitation()override{moved=1;}
    void event(idas3::EventSign s)override{
        using E=idas3::EventSign;const u32 sheet=s==E::Streak?0:s==E::DriverLevelUp?2:1;calls.made(kSelect,kResultSheets+0x100*sheet+8,s==E::VersusLevelUp);
    }
    void streak(int wins,int points)override{for(int v:{wins,points})for(int n=0,most=v==wins?2:6;v>0&&n<most;++n,v/=10)calls.made(kDraw,kResultSheets+8,u32(v%10+1));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: display_race_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& now=overlay<idas3::RaceDisplay>(m,kData);auto& d=overlay<idas3::RaceDisplayObject>(m,kObject);auto& blink=overlay<s32>(m,kBlink);
    auto& events=overlay<idas3::RaceEvents>(m,kEvents+0x2c);auto& invitation=overlay<idas3::Invitation>(m,kEvents);
    t.regions={{kObject,288,"display"},{kData,168,"numbers"},{kBlink,4,"blinking"},{kEvents,56,"events"}};t.scratch.push_back({kShape,24,"shape"});t.prepare();
    CallLog calls{t.cpu};Screen screen{calls,invitation.place_to_be_set};
    calls.replace(kPicture,2);calls.replace(kPacked,2);calls.replace(kDashes,1);calls.replace({kFirstName,kSecondName,kEventCall,kInvitationCall},1);calls.replace({kSelect,kDraw,kNumberSet},2);
    calls.replace(kRotate,-1);t.cpu.watches.push_back({kRotate,[&](Cpu& c){calls.original.push_back({kRotate,c.fr[4]});}});
    for(u32 r:{0x0c1f6610u,0x0c1f65c0u,0x0c1f6ac0u,kScale,0x0c1458c0u,0x0c145900u,0x0c145ac0u,0x0c145a00u,kPlace,kModel,kNextShape,0x0c1fa9e0u,0x0c1d4be0u,0x0c1fcc60u,0x0c1d7120u})calls.replace(r,-1);
    // Every object gets the same table of routines. Its adjustment is 8, so that a routine called with the wrong object shows.
    for(u32 e:{40u,56u,16u,72u}){m.w16(kTable+e,8);m.w32(kTable+e+4,e==40?kSelect:e==56?kDraw:e==16?kNumberSet:kPlace);}
    for(u32 o:{kMain,kTimeSheet,kDial,kNumber,kResultSheets,kResultSheets+0x100,kResultSheets+0x200})m.w32(o,kTable);
    const auto objects=[&]{
        for(u32 o:{8u,12u,16u,20u,224u,228u,232u,236u,240u,244u,248u,256u,260u,264u,272u,276u})m.w32(kObject+o,Screen::widget(o));
        {auto& o=overlay<idas3::RaceDisplayObject>(m,kObject);o.number=kNumber;o.speed_and_gear=kDial;o.sheet=kMain;o.view=kView;o.events=kEvents;}
    };
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,10);const int mode=t.integer(0,3);const u32 flags=u32(t.rng());m.w32(kMode,u32(mode));m.w32(kFlags,flags);calls.allow(kInvitationCall,which==8);calls.allow(kEventCall,which==9);blink=t.chance(50)?t.integer(0,62):t.pick({0,49,50,60});
        if(which<8){
            const auto time=[&]{return t.chance(80)?t.integer(0,1500000):t.pick({0,1,5999,6000,3593999,3594000,3594001,5000000});};
            const auto difference=[&]{const int v=t.chance(80)?t.integer(0,30000):t.pick({0,0,0,1,3593999,3594000,3594001,4000000});return t.chance(50)?-v:v;};
            objects();now.time_limit=t.chance(50)?t.integer(0,60000):t.pick({5999,30000,35999,36000,59999,60000,593999,594000,600000,900000});
            now.gear=t.integer(-1,6);now.manual=t.integer(0,1);now.dial=t.integer(0,3);now.unknown_24=0;now.total_time=time();
            const int begun=t.integer(1,4);for(int k=0;k<4;++k)now.split[k]=k<begun?time():-1;const auto maybe=[&]{return t.chance(30)?0:time();};now.to_beat.course_record=maybe();now.to_beat.car_record=maybe();now.to_beat.personal_best=maybe();now.to_beat.has_card=t.pick({0,1,1,2});
            now.to_course_record=difference();now.to_personal_best=difference();now.no_section_yet=t.chance(20);now.no_personal_best=t.chance(30);
            now.speed_kmh=t.chance(50)?t.real(0,260):t.pick({0.0f,9.99f,10.0f,99.9f,100.0f});now.tachometer=t.real(0,12000);now.player_progress=t.real(0,1);now.rival_progress=t.chance(20)?-1.0f:t.real(0,1);
            now.gap=t.chance(60)?t.real(-1,1)*t.pick({0.5f,20.0f,300.0f,12000.0f}):t.pick({0.0f,0.1f,-0.1f,0.0999f,-0.0999f,9999.9f,-9999.9f,9999.95f,-9999.95f,10050.0f,-10050.0f,1.0f,-1.0f,10.0f,99.99f,100.0f,1000.0f});
            now.show=t.chance(5)?0xffffffffu:0x7fffffffu;for(int k=0;k<4;++k)if(t.chance(60))now.show&=~(1u<<t.integer(0,30));if(t.chance(60))now.show&=~idas3::kShowSigns;
            if(t.chance(50))now.show&=u32(t.rng());m.w32(kData+108,0);
            for(auto& s:d.section_shown)s=t.pick({-1,-1,1});d.small=t.chance(40)?t.pick({1,1,1,2}):0;d.updates=t.chance(70)?t.integer(0,240):t.pick({40,41});d.checkpoint_passed=t.chance(50);
            screen.small=d.small!=0;screen.time_attack=which>=4;const bool retired=flags&0x200;
            if(which==0){if(!t.compare("display",i,[&]{auto& r=t.cpu.r;r[4]=kObject;r[5]=kData;t.cpu.call(0x0c0c96a0,kStack);return 0u;},[&]{idas3::draw_race_display(now,d,mode,screen);return 0u;}))return 1;}
            else if(which<4){
                d.face=kFace;if(!t.compare("race with a rival",i,[&]{auto& r=t.cpu.r;r[4]=kObject;r[5]=kData;t.cpu.call(0x0c0cae20,kStack);return 0u;},[&]{idas3::draw_race_with_rival(now,d,mode,blink,screen);return 0u;}))return 1;
            }else{
                d.time_sheet=kTimeSheet;if(!t.compare("time attack",i,[&]{auto& r=t.cpu.r;r[4]=kObject;r[5]=kData;t.cpu.call(0x0c0ceb20,kStack);return 0u;},[&]{idas3::draw_time_attack(now,d,mode,retired,screen);return 0u;}))return 1;
            }
        }else if(which==8){
            invitation={t.integer(0,5),t.integer(0,9),0,t.integer(0,1),{kResultSheets,kResultSheets+0x100,kResultSheets+0x200},t.integer(0,15),t.real(-6,6),t.real(-3,3),0};const bool open=t.chance(50);m.w32(0x0c320038,open?0x400:0);
            idas3::Banner drawn{};bool shown=false;t.cpu.watches.push_back({kDraw,[&](Cpu& c){shown=true;drawn={true,m.rf(c.r[6]),m.rf(c.r[6]+4)};}});
            idas3::Banner b{};if(!t.compare("invitation",i,[&]{t.cpu.r[4]=kEvents;t.cpu.call(0x0c16bf40,kStack);return 0u;},[&]{b=idas3::draw_invitation(invitation,open,mode);if(b.shown)calls.made(kDraw,kResultSheets+8,2);return 0u;}))return 1;
            t.cpu.watches.pop_back();if(shown!=b.shown||(shown&&(as_bits(drawn.x)!=as_bits(b.x)||as_bits(drawn.y)!=as_bits(b.y)))){std::printf("DIFFERENT PLACE in invitation %llu: %g %g, readable %g %g\n",(unsigned long long)i,drawn.x,drawn.y,b.x,b.y);return 1;}
        }else if(which==9){
            invitation={1,0,0,0,{kResultSheets,kResultSheets+0x100,kResultSheets+0x200},0,0,0,0};events={t.pick({0,0,1,180,181,300}),t.integer(0,1),t.integer(0,1)};const int limit=t.integer(0,7),wins=t.integer(0,31);
            const u32 result=flags;m.w32(kStreak,u32(wins));t.cpu.stubs.push_back({0x0c04fcc0,0});static const s32 limits[8]={0,1,3,5,10,20,30,99999999};t.cpu.stubs.push_back({0x0c050160,u32(limits[limit])});
            if(!t.compare("events",i,[&]{t.cpu.r[4]=kEvents;t.cpu.call(0x0c16c080,kStack);return 0u;},[&]{idas3::draw_events(events,mode,result,wins,limits[limit],screen);return 0u;}))return 1;
            t.cpu.stubs.pop_back();t.cpu.stubs.pop_back();
        }
        else{                                               // the start signal: one picture made of one shape, whose colour and size are noted
            const auto fader=[&]{const float p=t.pick({3.0f,60.0f});return idas3::Fader{1-p,1/(p+1),t.real(0,3),t.real(-1,4),0};};
            d.left={2.65f,-7.5f,5.85f,0.25f,t.real(0,3),t.real(-1,4),t.real(0,3),t.real(-1,4),{0,0}};d.right=fader();d.zoom=fader();d.updates=t.chance(30)?t.pick({0,1,5,6,7,8,58,59,60,119,120,179,180,209,210}):t.integer(0,239);
            objects();m.w32(kMain+16,kFace);for(u32 k=0;k<4;++k)m.w32(kFace+4*k,kFace+0x100+k);const int number=t.integer(-1,5);int shapes=0;u32 picture=0,size=0,colour=0;
            t.cpu.watches.push_back({kModel,[&](Cpu& c){picture=c.r[4]-kFace-0x100;}});t.cpu.watches.push_back({kScale,[&](Cpu& c){size=c.fr[4];}});
            t.cpu.watches.push_back({kNextShape,[&](Cpu& c){m.w32(c.r[5],shapes++?0x80000000:1);calls.returns(kNextShape,kShape);}});m.w32(0x0c9b0000,0);m.w32(kView+152,0x2000);
            idas3::StartSignal s{};if(!t.compare("start signal",i,[&]{t.cpu.r[4]=kObject;t.cpu.r[5]=u32(number);t.cpu.call(0x0c0c8a80,kStack);colour=m.r32(kShape+12);return 0u;},[&]{s=idas3::update_start_signal(d,number);return 0u;}))return 1;
            for(int k=0;k<3;++k)t.cpu.watches.pop_back();
            if(picture!=u32(s.picture)||size!=as_bits(s.size)||colour!=(u32(s.opacity)<<24|0xffffff)){std::printf("DIFFERENT SIGNAL %llu: %u %g %08X, readable %d %g %d\n",(unsigned long long)i,picture,as_float(size),colour,s.picture,s.size,s.opacity);return 1;}
        }
        if(!calls.same("the display",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of the race display",(unsigned long long)cases);t.report(0x0c0c8a80,0x0c0cf800,summary,start);
}
