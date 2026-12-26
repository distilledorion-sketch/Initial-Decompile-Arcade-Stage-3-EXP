// Shared by the tests: run an original routine and its readable version on the same memory and compare what they leave.
#pragma once
#include "sh4_test_cpu.h"
#include "../driving/car_state.h"
#include <chrono>
#include <cstdlib>
#include <functional>
#include <random>

namespace verify {
using namespace sh4;
constexpr u32 kStack=0x0dff0000,kMatrixStack=0x0d000000,kMatrixStackHeader=0x0c98ad0c;
struct Region{u32 address,size;const char* name;};
#ifndef IDAS3_OVERLAY
#define IDAS3_OVERLAY
template<class T>T& overlay(Memory& m,u32 address){note_layout<T>(address);return *reinterpret_cast<T*>(m.at(address,4));}
#endif

struct Harness{
    Memory m;Cpu cpu{m};std::mt19937 rng;std::unordered_set<u32> covered;u64 compared=0;
    std::vector<Region> regions;            // compared byte for byte
    std::vector<Region> scratch;            // the original's private workspace: may be written, is not compared
    std::vector<std::vector<u8>> before,original;

    float real(float lo,float hi){return std::uniform_real_distribution<float>(lo,hi)(rng);}
    int integer(int lo,int hi){return std::uniform_int_distribution<int>(lo,hi)(rng);}
    bool chance(int percent){return integer(1,100)<=percent;}
    template<class T>T pick(std::initializer_list<T> v){return *(v.begin()+integer(0,int(v.size())-1));}

    void prepare(){
        scratch.push_back({kStack-0x2000,0x2000,"stack"});
        scratch.push_back({kMatrixStackHeader,12,"matrix stack header"});scratch.push_back({kMatrixStack,0x1000,"matrix stack"});
        m.w32(kMatrixStackHeader,0x00200000);m.w32(kMatrixStackHeader+4,kMatrixStack);m.w32(kMatrixStackHeader+8,kMatrixStack);
        cpu.coverage=&covered;before.resize(regions.size());original.resize(regions.size());
    }
    // `run_original` sets registers and calls; `run_readable` does the same work with the readable code. Both return a
    // value that must also agree (return 0 if there is nothing to compare).
    bool compare(const char* what,u64 index,const std::function<u32()>& run_original,const std::function<u32()>& run_readable){
        for(std::size_t i=0;i<regions.size();++i){u8* p=m.at(regions[i].address,4);before[i].assign(p,p+regions[i].size);}
        layouts.begin();m.journal.clear();m.journalling=true;const u32 expected=run_original();m.journalling=false;
        for(const auto& w:m.journal){
            bool known=false;
            for(const auto* list:{&regions,&scratch})for(const Region& r:*list)known|=w.address>=r.address&&w.address<r.address+r.size;
            if(!known){std::printf("%s %llu: original wrote outside the compared memory: %08X\n",what,(unsigned long long)index,w.address);return false;}
        }
        for(std::size_t i=0;i<regions.size();++i){u8* p=m.at(regions[i].address,4);original[i].assign(p,p+regions[i].size);std::memcpy(p,before[i].data(),regions[i].size);}
        const u32 actual=run_readable();++compared;layouts.end();
        bool same=expected==actual;if(!same)std::printf("MISMATCH in %s %llu: returned %08X, readable %08X\n",what,(unsigned long long)index,expected,actual);
        for(std::size_t i=0;i<regions.size();++i){
            const u8* p=m.at(regions[i].address,4);if(!std::memcmp(p,original[i].data(),regions[i].size))continue;
            same=false;std::printf("MISMATCH in %s %llu, %s:\n",what,(unsigned long long)index,regions[i].name);int shown=0;
            for(u32 o=0;o<regions[i].size&&shown<14;o+=4){u32 a,b,c;std::memcpy(&a,original[i].data()+o,4);std::memcpy(&b,p+o,4);std::memcpy(&c,before[i].data()+o,4);
                if(a!=b){++shown;std::printf("  +%u (%08X): before %08X (%g)  original %08X (%g)  readable %08X (%g)\n",o,regions[i].address+o,c,as_float(c),a,as_float(a),b,as_float(b));}}
        }
        return same;
    }
    void report(u32 first,u32 end,const char* summary,std::chrono::steady_clock::time_point start){
        const double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
        u64 inside=0;for(u32 pc:covered)inside+=pc>=first&&pc<end;
        std::printf("PASS: %s, all byte-identical (%llu comparisons, %.1f s)\n",summary,(unsigned long long)compared,seconds);
        std::printf("original instructions executed: %llu in this routine, %zu including helpers\n",(unsigned long long)inside,covered.size());
        list_covered(covered);
        if(std::getenv("COVERAGE"))for(u32 pc=first;pc<end;pc+=2)if(!covered.count(pc))std::printf("%08X\n",pc);
    }
};
}   // namespace verify
