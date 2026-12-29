// For the tests of panels3d: notes which models the original draws, where, how large and in which shade, and what the readable version asks for, as the same calls.
#pragma once
#include "calls.h"
#include "compare.h"
#include "../panels3d/choices.h"

namespace verify {
struct Stage3d final:idas3::MenuPages{
    static constexpr u32 kSelf=0x0d010000,kManager=0x0d3f0000,kBanks=0x0d400000,kModels=0x0d500000,kGetManager=0x0c1baf40,kGetBank=0x0c1bb6e0,kSelect=0x0c05a8e0,kSubmit=0x0c1d7120,kEdit=0x0c1b8240,
        kEditMaterial=0x0c1b8540,kSetCorner=0x0c1b81c0,kCopy=0x0c1d5400,kApply=0x0c1b8fe0,kProjection=0x0c1b90e0,kNotice=0x0c1be520,kPush=0x0c1f6610,kPop=0x0c1f65c0,kMove=0x0c1f6ac0,kMoveBy=0x0c1fd060,kScale=0x0c1f69d0,
        kGlow=0x01000000,kPaint=0x80000000;
    Harness& t;CallLog calls;std::vector<idas3::Placement> matrix{1};std::map<u32,u32> shade_of,table;u32 angle=0;
    explicit Stage3d(Harness& h):t(h),calls(h.cpu){
        calls.replace({kGetBank,kSelect,kSubmit,kEdit,kEditMaterial,kCopy,kApply,kProjection,kPush,kPop,kMove,kMoveBy,kScale},-1);calls.replace(kGetManager,-1,kManager);calls.replace(kNotice,1);calls.replace(kSetCorner,3);
        on(kGetBank,[this](Cpu& c){if(c.r[4]!=kManager)throw Fault("wrong manager");calls.returns(kGetBank,kBanks+c.r[5]*0x100);});
        on(kSelect,[this](Cpu& c){if(c.r[4]!=kBanks+(c.r[5]>>16)*0x100)throw Fault("a model from the wrong set");calls.returns(kSelect,kModels+(c.r[5]>>16)*0x1000+(c.r[5]&0xffff)*16);});
        on(kCopy,[this](Cpu& c){calls.returns(kCopy,c.r[4]);});
        on(kEdit,[this](Cpu& c){if(!table.count(c.r[4])||c.r[6])throw Fault("unknown shade");shade_of[c.r[5]]=table[c.r[4]];});
        on(kEditMaterial,[this](Cpu& c){
            const u32 a=t.m.r32(c.r[4]+4),b=t.m.r32(c.r[4]+8);
            if(c.r[6]==6&&a==b&&a==(a&255)*0x01010101)shade_of[c.r[5]]=kGlow|(a&255);else if(c.r[6]==2&&a>>24==255)shade_of[c.r[5]]=kPaint|(a&0xffffff);else throw Fault("unknown change of a material");
        });
        on(kApply,[this](Cpu& c){calls.original.push_back({kApply,c.r[4],angle});angle=0;});on(kProjection,[this](Cpu& c){if(c.r[4]!=kSelf)throw Fault("wrong object");angle=c.r[5];});
        on(kPush,[this](Cpu& c){if(c.r[4])throw Fault("push of a matrix");matrix.push_back(matrix.back());});on(kPop,[this](Cpu& c){const u32 n=c.r[4]>1?c.r[4]:1;for(u32 i=0;i<n;++i)matrix.pop_back();if(matrix.empty())throw Fault("too many pops");});
        on(kMove,[this](Cpu& c){auto& p=matrix.back();p=p.moved(as_float(c.fr[4]),as_float(c.fr[5]),as_float(c.fr[6]));});
        on(kMoveBy,[this](Cpu& c){auto& p=matrix.back();p=p.moved(t.m.rf(c.r[4]),t.m.rf(c.r[4]+4),t.m.rf(c.r[4]+8));});
        on(kScale,[this](Cpu& c){if(c.fr[6]!=0x3f800000)throw Fault("depth is scaled");auto& p=matrix.back();p=p.sized(as_float(c.fr[4]),as_float(c.fr[5]));});
        on(kSubmit,[this](Cpu& c){const u32 n=c.r[4]-kModels;calls.original.push_back(shown(n>>12,n>>4&0xff,shade_of[c.r[4]],matrix.back()));shade_of.erase(c.r[4]);});
    }
    void on(u32 routine,std::function<void(Cpu&)> f){t.cpu.watches.push_back({routine,f});}
    static CallLog::Call shown(u32 set,u32 number,u32 shade,const idas3::Placement& p){return {kSubmit,set,number,shade,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(p.width),as_bits(p.height)};}
    bool same(const char* what,u64 i){
        if(matrix.size()!=1){std::printf("a matrix was left behind in %s %llu\n",what,(unsigned long long)i);return false;}matrix.assign(1,{});shade_of.clear();return calls.same(what,i);
    }
    // the readable side
    std::map<int,u32> shade_table;                         // Shade -> the original's colour table
    void shades(std::initializer_list<std::pair<idas3::Shade,u32>> list){table.clear();shade_table.clear();for(const auto& s:list){table[s.second]=u32(s.first);shade_table[int(s.first)]=s.second;}}
    void start(int view)override{calls.made(kApply,kSelf,view);}
    void show(idas3::MenuModel m,idas3::Placement p,idas3::Shade s)override{calls.readable.push_back(shown(m.set,m.number,u32(s),p));}
    void grey(idas3::Shade s,int level)override{for(u32 i=0;i<4;++i)calls.made(kSetCorner,shade_table.at(int(s)),i,0xff000000|u32(level)*0x010101);}
    void show_glowing(idas3::MenuModel m,idas3::Placement p,int strength)override{calls.readable.push_back(shown(m.set,m.number,kGlow|u32(strength),p));}
    void show_coloured(idas3::MenuModel m,idas3::Placement p,u32 rgb)override{calls.readable.push_back(shown(m.set,m.number,kPaint|rgb,p));}
    void notice()override{calls.made(kNotice,kSelf+0x8000);}
};
}   // namespace verify
