// needs: panels/card.cpp panels/numbers.cpp
// Compares panels/card.cpp: the screens of the card counter, and the eight pages about what is on a card.
//   panels_card_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/card.h"
using namespace verify;
namespace {
constexpr u32 kPanel=0x0d010000,kOwnList=0x0d012000,kSharedList=0x0d012100,kOwn=0x0d013100,kNameSheet=0x0d013200,kAtlas=0x0d013300,kPasswordSheet=0x0d013600,kContext=0x0d014000,kMemory=0x0d020000,kRow=0x0d030000,kNameCodes=0x0d016000,
    kFontAt=0x0d017000,kFontTable=0x0d017100,kLever=0x0d018000,kPlayer=0x0c31c99c,
    kAttach=0x0c1291c0,kFree=0x0c156b00,kLists=0x0c129040,kHalf=0x0c128ee0,kReader=0x0c0b0bc0,kMessage=0x0c0af3e0,kBeep=0x0c141f40,kCredits=0x0c113ee0,kClockDraw=0x0c111000,kClock=0x0c134680,kBlack=0x0c0c5200,
    kSubmit=0x0c1d7120,kSelect=0x0c05a8e0,kSet=0x0c1bb6e0,kReal=0x0c0dbf80,kNumber=0x0c0dbb20,kTime=0x0c0dcb80,kNoTime=0x0c0dd540,kDrawLever=0x0c113700,kEmpty=0x0d0f0300,kDrawText=0x0d0f0310,kPlaceText=0x0c0c6c20,kWrite=0x0c0c6a00,
    kCourses=0x0c0dda80,kNumberSize=0x0c0dbc20,kNoTimeSize=0x0c0dd600,kTurn=0x0c1f67e0;
struct Out final:idas3::StandingPictures,idas3::CounterScreenOut{
    CallLog& calls;RecordedSheet own_sheet;explicit Out(Drawing& d):calls(d.calls),own_sheet(d,kOwn){}
    void add(u32 list,int group,int picture){calls.made(kAttach,list,picture,group);}
    void shared_background(int half)override{add(kSharedList,0,half);}void shared(int p)override{add(kSharedList,1,p);}void own(int p)override{add(kOwnList,1,p);}
    void show(int n)override{own_sheet.show(n);}void show_moved(int n,idas3::Spot by)override{own_sheet.show_moved(n,by);}void put(int n,idas3::Spot a)override{own_sheet.put(n,a);}
    idas3::Spot place_of(int n)override{return own_sheet.place_of(n);}void set_size(float w,float h)override{own_sheet.set_size(w,h);}
    void standing(idas3::Spot by)override{for(u32 l:{kOwnList,kSharedList})calls.made(kLists,l,as_bits(by.x),as_bits(by.y),as_bits(by.z));}
    void background(int half)override{calls.made(kHalf,kOwnList,0,half);}
    void credits(int coins)override{calls.made(kCredits,kMemory+64,coins);}
    void clock()override{calls.made(kClockDraw,kMemory+128,1234);}
    void reader_message()override{calls.made(kMessage,kMemory+192);}
    void beep()override{calls.made(kBeep,2,1);}
    void black(int o)override{calls.made(kBlack,kMemory+256,u32(o)<<24,0);}
};
struct Pages final:idas3::CardPagesOut{
    Drawing& d;CallLog& calls;RecordedSheet sheet,names,passwords;explicit Pages(Drawing& x):d(x),calls(x.calls),sheet(x,kOwn),names(x,kNameSheet),passwords(x,kPasswordSheet){}
    void show(int n)override{sheet.show(n);}void show_moved(int n,idas3::Spot by)override{sheet.show_moved(n,by);}void put(int n,idas3::Spot a)override{sheet.put(n,a);}
    idas3::Spot place_of(int n)override{return sheet.place_of(n);}void set_size(float w,float h)override{sheet.set_size(w,h);}
    void model(int set,int number,idas3::Spot at)override{calls.made(kSubmit,set,u32(set)<<16|u32(number),as_bits(at.x),as_bits(at.y),as_bits(at.z));}
    void name_letter(int s,int letter,idas3::Spot at)override{RecordedSheet(d,kAtlas+0x100*u32(s)).show_moved(letter,at);}
    void car_name(int car,float higher)override{auto usual=names.place_of(car);auto up=usual;up.y+=higher;names.put(car,up);names.show(car);names.put(car,usual);}
    void number(u32 at,int digits,u32 packed){calls.made(kNumber,at,digits,packed);}
    void points(u32 value)override{const auto s=idas3::split_decimal(value);number(kRow,std::min(s.digits,8),s.low);if(s.digits>8)number(kRow+36,s.digits-8,s.high);}
    void real(u32 at,int value){calls.made(kReal,at,idas3::packed_decimal(value));}
    void uses_left(int v)override{real(kRow+72,v);}void statistic(int w,int v)override{real(kRow+0x100+16*u32(w),v);}
    static u32 cell(int c,bool time){return kRow+0x1000+0x100*u32(c)+(time?0:0x80);}
    void time(int c,u32 packed,float w,float h)override{calls.made(kNumberSize,cell(c,true),as_bits(w),as_bits(h));calls.made(kTime,cell(c,true),packed);}
    void no_time(int c,float w,float h)override{calls.made(kNoTimeSize,cell(c,false),as_bits(w),as_bits(h));calls.made(kNoTime,cell(c,false));}
    void password_letter(int p,idas3::Spot at)override{passwords.show_moved(p,at);}void password_size(float w,float h)override{passwords.set_size(w,h);}
    void lever()override{calls.made(kDrawLever,kLever);}
    void text(int line,float x,bool first)override{if(first)calls.made(kPlaceText,kFontAt,as_bits(x),as_bits(340.0f));calls.made(kWrite,kFontAt,d.word(0x0c31bb94+4*u32(line)),5);}
    void end_of_text()override{calls.made(kDrawText,kFontAt+8,77);}
    void arrow(idas3::Spot at,float w)override{calls.made(Drawing::kGlyph,kOwn,90,as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(w),as_bits(1.0f));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_card_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kPanel+444,8,"waiting"},{kPanel+4456,16,"lit parts"},{kPanel+1028,24,"statistics"}};t.scratch.push_back({kPanel,0x2000,"screen"});t.scratch.push_back({kContext,0x100,"error handling"});t.scratch.push_back({kMemory,0x8000,"new objects"});t.scratch.push_back({kRow,0x4000,"numbers"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Out out{d};Pages pages{d};for(u32 a:{kOwn,kNameSheet,kAtlas,kAtlas+0x100,kAtlas+0x200,kPasswordSheet})d.sheet(a);u32 next=kMemory;
    calls.replace({kFree,kReader,0x0c0b0b20u,0x0c0c4f60u,0x0c110a60u,0x0c112ba0u,0x0c1346a0u,0x0c15a3c0u,0x0c021d00u,0x0c0219a0u,0x0c134780u,0x0c1fa9e0u,0x0c1bb460u,kSelect,kSet,kCourses,kTurn,0x0c1f68a0u,0x0c1f6610u,0x0c0db880u,0x0c0dbce0u},-1);calls.replace(0x0c221fc0,-1,kContext);calls.replace(0x0c1baf40,-1,0x1000);
    calls.replace(kAttach,-1);calls.replace(0x0c021960,-1);calls.replace(kLists,-1);calls.replace({kHalf,kBlack,kWrite},3);calls.replace({kMessage,kNoTime,kDrawLever},1);calls.replace({kBeep,kCredits,kClockDraw,kReal,kTime,kDrawText},2);calls.replace(kClock,-1,1234);calls.replace(kEmpty,-1);
    calls.replace({kSubmit,kNumber,kPlaceText,kNumberSize,kNoTimeSize},-1);
    d.on(0x0c021960,[&](Cpu& c){calls.returns(0x0c021960,next);next+=(c.r[5]+15)&~15u;});
    d.on(kAttach,[&](Cpu& c){d.note({kAttach,c.r[4],c.r[6],c.r[7]});});
    d.on(kLists,[&](Cpu& c){d.note({kLists,c.r[4],d.word(c.r[5]),d.word(c.r[5]+4),d.word(c.r[5]+8)});});
    d.on(kNumber,[&](Cpu& c){d.note({kNumber,c.r[4],d.word(c.r[4]+4),c.r[5]});});for(u32 a:{kPlaceText,kNumberSize,kNoTimeSize})d.on(a,[&d,a](Cpu& c){d.note({a,c.r[4],c.fr[4],c.fr[5]});});
    d.on(kSet,[&](Cpu& c){calls.returns(kSet,c.r[5]);});d.on(kSelect,[&](Cpu& c){calls.returns(kSelect,c.r[5]);});
    // where the models of the pages go: the matrix stack, which here only ever holds a place
    std::vector<idas3::Spot> stack;d.on(0x0c1f6610,[&](Cpu&){stack.push_back(stack.back());});d.on(0x0c1fcc60,[&](Cpu&){stack.push_back({0,0,0});});d.on(0x0c1f65c0,[&](Cpu&){stack.pop_back();});
    d.on(0x0c1f6ac0,[&](Cpu& c){auto& s=stack.back();s.x+=as_float(c.fr[4]);s.y+=as_float(c.fr[5]);s.z+=as_float(c.fr[6]);});
    d.on(kSubmit,[&](Cpu& c){const auto& s=stack.back();d.note({kSubmit,c.r[4]>>16,c.r[4],as_bits(s.x),as_bits(s.y),as_bits(s.z)});});
    u32 angle=0;d.on(kTurn,[&](Cpu& c){angle=c.r[4];});
    m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);m.w32(kContext+36,kContext+96);m.w16(kFontTable+40,8);m.w32(kFontTable+44,kEmpty);m.w16(kFontTable+16,8);m.w32(kFontTable+20,kDrawText);m.w32(kFontAt,kFontTable);
    const auto* order=reinterpret_cast<const s32*>(m.at(0x0c26573c,4));
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,24);bool same=true;const char* what="";next=kMemory;m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);stack.assign(8,{0,0,0});
        const auto w=[&](u32 o,u32 v){m.w32(kPanel+o,v);};const auto call=[&](u32 routine){t.cpu.call(routine,kStack);return 0u;};r[4]=kPanel;const auto original=[&](u32 routine){return [&,routine]{r[4]=kPanel;return call(routine);};};
        w(436,kOwnList);w(440,kSharedList);m.w32(kOwnList+44,kOwn);
        if(which<3){
            const bool free=t.chance(50);calls.returns(kFree,free);m.w8(0x0c2fad4c,0);w(444,0);w(448,0);
            same=t.compare(what="opening",i,original(which==0?0x0c100420:which==1?0x0c1037e0:0x0c105f20),[&]{if(which==0)idas3::open_buy_screen(free,out);else if(which==1)idas3::open_renew_screen(out);else idas3::open_old_card_screen(out);return 0u;});
        }else if(which<9){
            idas3::CounterPicture p{t.integer(-1,12),t.integer(0,1),t.integer(0,15),t.integer(-1,3),t.chance(50),t.pick({4,4,19,0,7})};calls.returns(kFree,p.free_play);calls.returns(kReader,u32(p.reader));w(468,u32(p.coins_missing));w(300,kMemory+192);
            m.w32(kPanel+444,0);w(448,t.chance(50)?u32(t.integer(-1,400)):t.pick({299u,300u,301u,319u,359u}));auto& waited=overlay<s32>(m,kPanel+448);const bool out_of_cards=t.chance(20);
            if(which<5){auto& s=overlay<idas3::BuyScreenInMemory>(m,kPanel);s.buy.overlay=kMemory+256;s.buy.fading=p.fading;s.buy.fade=p.fade;s.buy.sold_out=out_of_cards;s.buy.countdown=kMemory+128;s.buy.message_seen=0;s.unknown_504[1]=kMemory+64;}
            else{auto& s=overlay<idas3::ReplaceScreenInMemory>(m,kPanel);s.replace.step=idas3::ReplaceStep(p.step);s.replace.unknown_456=kMemory+256;s.replace.fading=p.fading;s.replace.fade=p.fade;s.replace.unknown_476[0]=kMemory+128;s.replace.unknown_476[2]=kMemory+64;}
            same=t.compare(what="counter",i,original(which<5?0x0c102f40:which<7?0x0c105560:0x0c108060),[&]{if(which<5)idas3::draw_buy_screen(p,out_of_cards,out);else if(which<7)idas3::draw_renew_screen(p,waited,out);else idas3::draw_old_card_screen(p,waited,out);return 0u;});
        }else if(which<12){
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);card.screen.sheet=kOwn;card.name_sheet=kNameSheet;for(u32 k=0;k<3;++k)card.check.car_sheets[k]=kAtlas+0x100*k;card.check.name_letters=kNameCodes;auto* codes=reinterpret_cast<s32*>(m.at(kNameCodes,4));for(int k=0;k<5;++k)codes[k]=t.chance(70)?t.integer(0,242):t.pick({0,80,81,161,162});
            const idas3::NameAndCar n{t.integer(0,34),t.integer(0,5),t.integer(0,6),t.integer(0,9),codes,t.chance(50)};card.check.car=n.car;card.check.letters=n.letters;card.check.maker=n.maker;card.check.colour=n.colour;m.w32(kPlayer+68,n.manual);
            if(which==9){const float up=t.real(-1,1);same=t.compare(what="name and car",i,[&]{r[4]=kPanel;t.cpu.fr[4]=as_bits(up);return call(0x0c109300);},[&]{idas3::draw_name_and_car(n,up,pages);return 0u;});}
            else{const u32 points=t.chance(80)?u32(t.integer(0,1<<t.integer(1,29))):t.pick({0u,99999999u,100000000u,999999999u});const int uses=t.integer(0,51);m.w32(kPlayer+72,points);m.w32(0x0c31ce10,u32(uses));card.summary_row=kRow+72;card.summary_rows[0]=kRow;card.summary_rows[1]=kRow+36;
                same=t.compare(what="summary",i,original(0x0c10d080),[&]{idas3::draw_summary_page(n,points,uses,pages);return 0u;});}
        }else if(which<14){
            const int part=t.integer(0,10),car=t.chance(50)?t.pick({0,13,25,32,33,21}):t.integer(0,34),fitted=t.integer(0,4),course=t.integer(0,3);auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);for(u32 k=0;k<16;++k)card.lit[k]=t.chance(20);card.check.car=car;card.check.tuning_course=course;
            m.w8(0x0c31ca38+u32(part),u32(fitted));
            same=t.compare(what="part",i,[&]{r[4]=kPanel;r[5]=u32(part);return call(0x0c10a700);},[&]{idas3::light_part(card.lit,idas3::PartKind(part),fitted,car,course);return 0u;});
        }else if(which<17){
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);bool lit[16];for(u32 k=0;k<16;++k)card.lit[k]=lit[k]=t.chance(50);const int course=t.integer(0,4),courses=t.integer(1,5),level=t.integer(0,63);m.w8(0x0c31ca34,u32(course));m.w8(0x0c31ca40,u32(level));calls.returns(kCourses,u32(courses));card.screen.sheet=kOwn;
            same=t.compare(what="tuning",i,original(0x0c10d1e0),[&]{idas3::draw_tuning_page(lit,course,courses,level,pages);return 0u;});
        }else if(which<19){
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);card.screen.sheet=kOwn;const int page=t.integer(0,1);for(int k=0;k<36;++k){m.w32(0x0c31ca4c+4*u32(k),u32(t.integer(0,3000000)));const int kind=t.integer(0,2);card.times[k]=kind==1?Pages::cell(k,true):0;card.no_times[k]=kind==0?Pages::cell(k,false):0;card.at_night[k]=t.integer(0,1);}
            const idas3::TimesPage p{order,reinterpret_cast<const s32*>(m.at(0x0c31ca4c,4)),card.times,card.no_times,card.at_night};
            same=t.compare(what="times",i,[&]{r[4]=kPanel;r[5]=u32(page);return call(0x0c10d620);},[&]{idas3::draw_times_page(p,page,pages);return 0u;});
        }else if(which==19){
            w(436,kOwn);const int wins=t.chance(30)?t.integer(0,1):t.integer(0,12000),losses=t.chance(30)?t.integer(0,1):t.integer(0,12000),level=t.integer(0,40),run=t.integer(0,99);m.w32(0x0c31cb6c,u32(wins));m.w32(0x0c31cb70,u32(losses));m.w32(0x0c31cb74,u32(level));m.w32(0x0c31cb84,u32(run));
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);const auto s=idas3::versus_statistics(wins,losses,level,run);card.screen.sheet=kOwn;
            same=t.compare(what="statistics",i,[&]{r[4]=kPanel;t.cpu.fr[4]=as_bits(-0.17f);return call(0x0c10b000);},[&]{card.statistics=s;return 0u;});
            for(u32 k=0;k<6;++k)card.statistic_rows[k]=kRow+0x100+16*k;
            if(same)same=t.compare(what="versus",i,original(0x0c10d900),[&]{idas3::draw_versus_page(s,pages);return 0u;});
        }else if(which<22){
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);card.screen.sheet=kOwn;card.password_sheet=kPasswordSheet;const int page=t.integer(0,1);for(u32 k=0;k<36*16;++k)card.password[k/16][k%16]=t.integer(0,63);for(u32 k=0;k<36;++k)card.password_there[k]=t.chance(70);
            const idas3::PasswordsPage p{order,card.password,card.password_there,reinterpret_cast<const s32*>(m.at(0x0c261518,4)),reinterpret_cast<const s32*>(m.at(0x0c261548,4))};
            same=t.compare(what="passwords",i,[&]{r[4]=kPanel;r[5]=u32(page);return call(0x0c10da00);},[&]{idas3::draw_passwords_page(p,page,pages);return 0u;});
        }else if(which<24){
            auto& card=overlay<idas3::CardCheckInMemory>(m,kPanel);card.screen.sheet=kOwn;auto* lines=reinterpret_cast<idas3::Spot*>(card.settings.line_place);auto* choices=card.choice_at;for(int k=0;k<5;++k)lines[k]={t.real(-3,3),t.real(-2,2),0};for(int k=0;k<45;++k)choices[k]={t.real(-3,3),t.real(-2,2),0};
            idas3::SettingsPicture s{t.integer(0,3),t.integer(0,4),{},t.integer(0,1000),lines,choices};for(int k=0;k<5;++k){s.chosen[k]=t.integer(0,k==2?8:2);card.settings.draft[k]=s.chosen[k];}
            card.check.updates=s.updates;card.settings.editing=s.editing;card.settings.line=s.line;card.lever=kLever;card.settings_text=77;card.font=kFontAt;
            same=t.compare(what="settings",i,original(0x0c10dd00),[&]{idas3::draw_settings_page(s,pages);return 0u;});
        }else{
            const int updates=t.integer(0,1000);m.w32(kLever+12,u32(updates));m.w32(kLever+16,0);m.w32(kLever+28,as_bits(1.0f));calls.allow(kDrawLever,true);int turned=0;
            same=t.compare(what="lever",i,[&]{r[4]=kLever;call(0x0c113700);return angle&0xffff;},[&]{turned=idas3::lever_angle(updates);return u32(turned);});calls.allow(kDrawLever,false);calls.original.clear();
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of the card counter",(unsigned long long)cases);t.report(0x0c100000,0x0c114000,summary,start);
}
