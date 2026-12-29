// needs: panels/results.cpp panels/numbers.cpp
// Compares panels/results.cpp: how the result panel is laid out, and what is drawn of it in every update.
//   panels_results_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/results.h"
using namespace verify;
namespace {
constexpr u32 kPanel=0x0d010000,kRecord=0x0d011000,kSheet=0x0d012000,kRows=0x0d020000,kModels=0x0d014000,kFlash=0x0d015000,kFlashTable=0x0d016000,kContext=0x0d017000,
    kNumber=0x0c0db880,kTime=0x0c0dc780,kNoTime=0x0c0dd380,kReal=0x0c0dbce0,kDrawNumber=0x0c0dbb20,kDrawTime=0x0c0dcb80,kDrawNoTime=0x0c0dd540,kDrawReal=0x0c0dbf80,
    kColour=0x0c1458c0,kFlashColour=0x0c0d7e60,kFlashShow=0x0d0f0100,kCopy=0x0c1d5400,kCopyDone=0x0c0d7e20;
struct Screen final:idas3::ResultScreenOut,idas3::ResultRows{
    Harness& t;CallLog& calls;RecordedSheet sheet;const idas3::ResultPanel& p;u32 next=kRows;
    Screen(Drawing& d,const idas3::ResultPanel& panel):t(d.t),calls(d.calls),sheet(d,kSheet),p(panel){}
    void show(int n)override{sheet.show(n);}void show_moved(int n,idas3::Spot by)override{sheet.show_moved(n,by);}void put(int n,idas3::Spot a)override{sheet.put(n,a);}
    idas3::Spot place_of(int n)override{return sheet.place_of(n);}void set_size(float w,float h)override{sheet.set_size(w,h);}
    void colour(u32 c)override{calls.made(kColour,kSheet,c);}
    void time(int row,int time)override{calls.made(kDrawTime,p.time[row],idas3::packed_time(u32(time)));}
    void no_time(int row)override{calls.made(kDrawNoTime,p.no_time[row]);}
    void number(u32 row,int digits,u32 packed)override{calls.made(kDrawNumber,row,digits,packed);}
    void gap(u32 packed)override{calls.made(kDrawReal,p.gap,packed);}
    void no_gap()override{calls.made(kDrawNoTime,p.no_gap);}
    void flash(u32 c)override{calls.made(kFlashColour,kFlash,c);calls.made(kFlashShow,kFlash+8);}
    // making the rows: the original asks for memory first, so every row lies behind the one before it
    u32 take(u32 size){const u32 a=next;next+=size;return a;}
    void row(u32 routine,u32 at,int digits,const idas3::Spot* places,int first,int second){
        CallLog::Call c{routine,at,u32(digits),u32(first),u32(second)};for(int i=0;i<digits;++i)for(float v:{places[i].x,places[i].y,places[i].z})c.push_back(as_bits(v));calls.readable.push_back(c);
    }
    void number(u32& made,int digits,const idas3::Spot* a,int zero)override{made=take(36);row(kNumber,made,digits,a,zero,0);}
    void time(u32& made,int digits,const idas3::Spot* a,int zero,int marks)override{made=take(68);row(kTime,made,digits,a,zero,marks);}
    void no_time(u32& made,int digits,const idas3::Spot* a,int dash,int marks)override{made=take(80);row(kNoTime,made,digits,a,marks,dash);}
    void real_number(u32& made,int digits,const idas3::Spot* a,int zero,int decimals)override{made=take(48);row(kReal,made,digits,a,zero,decimals);}
    void flash(idas3::ResultPanel& q)override{q.flash_copy=take(64);take(12);q.flash=kFlash;q.flash_colour=t.m.r32(kFlash+4);calls.made(kCopyDone,kFlash);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_results_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& p=overlay<idas3::ResultPanel>(m,kPanel);auto& s=overlay<idas3::ResultSheet>(m,kRecord);auto& r=t.cpu.r;
    t.regions={{kPanel,312,"panel"}};t.scratch.push_back({kRows,0x1000,"rows"});t.scratch.push_back({kContext,0x100,"error handling"});t.prepare();
    Drawing d{t};Screen screen{d,p};auto& calls=d.calls;d.sheet(kSheet);u32 next=kRows;
    for(u32 a:{0x0c021960u,kNumber,kTime,kNoTime,kReal,kDrawNumber,0x0c0219a0u,0x0c22688cu})calls.replace(a,-1);
    calls.replace(0x0c200b40,-1,1);calls.replace(0x0c145420,-1,kSheet);calls.replace(0x0c1d4fc0,-1,64);calls.replace(0x0c221fc0,-1,kContext);calls.replace(kCopy,-1,0);calls.replace(0x0c0d7bc0,-1,kFlash);
    calls.replace(kCopyDone,1);calls.replace({kDrawTime,kDrawReal,kColour,kFlashColour},2);calls.replace({kDrawNoTime,kFlashShow},1);
    d.on(0x0c021960,[&](Cpu& c){calls.returns(0x0c021960,next);next+=c.r[5];});
    d.on(kDrawNumber,[&](Cpu& c){d.note({kDrawNumber,c.r[4],m.r32(c.r[4]+4),c.r[5]});});
    const auto row=[&](u32 routine){d.on(routine,[&d,&m,&calls,routine](Cpu& c){          // iPolRealNum has one argument more in front
        const bool real=routine==kReal;const u32 n=real?c.r[6]:c.r[5],at=real?c.r[7]:c.r[6],stack=c.r[15]+(real?4:0);
        CallLog::Call call{routine,c.r[4],n,m.r32(stack),routine==kNumber?0:m.r32(stack+4)};for(u32 i=0;i<3*n;++i)call.push_back(m.r32(at+4*i));d.note(call);calls.returns(routine,c.r[4]);});};
    for(u32 a:{kNumber,kTime,kNoTime,kReal})row(a);
    m.w16(kFlashTable+24,8);m.w32(kFlashTable+28,kFlashShow);m.w32(kFlash,kFlashTable);m.w32(kFlash+4,0x80ffffff);m.w32(kSheet+60,kModels);m.w32(kModels+4,kModels+64);m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);m.w32(kContext+36,kContext+96);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,40);bool same=true;const char* what="";const u32 colour=u32(t.rng());
        if(which<3){                                        // a new panel
            next=kRows;screen.next=kRows+84;m.w32(kContext+4,kContext+32);
            for(u32 k=0;k<312;k+=4)m.w32(kPanel+k,u32(t.rng()));
            const u32 routine=which==0?0x0c0ef020:which==1?0x0c0eeda0:0x0c0ee600,table=which==0?0x0c3881d4:which==1?0x0c3881fc:0x0c388224;
            same=t.compare(what="new panel",i,[&]{r[4]=kPanel;t.cpu.call(routine,kStack);return 0u;},[&]{
                p.methods=table;p.sheet=kSheet;const auto corner=Drawing::place(kSheet,19);
                if(which==0)idas3::open_times_only(p,corner,screen);else if(which==1)idas3::open_time_attack_result(p,corner,screen);else idas3::open_race_result(p,corner,screen);return 0u;});
        }else{
            const auto points=[&]{return t.chance(90)?t.integer(0,1<<t.integer(1,29)):t.pick({0,9,10,99999999,100000000,999999999});};
            s.outcome=t.integer(0,2);s.sections=t.integer(0,4);for(auto& v:s.time)v=t.chance(20)?0:t.integer(1,3000000);s.gap=t.chance(80)?t.real(-1,1)*t.pick({0.3f,20.0f,9000.0f}):t.pick({0.0f,0.09f,-0.09f,0.1f});
            s.no_gap=t.chance(20);for(auto& v:s.points)v=points();s.bank=points();s.lost_points=u8(t.integer(0,2));s.circuit=t.integer(0,1);s.goal_reached=t.chance(50);s.part_offered=t.chance(80);
            for(u32 k=0;k<5;++k){p.time[k]=kRows+0x100+80*k;p.no_time[k]=kRows+0x300+80*k;p.points[k]=kRows+0x500+36*k;p.points_beyond[k]=kRows+0x600+36*k;}
            p.sheet=kSheet;p.reached[0]=kRows+0x700;p.reached[1]=kRows+0x740;p.lost[0]=kRows+0x780;p.lost[1]=kRows+0x7c0;p.gap=kRows+0x800;p.no_gap=kRows+0x840;p.flash=kFlash;p.flash_copy=kRows+0x880;
            p.section_label={t.real(-3,3),t.real(-2,2),0};p.lost_label={t.real(-3,3),t.real(-2,2),t.real(-1,1)};p.total_label={t.real(-3,3),t.real(-2,2),0};p.blink=t.integer(0,200);
            p.offer_updates=t.chance(60)?t.integer(0,150):t.pick({48,49,50,51,109,110,111});p.offer={t.chance(50)?t.real(-0.3f,0.1f):t.chance(20)?t.pick({0.0f,-0.2f}):t.real(-20,10),0.02f,0};p.flash_on=t.integer(0,1);p.flash_colour=u32(t.rng());p.flash_phase=t.integer(0,3);
            p.flash_opacity=t.chance(70)?t.integer(0,255):t.pick({223,224,4,5,6,255});
            const u32 routine=which<9?0x0c0ef220:which<16?0x0c0edfe0:which<24?0x0c0eefc0:0x0c0eec80;what="panel";
            same=t.compare(what,i,[&]{r[4]=kPanel;r[5]=colour;r[6]=kRecord;t.cpu.call(routine,kStack);return 0u;},[&]{
                if(which<9)idas3::draw_result_times(s,colour,screen);else if(which<16)idas3::draw_result_points(p,s,colour,screen);
                else if(which<24)idas3::draw_time_attack_result(p,s,colour,screen);else idas3::draw_race_result(p,s,colour,screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu result panels",(unsigned long long)cases);t.report(0x0c0ec1a0,0x0c0ef240,summary,start);
}
