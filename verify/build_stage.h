// For routines that build a screen. Nearly everything they call creates pictures or objects, so all of it is replaced: whoever asks for an
// object gets the same harmless one. What is left is what the screen starts with, and only that is compared.
#pragma once
#include "calls.h"
#include "compare.h"
namespace verify {
struct BuildStage {
    static constexpr u32 kSelf=0x0d100000,kObject=0x0d200000,kMethods=0x0d210000,kMethod=0x0d220000;     // the last: every method of every object
    Harness& t;Memory& m;CallLog calls{t.cpu};
    std::vector<std::pair<u32,u32>> real{{0x0c192560,0x0c192a40},{0x0c1346a0,0x0c1346c0},{0x0c134680,0x0c1346a0}};         // these run: how long each menu lasts; setting and reading the clock
    std::vector<std::pair<u32,u32>> tested;                                                                                 // the routines under test: nothing inside them is replaced
    explicit BuildStage(Harness& h):t(h),m(h.m){
        t.prepare();calls.replace(kMethod,-1,kObject);
        for(u32 o=0;o<0x2000;o+=4)m.w32(kObject+o,kMethods);
        for(u32 o=0;o<0x1000;o+=8){m.w16(kMethods+o,0);m.w32(kMethods+o+4,kMethod);}
    }
    // Replaces everything the routine between these addresses calls, except `real`: it reads the constants the code loads, and its branches.
    // Constants that stand between the instructions can look like a branch into the middle of a tested routine: such a target is left alone.
    void replace_calls(u32 first,u32 end){
        tested.push_back({first,end});
        auto& stubs=t.cpu.stubs;stubs.erase(std::remove_if(stubs.begin(),stubs.end(),[&](const auto& s){return s.first>first&&s.first<end;}),stubs.end());
        const auto add=[&](u32 to){
            if(to<0x0c020000||to>=0x0c230000||(to&1)||(to>=first&&to<end))return;
            for(const auto& r:tested)if(to>r.first&&to<r.second)return;
            for(const auto& r:real)if(to>=r.first&&to<r.second)return;
            for(const auto& s:t.cpu.stubs)if((s.first&~1u)==to)return;
            t.cpu.stubs.push_back({to,kObject});
        };
        for(u32 pc=first;pc<end;pc+=2){
            const u32 w=m.r16(pc);
            if(w>>12==0xd){const u32 at=((pc+4)&~3u)+(w&0xff)*4;if(at<end+0x400)add(m.r32(at));}
            if(w>>12==0xb)add(pc+4+u32(s32(w<<20)>>19));
        }
    }
    // Note this call, and what it returns. `arguments` as in CallLog::replace.
    void note(u32 routine,int arguments,u32 result=kObject){
        auto& stubs=t.cpu.stubs;stubs.erase(std::remove_if(stubs.begin(),stubs.end(),[&](const auto& s){return s.first==routine;}),stubs.end());
        calls.replace(routine,arguments,result);
    }
    // Run the original, take everything back, run the readable version: the fields must agree. A word of the screen itself that is written but not
    // compared is reported, unless it is a pointer to something that was built or lies in `ignored`.
    bool same(const char* what,u64 index,const std::vector<Region>& fields,const std::vector<Region>& ignored,const std::function<u32()>& original,const std::function<u32()>& readable){
        const auto inside=[](const std::vector<Region>& list,u32 a){for(const Region& r:list)if(a>=r.address&&a<r.address+r.size)return true;return false;};
        m.journal.clear();m.journalling=true;const u32 expected=original();m.journalling=false;
        for(const auto& w:m.journal){
            if(inside(fields,w.address)||inside(ignored,w.address)||inside(t.scratch,w.address))continue;
            if(w.address>=kObject&&w.address<kMethod)continue;                                        // the harmless object
            if(w.address>=0x0cb53400&&w.address<0x0cb53800)continue;                                // exception records
            if(w.size==4&&m.r32(w.address)==kObject)continue;
            std::printf("%s %llu: %08X (+%u) = %X is not compared\n",what,(unsigned long long)index,w.address,w.address-kSelf,w.size==4?m.r32(w.address):m.r8(w.address));return false;
        }
        std::vector<std::vector<u8>> left;for(const Region& r:fields){const u8* p=m.at(r.address,1);left.emplace_back(p,p+r.size);}
        m.undo();const u32 actual=readable();++t.compared;bool ok=expected==actual;
        if(!ok)std::printf("MISMATCH in %s %llu: returned %X, readable %X\n",what,(unsigned long long)index,expected,actual);
        for(std::size_t i=0;i<fields.size();++i){
            const u8* p=m.at(fields[i].address,1);
            for(u32 o=0;o<fields[i].size;++o)if(p[o]!=left[i][o]){std::printf("MISMATCH in %s %llu, %s +%u: original %02X, readable %02X\n",what,(unsigned long long)index,fields[i].name,o,left[i][o],p[o]);ok=false;}
        }
        return calls.same(what,index)&&ok;
    }
};
}   // namespace verify
