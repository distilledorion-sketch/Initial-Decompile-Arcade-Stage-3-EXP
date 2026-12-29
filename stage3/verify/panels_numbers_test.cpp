// needs: panels/numbers.cpp
// Compares panels/numbers.cpp: how values are taken apart, and which picture is drawn where for every digit.
//   panels_numbers_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
using namespace verify;
namespace {constexpr u32 kRow=0x0d010000,kReal=0x0d011000,kPlaces=0x0d012000,kSheet=0x0d013000,kText=0x0d014000,kDigitTable=0x0d015000,kDrawDigit=0x0c0dbcc0;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_numbers_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRow,96,"number"},{kReal,12,"real number"},{kText,16,"text"}};t.prepare();
    Drawing d{t};RecordedSheet sheet{d,kSheet};auto& calls=d.calls;d.sheet(kSheet);m.w16(kDigitTable+16,0);m.w32(kDigitTable+20,kDrawDigit);
    auto& lead=overlay<idas3::Lead>(m,kRow);idas3::NumberRow& row=lead;auto& time=overlay<idas3::NoTimeRow>(m,kRow);auto& real=overlay<idas3::RealNumber>(m,kReal);
    const auto* places=reinterpret_cast<const idas3::Spot*>(m.at(kPlaces,4));auto& r=t.cpu.r;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const u32 shift=u32(t.integer(0,31)),value=t.chance(90)?u32(t.rng())>>shift:t.pick({0u,9u,10u,99999999u,100000000u,999999999u,0x80000000u,5999u,6000u,59999u,60000u,599999u,600000u,5999999u,6000000u});
        const auto call=[&](u32 routine){t.cpu.call(routine,kStack);return r[0];};
        for(u32 k=0;k<96;k+=4)m.w32(kRow+k,u32(t.integer(0,200)));
        for(u32 k=0;k<27;++k)m.w32(kPlaces+4*k,as_bits(t.real(-3,3)));
        row.methods=kDigitTable;row.places=kPlaces;row.sheet=kSheet;row.shown=t.chance(90)?t.integer(0,9):-1;row.zero=t.integer(0,60);row.width=t.real(0,2);row.height=t.real(0,2);
        row.right=t.chance(50)?0:t.real(-1,1);row.up=t.chance(50)?0:t.real(-1,1);
        const u32 packed=t.chance(80)?idas3::packed_decimal(s32(value)):u32(t.rng())>>shift;
        for(u32 k=0;k<16;k+=4)m.w32(kText+k,u32(t.rng()));
        const int which=t.integer(0,12);const char* what="";bool same=true;
        if(which==0)same=t.compare(what="decimal",i,[&]{r[4]=value;return call(0x0c156720);},[&]{return idas3::packed_decimal(s32(value));});
        else if(which==1)same=t.compare(what="time",i,[&]{r[4]=value;return call(0x0c1568a0);},[&]{return idas3::packed_time(value);});
        else if(which==2)same=t.compare(what="time as text",i,[&]{r[4]=kText;r[5]=value;call(0x0c156a40);return 0u;},[&]{idas3::time_text(reinterpret_cast<char*>(m.at(kText,1)),value);return 0u;});
        else if(which==3)same=t.compare(what="seconds",i,[&]{r[4]=value;return call(0x0c1569a0);},[&]{return idas3::packed_seconds(value);});
        else if(which==4)same=t.compare(what="split decimal",i,[&]{r[4]=kText;r[5]=value;call(0x0c0dd620);return 0u;},[&]{const auto s=idas3::split_decimal(value);m.w32(kText,u32(s.digits));m.w32(kText+4,s.low);m.w32(kText+8,s.high);return 0u;});
        else if(which==5)same=t.compare(what="number",i,[&]{r[4]=kRow;r[5]=packed;call(0x0c0dbb20);return 0u;},[&]{idas3::draw_number(row,places,packed,sheet);return 0u;});
        else if(which==6){const int n=t.integer(-1,8);same=t.compare(what="no number",i,[&]{r[4]=kRow;r[5]=u32(n);call(0x0c0dbc40);return 0u;},[&]{idas3::draw_no_number(row,places,n,sheet);return 0u;});}
        else if(which==7){real={kRow,t.integer(1,8),t.integer(0,4)};same=t.compare(what="real number",i,[&]{r[4]=kReal;r[5]=packed;call(0x0c0dbf80);return 0u;},[&]{idas3::draw_real_number(real,row,places,packed,sheet);return 0u;});}
        else if(which<10){
            time.most=t.pick({7,7,7,6,5,8});time.marks=t.chance(80)?t.integer(0,40):-1;time.marks_at={t.real(-3,3),t.real(-2,2),t.real(-1,1)};time.marks_width=t.real(0,2);time.marks_height=t.real(0,2);time.dash=t.integer(0,40);
            time.dash_width=t.real(0,2);time.dash_height=t.real(0,2);
            if(which==8)same=t.compare(what="time on the screen",i,[&]{r[4]=kRow;r[5]=packed;call(0x0c0dcb80);return 0u;},[&]{idas3::draw_time(time,places,packed,sheet);return 0u;});
            else same=t.compare(what="no time",i,[&]{r[4]=kRow;call(0x0c0dd540);return 0u;},[&]{idas3::draw_no_time(time,places,sheet);return 0u;});
        }else{
            lead.places_used=t.integer(1,8);lead.decimals=t.integer(0,3);lead.updates=t.integer(0,200);lead.sign={t.real(-3,3),t.real(-2,2),t.real(-1,1)};
            const float metres=t.chance(80)?t.real(-1,1)*t.pick({0.3f,20.0f,500.0f,9999.0f}):t.pick({0.0f,-0.0f,0.09f,-0.09f,0.1f,-0.1f,100.0f});
            if(which==12)same=t.compare(what="no lead",i,[&]{r[4]=kRow;call(0x0c0dce80);return 0u;},[&]{idas3::draw_no_lead(lead,sheet);return 0u;});
            else same=t.compare(what="lead",i,[&]{r[4]=kRow;t.cpu.fr[4]=as_bits(metres);call(0x0c0dcf40);return 0u;},[&]{idas3::draw_lead(lead,places,metres,sheet,sheet);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu numbers",(unsigned long long)cases);t.report(0x0c0db740,0x0c0dd700,summary,start);
}
