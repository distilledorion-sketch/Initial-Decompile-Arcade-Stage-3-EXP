// needs: cards/session.cpp cards/printing.cpp cards/card.cpp cards/course_times.cpp
// Compares what the machine does with a card, step by step, the messages, and what is printed on the card with cards/.
//   cards_session_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cards/printing.h"
using namespace verify;
namespace {
constexpr u32 kDesk=0x0c2fae64,kPlayer=0x0c31c99c,kBusy=0x0c2fa3c8,kReader=0x0c2fad10,kDevice=0x0c2f9b94,kCard=0x0c4015b0,kStripe=0x0c40180c,kCopy=0x0c401674,kScreen=0x0d010000,kTable=0x0d011000,kReturnScreen=0x0d012000,kNotice=0x0c2faea8;
constexpr u32 kUpdate=0x0c0af820,kEmpty=0x0c0b09c0,kForget=0x0c0af860,kLook=0x0c149a00,kCancel=0x0c149860,kResetShutter=0x0c1481a0,kOpen=0x0c0af9a0,kClose=0x0c0afa20,kTakeIn=0x0c0afaa0,kRead=0x0c0aff20,
    kWrite=0x0c0aff80,kEject=0x0c0af960,kNew=0x0c0af900,kCross=0x0c0b0580,kFront=0x0c0b02a0,kCourses=0x0c0b0620,kStars=0x0c0b0780,kPack=0x0c0afb00,kScramble=0x0c0afc60,kPrepare=0x0c0aeaa0,kPrint=0x0c149ac0,kDraw=0x0c13d380,
    kSend=0x0c149bc0,kTotal=0x0c18a940,kAnswers=0x0c14a6c0,kMessage=0x0c0c6a00,kScreenDraw=0x0c123450,kHasReader=0x0c0b0ae0,kStartOver=0x0c0b0b20,kDrawMessage=0x0c0af3e0,kDrawPlayer=0x0c112e60,kAlarm=0x0c141f40,kRestore=0x0c133880,kKeep=0x0c133840,kSound=0x0c141f80,kFullTime=0x0c192780,kInsert=0x0d013000,kText=0x0c1faae0;
constexpr u32 kLoad[4]={0,0x0c0afd00,0x0c0afdc0,0x0c0afe80},kUse[4]={0,0x0c0afb80,0x0c0afb20,0x0c0afb60};
struct Desk final:idas3::CardReader,idas3::CardData{
    Memory& m;CallLog& calls;bool load_result[4]{},read_result=false,star_result=false,is_empty=false;std::string printed;
    Desk(Memory& a,CallLog& c):m(a),calls(c){}
    void update()override{calls.made(kUpdate);}
    bool busy()override{return m.r32(kBusy)!=0;}
    idas3::CardPlace card()override{return idas3::CardPlace(m.r32(kReader+36));}
    idas3::Shutter shutter()override{return idas3::Shutter(m.r32(kReader+48));}
    bool failed()override{return m.r32(0x0c40199c)==3;}
    bool waiting_for_card()override{return m.r32(kReader+44)==3;}
    bool empty()override{calls.made(kEmpty);return is_empty;}
    void forget_fault()override{calls.made(kForget);}
    void look()override{calls.made(kLook,kDevice);}
    void cancel()override{calls.made(kCancel,kDevice);}
    void reset_shutter()override{calls.made(kResetShutter,kDevice);}
    void open_shutter()override{calls.made(kOpen);}
    void close_shutter()override{calls.made(kClose);}
    void take_in()override{calls.made(kTakeIn);}
    bool read()override{calls.made(kRead);return read_result;}
    void write()override{calls.made(kWrite);}
    void eject()override{calls.made(kEject);}
    void new_card()override{calls.made(kNew);}
    void cross_out()override{calls.made(kCross);}
    void print_front()override{calls.made(kFront);}
    void print_courses()override{calls.made(kCourses);}
    bool print_stars()override{calls.made(kStars);return true;}
    bool load(int v)override{calls.made(kLoad[v]);return load_result[v];}
    void use(int v)override{calls.made(kUse[v]);}
    void pack()override{calls.made(kPack);}
    void scramble()override{calls.made(kScramble);}
    void remember()override{std::memcpy(m.at(kCopy,1),m.at(kStripe,1),207);}
    bool unchanged()override{return !std::memcmp(m.at(kCopy,1),m.at(kStripe,1),207);}
    bool prepare_star()override{calls.made(kPrepare);return star_result;}
    bool ready(){const u32 p=m.r32(kReader+36);return !m.r32(kReader+40)&&!m.r32(kReader+44)&&(p==1||p==3);}
    void print(const std::string& s){printed=s;calls.made(kPrint,kDevice);}
    void draw(int slot,idas3::StarChoice c){constexpr u32 first[4]={0x0c2559d0,0x0c257410,0x0c259710,0x0c259fd0};calls.made(kDraw,picture(slot),first[int(c.picture)]+0x8c0*u32(c.which));}

