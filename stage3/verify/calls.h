// For code that mostly calls other code (screens, phases): replace the routines it calls, note every call with its
// arguments, and require the readable version to make the same calls in the same order.
#pragma once
#include "sh4_test_cpu.h"
#include <map>

namespace verify {
struct CallLog{
    using Call=std::vector<sh4::u32>;               // address, then the arguments that were checked
    sh4::Cpu& cpu;std::vector<Call> original,readable;std::map<sh4::u32,sh4::u64> seen;
    explicit CallLog(sh4::Cpu& c):cpu(c){}
    // Do not run this routine; it returns `result`. `arguments` = how many of r4.. to compare; -1 = do not note the call.
    void replace(sh4::u32 routine,int arguments,sh4::u32 result=0){
        cpu.stubs.push_back({routine,result});if(arguments<0)return;
        cpu.watches.push_back({routine,[this,routine,arguments](sh4::Cpu& c){Call call{routine};for(int i=0;i<arguments;++i)call.push_back(c.r[4+i]);original.push_back(call);++seen[routine];}});
    }
    void replace(std::initializer_list<sh4::u32> routines,int arguments,sh4::u32 result=0){for(sh4::u32 r:routines)replace(r,arguments,result);}
    void returns(sh4::u32 routine,sh4::u32 result){for(auto& s:cpu.stubs)if(s.first==routine){s.second=result;return;}throw sh4::Fault("no such replacement");}
    // Let the original really run a replaced routine for a while (allowed), or replace it again.
    void allow(sh4::u32 routine,bool allowed){
        const sh4::u32 from=allowed?routine:routine|1,to=allowed?routine|1:routine;
        for(auto& s:cpu.stubs)if(s.first==from)s.first=to;
        for(auto& w:cpu.watches)if(w.first==from)w.first=to;
    }
    template<class... A>void made(sh4::u32 routine,A... arguments){readable.push_back({routine,static_cast<sh4::u32>(arguments)...});}
    bool same(const char* what,sh4::u64 index){
        const bool ok=original==readable;
        if(!ok){
            std::printf("DIFFERENT CALLS in %s %llu\n",what,(unsigned long long)index);
            for(const auto* list:{&original,&readable}){std::printf(list==&original?"  original:":"  readable:");for(const Call& c:*list){std::printf(" %08X",c[0]);if(c.size()>1){std::printf("(");for(std::size_t i=1;i<c.size();++i)std::printf(i>1?",%X":"%X",c[i]);std::printf(")");}}std::puts("");}
        }
        original.clear();readable.clear();return ok;
    }
};
}   // namespace verify
