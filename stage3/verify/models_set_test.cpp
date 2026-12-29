// needs: models/model_set.cpp models/model_file.cpp
// Loading models: which files are asked for, how their tables are filled in and in which order textures and shapes are prepared. At once (0C0584A0) and in the background (0C058860, 0C058D20).
//   models_set_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../models/model_set.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kMethods=0x0d011000,kNames=0x0d011100,kShapeTable=0x0d012000,kTextureTable=0x0d013000,kList=0x0d014000,kJobs=0x0d015000,kShapes=0x0d020000,kPixels=0x0d030000,
    kForget=0x0c0ff000,kExists=0x0c04c860,kRead=0x0c04e480,kReadTable=0x0c04e760,kBegin=0x0c04d600,kAllocate=0x0c021960,kNew=0x0c021ee0,kColourMode=0x0c1f8420,kPrepare=0x0c1d8a60,kCompile=0x0c1cf360,
    kNumber=0x0c1f6f80,kCopying=0x0c212960,kDiscard=0x0c058400,kNext=0x0c2f4b94,kPrint=0x0c055d60,kStop=0x0c030760,kFree=0x0c1f7100;
struct World {u32 shapes_there,pixels_there,shape_bytes,texture_bytes,no_list,copies;} world;
u32 text(const std::string& s){u32 h=2166136261u;for(char c:s)h=(h^u8(c))*16777619u;return h;}
bool fails(u32 shape){return (shape>>4)%5==0;}
bool there(const std::string& path){return path.find("_pol")!=std::string::npos?world.shapes_there!=0:world.pixels_there!=0;}
u32 data_of(const std::string& path){return path.find("_pol")!=std::string::npos?kShapes:path.find(".tbl")!=std::string::npos?kTextureTable:kPixels;}
struct Loader final:idas3::ModelLoader{
    CallLog& calls;Memory& m;u32 wait=0;Loader(CallLog& c,Memory& mem):calls(c),m(mem){}
    void* at(u32 a)override{return m.at(a,4);}
    void forget(idas3::ModelSet&)override{calls.made(kForget,kSelf);}
    bool exists(const std::string& p)override{calls.made(kExists,text(p));return there(p);}
    u32 read(const std::string& p,s32* bytes)override{calls.made(kRead,text(p),bytes?1:0);if(bytes)*bytes=s32(world.texture_bytes);return data_of(p);}
    u32 read_table(const std::string& p,s32* bytes)override{calls.made(kReadTable,text(p));*bytes=s32(world.shape_bytes);return kShapeTable;}
    u32 begin_read(const std::string& p)override{calls.made(kBegin,text(p));return kJobs+(data_of(p)==kShapes?0:128);}
    u32 allocate(s32 bytes)override{calls.made(kAllocate,bytes);return world.no_list?0:kList;}
    void colour_mode(int mode)override{calls.made(kColourMode,mode);}
    bool prepare_textures(u32 shape,u32 table)override{calls.made(kPrepare,shape,table);return fails(shape);}
    u32 compile(u32 shape)override{calls.made(kCompile,shape,0);return shape*3+1;}
    void next_textures(s32 base)override{calls.made(kNumber,base);}
    bool still_copying()override{calls.made(kCopying);return ++wait%(world.copies+1)!=0;}
    void discard_files(idas3::ModelSet&)override{calls.made(kDiscard,kSelf);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: models_set_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    static_assert(sizeof(idas3::ModelSet)==76&&sizeof(idas3::FileJob)==104,"sizes");
    t.regions={{kSelf,76,"set"},{kShapeTable,256,"shape table"},{kTextureTable,512,"texture table"},{kList,256,"models"},{kNext,4,"next texture"}};t.scratch={{0x0cb53400,0x100,"exception list"},{0x0c380780,0x40,"exception list"}};t.prepare();
    CallLog calls{t.cpu};auto& r=t.cpu.r;Loader loader(calls,m);u32 wait=0,made=0;const auto string=[&](u32 a){return std::string(reinterpret_cast<const char*>(m.at(a,1)));};
    // Every replaced routine notes its call and decides what it returns.
    const auto replace=[&](u32 routine,std::function<u32(Cpu&,CallLog::Call&)> f){const std::size_t at=t.cpu.stubs.size();t.cpu.stubs.push_back({routine,0});t.cpu.watches.push_back({routine,[&,at,routine,f](Cpu& c){CallLog::Call call{routine};c.stubs[at].second=f(c,call);calls.original.push_back(call);}});};
    using Call=CallLog::Call;
    replace(kForget,[&](Cpu& c,Call& l){l.push_back(c.r[4]);return 0u;});replace(kExists,[&](Cpu& c,Call& l){l.push_back(text(string(c.r[5])));return u32(there(string(c.r[5])));});
    replace(kRead,[&](Cpu& c,Call& l){const std::string p=string(c.r[4]);l.push_back(text(p));l.push_back(c.r[5]!=0);if(c.r[5])m.w32(c.r[5],world.texture_bytes);return data_of(p);});
    replace(kReadTable,[&](Cpu& c,Call& l){l.push_back(text(string(c.r[4])));m.w32(c.r[5],world.shape_bytes);return kShapeTable;});
    replace(kBegin,[&](Cpu& c,Call& l){const std::string p=string(c.r[5]);l.push_back(text(p));return kJobs+(data_of(p)==kShapes?0:128);});
    replace(kAllocate,[&](Cpu& c,Call& l){l.push_back(c.r[5]);return world.no_list?0:kList;});replace(kColourMode,[&](Cpu& c,Call& l){l.push_back(c.r[4]);return 0u;});
    replace(kPrepare,[&](Cpu& c,Call& l){l.push_back(c.r[4]);l.push_back(c.r[5]);return fails(c.r[4])?0x10u:0u;});replace(kCompile,[&](Cpu& c,Call& l){l.push_back(c.r[4]);l.push_back(c.r[5]);return c.r[4]*3+1;});
    replace(kNumber,[&](Cpu& c,Call& l){l.push_back(c.r[4]);return 0u;});replace(kCopying,[&](Cpu&,Call&){return u32(++wait%(world.copies+1)!=0);});replace(kDiscard,[&](Cpu& c,Call& l){l.push_back(c.r[4]);return 0u;});
    for(u32 a:{kNew,kPrint,kStop,kFree})t.cpu.stubs.push_back({a,kJobs});
    m.w16(0x0c058e34,9);m.w16(0x0c058ea8,9);                 // two instructions that hold interrupts back while compiling; the test CPU has none, so they do nothing
    m.w16(kMethods+24,0);m.w32(kMethods+28,kForget);auto& self=overlay<idas3::ModelSet>(m,kSelf);auto& next=overlay<s32>(m,kNext);
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){
            const s32 shapes=t.integer(0,40),textures=t.integer(0,24);world={u32(t.chance(50)),u32(t.chance(50)),u32(shapes*4+t.integer(0,3)),u32(textures*16+t.integer(0,15)),u32(t.chance(10)),u32(t.integer(0,2))};wait=loader.wait=0;++made;
            for(u32 o=0;o<76;o+=4)m.w32(kSelf+o,t.rng());m.w32(kSelf,kMethods);for(u32 k=0;k<64;++k)m.w32(kShapeTable+k*4,0x8c000000+u32(t.integer(0,0xffff))*4);for(u32 k=0;k<128;++k)m.w32(kTextureTable+k*4,t.rng());
            next=t.integer(0,3000);std::string name="/driveA/model/";for(int n=t.integer(1,30);n>0;--n)name+=char('a'+t.integer(0,25));
            const std::string pol=name+"_pol",tex=name+"_tex";std::strcpy(reinterpret_cast<char*>(m.at(kNames,1)),pol.c_str());std::strcpy(reinterpret_cast<char*>(m.at(kNames+128,1)),tex.c_str());
            m.w32(kJobs+100,kShapes);m.w32(kJobs+228,kPixels);
            const auto call=[&](u32 routine){r[4]=kSelf;r[5]=kNames;r[6]=kNames+128;return t.cpu.call(routine,kStack);};
            if(t.chance(50)){if(!t.compare("at once",i,[&]{return call(0x0c0584a0)*0;},[&]{idas3::load_models(self,pol,tex,next,loader);return 0u;})||!calls.same("at once",i))return 1;continue;}
            if(!t.compare("begin",i,[&]{return call(0x0c058860)*0;},[&]{idas3::begin_loading(self,pol,tex,loader);return 0u;})||!calls.same("begin",i))return 1;
            self.ready=t.chance(5);m.w32(kJobs+16,u32(t.chance(60)?1:t.integer(0,3)));m.w32(kJobs+144,u32(t.chance(60)?1:t.integer(0,3)));
            if(!t.compare("finish",i,[&]{return call(0x0c058d20);},[&]{return u32(idas3::finish_loading(self,next,loader));})||!calls.same("finish",i))return 1;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu sets of models loaded",(unsigned long long)cases);t.report(0x0c0584a0,0x0c058f40,summary,start);
}