    void send(int slot){calls.made(kSend,kDevice,picture(slot),m.r32(0x0c24bc30+4*u32(slot))+1);}
    u32 picture(int slot){return 0x0c401010+72*m.r32(0x0c24bc30+4*u32(slot));}
};
struct Help final:idas3::ReturnHelp{
    CallLog& calls;bool reader=false;explicit Help(CallLog& c):calls(c){}
    bool has_reader()override{calls.made(kHasReader);return reader;}void start_over()override{calls.made(kStartOver);}void draw_message()override{calls.made(kDrawMessage);}
    void draw(int n)override{calls.made(kScreenDraw+4,kTable+0x100,n);}void draw_background()override{calls.made(kDrawPlayer);}void alarm()override{calls.made(kAlarm,2,1);}
};
struct Insert final:idas3::InsertHelp{
    Memory& m;CallLog& calls;Desk& desk;bool reader=false;Insert(Memory& a,CallLog& c,Desk& d):m(a),calls(c),desk(d){}
    bool has_reader()override{calls.made(kHasReader);return reader;}bool card_in_place()override{return desk.ready();}void start_over()override{calls.made(kStartOver);}
    void restore_player()override{calls.made(kRestore);}void keep_player()override{calls.made(kKeep);}void refuse_sound()override{calls.made(kSound,7,1);}
    void show_reading(bool on)override{m.w32(kTable+0x200+28,on);}int full_menu_time()override{return 2479;}void draw(bool error)override{if(error)calls.made(kText);calls.made(kScreenDraw,kInsert+96);}
};
struct Printer final:idas3::CardPrinter{      // CardData also has a load(), so the printer is a class of its own
    Desk& d;explicit Printer(Desk& a):d(a){}
    bool busy()override{return d.busy();}bool ready()override{return d.ready();}void print(const std::string& s)override{d.print(s);}
    void draw(int slot,idas3::StarChoice c)override{d.draw(slot,c);}void load(int slot)override{d.send(slot);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cards_session_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kDesk,64,"desk"},{kPlayer,1228,"player"},{kCopy,208,"copy of the stripe"},{kReturnScreen,284,"return screen"},{kInsert,1740,"insert screen"},{kTable+0x200,32,"picture"},{0x0c4019a0,4,"problem"},{0x0c2faeac,4,"message shown"}};t.scratch={};t.prepare();
    CallLog calls{t.cpu};Desk desk(m,calls);Printer printer(desk);std::string printed;
    calls.replace({kUpdate,kEmpty,kForget,kOpen,kClose,kTakeIn,kRead,kWrite,kEject,kNew,kPack,kScramble,kPrepare},0);calls.replace({kLook,kCancel,kResetShutter},1);
    for(int v=1;v<4;++v){calls.replace(kLoad[v],0);calls.replace(kUse[v],0);}
    calls.replace(kDraw,2);calls.replace(kSend,3);calls.replace(kTotal,-1);calls.replace(kAnswers,-1);calls.replace(kMessage,3);calls.replace(kPrint,1,1);
    calls.replace({0x0c1faae0,0x0c0d4300,0x0c1fa9e0},-1);calls.replace(kFullTime,-1,2479);calls.replace(kScreenDraw,1);calls.replace({kRestore,kKeep},0);calls.replace(kSound,2);Insert insert(m,calls,desk);
    t.cpu.watches.push_back({kPrint,[&](Cpu& c){printed.assign(reinterpret_cast<const char*>(m.at(c.r[5],1)));if(printed.size()!=c.r[6]||c.r[7]!=0)printed="?";}});
    calls.replace({kHasReader,kStartOver,kDrawMessage,kDrawPlayer},0);calls.replace({kAlarm,kScreenDraw+4},2);Help help(calls);
    t.cpu.watches.push_back({kText,[&](Cpu& c){if(c.r[4]==0x0c264788)calls.original.push_back({kText});}});      // "Card Error!"; the others are debug output
    const u32 outer[5]={kCross,kFront,kCourses,kStars,kPrepare};for(int k=0;k<4;++k)calls.replace(outer[k],0);
    auto& d=overlay<idas3::CardDesk>(m,kDesk);auto& p=overlay<idas3::PlayerData>(m,kPlayer);auto& card=overlay<idas3::Card>(m,kCard);idas3::CardJob job{d,desk,desk,p};
    const auto noise=[&](u32 at,u32 bytes){for(u32 i=0;i<bytes;++i)m.w8(at+i,u8(t.rng()));};
    std::vector<std::vector<const char*>> lists;const auto texts=[&](u32 at,int n){std::vector<const char*> v;for(int i=0;i<n;++i)v.push_back(reinterpret_cast<const char*>(m.at(m.r32(at+4*u32(i)),1)));lists.push_back(v);return lists.back().data();};
    lists.reserve(8);const idas3::CardTexts words{texts(0x0c25ec6c,221),texts(0x0c25fdec,10),reinterpret_cast<const char*>(m.at(m.r32(0x0c25fdcc),1)),texts(0x0c25fd18,7),texts(0x0c25fa38,35),texts(0x0c25fd80,9),texts(0x0c25fddc,2)};
    using namespace idas3;
    struct Procedure{const char* name;u32 address;int argument;std::function<bool()> run;};int argument=0;
    const std::vector<Procedure> procedures={{"take card",0x0c0b1220,0,[&]{return take_card(job);}},{"read card",0x0c0b1380,0,[&]{return read_card_data(job);}},{"give back",0x0c0b15c0,2,[&]{return give_card_back(job,argument==1);}},
        {"no card",0x0c0b2600,1,[&]{return go_on_without_card(job,argument!=0);}},{"first save",0x0c0b1700,0,[&]{return first_save(job);}},{"replace",0x0c0b1820,0,[&]{return replace_card(job);}},{"replace old",0x0c0b1da0,0,[&]{return replace_old_version(job);}},
        {"in place",0x0c0b1c20,0,[&]{return renew_in_place(job);}},{"finish",0x0c0b2160,1,[&]{return finish_game(job,argument!=0);}},{"finish unsaved",0x0c0b2720,0,[&]{return finish_without_saving(job);}}};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        noise(kDesk,64);noise(kPlayer,1228);d.step=t.integer(0,20);d.waited=t.pick({0,119,120,121,122,179,180,181,182,t.integer(0,300)});d.star_slot=u8(t.integer(0,3));d.single_star=t.pick({0,0,1});p.more_stars=t.pick({0,1,1});p.stars_printed=t.integer(0,30);d.stars_at_once=t.pick({1,2,4});
        m.w32(kBusy,t.pick({0,0,0,1,2}));for(u32 k=36;k<=44;k+=4)m.w32(kReader+k,u32(t.chance(70)&&k>36?0:t.integer(0,4)));m.w32(kReader+48,u32(t.integer(0,3)));m.w32(0x0c40199c,u32(t.pick({3,3,m.r32(kBusy)?1:0})));
        for(int v=1;v<4;++v){desk.load_result[v]=t.chance(35);calls.returns(kLoad[v],desk.load_result[v]);}desk.read_result=t.chance(70);desk.star_result=t.chance(70);desk.is_empty=t.chance(40);calls.returns(kRead,desk.read_result);calls.returns(kPrepare,desk.star_result);calls.returns(kEmpty,desk.is_empty);calls.returns(kStars,1);
        noise(kStripe,207);std::memcpy(m.at(kCopy,1),m.at(kStripe,1),207);if(t.chance(40))m.w8(kCopy+u32(t.integer(0,206)),t.rng()&255);
        const auto& what=procedures[u32(t.integer(0,int(procedures.size())-1))];argument=what.argument==0?0:t.integer(0,what.argument);
        if(!t.compare(what.name,i,[&]{t.cpu.r[4]=u32(argument);return t.cpu.call(what.address,kStack);},[&]{return u32(what.run());})||!calls.same(what.name,i))return 1;

