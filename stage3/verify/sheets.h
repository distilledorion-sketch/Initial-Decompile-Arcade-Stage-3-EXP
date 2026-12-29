// For the tests of panels: notes what the original draws on a sheet of pictures, and what the readable version asks for, as the same calls.
#pragma once
#include "calls.h"
#include "compare.h"
#include "../panels/numbers.h"

namespace verify {
struct Drawing{
    // Routines of a sheet are reached through its table. Its adjustment is 8, so that a routine called with the wrong object shows.
    static constexpr u32 kTable=0x0d0e0000,kShow=0x0d0f0000,kMoved=0x0d0f0010,kPlaceOf=0x0d0f0020,kPut=0x0d0f0030,kGlyph=0x0c145c00,kSize=0x0c145900;
    Harness& t;CallLog calls;float at[3]{},size[2]{1,1};
    explicit Drawing(Harness& h):t(h),calls(h.cpu){
        for(u32 e:{40u,56u,72u,80u}){t.m.w16(kTable+e,8);t.m.w32(kTable+e+4,e==40?kShow:e==56?kMoved:e==72?kPlaceOf:kPut);}
        calls.replace(kShow,2);calls.replace({kMoved,kPlaceOf,kPut,kGlyph,kSize},-1);
        on(kMoved,[this](Cpu& c){note({kMoved,c.r[4]-8,c.r[5],word(c.r[6]),word(c.r[6]+4),word(c.r[6]+8),c.r[7]});});
        on(kPlaceOf,[this](Cpu& c){const auto p=place(c.r[4]-8,s32(c.r[5]));t.m.w32(c.r[2],as_bits(p.x));t.m.w32(c.r[2]+4,as_bits(p.y));t.m.w32(c.r[2]+8,as_bits(p.z));});
        on(kPut,[this](Cpu& c){note({kPut,c.r[4]-8,c.r[5],word(c.r[15]),word(c.r[15]+4),word(c.r[15]+8)});});
        on(kSize,[this](Cpu& c){note({kSize,c.r[4],c.fr[4],c.fr[5]});});
        // The matrix routines: only a place and a size ever go through them.
        calls.replace({0x0c1fcc60,0x0c1fd060,0x0c1f6ac0,0x0c1f69d0,0x0c1fbd60,0x0c1f65c0},-1);
        on(0x0c1fcc60,[this](Cpu&){at[0]=at[1]=at[2]=0;size[0]=size[1]=1;});
        on(0x0c1fd060,[this](Cpu& c){for(u32 i=0;i<3;++i)at[i]+=t.m.rf(c.r[4]+4*i);});
        on(0x0c1f6ac0,[this](Cpu& c){for(u32 i=0;i<3;++i)at[i]+=as_float(c.fr[4+i]);});
        on(0x0c1f69d0,[this](Cpu& c){size[0]*=as_float(c.fr[4]);size[1]*=as_float(c.fr[5]);});
        on(kGlyph,[this](Cpu& c){note({kGlyph,c.r[4],c.r[5],as_bits(at[0]),as_bits(at[1]),as_bits(at[2]),as_bits(size[0]),as_bits(size[1])});});
    }
    void on(u32 routine,std::function<void(Cpu&)> f){t.cpu.watches.push_back({routine,f});}
    void note(CallLog::Call c){calls.original.push_back(c);}
    void sheet(u32 address){t.m.w32(address,kTable);}
    u32 word(u32 a){return t.m.r32(a);}
    static idas3::Spot place(u32 sheet,int picture){return {float(picture)*0.25f-3,float(sheet>>8&15)*0.5f-float(picture%7),-0.15f+float(picture%3)*0.01f};}
};
// The readable version's side of one sheet.
struct RecordedSheet final:idas3::Sheet,idas3::DigitScreen{
    Drawing& d;u32 at;RecordedSheet(Drawing& drawing,u32 address):d(drawing),at(address){}
    void show(int n)override{d.calls.made(Drawing::kShow,at+8,n);}
    void show_moved(int n,idas3::Spot p)override{d.calls.made(Drawing::kMoved,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z),0);}
    void put(int n,idas3::Spot p)override{d.calls.made(Drawing::kPut,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z));}
    idas3::Spot place_of(int n)override{return Drawing::place(at,n);}
    void set_size(float w,float h)override{d.calls.made(Drawing::kSize,at,as_bits(w),as_bits(h));}
    void picture(int n,idas3::Spot p,float w,float h)override{d.calls.made(Drawing::kGlyph,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(w),as_bits(h));}
};
}   // namespace verify
