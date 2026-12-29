// needs: models/model_file.cpp
// Model files: made-up shapes are compiled (0C1D5160), measured (0C1D4FC0), walked through (0C1D4C40) and changed; tables of places are filled in (0C06C9C0).
// The original writes through the processor's store queues, which the test CPU does not have; two watches make it write to memory instead.
//   models_file_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../models/model_file.h"
using namespace verify;
namespace {
constexpr u32 kShape=0x0d010000,kShapeBytes=0x4000,kModel=0x0d020000,kModelBytes=0x6000,kSelf=0x0d030000,kJobs=0x0d030100,kTable=0x0d031000,kTextures=0x0d032000,
    kQueueSetting=0x0d033000,kCursor=0x0d034000,kBump=0x0c98aaf8,kGloss=0x0c37977c,kEntry=0x0c2e8904;
// Writes a shape and returns where it ends.
u32 make_shape(Harness& t,bool& strange){
    strange=false;
    Memory& m=t.m;u32 at=kShape;const auto put=[&](u32 v){m.w32(at,v);at+=4;};const auto real=[&](float a,float b){put(as_bits(t.real(a,b)));};
    put(t.chance(3)?0x80000000u:t.pick({0u,1u}));put(t.rng());for(int i=0;i<4;++i)real(-9,9);
    const int materials=t.integer(0,4);
    for(int k=0;k<materials;++k){
        const u32 start=at;const int shading=t.chance(1)?-4:t.pick({0,1,5,33,-1,-1,-2,-3});strange|=shading==-4;std::vector<u32> corners;
        put((t.rng()&0xf0fff0ffu)|u32(t.pick({0,1,2,3,4,0,2}))<<24|0x80000000u);put(t.rng());put(t.rng());put(t.rng());for(int i=0;i<4;++i)real(-9,9);put(u32(t.integer(-1,20)));put(u32(shading));
        real(0,1);for(int i=0;i<8;++i){if(t.chance(4))put(as_bits(1.005f));else real(t.chance(5)?-.5f:0,t.chance(5)?1.5f:1);}put(0);
        const int strips=t.integer(1,4);
        for(int s=0;s<strips;++s){
            const u32 flags=(t.rng()&0x1c3)|u32(t.pick({0,0,8,16}))|(t.chance(60)?0x400:1);const int count=t.integer(flags&8?1:3,7);put(flags);put(u32(count));
            for(int i=0;i<count*(flags&8?3:1);++i){
                if(shading!=-2&&!corners.empty()&&t.chance(30)){const u32 to=corners[std::size_t(t.integer(0,int(corners.size())-1))];put(t.rng()&~1u);put(to-(at+4));continue;}
                corners.push_back(at);put(as_bits(t.real(-9,9))|1);real(-9,9);real(-9,9);
                if(shading==-3){for(int n=0;n<3;++n)put(t.rng());real(-9,9);real(-9,9);}
                else{for(int n=0;n<(shading==-2?9:3);++n)real(-1,1);real(-9,9);real(-9,9);}
            }
        }
        if(t.chance(50)&&k+1<materials)put(0);              // end of the strips; without it the next material's first word, which is negative, ends them
        m.w32(start+76,at-start-80);
    }
    put(0);return at;
}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: models_file_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kShape,kShapeBytes,"shape"},{kModel,kModelBytes,"model"},{kSelf,64,"files"},{kTable,256,"places"},{kTextures,512,"textures"}};
    t.scratch={{kQueueSetting,16,"store queue"},{0x0c37f110,4,"store queue counter"},{kCursor,64,"walk"}};t.prepare();auto& r=t.cpu.r;
    t.cpu.watches.push_back({0x0c1d59e6,[](Cpu& c){c.r[1]=kQueueSetting;}});t.cpu.watches.push_back({0x0c1d59f6,[](Cpu& c){c.r[10]=(c.r[10]&0x03ffffff)|kRamBase;}});
    static_assert(sizeof(idas3::ShapeMaterial)==80&&sizeof(idas3::ShapeCorner)==32&&sizeof(idas3::BumpCorner)==56&&sizeof(idas3::PaintedCorner)==32&&sizeof(idas3::ShapeHead)==24,"sizes");
    static_assert(sizeof(idas3::Model)==96&&sizeof(idas3::Material)==64&&sizeof(idas3::Strip)==32&&sizeof(idas3::TextureEntry)==16,"sizes");
    auto& shape=overlay<idas3::ShapeHead>(m,kShape);auto& model=overlay<idas3::Model>(m,kModel);const auto* gloss=&overlay<u32>(m,kGloss);const auto address=[&](const void* p){return p?u32(static_cast<const u8*>(p)-m.at(kRamBase,4))+kRamBase:0u;};
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u32 f=0;f<1024;++f)if(!t.compare("corner",f,[&]{r[4]=f;return t.cpu.call(0x0c1d8440,kStack);},[&]{return u32(idas3::corner_bytes(f));}))return 1;
        for(u64 i=0;i<cases;++i){
            bool strange;const u32 shape_end=make_shape(t,strange);if(shape_end>kShape+kShapeBytes)throw Fault("shape too long");
            for(u32 o=0;o<kModelBytes;o+=4)m.w32(kModel+o,0x5a5a0000+o);m.wf(kBump,t.chance(20)?1.f:t.real(0,1));
            const auto measure=[&](u32 at){return t.compare("size",i,[&]{r[4]=at;return t.cpu.call(0x0c1d4fc0,kStack);},[&]{return u32(idas3::compiled_bytes(overlay<idas3::ShapeHead>(m,at)));});};
            if(shape.format!=0x80000000&&!measure(kShape))return 1;
            if(!t.compare("compiled",i,[&]{r[4]=kShape;r[5]=kModel;return t.cpu.call(0x0c1d5160,kStack)*0;},[&]{idas3::compile_model(shape,model,m.rf(kBump),gloss);return 0u;}))return 1;
            if(!measure(kModel))return 1;
            if(strange)continue;                             // a shading below -3 gives a model without its material, which nothing can read
            if(model.bytes!=96){                             // every packet, in order
                if(t.chance(30))std::memset(m.at(kModel+88,4),0,8);
                r[4]=kModel;r[5]=kCursor;t.cpu.call(0x0c1d4be0,kStack);idas3::ModelWalk walk(model);
                for(int n=0;;++n){
                    r[4]=kCursor;r[5]=kCursor+48;r[6]=kCursor+52;const u32 at=t.cpu.call(0x0c1d4c40,kStack),kind=m.r32(kCursor+48);const idas3::Packet p=walk.next();
                    if(at!=address(p.at)||kind!=u32(p.kind)){std::printf("packet %d of model %llu: %08X kind %X, readable %08X kind %X\n",n,(unsigned long long)i,at,kind,address(p.at),u32(p.kind));return 1;}
                    if(p.kind==idas3::Packet::kEnd)break;
                }
            }
            const float opacity=t.chance(20)?t.pick({0.f,1.f,1.005f}):t.real(-.2f,1.2f);const bool few=t.chance(20);const int part=t.integer(few?0:-3,few?2:70),whole=t.integer(-1,few?1:60),mode=t.integer(0,3);
            if(!t.compare("opacity",i,[&]{r[4]=kModel;t.cpu.fr[4]=as_bits(opacity);return t.cpu.call(0x0c16e860,kStack)*0;},[&]{idas3::set_opacity(model,opacity);return 0u;}))return 1;
            if(!t.compare("part",i,[&]{r[4]=kModel;r[5]=u32(part);r[6]=u32(whole);return t.cpu.call(0x0c16e820,kStack)*0;},[&]{idas3::set_opacity(model,part,whole);return 0u;}))return 1;
            if(!t.compare("edges",i,[&]{r[4]=kModel;r[5]=u32(mode);return t.cpu.call(0x0c16e980,kStack)*0;},[&]{idas3::set_edge_mode(model,mode);return 0u;}))return 1;
            const int shapes=t.integer(0,40),textures=t.integer(0,30);
            m.w32(kSelf+8,u32(shapes));m.w32(kSelf+12,kTable);m.w32(kSelf+16,kShape);m.w32(kSelf+20,u32(textures));m.w32(kSelf+24,kTextures);m.w32(kSelf+28,kModel);m.w8(kSelf+32,0);
            for(u32 k=0;k<4;++k){m.w32(kSelf+36+k*4,kJobs);}m.w32(kJobs+16,1);for(u32 k=0;k<64;++k)m.w32(kTable+k*4,t.rng());for(u32 k=0;k<128;++k)m.w32(kTextures+k*4,t.rng());
            if(!t.compare("places",i,[&]{r[4]=kSelf;return t.cpu.call(0x0c06c9c0,kStack);},[&]{
                idas3::place_shapes(&overlay<u32>(m,kTable),shapes,kShape);idas3::place_textures(&overlay<idas3::TextureEntry>(m,kTextures),textures,kModel);m.w8(kSelf+32,1);return 1u;}))return 1;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu shapes compiled, walked through and changed",(unsigned long long)cases);t.report(0x0c1d4be0,0x0c1d6f00,summary,start);
}
