// needs: panels/menus.cpp panels/numbers.cpp
// Compares panels/menus.cpp: signs, clocks, credits and fading in the menus before a race.
//   panels_menus_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/menus.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kList=0x0d012000,kWords=0x0d012100,kCard=0x0d012200,kPane=0x0d013000,kOne=0x0d014000,kTwo=0x0d014100,kSmallSheet=0x0d012300,kEmblems=0x0d015000,kContext=0x0d016000,
    kFlatItem=0x0c128f80,kStanding=0x0c129040,kMenu=0x0c1bbcc0,kBlack=0x0c0c5200,kDigits=0x0c0dbb20;
struct Screen final:idas3::MenuScreen,idas3::SmallNumber{
    Drawing& d;CallLog& calls;RecordedSheet words,card,small;bool maker=false;u32 cover=0;explicit Screen(Drawing& x):d(x),calls(x.calls),words(x,kWords),card(x,kCard),small(x,kSmallSheet){}
    void sign(int n,idas3::Spot by)override{if(!maker){words.show_moved(n,by);return;}const auto p=Drawing::place(kWords,22);calls.made(kFlatItem,kList,n,as_bits(p.x+by.x),as_bits(p.y+by.y),as_bits(p.z+by.z));}
    void sign(int n)override{if(n==100)card.show(0);else words.show(n);}
    void standing()override{calls.made(kStanding,kList,0);}void menu()override{calls.made(kMenu,kPane);}void black(int o)override{calls.made(kBlack,cover,u32(o)<<24,0);}
    void number(bool two,u32 packed)override{calls.made(kDigits,two?kTwo:kOne,packed);}
    void unit(int n)override{const idas3::Spot at{d.t.m.rf(kSelf+24),d.t.m.rf(kSelf+28),d.t.m.rf(kSelf+32)};small.show_moved(n,at);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_menus_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kSelf+552,4,"signs"}};t.scratch.push_back({kSelf,552,"screen"});t.scratch.push_back({kEmblems+416,4,"emblems"});t.scratch.push_back({kContext,0x100,"error handling"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Screen screen{d};for(u32 s:{kWords,kCard,kSmallSheet})d.sheet(s);m.w32(kList+44,kWords);
    calls.replace({kStanding,kDigits},2);calls.replace(kMenu,1);calls.replace(kBlack,3);calls.replace(kFlatItem,-1);d.on(kFlatItem,[&](Cpu& c){d.note({kFlatItem,c.r[4],c.r[5],as_bits(d.at[0]),as_bits(d.at[1]),as_bits(d.at[2])});});
    calls.replace({0x0c1d0880u,0x0c1d09e0u,0x0c1fa9e0u,0x0c10f420u,0x0c10f460u,0x0c10f840u,0x0c10f8c0u,0x0c10fa00u,0x0c1fc2a0u,0x0c114000u},-1);calls.replace(0x0c221fc0,-1,kContext);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,5);bool same;const char* what;const auto w=[&](u32 o,u32 v){m.w32(kSelf+o,v);};const auto call=[&](u32 a){r[4]=kSelf;t.cpu.call(a,kStack);return 0u;};
        m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);m.w32(kContext+36,kContext+96);screen.maker=which==0;screen.cover=kPane+0x100;const u32 cover=kPane+0x100;
        const int updates=t.integer(0,400);idas3::MenuFade f{t.integer(0,1),0,15};
        if(which==0){f.length=t.cpu.call(0x0c192560,kStack)/2;f.updates=t.integer(0,f.length);const u32 renewal=u32(t.integer(0,3));w(436,kList);w(444,u32(updates));w(452,cover);w(456,u32(f.updates));w(460,u32(f.on));w(496,kPane);w(500,kEmblems);m.w8(0x0c31ce44,renewal);
            same=t.compare(what="makers",i,[&]{return call(0x0c12cfa0);},[&]{idas3::draw_maker_menu(f,renewal==2,updates,screen);return 0u;});}
        else if(which==1){f.updates=t.integer(0,15);const int notice=t.integer(0,3),card=t.integer(0,2);w(436,kList);w(440,kCard);w(448,u32(f.updates));w(456,u32(f.on));w(464,cover);w(520,u32(notice));w(528,u32(card));w(576,kPane);
            same=t.compare(what="game modes",i,[&]{return call(0x0c1261c0);},[&]{idas3::draw_mode_menu(f,idas3::ModeNotice(notice==3?0:notice),card==1,screen);return 0u;});}
        else if(which==2){const u32 renewal=u32(t.integer(0,2));const int now=t.integer(0,3),before=t.integer(-1,3);f.length=t.integer(1,20);f.updates=t.integer(0,f.length);m.w8(0x0c31ce44,renewal);w(420,kPane+0x200);w(436,kList);w(440,kWords);w(468,cover);w(472,u32(f.updates));w(476,u32(f.length));w(480,u32(f.on));w(496,u32(now));w(500,u32(before));w(1048,kPane);
            same=t.compare(what="tuning course",i,[&]{return call(0x0c12ba00);},[&]{idas3::draw_course_sign(renewal==1,now,before,screen);if(f.on)screen.black(int(float(f.updates)/float(f.length)*255.0f));screen.standing();screen.menu();return 0u;});}
        else if(which==3){const int clock=t.integer(0,4900);w(4,kOne);w(8,kTwo);same=t.compare(what="clock",i,[&]{r[4]=kSelf;r[5]=u32(clock);t.cpu.call(0x0c111000,kStack);return 0u;},[&]{idas3::draw_menu_clock(clock,screen);return 0u;});}
        else if(which==4){const int credits=t.integer(-2,30),one=t.integer(-1,60),two=t.integer(-1,60);auto& coins=overlay<idas3::CreditsInMemory>(m,kSelf);coins.sheet=kSmallSheet;coins.one_digit=kOne;coins.two_digits=kTwo;coins.unit=one;coins.unit_two_digits=two;coins.unit_place={t.real(-1,1),t.real(-1,1),0};
            same=t.compare(what="credits",i,[&]{r[4]=kSelf;r[5]=u32(credits);t.cpu.call(0x0c113ee0,kStack);return 0u;},[&]{idas3::draw_credits(credits,one,two,screen);return 0u;});}
        else{
            const int course=t.integer(0,8);struct Rivals final:idas3::Opponents{int number[6];int of_course(int,int n)const override{return number[n];}} rivals;for(int k=0;k<6;++k){r[4]=u32(course);r[5]=u32(k);rivals.number[k]=s32(t.cpu.call(0x0c133b40,kStack));}calls.original.clear();
            for(u32 k=0;k<31;++k)m.w8(0x0c31ca10+k,t.chance(40)?0:u32(t.rng()));const int selected=t.chance(60)?rivals.number[t.integer(0,2)]:-1;f.length=7;f.updates=t.integer(0,7);w(448,u32(selected));w(452,u32(course));w(480,cover);w(484,u32(f.updates));w(488,u32(f.on));w(556,kPane);
            same=t.compare(what="opponents",i,[&]{return call(0x0c132380);},[&]{m.w32(kSelf+552,idas3::beaten_signs(rivals,course,selected,m.at(0x0c31ca10,1)));if(f.on)screen.black(int(float(f.updates)/7*255.0f));screen.menu();return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& e){std::printf("original code stopped at %08X: %s\n",t.cpu.where,e.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu flat pictures of the menus",(unsigned long long)cases);t.report(0x0c111000,0x0c132500,summary,start);
}
