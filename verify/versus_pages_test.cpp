// needs: versus/pages.cpp panels/numbers.cpp panels3d/stage.cpp panels3d/courses.cpp story/selection.cpp
// Compares the pages two cabinets show while they find each other with versus/pages.cpp: the other player's card (both copies of it), the two questions, the coming
// race, and the car you can play with while you wait.
//   versus_pages_test <idas3_main_0C020000.bin> [cases] [seed]
#include "menu_stage.h"
#include "../versus/pages.h"
using namespace verify;using idas3::Shade;using idas3::Spot;using idas3::CardRow;
namespace {
constexpr u32 kSelf=Stage3d::kSelf,kChosen=0x0d020000,kOther=0x0d020100,kNumbers=0x0d021000,kCars=0x0d021100,kLettersA=0x0d021200,kLettersB=0x0d021300,kLettersC=0x0d021400,kWords=0x0d021500,kSheetTable=0x0d021600,kObjects=0x0d022000,
    kLinked=0x0d030000,kPair=0x0d030400,kSlot=0x0d030410,kManager=0x0d030420,kContext=0x0d030500,kSettings=0x0d030600,
    kShow=0x0d0f0000,kMoved=0x0d0f0010,kPlaceOf=0x0d0f0020,kPut=0x0d0f0030,kSize=0x0c145900,kAllocate=0x0c021960,kNumber=0x0c0db880,kNoTimeMade=0x0c0dd380,kTimeMade=0x0c0dc780,
    kDrawNumber=0x0c0dbb20,kDrawNone=0x0c0dbc40,kTimeSize=0x0c0dbc20,kDrawTime=0x0c0dcb80,kNoTimeSize=0x0c0dd600,kDrawNoTime=0x0c0dd540,kCard=0x0c13c8e0,kTimes=0x0c13cee0,kFields=0x0c169ae0,kCardB=0x0c16fd40,kTimesB=0x0c16fd60;
// The two classes with the card, and where they keep things.
struct Class {const char* name;u32 look,rows,times,draw,draw_times,down,numbers,cars,letters,car,updates,drawn,values,time_list,no_time_list,name_at;int last;};
constexpr Class kClasses[2]={{"waiting",0x0c13c700,0x0c13b6a0,0x0c13c180,0x0c13c8e0,0x0c13cee0,1392,256,260,1456,268,44,1436,1468,324,476,1400,188},{"challenge",0x0c169620,0x0c168600,0x0c1690a0,0x0c169b00,0x0c16a100,1596,436,440,500,468,448,1640,1664,528,680,1604,189}};
struct Page final:idas3::CardStage{
    Stage3d& s;u32 numbers[5]{},list=0,no_list=0;explicit Page(Stage3d& r):s(r){}
    void start(int v)override{s.start(v);}void show(idas3::MenuModel m,idas3::Placement p,Shade h)override{s.show(m,p,h);}void grey(Shade h,int l)override{s.grey(h,l);}
    void show_glowing(idas3::MenuModel m,idas3::Placement p,int v)override{s.show_glowing(m,p,v);}void show_coloured(idas3::MenuModel m,idas3::Placement p,u32 c)override{s.show_coloured(m,p,c);}
    void number(CardRow r,u32 packed,int digits)override{s.calls.made(kDrawNumber,numbers[int(r)],packed,digits);}
    void no_number(CardRow r,int digits)override{s.calls.made(kDrawNone,numbers[int(r)],digits);}
    void time(int n,u32 packed,float w,float h)override{s.calls.made(kDrawTime,list+4*u32(n),packed,as_bits(w),as_bits(h));}
    void no_time(int n,float w,float h)override{s.calls.made(kDrawNoTime,no_list+4*u32(n),as_bits(w),as_bits(h));}
};
Spot place(u32 sheet,int picture){return {float(picture)*0.0625f-3,float(sheet>>8&15)*0.5f-float(picture%7)*0.3f,float(picture%3)*0.01f};}
struct Pictures final:idas3::Sheet{
    Stage3d& s;u32 at;Pictures(Stage3d& r,u32 a):s(r),at(a){}
    void show(int n)override{s.calls.made(kShow,at,n);}
    void show_moved(int n,Spot p)override{s.calls.made(kMoved,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z));}
    void put(int n,Spot p)override{s.calls.made(kPut,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z));}
    Spot place_of(int n)override{return place(at,n);}
    void set_size(float w,float h)override{s.calls.made(kSize,at,as_bits(w),as_bits(h));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: versus_pages_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,1756,"page"}};t.scratch.push_back({kObjects,0x4000,"numbers"});t.scratch.push_back({kContext,64,"exceptions"});t.scratch.push_back({0x0ca9bad8,4,"top"});t.scratch.push_back({0x0caae194,4,"top"});
    t.scratch.push_back({0x0c31dd20,4,"top is known"});t.scratch.push_back({0x0c31ffcc,4,"top is known"});t.scratch.push_back({kManager-0x100,0x100,"free"});t.prepare();
    static Stage3d stage(t);static Page page(stage);auto& calls=stage.calls;const auto start=std::chrono::steady_clock::now();
    for(u32 e:{40u,56u,72u,80u}){m.w16(kSheetTable+e,8);m.w32(kSheetTable+e+4,e==40?kShow:e==56?kMoved:e==72?kPlaceOf:kPut);}for(u32 s:{kNumbers,kCars,kLettersA,kLettersB,kLettersC,kWords})m.w32(s,kSheetTable);
    calls.replace({kShow,kMoved,kPlaceOf,kPut,kSize,kAllocate,kNumber,kNoTimeMade,kTimeMade,kDrawNumber,kTimeSize,kDrawTime,kNoTimeSize,kDrawNoTime},-1);calls.replace(kDrawNone,2);m.w32(Stage3d::kManager+268,Stage3d::kManager+0x200);calls.replace({0x0c1fc5a0,0x0c1bb460,0x0c055d60,0x0c111000,0x0c0c5200,0x0c078720,0x0c1f6770,0x0c1f6780,0x0c1fbd60,0x0c1fcc60,0x0c145c00,kFields},-1);
    stage.on(0x0c1fcc60,[&](Cpu&){stage.matrix.push_back({});});
    const auto word=[&](u32 a){return m.r32(a);};const auto note=[&](CallLog::Call c){calls.original.push_back(c);};
    stage.on(kShow,[&](Cpu& c){note({kShow,c.r[4]-8,c.r[5]});});stage.on(kMoved,[&](Cpu& c){note({kMoved,c.r[4]-8,c.r[5],word(c.r[6]),word(c.r[6]+4),word(c.r[6]+8)});});
    stage.on(kPut,[&](Cpu& c){note({kPut,c.r[4]-8,c.r[5],word(c.r[15]),word(c.r[15]+4),word(c.r[15]+8)});});stage.on(kSize,[&](Cpu& c){note({kSize,c.r[4],c.fr[4],c.fr[5]});});
    stage.on(kPlaceOf,[&](Cpu& c){const u32 out=c.r[2];const Spot p=place(c.r[4]-8,s32(c.r[5]));m.wf(out,p.x);m.wf(out+4,p.y);m.wf(out+8,p.z);});
    u32 next=0;stage.on(kAllocate,[&](Cpu&){calls.returns(kAllocate,kObjects+next);next+=96;});
    // Every number and time is made from a list of places.
    struct Made {u32 routine,count,slot;std::vector<u32> at;};std::vector<Made> made;
    for(u32 r:{kNumber,kNoTimeMade,kTimeMade})stage.on(r,[&,r](Cpu& c){if(c.r[7]!=kNumbers)throw Fault("wrong sheet");Made k{r,c.r[5],c.r[4],{}};const u32 n=r==kNumber?c.r[5]:7;for(u32 i=0;i<3*n;++i)k.at.push_back(word(c.r[6]+4*i));made.push_back(k);calls.returns(r,c.r[4]);});
    u32 width=0,height=0;for(u32 r:{kTimeSize,kNoTimeSize})stage.on(r,[&](Cpu& c){width=c.fr[4];height=c.fr[5];});
    stage.on(kDrawNumber,[&](Cpu& c){note({kDrawNumber,c.r[4],c.r[5],word(c.r[4]+4)});});stage.on(kDrawTime,[&](Cpu& c){note({kDrawTime,word(c.r[4]),c.r[5],width,height});});stage.on(kDrawNoTime,[&](Cpu& c){note({kDrawNoTime,word(c.r[4]),width,height});});
    // The linked cabinet: number 1 of 2, and this one is number 0.
    m.w32(kSlot,kManager);m.w32(kManager+12,2);m.w32(kManager+16,0);m.w32(kPair,kLinked-0x40);m.w32(kPair+4,0x40);t.cpu.stubs.push_back({0x0c05a300,kSlot});t.cpu.stubs.push_back({0x0c161b20,kPair});t.cpu.stubs.push_back({0x0c221fc0,kContext});m.w32(kContext+4,kContext+16);
    t.cpu.stubs.push_back({0x0c04fcc0,kSettings});t.cpu.stubs.push_back({0x0c192560,15});t.cpu.stubs.push_back({0x0c134680,3});
    static Pictures numbers(stage,kNumbers),cars(stage,kCars),letters_a(stage,kLettersA),letters_b(stage,kLettersB),letters_c(stage,kLettersC),words(stage,kWords);const idas3::CardSheets sheets{numbers,cars,letters_a,letters_b,letters_c};
    auto& other=overlay<idas3::CabinetState>(m,kLinked);
    const auto run=[&](const char* what,u64 i,u32 routine,std::initializer_list<u32> arguments,const std::function<void()>& readable){
        return t.compare(what,i,[&]{t.cpu.r[4]=kSelf;u32 k=5;for(u32 a:arguments)t.cpu.r[k++]=a;t.cpu.call(routine,kStack);return 0u;},[&]{readable();return 0u;})&&stage.same(what,i);
    };
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<1756;o+=4)m.w32(kSelf+o,u32(t.rng()));for(u32 o=0;o<sizeof(other);o+=4)m.w32(kLinked+o,t.chance(30)?0:u32(t.rng()));
        const auto amount=[&]{int v=t.integer(0,1<<t.integer(0,30));return t.chance(10)?0:v;};
        other.absent=0;other.mode=s16(t.integer(0,16));other.car=t.integer(0,34);other.letters=u8(t.integer(-1,5));for(auto& l:other.name)l=u8(t.integer(0,223));other.wins=t.chance(20)?0:t.integer(0,9999);other.losses=t.chance(20)?0:t.integer(0,9999);other.run=amount();other.points=t.chance(30)?t.integer(90000000,2000000000):amount();other.level=t.integer(0,40);
        const int kind=int(i%6);
        if(kind<3){
            const Class& k=kClasses[t.integer(0,1)];const float down=t.chance(50)?1.2f:t.real(0,2);m.wf(kSelf+k.down,down);m.w32(kSelf+k.numbers,kNumbers);m.w32(kSelf+k.cars,kCars);for(u32 s=0;s<3;++s)m.w32(kSelf+k.letters+4*s,kLettersA+0x100*s);
            auto& p=overlay<idas3::OtherPlayer>(m,kSelf+k.values);
            if(kind==0){
                auto& car=overlay<s32>(m,kSelf+k.car);auto& updates=overlay<u32>(m,kSelf+k.updates);if(!run(k.name,i,k.look,{},[&]{idas3::look_at_other_player(p,car,other,k.last);++updates;}))return 1;
                // Where everything goes. The objects themselves are not looked at.
                next=0;made.clear();const Spot zero=place(kNumbers,36);const auto places=idas3::card_places(zero,down);
                const auto same=[&](std::size_t n,u32 count,const Spot* spots,std::size_t have){if(n>=made.size()||made[n].count!=count)return false;for(std::size_t d=0;d<have;++d)if(made[n].at[3*d]!=as_bits(spots[d].x)||made[n].at[3*d+1]!=as_bits(spots[d].y)||made[n].at[3*d+2]!=as_bits(spots[d].z))return false;return true;};
                m.journal.clear();t.cpu.r[4]=kSelf;t.cpu.call(k.rows,kStack);
                if(made.size()!=5||!same(0,8,places.run,8)||!same(1,8,places.points,8)||!same(2,2,places.points+8,2)||!same(3,4,places.won,4)||!same(4,2,places.level,2)||word(kSelf+k.name_at)!=as_bits(places.name.x)||word(kSelf+k.name_at+4)!=as_bits(places.name.y)){std::printf("DIFFERENT PLACES for numbers, %s %llu\n",k.name,(unsigned long long)i);return 1;}
                for(u32 n=0;n<5;++n)if(word(kSelf+k.drawn+4*n)!=made[n].slot){std::puts("a number is somewhere else");return 1;}
                next=0;made.clear();t.cpu.r[4]=kSelf;t.cpu.call(k.times,kStack);std::size_t n=0;
                static const int menu[9]={0,1,2,3,5,8,4,6,7};
                for(int row=0;row<9;++row)for(int back=0;back<2;++back)for(int wet=0;wet<2;++wet){
                    if(menu[row]==8&&!wet)continue;const auto at=idas3::card_time_places(zero,down,row,back,wet);const u32 slot=4*u32(4*menu[row]+2*back+wet);
                    for(u32 r:{kNoTimeMade,kTimeMade}){if(!same(n,6,at.digit,7)||made[n].routine!=r||word(kSelf+(r==kTimeMade?k.time_list:k.no_time_list)+slot)!=made[n].slot){std::printf("DIFFERENT PLACES for a time, %s %llu, row %d %d %d\n",k.name,(unsigned long long)i,row,back,wet);return 1;}++n;}
                }
                if(n!=made.size()){std::puts("more times than expected");return 1;}calls.original.clear();t.compared+=2;
            }else{
                u32 n=0;for(u32& a:page.numbers){a=kObjects+0x100*n;m.w32(kSelf+k.drawn+4*n++,a);}
                if(kind==1){
                    p={amount(),t.chance(30)?t.integer(90000000,2000000000):amount(),t.integer(-3,1100),t.integer(0,40),t.integer(0,7),{}};for(auto& l:p.letter)l=t.chance(80)?t.integer(0,223):t.pick({80,81,161,162});const int car=t.integer(0,34);m.w32(kSelf+k.car,u32(car));
                    m.wf(kSelf+k.name_at,3.36f);m.wf(kSelf+k.name_at+4,-(2.08f-down));m.wf(kSelf+k.name_at+8,0);m.wf(kSelf+k.name_at+24,0);m.wf(kSelf+k.name_at+28,-1.46f);m.wf(kSelf+k.name_at+32,0);
                    stage.matrix.assign(2,{});              // the original takes one matrix more from the stack than it puts there
                    if(!run(k.name,i,k.draw,{},[&]{idas3::draw_other_player(p,car,other.mode,down,sheets,page);}))return 1;
                }else{
                    for(auto& c:other.best)for(auto& d:c)for(auto& w:d)w=t.chance(30)?0:t.integer(1,5999999);page.list=kObjects+0x1000;page.no_list=kObjects+0x2000;
                    for(u32 n=0;n<38;++n){m.w32(kSelf+k.time_list+4*n,page.list+4*n);m.w32(page.list+4*n,page.list+4*n);m.w32(kSelf+k.no_time_list+4*n,page.no_list+4*n);m.w32(page.no_list+4*n,page.no_list+4*n);}
                    m.w32(0x0c31dd20,0);m.w32(0x0c31ffcc,0);const int which=t.integer(0,1);
                    if(!run(k.name,i,k.draw_times,{u32(which)},[&]{idas3::draw_other_times(other,which,down,sheets,page);}))return 1;
                }
            }
        }else if(kind==3){
            idas3::Question q{t.integer(0,1),t.chance(50),t.integer(0,60)};stage.shades({{Shade::Chosen,kChosen},{Shade::Other,kOther}});
            if(t.chance(50)){
                const int setting=t.integer(0,3);m.w32(kSettings+12,(u32(t.rng())&~0xc0u)|u32(setting)<<6);m.w32(kSelf+448,u32(q.updates));m.w32(kSelf+456,0);m.w32(kSelf+468,q.confirmed?2:t.pick({0,1,3}));m.w32(kSelf+480,u32(q.choice));m.w32(kSelf+496,kChosen);m.w32(kSelf+492,kOther);m.w32(kSelf+436,kWords);
                if(!run("accepting challenges",i,0x0c172a80,{},[&]{idas3::draw_accept_question(q,setting,words,stage);}))return 1;
            }else{
                const int state=q.confirmed?4:t.pick({0,1,2,3,5});m.w32(kSelf+452,u32(state));m.w32(kSelf+1660,u32(q.updates));m.w32(kSelf+1736,u32(q.choice));m.w32(kSelf+1748,kChosen);m.w32(kSelf+1744,kOther);auto& at=overlay<s32>(m,kSelf+1740);at=t.integer(0,2);const bool view=t.chance(50);m.w8(0x0c92ed00,view?16:0);
                calls.replace(kCardB,1);calls.replace(kTimesB,2);
                const bool ok=run("challenging",i,0x0c16faa0,{},[&]{idas3::draw_challenge_question(q,stage);at=idas3::next_card_page(at,view&&state==1);if(at==0)calls.made(kCardB,kSelf);else calls.made(kTimesB,kSelf,at-1);});
                for(int n=0;n<2;++n){t.cpu.stubs.pop_back();t.cpu.watches.pop_back();}if(!ok)return 1;
            }
        }else if(kind==4){
            const idas3::ComingRace r{t.integer(0,8),t.chance(50),t.chance(50),t.chance(50)};m.w32(0x0c31c9a0,u32(r.course));m.w32(0x0c31c9a4,r.night);m.w32(0x0c31c9a8,r.backwards);m.w32(0x0c31c9bc,r.wet);m.w32(kSelf+392,0);
            if(!run("coming race",i,0x0c1394a0,{},[&]{idas3::draw_coming_race(r,stage);}))return 1;
        }else{
            auto& screen=overlay<idas3::WaitingScreenInMemory>(m,kSelf);auto& car=screen.car;car={t.real(-7,7),t.real(-7,7),t.real(0,0.4f),t.real(0,0.4f),t.real(-6,-4),t.real(-6,-4)};auto& w=screen.words;for(int n=0;n<2;++n){w.going_back[n]=t.integer(0,1);w.place[n]=t.integer(0,13);}
            const idas3::WaitingControls in{u8(t.integer(0,255)),u8(t.integer(0,255)),u8(t.integer(0,255)),u8(t.pick({0,16,32,48}))};m.w16(0x0c92f0e0,u16(in.wheel<<8|t.integer(0,255)));m.w16(0x0c92f0e2,u16(in.accelerator<<8|t.integer(0,255)));m.w16(0x0c92f0e4,u16(in.brake<<8|t.integer(0,255)));m.w8(0x0c92ed20,in.lever);
            const bool view=t.chance(30);m.w8(0x0c92ed00,view?16:0);auto& at=screen.card_page;at=t.integer(0,2);auto& updates=screen.updates;updates=t.integer(0,1300);screen.step=2;m.w32(kSelf+28,2);screen.fading=0;m.w32(kSelf+212,0);m.w32(kSelf+216,0);m.w32(kSelf+220,0);
            calls.replace(0x0c13c700,1);calls.replace(kCard,1);calls.replace(kTimes,2);
            const bool ok=run("waiting",i,0x0c13a880,{},[&]{
                idas3::slide_words(w,updates);calls.made(0x0c13c700,kSelf);idas3::move_waiting_car(car,in);
                if(float(in.brake)/255.0f<0.3f){if(at)calls.made(kTimes,kSelf,at-1);else calls.made(kCard,kSelf);at=idas3::next_card_page(at,view);}
                ++updates;});
            for(int n=0;n<3;++n){t.cpu.stubs.pop_back();t.cpu.watches.pop_back();}if(!ok)return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pages between two cabinets",(unsigned long long)cases);t.report(0x0c139000,0x0c13d400,summary,start);
}
