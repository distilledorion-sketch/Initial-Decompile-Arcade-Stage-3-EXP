// needs: panels/title.cpp panels/numbers.cpp
// Compares the title before a race with panels/title.cpp: how the names come in, and every picture on the page of all three kinds.
//   panels_title_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../panels/title.h"
using namespace verify;
namespace {
constexpr u32 kTitle=0x0d010000,kWords=0x0d010200,kSheet=0x0d010300,kSheetTable=0x0d010400,kTexts=0x0d010800,kTextTable=0x0d010900,kDigits=0x0d011000,kDigitTable=0x0d011800,kNumbers=0x0d012000,
    kShow=0x0d0f0000,kMoved=0x0d0f0010,kPlaceOf=0x0d0f0020,kDrawText=0x0d0f0030,kClear=0x0d0f0040,kApply=0x0d0f0050,
    kBegin=0x0c145a00,kBeside=0x0c145ae0,kPicture=0x0c145c00,kEnd=0x0c1f65c0,kNumber=0x0c0dbf80,kColour=0x0c0d7e60,kPlaceText=0x0c0c6c20,kWrite=0x0c0c68e0,kTextColour=0x0c0c6dc0,kRace=0x0c31c99c,kNoBoost=0x0c16de40;
idas3::Spot place_of(int n){return {float(n)*0.03f-1,1.5f-float(n%7)*0.4f,-0.1f+float(n%3)*0.01f};}
struct Page final:idas3::TitleSheet,idas3::TitleText,idas3::VersusNumbers,idas3::DigitPictures{
    CallLog& calls;explicit Page(CallLog& c):calls(c){}
    void show(int n)override{calls.made(kShow,kSheet,n);}void show_moved(int n,idas3::Spot p)override{calls.made(kMoved,kSheet,n,as_bits(p.x),as_bits(p.y),as_bits(p.z));}
    void put(int,idas3::Spot)override{throw Fault("not used");}idas3::Spot place_of(int n)override{return ::place_of(n);}void set_size(float,float)override{throw Fault("not used");}
    void picture(int n,idas3::Spot p,float w,float h)override{calls.made(kPicture,kSheet,n,as_bits(p.x),as_bits(p.y),as_bits(p.z));if(w!=1||h!=1)throw Fault("another size");}
    void show_beside(int n,int anchor,float x,float y)override{calls.made(kBeside,kSheet,n,anchor,as_bits(x),as_bits(y));}
    void write(int w,int name,float x,float y,u32 colour)override{calls.made(kWrite,kTexts+16*w,kTitle+84+16*name,as_bits(x),as_bits(y),colour);}
    void add(int w,int name,float x,float y)override{calls.made(kWrite,kTexts+16*w,kTitle+84+16*name,as_bits(x),as_bits(y),1);}
    void draw(int which)override{calls.made(kDrawText,kTexts+16*which,777);}void draw(int which,u32 packed)override;
    void colour(int d,u32 argb)override{calls.made(kColour,kDigits+16*d,argb);calls.made(kApply,kDigits+16*d);}
};
}
struct Numbers final:idas3::VersusNumbers{CallLog& calls;explicit Numbers(CallLog& c):calls(c){}void draw(int which,u32 packed)override{calls.made(kNumber,kNumbers+16*which,packed);}};
void Page::draw(int,u32){}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_title_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kTitle,264,"title"}};t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    // The matrix routines: only places ever go through them.
    std::vector<std::array<float,3>> at(1);u32 anchor=0;
    calls.replace({0x0c1fcc60,0x0c1f6610,kEnd,0x0c1f6ac0,0x0c1fd060,0x0c1f64a0,0x0c1fbd60,kBegin,kBeside,kPicture,kMoved,kPlaceOf,kPlaceText,kWrite,kTextColour,kClear,0x0c0c6ca0},-1);
    on(0x0c1fcc60,[&](Cpu&){at.push_back({0,0,0});});on(0x0c1f6610,[&](Cpu&){at.push_back(at.back());});on(kEnd,[&](Cpu&){at.pop_back();if(at.empty())throw Fault("too many pops");});
    on(0x0c1f6ac0,[&](Cpu& c){for(u32 i=0;i<3;++i)at.back()[i]+=as_float(c.fr[4+i]);});on(0x0c1fd060,[&](Cpu& c){for(u32 i=0;i<3;++i)at.back()[i]+=m.rf(c.r[4]+4*i);});on(0x0c1f64a0,[&](Cpu& c){for(u32 i=0;i<3;++i)at.back()[i]+=m.rf(c.r[4]+4*i);});
    on(0x0c1fbd60,[&](Cpu& c){for(u32 i=0;i<3;++i)m.wf(c.r[4]+4*i,at.back()[i]);});
    on(kBegin,[&](Cpu& c){anchor=c.r[5];at.push_back({0,0,0});});on(kBeside,[&](Cpu& c){calls.original.push_back({kBeside,c.r[4],c.r[5],anchor,as_bits(at.back()[0]),as_bits(at.back()[1])});});
    on(kPicture,[&](Cpu& c){calls.original.push_back({kPicture,c.r[4],c.r[5],m.r32(c.r[6]),m.r32(c.r[6]+4),m.r32(c.r[6]+8)});});
    on(kMoved,[&](Cpu& c){calls.original.push_back({kMoved,c.r[4],c.r[5],m.r32(c.r[6]),m.r32(c.r[6]+4),m.r32(c.r[6]+8)});});
    on(kPlaceOf,[&](Cpu& c){const auto p=place_of(s32(c.r[5]));m.wf(c.r[2],p.x);m.wf(c.r[2]+4,p.y);m.wf(c.r[2]+8,p.z);});
    // Writing: a place, a colour, then the text. A text that is not cleared first keeps its colour.
    u32 x=0,y=0,colour=1;on(kPlaceText,[&](Cpu& c){x=c.fr[4];y=c.fr[5];colour=1;});on(kTextColour,[&](Cpu& c){colour=c.r[5];});
    on(kWrite,[&](Cpu& c){calls.original.push_back({kWrite,c.r[4],c.r[5],x,y,colour});});
    calls.replace(kShow,2);calls.replace(kDrawText,2);calls.replace(kNumber,2);calls.replace(kColour,2);calls.replace(kApply,1);calls.replace(kNoBoost,-1);
    const auto entry=[&](u32 table,u32 slot,u32 routine){m.w16(table+slot,0);m.w32(table+slot+4,routine);};
    entry(kSheetTable,40,kShow);entry(kSheetTable,56,kMoved);entry(kSheetTable,72,kPlaceOf);m.w32(kSheet,kSheetTable);entry(kTextTable,16,kDrawText);entry(kTextTable,40,kClear);m.w32(kTexts,kTextTable);m.w32(kTexts+16,kTextTable);
    // making the page: only the numbers matter here
    calls.replace(0x0c14b880,-1);calls.replace(0x0c021960,-1);calls.replace(0x0c0d7e20,-1);u32 made=0,numbers_made=0;calls.replace(0x0c0d7bc0,-1);calls.replace(0x0c0dbce0,-1);
    on(0x0c0d7bc0,[&](Cpu&){calls.returns(0x0c0d7bc0,kDigits+16*made++);});on(0x0c0dbce0,[&](Cpu&){calls.returns(0x0c0dbce0,kNumbers+16*numbers_made++);});m.w32(kSheet+60,kSheet+0x80);
    entry(kDigitTable,24,kApply);for(u32 i=0;i<11;++i)m.w32(kDigits+16*i,kDigitTable);m.w32(kWords+4,kSheet);
    auto& title=overlay<idas3::TitleScreen>(m,kTitle);auto& words=overlay<idas3::CourseWords>(m,kWords);const auto* path=reinterpret_cast<const idas3::NamePlace*>(m.at(0x0c31ee90,4));const auto* rivals=reinterpret_cast<const idas3::RivalRace*>(m.at(0x0c2fc77c,4));
    Page page{calls};Numbers numbers{calls};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<264;k+=4)m.w32(kTitle+k,u32(t.integer(0,300)));
        title.words=kWords;title.sheet=kSheet;title.own_text=kTexts;title.other_text=kTexts+16;title.path=0x0c31ee90;title.unknown_56=777;title.updates=t.integer(-1,140);title.phase=t.pick({0,1,1,1,1,2});title.x=t.real(-1,1);title.y=t.real(-1,1);
        for(auto* p:{&title.own,&title.other})*p={t.real(-700,700),t.real(-5,5),0};for(int& n:title.letters_in)n=t.integer(0,6);title.shown_for=t.pick({0,50,99,100,101,102,129,130,131,200});title.own_step=t.integer(0,82);title.other_step=t.integer(0,82);title.emblem=t.integer(-1,70);
        for(u32 k=0;k<6;++k){title.number[k]=kNumbers+16*k;title.value[k]=t.integer(0,9999);}for(u32 k=0;k<11;++k)title.digit[k]=kDigits+16*k;title.digit_opacity=t.pick({0,8,240,247,248,255,t.integer(0,255)});
        idas3::TitleRace race{t.pick({0,1,2}),t.integer(0,8),t.integer(0,1),t.integer(0,1),t.integer(0,1)};words.rival=t.chance(70)?t.integer(0,30):-1;const int model=t.integer(0,17);const bool boost_off=t.chance(50);
        if(words.rival<0&&race.mode!=2)race.mode=2;
        m.w32(kRace,u32(race.mode));m.w32(kRace+4,u32(race.course));m.w32(kRace+8,u32(race.night));m.w32(kRace+12,u32(race.backwards));m.w32(kRace+32,u32(race.wet));m.w32(kRace+28,u32(model));calls.returns(kNoBoost,boost_off);
        const auto run=[&](u32 routine){return [&,routine]{at.assign(1,{0,0,0});r[4]=kTitle;t.cpu.call(routine,kStack);if(at.size()!=1)throw Fault("a matrix was left behind");return 0u;};};
        const char* what="";bool same=true;
        switch(i%7){
        case 0:same=t.compare(what="names against a rival",i,run(0x0c14c1e0),[&]{idas3::update_title(title,path,page);return 0u;});break;
        case 1:same=t.compare(what="names and numbers",i,run(0x0c14d4c0),[&]{idas3::update_versus_title(title,path,page,page);return 0u;});break;
        case 2:case 3:same=t.compare(what="title against a rival",i,run(0x0c14c380),[&]{idas3::draw_rival_title(title,words,rivals,race,page,page);return 0u;});break;
        case 4:same=t.compare(what="title for two cabinets",i,run(0x0c14d560),[&]{idas3::draw_versus_title(title,words,rivals,race,boost_off,page,numbers,page);return 0u;});break;
        case 5:same=t.compare(what="title of a time attack",i,run(0x0c14d900),[&]{idas3::draw_time_attack_title(title,words,rivals,race,model,page);return 0u;});break;
        case 6:{
            const int wins=t.pick({0,t.integer(0,9999)}),losses=t.pick({0,t.integer(0,9999)}),races=t.pick({0,t.integer(1,9999)}),won=t.integer(0,races);
            m.w32(0x0c31cb6c,u32(wins));m.w32(0x0c31cb70,u32(losses));m.w32(kStack+4,u32(races));m.w32(kStack+8,u32(won));made=numbers_made=0;
            same=t.compare(what="numbers of both players",i,[&]{r[4]=kTitle;t.cpu.call(0x0c14c4c0,kStack);return 0u;},[&]{title.methods=0x0c38ab0c;for(int k=0;k<11;++k)page.colour(k,0xffffff);idas3::start_versus_numbers(title,wins,losses,races,won);return 0u;});
        }break;
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu titles",(unsigned long long)cases);t.report(0x0c14b700,0x0c14d980,summary,start);
}