        {               // the screen that returns the card
            auto& s=overlay<ReturnScreen>(m,kReturnScreen);noise(kReturnScreen,284);s.done=0;s.retries=t.integer(0,6);s.since_failure=t.pick({0,59,60,61,t.integer(0,80)});s.waiting_for_player=t.pick({0,299,300,319,339,340,t.integer(0,400)});s.prompt=t.integer(0,1);m.w32(kReturnScreen+8,kTable+0x100);m.w32(kTable+0x100,kTable+0x120);m.w16(kTable+0x120+40,0);m.w32(kTable+0x120+44,kScreenDraw+4);
            d.step=t.integer(0,20);d.failed_step=t.integer(0,20);if(t.chance(70))p.flags|=t.pick({1,2,3});else p.flags&=~3u;m.w32(0x0c4019a0,u32(t.pick({0,3,4,5,6,7,8,9,t.integer(0,14),-1})));m.w32(kBusy,t.pick({0,1}));
            const ReturnButtons b{t.chance(50),t.chance(10)};m.w8(0x0c92ece0,b.confirm?16u:t.chance(50)?0u:16u);m.w8(0x0c92ed00,b.confirm||m.r8(0x0c92ece0)==0?128u:0u);m.w8(0x0c92ed40,b.skip?2u:0xfdu);help.reader=t.chance(95);calls.returns(kHasReader,help.reader);
            if(!t.compare("return",i,[&]{t.cpu.r[4]=kReturnScreen;return t.cpu.call(0x0c047e80,kStack)*0;},[&]{return_card(s,job,overlay<Problem>(m,0x0c4019a0),b,help);return 0u;})||!calls.same("return",i))return 1;
        }
        {               // the screen that asks for the card
            auto& s=overlay<InsertScreen>(m,kInsert);noise(kInsert,1740);s.stage=InsertStage(t.pick({0,1,1,1,2,3,3,4,5}));s.fade=t.pick({0,1,14,15,16,t.integer(0,16)});s.updates=t.pick({179,180,181,t.integer(0,300)});s.no_card=t.chance(40);s.card_error=u8(t.chance(10));s.link_lost=u8(t.chance(15));s.reason=t.integer(0,3);s.card_is_in=t.pick({0,1,1,2});
            m.w32(kInsert+460,kTable+0x200);m.w32(kInsert+96+336,kTable);m.w16(kTable+48,0);m.w32(kTable+52,kScreenDraw);p.menu_time=t.pick({0,1,2,-5,900});p.unknown_0[0]=t.pick({0,3});p.renewal=u8(t.pick({0,0,1,2}));p.uses_left=t.integer(-1,3);if(t.chance(70))p.flags&=~kRetired;
            d.step=t.pick({0,1,2,3,4,6,6,7,14,15,19,19,19,t.integer(0,20)});m.w32(0x0c4019a0,u32(t.pick({0,0,3,4,5,6,7,8,9,10,-1})));m.w32(kBusy,t.pick({0,0,1}));m.w32(kReader+36,u32(t.integer(0,3)));m.w32(kReader+40,t.chance(70)?0:1);m.w32(kReader+44,t.pick({0,3,3}));insert.reader=t.chance(85);calls.returns(kHasReader,insert.reader);
            const InsertButtons b{t.chance(60),t.chance(60),t.chance(30),false};m.w8(0x0c92ece0,u8((b.view_held?16:0)|(b.start_held?128:0)));m.w8(0x0c92ed00,b.start_pressed?128u:0u);
            if(!t.compare("insert",i,[&]{t.cpu.r[4]=kInsert;return t.cpu.call(0x0c0fe660,kStack)*0;},[&]{insert_card(s,job,overlay<Problem>(m,0x0c4019a0),b,insert);return 0u;})||!calls.same("insert",i))return 1;
        }
        if(i%2==0){     // messages
            const u32 fault=u32(t.integer(0,13));m.w32(kReader+40,fault);const bool answers=t.chance(80),stock=t.chance(80),line=t.chance(30);calls.returns(kAnswers,answers);m.w8(0x0c2fad4c,stock?0:1);m.w32(0x0c2fa390+44,(t.rng()&~1u)|u32(line));m.w32(kBusy,u32(t.integer(0,3)));
            d.error=t.chance(50)?0:u32(t.integer(0,15));d.step=t.integer(0,20);m.w32(kNotice,t.chance(90)?kScreen:0);m.w8(kNotice+4,u8(t.chance(10)));
            if(!t.compare("message",i,[&]{return t.cpu.call(0x0c0af440,kStack)*0;},[&]{const auto r=card_message(d,{ReaderFault(fault),desk.failed(),answers,!stock,line,m.r32(kBusy)==3});
                if(r.problem!=Problem::None)m.w32(0x0c4019a0,u32(r.problem));
                if(r.message>=0&&m.r32(kNotice)&&!m.r8(kNotice+4)){calls.made(kMessage,kScreen,m.r32(0x0c2faeb4+4*u32(r.message)),1);m.w8(kNotice+4,1);}return 0u;})||!calls.same("message",i))return 1;
        }
        {               // printing
            const int which=t.integer(0,3);for(int k=0;k<3;++k)calls.allow(outer[1+k],true);calls.allow(kPrepare,true);m.w32(kReader+36,u32(t.chance(80)?t.pick({1,3}):t.integer(0,4)));if(t.chance(80))m.w32(kReader+40,0),m.w32(kReader+44,0);
            const int met=t.integer(0,2);for(auto& r:p.rivals)r=u8(met==0?0x10:t.chance(met==1?90:70)?0x10:t.integer(0,15));p.round=t.pick({0,0,0,1,7});for(auto& x:p.course_printed)x=u8(t.integer(0,1));
            p.player_number=t.integer(0,999);p.name_length=t.integer(0,5);noise(kCard,196);for(auto& x:card.name)x=u8(t.integer(0,220));card.car=u32(t.integer(0,34));
            d.print_row=t.integer(0,2);d.print_column=t.integer(0,9);d.star_slot=u8(t.integer(0,which==3?1:2));p.printing_star=t.integer(0,1);p.stars_printed=t.integer(0,30);d.star_step=t.integer(0,3);m.w32(kBusy,t.pick({0,0,1}));const int total=t.chance(50)?t.integer(0,30):p.stars_printed+t.integer(0,5);calls.returns(kTotal,u32(total));
            const u32 address[4]={kFront,kCourses,kStars,kPrepare};const char* name[4]={"front","courses","stars","prepare star"};printed=desk.printed="";
            const bool ok=t.compare(name[which],i,[&]{return u32(t.cpu.call(address[which],kStack)!=0);},[&]{switch(which){case 0:return u32(print_front(p,card,words,printer));case 1:return u32(print_courses(p,words,printer));case 2:return u32(print_stars(d,p,words,printer));default:return u32(prepare_star(d,p,total,printer));}})&&calls.same(name[which],i);
            if(ok&&printed!=desk.printed)std::printf("MISMATCH in %s %llu: another text\n",name[which],(unsigned long long)i);
            if(!ok||printed!=desk.printed)return 1;
            for(int k=0;k<3;++k)calls.allow(outer[1+k],false);calls.allow(kPrepare,false);
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu steps with a card, and as many prints",(unsigned long long)cases);t.report(0x0c0aea00,0x0c0b3000,summary,start);
}
