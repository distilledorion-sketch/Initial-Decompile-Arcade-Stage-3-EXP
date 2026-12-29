// needs: cars/assembly.cpp models/model_file.cpp
// How a car is put together: file names (0C035AC0), choices (0C0283C0 and others), opponents (0C035F00), preparing the models (0C0267C0), strengths (0C028B80, 0C028C80)
// and everything that follows from a change of parts or colour (0C029040).
//   cars_assembly_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../cars/assembly.h"
using namespace verify;
namespace {
constexpr u32 kCar=0x0d010000,kCarBytes=0x960,kFile=0x0d011000,kNumbers=0x0d012000,kModels=0x0d020000,kModelBytes=0x580,kCopies=0x0d050000,kFileModels=136,kWork=0x0d013000,
    kCopy=0x0c1cf360,kPrepare=0x0c1d8a60,kPending=0x0c212960,kContext=0x0c2f4b94,kWet=0x0c31c9bc,kNumberTable=0x0c33b250;
Harness t;
u32 at(const void* p){return p?u32(static_cast<const u8*>(p)-t.m.at(kRamBase,4))+kRamBase:0;}
template<class T>T* host(u32 a){return a?&overlay<T>(t.m,a):nullptr;}
struct Car {                                                 // the readable structures, taken from and put back into the game's memory
    idas3::CarModels models{};idas3::CarPaint paint{};std::vector<idas3::Model*> file=std::vector<idas3::Model*>(kFileModels);
    void load(){
        Memory& m=t.m;auto& c=overlay<idas3::CarInMemory>(m,kCar);models.number=c.model;models.numbers=&overlay<s32>(m,c.numbers);for(u32 i=0;i<kFileModels;++i)file[i]=host<idas3::Model>(m.r32(kFile+i*4));models.file=file.data();
        for(u32 i=0;i<47;++i)models.tunnel[i]=host<idas3::Model>(c.tunnel[i]);for(u32 i=0;i<107;++i)paint.layer[i]=host<idas3::Material>(c.layer[i].at);
        for(u32 i=0;i<8;++i)paint.takes_colour[i]=c.takes_colour[i];
        for(u32 i=0;i<100;++i)paint.same[i]=host<idas3::Material>(c.same[i].at);
        paint.count=c.same_count;paint.gloss=c.gloss;paint.red=c.red;paint.green=c.green;paint.blue=c.blue;paint.highlight=c.highlight;
        paint.reflections=c.reflections;paint.tunnel_light=c.tunnel_light;paint.colour_changed=c.colour_changed!=0;
    }
    void store(){
        auto& c=overlay<idas3::CarInMemory>(t.m,kCar);for(u32 i=0;i<47;++i)c.tunnel[i]=at(models.tunnel[i]);for(u32 i=0;i<107;++i)c.layer[i].at=at(paint.layer[i]);
        for(u32 i=0;i<8;++i)c.takes_colour[i]=paint.takes_colour[i];for(u32 i=0;i<100;++i)c.same[i].at=at(paint.same[i]);
        c.same_count=paint.count;c.gloss=paint.gloss;c.red=paint.red;c.green=paint.green;c.blue=paint.blue;c.highlight=paint.highlight;
        c.reflections=paint.reflections;c.tunnel_light=paint.tunnel_light;if(!paint.colour_changed)c.colour_changed=0;
    }
};
void make_model(u32 model,bool many){
    Memory& m=t.m;u32 p=model+96;const auto put=[&](u32 v){m.w32(p,v);p+=4;};for(u32 o=0;o<96;o+=4)m.w32(model+o,0);m.w32(model,0x100);
    const u32 sure=t.chance(80)?0:u32(t.integer(1,2));       // a model without any material would stop the original
    for(u32 s=0;s<3;++s){
        if(s!=sure&&t.chance(70))continue;
        const u32 start=p;const bool crowd=many&&s==sure&&t.chance(50);
        for(int k=crowd?9:t.integer(1,many?2:1);k>0;--k){
            const u32 colour=t.rng();put(0x08000500);put(t.rng()&0x1ff);put(t.rng());put(t.chance(60)?colour|0xffffff:colour);for(int i=0;i<4;++i)put(t.rng());
            for(int i=0;i<2;++i){put(0x08000000);put(u32(t.chance(60)?-1:t.integer(0,40)));put(0x08000000);put(t.rng());}
            for(int n=crowd?0:t.integer(1,2);n>0;--n){const u32 count=u32(t.integer(0,1));put((t.rng()&0xfffff0ff)|0x700);for(int i=0;i<5;++i)put(t.rng());put(10);put(count);p+=count*24;}
        }
        m.w32(model+64+s*8,start-(model+64+s*8));m.w32(model+68+s*8,p-start);
    }
    m.w32(model+24,p-model);if(p>model+kModelBytes)throw Fault("model too long");
}
struct Loading final:idas3::CarLoading{
    CallLog& calls;u32 n=0;explicit Loading(CallLog& c):calls(c){}
    static u32 copy_to(u32 model,u32 n){const u32 to=kCopies+n*kModelBytes;std::memcpy(t.m.at(to,4),t.m.at(model,4),kModelBytes);return to;}
    idas3::Model* copy(idas3::Model& m)override{calls.made(kCopy,at(&m),0);return host<idas3::Model>(copy_to(at(&m),n++));}
    void prepare_textures(idas3::Model& m)override{calls.made(kPrepare,at(&m),0);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: cars_assembly_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kCar,kCarBytes,"car"},{kModels,kFileModels*kModelBytes,"models"},{kCopies,47*kModelBytes,"copies"}};t.scratch={{kContext,4,"texture base"},{0x0c989fc8,4,"texture base"},{kWork,256,"work"}};t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;
    u32 copies=0;Loading loading(calls);auto& body=overlay<idas3::CarInMemory>(m,kCar);
    t.cpu.stubs.push_back({kCopy,0});t.cpu.watches.push_back({kCopy,[&](Cpu& c){calls.original.push_back({kCopy,c.r[4],c.r[5]});c.stubs[0].second=Loading::copy_to(c.r[4],copies++);}});calls.replace(kPrepare,2);
    for(u32 a:{kPending,0x0c16d680u})t.cpu.stubs.push_back({a,0});
    r[4]=1;r[5]=0xffff;t.cpu.call(0x0c191460,kStack);         // the program fills its table of track widths when it starts
    std::vector<const idas3::Track*> wider;std::vector<const u8(*)[36]> colours;for(u32 i=0;i<35;++i){wider.push_back(&overlay<idas3::Track>(m,m.r32(0x0caaea20+i*4)));colours.push_back(reinterpret_cast<const u8(*)[36]>(m.at(m.r32(0x0c33b1a0+i*4),1)));}
    const idas3::AppearanceTables tables{colours.data(),&overlay<s32>(m,0x0c298320),wider.data()};
    const auto start=std::chrono::steady_clock::now();
    try{
        std::string found[4];t.cpu.stubs.push_back({0x0c021960,kWork});t.cpu.stubs.push_back({0x0c033a00,0});t.scratch.push_back({0x0cb53400,0x100,"exception list"});t.scratch.push_back({0x0c380780,0x40,"exception list"});
        t.cpu.watches.push_back({0x0c033a00,[&](Cpu& c){const u32 where[4]={c.r[6],c.r[7],m.r32(c.r[15]),m.r32(c.r[15]+4)};for(int k=0;k<4;++k)found[k]=reinterpret_cast<const char*>(m.at(where[k],1));}});
        for(u32 car=0;car<=35;++car){                        // the files of every car, and of one that has none
            const u32 row=m.r32(0x0c2ef384+(car%35)*4),name=0x0c2ef410+row*64;if(car==35)m.w8(name,0);
            r[4]=car%35;r[5]=1;t.cpu.call(0x0c035ac0,kStack);const auto files=idas3::car_files(overlay<idas3::CarName>(m,name));
            if(found[0]!=files.shapes||found[1]!=files.textures||found[2]!=files.mounts||found[3]!=files.shadow){std::printf("other files for car %u: %s %s %s %s\n",car,found[0].c_str(),found[1].c_str(),found[2].c_str(),found[3].c_str());return 1;}
        }
        for(u32 a:{0x0c057920u,0x0c0257a0u,0x0c025980u,0x0c025cc0u})t.cpu.stubs.push_back({a,0});
        for(u32 car=0;car<35;++car){                         // the order of the versions in its file
            m.w32(kStack+8,1);r[4]=kCar;r[5]=car;t.cpu.call(0x0c026360,kStack);idas3::VersionOrder order;idas3::standard_order(s32(car),order);
            if(body.model!=s32(car)||body.rival!=-1||body.layers!=3||body.shadows!=3||body.lights.updates!=40||std::memcmp(order,body.order,sizeof order)){std::printf("other order for car %u\n",car);return 1;}
        }
        for(u64 i=0;i<cases;++i){
            const s32 car=t.chance(40)?t.pick({0,9,10,18,22,24,33}):t.integer(0,34);for(u32 o=0;o<kCarBytes;o+=4)m.w32(kCar+o,t.rng());body.model=car;auto& fitted=overlay<u32>(m,kCar+0x2d4);auto& order=body.order;idas3::standard_order(car,order);
            body.colour_changed=0;
            for(int n=0;n<4;++n){                            // one choice, or a whole opponent
                static constexpr u32 kFit[]={0x0c0283c0,0x0c028400,0x0c028480,0x0c0284c0,0x0c028500,0x0c028540,0x0c028580,0x0c0285c0,0x0c028660,0x0c0286c0,0x0c028720,0x0c028760};
                const int what=t.integer(0,11),choice=t.integer(0,what==7?6:what==9?3:7);
                if(!t.compare("choice",i,[&]{r[4]=kCar;r[5]=u32(choice);return t.cpu.call(kFit[what],kStack)*0;},[&]{idas3::fit(fitted,idas3::Choice(what),choice,order,car);if(what==idas3::kColour)body.colour_changed=1;return 0u;}))return 1;
            }
            s32 letters[5];for(int k=0;k<5;++k){letters[k]=t.integer(0,300);m.w32(kWork+u32(k)*4,u32(letters[k]));}
            r[4]=kWork;r[5]=kWork+32;t.cpu.call(0x0c057280,kStack);const auto plate=idas3::plate_from_name(letters);
            for(u32 k=0;k<5;++k)if(m.r32(kWork+32+k*4)!=plate.digit[k]){std::printf("other plate in %llu\n",(unsigned long long)i);return 1;}
            s32 rival=t.integer(-1,30);
            if(rival>=0&&!t.compare("opponent",i,[&]{r[4]=kCar;r[5]=u32(rival);return t.cpu.call(0x0c035f00,kStack)*0;},[&]{
                idas3::fit_like_rival(fitted,body.plate,overlay<idas3::RivalCar>(m,0x0c2f4758+u32(rival)*12),overlay<idas3::RivalPlate>(m,0x0c2f48cc+u32(rival)*20),order,car);
                body.rival=rival;body.colour_changed=1;return 0u;}))return 1;
            if(t.chance(60)){static constexpr s32 kStory[]={0,13,29,22,7,8,28,24,12};if(t.chance(50))rival=t.chance(60)?-1:kStory[t.integer(0,8)];}body.rival=rival;
            if(i%4!=0)continue;
            const bool real=t.chance(70);const u32 count=u32(t.chance(20)?5:kFileModels);
            for(u32 k=0;k<kFileModels;++k){if(i<80||t.chance(20))make_model(kModels+k*kModelBytes,i%3==0);m.w32(kFile+k*4,kModels+k*kModelBytes);}
            for(u32 k=0;k<212;++k)m.w32(kNumbers+k*4,u32(t.chance(30)?-1:t.integer(0,int(count)-1)));
            m.w32(kCar+4,kFile);body.numbers=real?m.r32(kNumberTable+u32(car)*4):kNumbers;m.w32(kCar+44,u32(t.integer(0,500)));for(u32 k=0;k<16;++k)m.w32(kCar+0x294+k*4,0);for(u32 k=0;k<107;++k)m.w32(kCar+0xe8+k*4,0);for(u32 k=0;k<100;++k)m.w32(kCar+0x6e0+k*4,0);for(u32 k=0;k<47;++k)m.w32(kCar+0x898+k*4,0);
            copies=loading.n=0;Car c;const int first_texture=s32(m.r32(kCar+44));
            if(!t.compare("prepare",i,[&]{r[4]=kCar;return t.cpu.call(0x0c0267c0,kStack)*0;},[&]{c.load();idas3::prepare_car(c.models,c.paint,first_texture,loading);c.store();return 0u;})||!calls.same("prepare",i))return 1;
            c.load();for(int place=-0;place<212;place+=t.integer(1,20))if((r[4]=kCar,r[5]=u32(place),t.cpu.call(0x0c026100,kStack))!=at(c.models.at(place))){std::printf("place %d differs\n",place);return 1;}
            for(int n=0;n<2;++n){const int place=t.pick({-1,81,141,80,186,139,140,t.integer(80,186),t.integer(80,186)});const float strength=t.real(0,1);const bool tunnel=t.chance(50);
                if(!t.compare("strength",i,[&]{r[4]=kCar;r[5]=u32(place);t.cpu.fr[4]=as_bits(strength);return t.cpu.call(tunnel?0x0c028c80:0x0c028b80,kStack)*0;},[&]{c.load();(tunnel?idas3::set_tunnel_light:idas3::set_reflection)(c.models,c.paint,place,strength);c.store();return 0u;}))return 1;}
            for(int n=0;n<5;++n){
            const u32 wet=u32(t.integer(0,1)),scene=u32(t.integer(0,17));m.w32(kWet,wet);body.scene=s32(scene);if(n){fitted=t.rng()&(t.chance(50)?0xffffffff:t.rng());body.colour_changed=u8(t.integer(0,1));}
            if(!t.compare("refresh",i,[&]{r[4]=kCar;return t.cpu.call(0x0c029040,kStack)*0;},[&]{
                c.load();idas3::AppearanceResult out{};idas3::refresh_car({fitted,rival,s32(scene),wet==1},tables,c.models,c.paint,out);c.store();
                std::memcpy(body.places,out.places,sizeof out.places);body.lights.fitted=out.pop_up_lights;body.wider=out.wider;for(u32 k=0;k<4;++k)body.strength[k]=out.strength[k];return 0u;}))return 1;}
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu cars chosen, %llu put together",(unsigned long long)cases,(unsigned long long)(cases+3)/4);t.report(0x0c0267c0,0x0c029a00,summary,start);
}
