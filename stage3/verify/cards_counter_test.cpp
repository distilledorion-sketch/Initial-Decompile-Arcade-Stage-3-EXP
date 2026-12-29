// needs: cards/counter.cpp
// Compares the screens of the card counter with cards/counter.cpp.
//   cards_counter_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/counter.h"
using namespace verify;
using idas3::ReplaceKind;
namespace {
constexpr u32 kScreen=0x0d023000,kObject=0x0d024000,kTable=0x0d024400,kFields=kScreen+444,kNext=kScreen+64,
    kFlags=0x0c31ce38,kClock=0x0c31ce34,kNumber=0x0c31ce24,kOptions=0x0c31ce3c,kRenewal=0x0c31ce44,kCars=0x0c31ce28,kPlayer=0x0c31c99c,kEvent=0x0c2eff1c,kPressed=0x0c92ed00,kHeld=0x0c92ece0,kLever=0x0c92ed40,kEmpty=0x0c2fad4c,kFailedStep=0x0c2fae80,kDevice=0x0c2f9b94,
    kFree=0x0c156b00,kPay=0x0c202b60,kAskPrice=0x0c202b20,kMissing=0x0c156c40,kSound=0x0c141f80,kRandom=0x0c1f9e60,kReader=0x0c0b0ae0,kSave=0x0c0b1700,kReplace=0x0c0b1820,kReplaceOld=0x0c0b1da0,kRenew=0x0c0b1c20,kGiveBack=0x0c0b15c0,kWithout=0x0c0b2600,
    kMessage=0x0c0aefa0,kProblem=0x0c0aef80,kForget=0x0c0af860,kStartOver=0x0c0b0b20,kGoTo=0x0c0b0c00,kLook=0x0c149a00,kForgetPlayer=0x0c133880,kCarAt=0x0c133aa0,kChooseCar=0x0c133a60,kPedal=0x0c0d4300,kWheel=0x0c09bc40,kAnswer=0x0c0af820,kTakeNew=0x0c0af900,kIdle=0x0c0b09c0,kMenus=0x0c11b900,kText=0x0c0b0a80,kRest=0x0c0ff000,kOpenShutter=0x0c0af9a0,kClean=0x0c149940,kDesk=0x0c2fae64,kState=0x0c4019a0,kPort=0x0c2fad10,kStatus=0x0c2fa3c8;
struct Desk final:idas3::Counter,idas3::SettingWheel,idas3::CardBox,idas3::CleaningReader{
    CallLog& calls;bool free=false,paid=false,reader=false,done=false,wrong=false,taken=false,idle=false;int missing=0,number=0,trouble=0,wheel=0,status=0;explicit Desk(CallLog& c):calls(c){}
    bool free_play()override{return free;}
    void ask_price()override{calls.made(kAskPrice,0,2);}
    bool pay()override{calls.made(kPay,0,2);return paid;}
    int coins_missing()override{return missing;}
    void sound(int w,int channel)override{calls.made(kSound,w,channel);}
    int random()override{return number;}
    bool has_reader()override{return reader;}
    bool first_save()override{calls.made(kSave);return done;}
    bool replace_card()override{calls.made(kReplace);return done;}
    bool replace_old_version()override{calls.made(kReplaceOld);return done;}
    bool renew_in_place()override{calls.made(kRenew);return done;}
    bool give_card_back(bool report)override{calls.made(kGiveBack,report);return done;}
    bool go_on_without_card()override{calls.made(kWithout,0);return done;}
    bool message()override{return wrong;}
    idas3::Problem problem()override{return idas3::Problem(trouble);}
    void forget_fault()override{calls.made(kForget);}
    void start_over()override{calls.made(kStartOver);}
    void go_to_step(int step)override{calls.made(kGoTo,step);}
    void look()override{calls.made(kLook,kDevice);}
    void forget_player()override{calls.made(kForgetPlayer);}
    int car_of_maker(int maker,int n)override{calls.made(kCarAt,maker,n);return maker*3+n;}
    void choose_car(int maker,int n)override{calls.made(kChooseCar,maker,n);}
    int value(int line)override{calls.made(kWheel,kObject+0x20*u32(line));return wheel;}
    int answer()override{return status;}
    bool take_new_card()override{return taken;}
    bool reader_is_empty()override{return idle;}
    idas3::Shutter shutter_state{};bool slot_waits=false;
    idas3::Shutter shutter()override{return shutter_state;}
    void open_shutter()override{calls.made(kOpenShutter);}
    bool waiting_for_card()override{return slot_waits;}
    void clean()override{calls.made(kClean,kDevice);}
    bool empty()override{return idle;}
    void run_menus()override{calls.made(kMenus,kScreen);}
    void show(idas3::BoxStep s)override{calls.made(kText,s==idas3::BoxStep::Empty?0x0c26718c:0x0c26719c);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_counter_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):30000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kNext,4,"next menu"},{kFields,84,"screen"},{kScreen+528,16,"screen"},{kScreen+1452,112,"settings"},{kFlags,4,"flags"},{kClock,4,"clock"},{kNumber,4,"player number"},{kOptions,8,"options"},{kScreen+140,4,"box"},{kDesk,64,"card desk"},{kState,4,"cleaning"},{0x0d025000,52,"wheel"},{0x0d025040,4,"slide"}};
    t.scratch={{kObject,0x100,"object"},{kScreen+448,4,"counter"}};t.prepare();CallLog calls{t.cpu};auto& cpu=t.cpu;Desk desk{calls};
    calls.replace({kAskPrice,kPay,kSound,kCarAt,kChooseCar},2);calls.replace({kGiveBack,kWithout,kGoTo,kLook,kWheel,kMenus,kText},1);calls.replace(kOpenShutter,0);calls.replace(kClean,1);calls.replace({kSave,kReplace,kReplaceOld,kRenew,kForget,kStartOver,kForgetPlayer},0);
    calls.replace({kFree,kMissing,kRandom,kReader,kMessage,kProblem,kPedal,kAnswer,kTakeNew,kIdle,kRest,0x0c055d60,0x0c1fa9e0,0x0c0d4340,0x0c1f6ad0,0x0c0c5200,0x0c05a8e0,0x0c1d7120,0x0c1f65c0,0x0c1f6610,0x0c1f68a0},-1);
    cpu.watches.push_back({kCarAt,[&](Cpu& c){calls.returns(kCarAt,c.r[4]*3+c.r[5]);}});bool pedal=false,brake=false;cpu.watches.push_back({kPedal,[&](Cpu& c){calls.returns(kPedal,c.r[5]==1?pedal:brake);}});
    for(u32 at=0;at<96;at+=8){m.w32(kTable+at,0);m.w32(kTable+at+4,kRest);}{auto& front=overlay<idas3::MenuScreenInMemory>(m,kScreen);front.common_methods=kTable;front.done_menu=0x600;front.other_menu=0x700;}
    auto& next=overlay<u32>(m,kNext);auto& clock=overlay<s32>(m,kClock);idas3::CounterWork work{next,clock,overlay<u32>(m,kFlags),desk};
    const auto run=[&](u32 routine){return [&,routine]{cpu.r[4]=kScreen;return cpu.call(routine,kStack)*0;};};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const auto fresh=[&]{overlay<idas3::MenuScreenInMemory>(m,kScreen);                               // a new situation: buttons, coins, and what the machine answers
            for(u32 at=0;at<84;at+=4)m.w32(kFields+at,u32(t.integer(0,1)));next=0;m.w32(kFlags,t.rng());clock=t.pick({0,1,1,2,300,2000});m.w32(kEvent,u32(t.pick({0,0,0,1,2,3})));
            pedal=t.chance(12);brake=t.chance(12);const u32 pressed=u32(t.rng()&0x6f)|(t.chance(12)?0x80u:0u)|(t.chance(20)?0x10u:0u),held=u32(t.pick({0,0x90,0x90,0xff,0x80,0x10})),lever=u32(t.pick({0,0,0,0x10,0x20,0x30}));m.w8(kPressed,pressed);m.w8(kHeld,held);m.w8(kLever,lever);
            desk.free=t.chance(50);desk.paid=t.chance(30);desk.reader=t.chance(70);desk.done=t.chance(25);desk.wrong=t.chance(40);desk.missing=t.integer(0,4);desk.number=t.integer(0,32767);desk.trouble=t.integer(0,13);desk.wheel=t.integer(0,4);desk.status=t.pick({0,0,1,2,3,3});desk.taken=t.chance(50);desk.idle=t.chance(50);
            for(const auto& [routine,value]:{std::pair<u32,u32>{kFree,desk.free},{kPay,desk.paid},{kReader,desk.reader},{kMessage,desk.wrong},{kMissing,u32(desk.missing)},{kRandom,u32(desk.number)},{kProblem,u32(desk.trouble)},{kWheel,u32(desk.wheel)},{kAnswer,u32(desk.status)},{kTakeNew,desk.taken},{kIdle,desk.idle}})calls.returns(routine,value);
            for(u32 r:{kSave,kReplace,kReplaceOld,kRenew,kGiveBack,kWithout})calls.returns(r,desk.done);
            return idas3::CounterInput{(pressed&0x80)!=0,(pressed&0x10)!=0,(held&0x90)==0x90,pedal,brake,lever&0x20?-1:lever&0x10?1:0,s32(m.r32(kEvent))};
        };
        // buying a card
        auto in=fresh();auto& buy=overlay<idas3::BuyScreenInMemory>(m,kScreen).buy;buy.step=idas3::BuyStep(t.integer(0,7));buy.fade=t.pick({0,0,1,14,15,16});buy.updates=t.pick({0,1,119,120,121,122});buy.leaving=t.pick({0,3,4,5});buy.bought=0;buy.sold_out=t.chance(20);buy.pictures[0]=buy.pictures[1]=kObject;
        if(!t.compare("buying",i,run(0x0c102b80),[&]{idas3::update_buy_screen(buy,work,overlay<s32>(m,kNumber),in);return 0u;})||!calls.same("buying",i))return 1;
        // replacing one
        for(const ReplaceKind kind:{ReplaceKind::UsedUp,ReplaceKind::OldVersion}){
            in=fresh();auto& s=overlay<idas3::ReplaceScreenInMemory>(m,kScreen).replace;s.step=idas3::ReplaceStep(t.integer(0,11));s.fade=t.pick({0,0,1,14,15,16});s.updates=t.pick({0,3,4,29,30,31,119,120,121,160,161,799,800,801});if(s.step==idas3::ReplaceStep::Question)s.bought=0;s.failed_step=t.pick({0,3,8,14,5});
            const bool empty=t.chance(30);m.w8(kEmpty,empty);m.w32(kFailedStep,u32(t.pick({0,3,8,14,5,-1})));const int maker=t.integer(0,6);m.w32(kPlayer+40,u32(maker));m.w32(kPlayer+16,u32(maker*3+t.integer(0,8)));m.w32(kCars,u32(t.integer(0,7)));
            idas3::ReplaceWork w{work,0x600,0x700,empty,overlay<s32>(m,kFailedStep),maker,s32(m.r32(kPlayer+16)),overlay<s32>(m,kCars)};
            if(!t.compare("replacing",i,run(kind==ReplaceKind::UsedUp?0x0c104e40:0x0c107a60),[&]{idas3::update_replace_screen(kind,s,w,in);return 0u;})||!calls.same("replacing",i))return 1;
        }
        // what is on the card: a new one, a renewed one, and an old one with its settings
        for(int kind=0;kind<3;++kind){
            in=fresh();const auto word=[&](u32 at)->s32&{return overlay<s32>(m,kScreen+at);};auto& page=overlay<idas3::CheckScreenInMemory>(m,kFields);auto& wheels=overlay<idas3::SettingsInMemory>(m,kScreen+1432);
            page.step=t.integer(0,3);page.fade=t.pick({0,0,1,14,15,16});page.page=t.pick({0,3,6,7,7,7});page.editing=t.integer(0,2);bool may_leave=t.chance(80);page.may_leave=may_leave;
            idas3::RenewedCheck renewed{t.pick({0,0,1,2,8}),t.pick({0,59,60,61,149,150,151})};word(532)=renewed.step;word(536)=renewed.updates;const int renewal=t.integer(0,2),failed=t.pick({0,0,3,5});m.w8(kRenewal,u32(renewal));m.w32(kFailedStep,u32(failed));
            for(u32 k=0;k<5;++k){wheels.wheels[k]=kObject+0x20*k;wheels.kept[k]=t.integer(0,4);wheels.draft[k]=t.integer(0,4);}wheels.shown=t.integer(0,4);wheels.editing=t.integer(0,2);wheels.line=t.integer(0,4);for(u32 k=0;k<8;k+=4)m.w32(kOptions+k,t.rng());
            if(!t.compare("checking",i,run(kind==0?0x0c10e760:kind==1?0x0c10ecc0:0x0c10c6c0),[&]{
                const bool confirm=in.accelerator||in.start;page.confirm=confirm;page.next_page=in.view?0x10:0;
                if(kind==1){idas3::update_renewed_check(renewed,may_leave,renewal,failed,in,desk);word(532)=renewed.step;word(536)=renewed.updates;page.may_leave=may_leave;}
                idas3::CheckScreen s{page.step,page.fading,page.fade,page.page,page.editing,may_leave};
                if(kind==2){
                    idas3::SettingsPage p{wheels.shown,idas3::Editing(wheels.editing),wheels.line,{},{}};for(u32 k=0;k<5;++k){p.kept[k]=wheels.kept[k];p.draft[k]=wheels.draft[k];}
                    idas3::update_settings_page(p,s.page,in,*reinterpret_cast<std::uint8_t(*)[7]>(m.at(kOptions,4)),desk,desk);
                    wheels.shown=p.shown;wheels.editing=int(p.editing);wheels.line=p.line;for(u32 k=0;k<5;++k){wheels.kept[k]=p.kept[k];wheels.draft[k]=p.draft[k];}++page.updates;s.editing=page.editing=int(p.editing);
                }
                if(((s.page==idas3::kSettingsPage&&s.editing)||!may_leave))page.confirm=0;       // the original clears its note of the button
                if(idas3::update_check_screen(s,clock,confirm,in.view,idas3::kScreenFade,desk))next=idas3::kSelectionDone;
                page.step=s.step;page.fading=s.fading;page.fade=s.fade;page.page=s.page;return 0u;
            })||!calls.same("checking",i))return 1;
        }
        {   // the wheel itself
            const u32 kWheelAt=0x0d025000;auto& w=overlay<idas3::WheelValueInMemory>(m,kWheelAt);auto& slide=overlay<float>(m,kWheelAt+64);
            w.values=t.integer(1,9);w.lowest=t.integer(0,2);w.highest=w.lowest+t.integer(0,8);w.value=t.integer(w.lowest,w.highest);w.dead_zone=t.pick({0.2f,0.0f,0.5f});w.slowest=t.pick({0.06f,0.3f,0.5f});w.fastest=t.pick({0.4f,0.4f,0.05f});
            w.per_turn=t.pick({0.2f,1.0f,3.0f});w.slowing=t.pick({0.00162f,0.01f,0.2f});w.speed=t.real(-0.5f,0.1f);w.moves=t.pick({0,0,1,1,2});w.goes_round=u8(t.integer(0,1));slide=t.real(-0.1f,1);
            for(int n=0;n<6;++n){
                const float wheel=t.pick({0.0f,0.1f,-0.1f,t.real(-1,1),t.real(-1,1)});calls.allow(kWheel,true);overlay<idas3::WheelValueInMemory>(m,kWheelAt);
                const bool same=t.compare("wheel",i,[&]{cpu.r[4]=kWheelAt;cpu.r[5]=kWheelAt+64;cpu.fr[4]=as_bits(wheel);return cpu.call(kWheel,kStack);},[&]{return u32(idas3::turn_wheel_value(w,slide,wheel));});
                calls.allow(kWheel,false);calls.original.clear();if(!same)return 1;
            }
        }
        // left over
        in=fresh();auto& save=overlay<idas3::SaveScreen>(m,kFields);save.step=t.integer(0,5);save.fade=t.pick({0,0,1,14,15,16});save.out_of_time=0;next=u32(t.pick({0,2}));
        if(!t.compare("saving",i,run(0x0c132f40),[&]{idas3::update_save_screen(save,work,0x600,in);return 0u;})||!calls.same("saving",i))return 1;
        fresh();auto& box=overlay<idas3::BoxStep>(m,kScreen+140);box=idas3::BoxStep(t.integer(0,8));const bool empty=t.chance(40);m.w8(kEmpty,empty);
        if(!t.compare("card box",i,run(0x0c123200),[&]{idas3::update_card_box(box,empty,desk,desk);return 0u;})||!calls.same("card box",i))return 1;
        // cleaning the reader
        fresh();auto& card_desk=overlay<idas3::CardDesk>(m,kDesk);card_desk.step=t.pick({0,0,1,2,2,4,4,5,5,19,20});card_desk.display=t.integer(0,9);desk.shutter_state=idas3::Shutter(t.integer(0,3));desk.slot_waits=t.chance(50);
        m.w32(kPort+48,u32(desk.shutter_state));m.w32(kPort+44,desk.slot_waits?3:u32(t.integer(0,2)));m.w32(kStatus,u32(desk.status));
        if(!t.compare("cleaning",i,[&]{return cpu.call(0x0c0b2a00,kStack);},[&]{return u32(idas3::clean_reader(card_desk,overlay<s32>(m,kState),desk));})||!calls.same("cleaning",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    for(const auto& c:calls.seen)std::printf("%08X %llu  ",c.first,(unsigned long long)c.second);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of every screen at the card counter",(unsigned long long)cases);t.report(0x0c104e40,0x0c105400,summary,start);
}
