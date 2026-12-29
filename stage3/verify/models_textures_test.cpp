// needs: models/textures.cpp models/model_file.cpp
// Textures: size and layout for every kind (0C2136A0, 0C1F7420), and sharing them between models: prepare, release, rebind, replace (0C1D8A60, 0C1DC380, 0C1D8F60, 0C1D9080, 0C1F6FA0).
//   models_textures_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../models/textures.h"
using namespace verify;
namespace {
constexpr u32 kShape=0x0d00c000,kModel=0x0d010000,kModelBytes=0x4000,kModels=3,kUses=0x0d030000,kStored=0x0d031000,kTaken=0x0d033000,kEntries=0x0d034000,kContext=0x0d035000,kSlots=64,kNumbers=48,
    kPlain=0x0cb0f724,kCreate=0x0c212ac0,kFill=0x0c212dc0,kDiscard=0x0c2131e0,kBase=0x0c989fc8,kColourMode=0x0c37c754;
bool fails(u32 kind){return (kind>>16&7)==0;}
struct Memory2 final:idas3::GraphicsMemory{
    CallLog& calls;Memory& m;explicit Memory2(CallLog& c,Memory& mem):calls(c),m(mem){}
    u32 at(const void* p){return u32(static_cast<const u8*>(p)-m.at(kRamBase,4))+kRamBase;}
    static void set(Memory& m,u32 object,u32 w,u32 h,u32 kind){auto& t=overlay<idas3::StoredTexture>(m,object);t.width=s32(w);t.height=s32(h);t.layout=kind&0x3d;t.colours=(kind&7)<<27;t.place=(kind>>8)&0x00fffff8;}
    int create(idas3::StoredTexture& t,const idas3::TextureEntry& e)override{calls.made(kCreate,at(&t),e.width,e.height,e.kind);if(!fails(e.kind))set(m,at(&t),u32(e.width),u32(e.height),e.kind);return fails(e.kind)?4:0;}
    void fill(idas3::StoredTexture& t,u32 pixels)override{calls.made(kFill,at(&t),pixels,0,0);}
    bool discard(idas3::StoredTexture& t)override{calls.made(kDiscard,at(&t));return fails(t.colours>>11);}
};
void make_model(Harness& t,u32 model){
    Memory& m=t.m;u32 at=model+96;const auto put=[&](u32 v){m.w32(at,v);at+=4;};for(u32 o=0;o<96;o+=4)m.w32(model+o,0);m.w32(model,0x100);
    const int few=t.integer(1,8);
    const auto strip=[&]{const u32 format=u32(t.pick({2,10,74,266})),count=u32(t.integer(0,4));put((t.rng()&0xfffff0ff)|0x700);for(int i=0;i<5;++i)put(t.rng());put(format);put(count);at+=count*u32(idas3::corner_bytes(format));};
    for(u32 s=0;s<3;++s){
        if(t.chance(25))continue;
        const u32 start=at;if(t.chance(10))strip();
        for(int k=t.integer(1,4);k>0;--k){
            put(0x08000500);for(int i=0;i<7;++i)put(t.rng());for(int i=0;i<2;++i){put(0x08000000);put(u32(t.chance(20)?-1:t.integer(0,few)));put(0x08000000);put(t.rng());}
            for(int n=t.integer(1,3);n>0;--n)strip();
        }
        for(int n=t.integer(0,3);n>0;--n){put(0x08000000);put(0);}
        m.w32(model+64+s*8,start-(model+64+s*8));m.w32(model+68+s*8,at-start);
    }
    m.w32(model+24,at-model);
}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: models_textures_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    static_assert(sizeof(idas3::StoredTexture)==60,"size");
    t.regions={{kShape,4096,"shape"},{kModel,kModelBytes*kModels,"model"},{kUses,512,"uses"},{kStored,kSlots*60,"stored"},{kTaken,8,"taken"}};t.scratch={{0x0c989fb4,4,"counter"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;Memory2 memory(calls,m);
    m.w32(0x0c985de4,kUses);m.w32(0x0c9869e0,kStored);m.w32(0x0c985de0,kTaken);m.w32(0x0c37c744,2);m.w32(0x0c37c748,0);m.w32(0x0c9803a4,0xffffffff);m.w32(0x0c9803a0,0);m.w32(0x0c37c74c,0);m.w32(0x0c9803fc,0);m.w32(0x0c980228,0);
    m.w32(0x0c37f564,kContext);
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){                            // one texture
            const int kind=t.integer(0,19),side=8<<t.integer(0,7);const bool small=kind==16||kind==17,odd=!small&&t.chance(3);const int w=odd?t.pick({4,2048,24,12}):small?std::min(side,64):side,h=t.chance(60)?w:std::min(8<<t.integer(0,7),small?64:1024);
            const u32 all=u32(kind)<<8|u32(t.integer(0,t.chance(5)?9:4));m.w32(kContext+156,u32(t.pick({0,1,2,3})));auto& s=overlay<idas3::StoredTexture>(m,kStored);
            for(u32 o=0;o<60;o+=4)m.w32(kStored+o,t.rng());
            if(!t.compare("kind",i,[&]{r[4]=kStored;r[5]=u32(w);r[6]=u32(h);r[7]=all;return t.cpu.call(0x0c2136a0,kStack);},[&]{return idas3::describe_texture(s,w,h,all,m.r32(kContext+156)==3)?0u:4u;}))return 1;
            if(odd)continue;
            s.place=t.rng()&0x01ffffff;
            if(!t.compare("codes",i,[&]{r[4]=kStored;return t.cpu.call(0x0c1f7420,kStack)*0;},[&]{idas3::make_codes(s);return 0u;}))return 1;
        }
        t.cpu.stubs.push_back({kCreate,0});t.cpu.watches.push_back({kCreate,[&](Cpu& c){calls.original.push_back({kCreate,c.r[4],c.r[5],c.r[6],c.r[7]});c.stubs[0].second=fails(c.r[7])?4:0;if(!fails(c.r[7]))Memory2::set(m,c.r[4],c.r[5],c.r[6],c.r[7]);}});
        t.cpu.stubs.push_back({kDiscard,0});t.cpu.watches.push_back({kDiscard,[&](Cpu& c){calls.original.push_back({kDiscard,c.r[4]});c.stubs[1].second=fails(m.r32(c.r[4]+8)>>11);}});
        calls.replace(kFill,4);const auto& plain=overlay<idas3::StoredTexture>(m,kPlain);const auto* entries=&overlay<idas3::TextureEntry>(m,kEntries);
        for(u64 i=0;i<cases;++i){                            // three models come and go
            for(u32 k=0;k<kModels;++k)make_model(t,kModel+k*kModelBytes);
            for(u32 k=0;k<kNumbers;++k){m.w32(kUses+k*8,0);m.w32(kUses+k*8+4,0xffffffff);}for(u32 k=0;k<kSlots*15;++k)m.w32(kStored+k*4,t.rng());for(u32 k=0;k<kSlots;++k)m.w32(kStored+k*60+44,0);
            const bool nearly=t.chance(30);m.w32(kTaken,t.chance(30)?0xffffffff:t.rng()&t.rng());m.w32(kTaken+4,nearly?15:0);m.w32(kPlain+48,t.rng()&0x3f);m.w32(kPlain+52,t.rng());m.w32(kColourMode,u32(t.integer(0,3)));
            for(u32 k=0;k<24;++k){m.w16(kEntries+k*16,u32(8<<t.integer(0,7)));m.w16(kEntries+k*16+2,u32(8<<t.integer(0,7)));m.w32(kEntries+k*16+4,t.rng());m.w32(kEntries+k*16+8,t.rng());m.w32(kEntries+k*16+12,u32(t.integer(0,12)));}
            idas3::TextureStore store{&overlay<idas3::TextureUse>(m,kUses),&overlay<idas3::StoredTexture>(m,kStored),&overlay<u32>(m,kTaken),2,plain,0,m.r32(kColourMode),memory};int base[kModels];
            for(u32 k=0;k<kModels;++k){base[k]=t.integer(0,12);m.w32(kBase,u32(base[k]));store.base=base[k];const u32 at=kModel+k*kModelBytes;auto& model=overlay<idas3::Model>(m,at);
                if(!t.compare("prepare",i,[&]{r[4]=at;r[5]=kEntries;return u32(t.cpu.call(0x0c1d8a60,kStack)!=0);},[&]{return u32(idas3::prepare_textures(model,entries,store));})||!calls.same("prepare",i))return 1;}
            {                                                // and a shape that is not compiled yet
                u32 at=kShape;const auto put=[&](u32 v){m.w32(at,v);at+=4;};put(t.chance(5)?0x80000001:u32(t.integer(0,1)));for(int k=0;k<5;++k)put(t.rng());
                for(int k=t.integer(0,6);k>0;--k){put((t.rng()&0x7fffffff)|0x01000000);for(int n=0;n<7;++n)put(t.rng());put(u32(t.chance(25)?-1:t.integer(0,6)));for(int n=0;n<10;++n)put(t.rng());const int words=t.integer(0,20);put(u32(words*4));for(int n=0;n<words;++n)put(t.rng());}
                put(0);auto& shape=overlay<idas3::ShapeHead>(m,kShape);
                if(!t.compare("shape",i,[&]{r[4]=kShape;r[5]=kEntries;return u32(t.cpu.call(0x0c1d8a60,kStack)!=0);},[&]{return u32(idas3::prepare_textures(shape,entries,store));})||!calls.same("shape",i))return 1;
            }
            const u32 number=u32(t.integer(0,30))|(t.chance(50)?idas3::kFromStart:0),pixels=t.rng();
            if(!t.compare("replace",i,[&]{r[4]=number;r[5]=pixels;return t.cpu.call(0x0c1f6fa0,kStack);},[&]{return u32(idas3::replace_picture(number,pixels,store));})||!calls.same("replace",i))return 1;
            for(u32 k=0;k<kModels;++k){m.w32(kBase,u32(base[k]));store.base=base[k];const u32 at=kModel+k*kModelBytes;auto& model=overlay<idas3::Model>(m,at);const bool other=t.chance(50);
                if(!t.compare("rebind",i,[&]{r[4]=at;r[5]=other?kEntries:0;r[6]=other;return t.cpu.call(0x0c1d9080,kStack);},[&]{return u32(idas3::rebind_textures(model,other?entries:nullptr,store));}))return 1;
                if(!t.compare("release",i,[&]{r[4]=at;return u32(t.cpu.call(0x0c1d8f60,kStack)!=0);},[&]{return u32(idas3::release_textures(model,store));})||!calls.same("release",i))return 1;}
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu textures and %llu sets of models",(unsigned long long)cases,(unsigned long long)cases);t.report(0x0c1d8440,0x0c1d9440,summary,start);
}
