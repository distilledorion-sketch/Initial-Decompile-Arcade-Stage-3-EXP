// needs: models/edit.cpp models/model_file.cpp
// Changing compiled models: colour, corners, texture. Made-up models are changed by the original (mdledit.cc) and by models/edit.cpp.
//   models_edit_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../models/edit.h"
using namespace verify;
namespace {
constexpr u32 kModel=0x0d010000,kModelSize=0x4000,kEdit=0x0d015000,kCorners=0x0d016000,kPlaces=0x0d018000;
u32 make_model(Harness& t,std::vector<u32>& places){
    Memory& m=t.m;const u32 format=t.chance(45)?10:t.chance(80)?74:t.pick({8u,72u});const int bytes=idas3::corner_bytes(format);
    for(u32 o=0;o<96;o+=4)m.w32(kModel+o,0);m.w32(kModel,0x100);u32 at=kModel+96;const auto put=[&](u32 v){m.w32(at,v);at+=4;};
    bool any=false;
    for(u32 s=0;s<3;++s){
        if(any&&t.chance(40))continue;
        const u32 start=at;put(0x08000500);for(int i=0;i<15;++i)put(t.rng());any=true;
        for(int k=t.integer(1,3);k>0;--k){const int count=t.integer(1,20);put(0x08000700);for(int i=0;i<5;++i)put(t.rng());put(format);put(u32(count));
            for(int i=0;i<count;++i){places.push_back((at-kModel)|u32(t.integer(0,3)));put((t.rng()&0x60ffffff)|(i==count-1?0x80000000:0));for(int n=4;n<bytes;n+=4)put(as_bits(t.real(-2,2)));}}
        for(int k=t.integer(0,2);k>0;--k){put(0x08000000);put(0);}
        m.w32(kModel+64+s*8,start-(kModel+64+s*8));m.w32(kModel+68+s*8,at-start);
    }
    return at;
}
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: models_edit_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kModel,kModelSize,"model"},{kEdit,36,"editor"}};t.prepare();for(u32 a:{0x0c1fa9e0u,0x0c1faae0u,0x0c055d60u})t.cpu.stubs.push_back({a,0});auto& r=t.cpu.r;
    auto& model=overlay<idas3::Model>(m,kModel);auto& edit=overlay<idas3::ModelEdit>(m,kEdit);auto& places=overlay<idas3::ModelPlaces>(m,kEdit+12);const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        std::vector<u32> list;make_model(t,list);for(u32 k=0;k<36;k+=4)m.w32(kEdit+k,t.rng());edit.model=kModel;const auto run=[&](u32 routine){return [&,routine]{r[4]=kEdit;t.cpu.call(routine,kStack);return 0u;};};
        bool same=true;
        switch(i%5){
        case 0:same=t.compare("binding",i,[&]{r[4]=kEdit;r[5]=kModel;t.cpu.call(0x0c0d7de0,kStack);return 0u;},[&]{edit.model=kModel;edit.colour=idas3::colour_of(model);return 0u;});break;
        case 1:same=t.compare("colour",i,run(0x0c0d7e80),[&]{idas3::set_colour_of(model,edit.colour);return 0u;});break;
        case 2:same=t.compare("counting corners",i,run(0x0c0d8400),[&]{idas3::look_at_corners(model,places);return 0u;});break;
        case 3:{
            idas3::look_at_corners(model,places);const int most=int(list.size()),different=t.integer(1,most);places.moved=kCorners;places.different=different;places.places=kPlaces;
            std::vector<int> first(1,0);while(int(first.size())<different)first.push_back(t.integer(first.back(),std::min(first.back()+3,most)));auto* corner=&overlay<idas3::MovableCorner>(m,kCorners);
            for(int k=0;k<different;++k){corner[k].first_place=first[std::size_t(k)];for(float& v:corner[k].value)v=t.real(-9,9);}for(u32 k=0;k<list.size();++k)m.w32(kPlaces+4*k,list[k]);
            same=t.compare("moving corners",i,run(0x0c0d84a0),[&]{idas3::write_corners(model,places,corner,&overlay<u32>(m,kPlaces));return 0u;});
        }break;
        case 4:same=t.compare("texture",i,[&]{r[4]=kModel;t.cpu.call(0x0c16ea20,kStack);return 0u;},[&]{idas3::move_texture_up(model);return 0u;});break;
        }
        if(!same)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu changes of models",(unsigned long long)cases);t.report(0x0c0d7d60,0x0c0d8600,summary,start);
}
