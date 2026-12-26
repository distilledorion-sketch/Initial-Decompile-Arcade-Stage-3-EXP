// needs: cars/viewer.cpp models/model_file.cpp cars/assembly.cpp
// The developers' car viewer, page by page: its state and everything it does to the car. The texts it prints are not compared.
//   cars_viewer_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cars/viewer.h"
using namespace verify;
namespace {
constexpr u32 kViewer=0x0d010000,kModel=0x0d012000,kFile=0x0d013000,kNumbers=0x0d013400,kShapes=0x0d014000,kNames=0x0d018000,kKeys=0x0c92ece0,kLevers=0x0c92f0e0,kSmall=0x0c2efcd0,
    kLoad=0x0c0377c0,kRefresh=0x0c029040,kColour=0x0c028da0,kReflection=0x0c028b80,kTunnel=0x0c028c80,kBackground=0x0c1f7e40;
constexpr u32 kFit[idas3::kChoices]={0x0c0283c0,0x0c028400,0x0c028480,0x0c0284c0,0x0c028500,0x0c028540,0x0c028580,0x0c0285c0,0x0c028660,0x0c0286c0,0x0c028720,0x0c028760};
Harness t;
struct Car final:idas3::ViewerCar{
    CallLog& calls;explicit Car(CallLog& c):calls(c){}
    void load()override{calls.made(kLoad,kViewer);}void choose(idas3::Choice what,int choice)override{calls.made(kFit[what],kModel,choice);}void set_rival(int rival)override{t.m.w32(kModel+0x350,u32(rival));}
    void refresh()override{calls.made(kRefresh,kModel);}void set_colour(u32 rgb)override{calls.made(kColour,kModel,rgb);}
    void set_strength(bool tunnel,int place,float s)override{calls.made(tunnel?kTunnel:kReflection,kModel,place,as_bits(s));}void set_background(u32 g)override{calls.made(kBackground,g,g,g);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_viewer_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    static_assert(sizeof(idas3::CarViewer)==808&&sizeof(idas3::ViewerLight)==60,"sizes");
    t.regions={{kViewer,808,"viewer"},{kModel+0x350,4,"opponent"},{kSmall,4,"picture"}};t.scratch={{0x0cb53400,0x100,"exception list"},{0x0c380780,0x40,"exception list"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;Car car(calls);auto& v=overlay<idas3::CarViewer>(m,kViewer);auto& small=overlay<s32>(m,kSmall);
    for(u32 a:kFit)calls.replace(a,2);calls.replace(kColour,2);calls.replace(kBackground,3);calls.replace({kLoad,kRefresh},1);for(u32 a:{0x0c1fa9e0u,0x0c1faae0u,0x0c1faac0u,0x0c1f43c0u,0x0c1f4400u})t.cpu.stubs.push_back({a,0});
    for(u32 a:{kReflection,kTunnel}){t.cpu.stubs.push_back({a,0});t.cpu.watches.push_back({a,[&,a](Cpu& c){calls.original.push_back({a,c.r[4],c.r[5],c.fr[4]});}});}
    std::vector<const u8(*)[36]> colours;for(u32 i=0;i<35;++i)colours.push_back(reinterpret_cast<const u8(*)[36]>(m.at(m.r32(0x0c33b1a0+i*4),1)));
    const idas3::ViewerTables tables{&overlay<s32>(m,0x0c2efd34),&overlay<idas3::CarCatalogue>(m,0x0c30ecc0),colours.data(),
        [](const idas3::CarCatalogue& c,int course){return static_cast<const idas3::TuningStep*>(&overlay<idas3::TuningStep>(t.m,overlay<idas3::TuningCourse>(t.m,c.courses+u32(course)*8).steps));},
        [](const idas3::CarCatalogue& c){return static_cast<const idas3::TuningCourse*>(&overlay<idas3::TuningCourse>(t.m,c.courses));}};
    const auto start=std::chrono::steady_clock::now();
    try{
        for(u64 i=0;i<cases;++i){
            for(u32 o=0;o<808;o+=4)m.w32(kViewer+o,t.rng());v.model=kModel;v.names=kNames;v.cars=35;v.page=t.integer(0,7);v.item=t.integer(0,5);v.held=t.pick({0,9,10,11,14,15,20,37});v.car=t.integer(0,34);const int page=t.integer(1,7);
            v.line=page==6?t.integer(0,11):t.integer(0,2);for(s32* c:{&v.red,&v.green,&v.blue,&v.background})*c=t.chance(20)?t.pick({0,1,254,255}):t.integer(0,255);v.slider=t.integer(0,4);v.colour=t.integer(0,7);v.night=t.integer(0,1);
            const auto& shop=tables.catalogue[tables.cars[v.car]];if(v.colour>=shop.colour_count)v.colour=t.chance(50)?0:shop.colour_count-1;
            static constexpr int kVersions[12]={6,6,6,6,6,6,6,8,3,2,2,32};for(int k=0;k<12;++k)v.choice[k]=t.chance(20)?t.pick({0,kVersions[k]-1}):t.integer(0,kVersions[k]-1);
            v.points=t.chance(20)?t.pick({0,1000,120000,121000,500}):t.integer(0,121)*1000;v.course=t.integer(0,shop.course_count-1);small=t.integer(0,1);
            if(t.chance(5)){const auto& c=overlay<idas3::TuningCourse>(m,shop.courses+u32(t.integer(0,shop.course_count-1))*8);m.w32(c.steps+u32(t.integer(0,c.count-1))*20,u32(t.integer(0,11)));}    // extras come last in the game's own lists
            const idas3::ViewerKeys keys{u8(t.chance(50)?1<<t.integer(0,7):t.rng()&t.rng()),u8(t.chance(40)?0:t.chance(70)?1<<t.integer(0,5):t.rng()&t.rng())};m.w8(kKeys,keys.held);m.w8(kKeys+32,keys.pressed);
            std::uint16_t levers[8];for(u32 k=0;k<8;++k){levers[k]=u16(t.rng());m.w16(kLevers+k*2,levers[k]);}
            static constexpr u32 kPage[8]={0,0x0c037d00,0x0c037e40,0x0c037fe0,0x0c0387a0,0x0c038b60,0x0c038ce0,0x0c039020};
            if(!t.compare("page",u64(page),[&]{r[4]=kViewer;return t.cpu.call(kPage[page],kStack)*0;},[&]{
                switch(page){case 1:idas3::viewer_menu(v,keys);break;case 2:idas3::viewer_pick_car(v,keys,car);break;case 3:idas3::viewer_light(v,keys,levers);break;case 4:idas3::viewer_material(v,keys,tables,car);break;
                case 5:idas3::viewer_env_map(v,keys,levers,small,car);break;case 6:idas3::viewer_parts(v,keys,car);break;case 7:idas3::viewer_parts_by_points(v,keys,tables,car);break;}return 0u;})||!calls.same("page",u64(page)))return 1;
        }
        // The distance, inside the routine that loads a car. Making the car itself is replaced; its shapes are made up.
        calls.allow(kLoad,true);for(auto a:{std::pair<u32,u32>{0x0c021960,kModel},{0x0c026360,kModel}})t.cpu.stubs.push_back(a);idas3::CarModels models{};std::vector<idas3::Model*> file(40);models.file=file.data();models.numbers=&overlay<s32>(m,kNumbers);
        for(u32 k=0;k<40;++k){file[k]=&overlay<idas3::Model>(m,kShapes+k*96);m.w32(kFile+k*4,kShapes+k*96);}
        float distance=0;t.cpu.stubs.push_back({0x0c1f6ac0,0});t.cpu.watches.push_back({0x0c1f6ac0,[&](Cpu& c){distance=as_float(c.fr[6]);}});t.cpu.stubs.push_back({0x0c033700,0});
        for(u64 i=0;i<cases/8;++i){
            v.model=0;v.car=t.integer(0,34);v.colour=0;const int count=t.integer(1,39),angle=t.integer(500,16000);m.w32(kViewer+0x184,u32(angle));m.w32(kModel+4,kFile);m.w32(kModel+36,u32(count));m.w32(kModel+0x354,kNumbers);
            for(u32 k=0;k<212;++k)m.w32(kNumbers+k*4,u32(t.chance(30)?-1:t.integer(0,39)));for(u32 k=0;k<40;++k)for(u32 o=8;o<20;o+=4)m.wf(kShapes+k*96+o,t.real(-3,3));
            r[4]=kViewer;t.cpu.call(kLoad,kStack);const float mine=idas3::viewing_distance(models,count,angle);
            if(as_bits(mine)!=as_bits(distance)){std::printf("distance %llu: original %g, readable %g\n",(unsigned long long)i,distance,mine);return 1;}
            calls.original.clear();++t.compared;
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the seven pages",(unsigned long long)cases);t.report(0x0c0377c0,0x0c0398a0,summary,start);
}
