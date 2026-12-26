// needs: panels/talk_files.cpp
// Compares how a talk with a rival begins, and how one is exchanged for another, with panels/talk_files.cpp: the names of all files that are asked for, and the calls.
//   panels_talk_files_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../panels/talk_files.h"
#include "../story/rivals.h"
#include <string>
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kMethods=BuildStage::kMethods,kFlags=0x0c31ce38,kFriend=0x0c31ce45,kMemory=0x0c31ac68;
constexpr u32 kModel=0x0c145fe0,kPlain=0x0c145420,kColours=0x0c191a40,kRandom=0x0c1f9e60,kPictures=0x0c0f4660,kText=0x0c0f5f40,kFirst=0x0c0f8160,kChoose=0x0c0f4b40,kShow=0x0c0f4bc0,kCount=0x0d221000,kDelete=0x0d221010;
struct Exchange final:idas3::TalkExchange{
    CallLog& calls;int first=0;explicit Exchange(CallLog& c):calls(c){}
    void throw_away_pictures()override{calls.made(kDelete,kObject);}
    void throw_away_text()override{calls.made(kDelete,kObject);}
    void make_pictures(const idas3::TalkPlace& p)override{calls.made(kPictures,p.rival,p.view);}
    void make_text(const idas3::TalkPlace& p)override{calls.made(kText,p.rival,p.talk);}
    int first_picture()override{calls.made(kFirst,kObject);return first;}
    void choose_picture(int p)override{calls.made(kChoose,kObject,p);}
    void show_picture()override{calls.made(kShow,kObject);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_talk_files_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};CallLog& calls=stage.calls;Exchange exchange{calls};auto& original=calls.original;
    // working with names runs for real, and so do the lookups by rival
    stage.real.push_back({0x0c222100,0x0c223000});for(u32 r:{0x0c1345c0u,0x0c191920u,0x0c226980u,0x0c226a00u,0x0c226aa0u,0x0c222348u,0x0c0fa5e0u})stage.real.push_back({r,r+1});
    for(const auto& r:std::initializer_list<std::pair<u32,u32>>{{0x0c0f8780,0x0c0f8940},{0x0c0f8b00,0x0c0f9a00},{0x0c0f9a00,0x0c0fa540},{0x0c0fa5e0,0x0c0faa80}})stage.replace_calls(r.first,r.second);
    calls.allow(0x0c0f9a00,true);
    const auto text=[&](u32 a){std::string s;for(;m.r8(a);++a)s+=char(m.r8(a));return s;};std::vector<std::string> files,expected;
    t.cpu.watches.push_back({kModel,[&](Cpu& c){const std::string p=text(c.r[5]),q=text(c.r[6]);files.push_back(p.substr(0,p.size()-3));if(p.substr(p.size()-3)!="pol"||q!=files.back()+"tex")files.push_back("not a pair: "+q);}});
    stage.note(kColours,2);stage.note(kRandom,-1);stage.note(kFirst,1,0);stage.note(kChoose,2);stage.note(kShow,1);stage.note(kPictures,-1);stage.note(kText,-1);
    t.cpu.watches.push_back({kPictures,[&](Cpu& c){original.push_back({kPictures,m.r32(c.r[15]),m.r32(c.r[15]+4)});}});t.cpu.watches.push_back({kText,[&](Cpu& c){original.push_back({kText,c.r[5],c.r[6]});}});
    // every object's method for deleting, and the one that counts shapes: no shapes, so nothing to prepare
    t.cpu.stubs.push_back({kCount,0});m.w32(kMethods+64+4,kCount);t.cpu.stubs.push_back({kDelete,kObject});m.w32(kMethods+8+4,kDelete);t.cpu.watches.push_back({kDelete,[&](Cpu& c){original.push_back({kDelete,c.r[4]});}});
    const auto words=[&](u32 a){return reinterpret_cast<const std::int32_t*>(m.at(a,4));};
    const idas3::TalkPlaces places{words(0x0c2637f8),words(0x0c263874)};
    const std::vector<Region> kPlaceFields={{kSelf+368,24,"place"},{kSelf+504,4,"car"},{kFlags,4,"flags"}};
    const std::vector<Region> kScene={{kSelf+392,136,"the scene's own"},{kMemory,8,"picture memory"},{kFriend,1,"friend"},{0x0c31ac6c,4,"picture"}};const std::vector<Region> none;
    const auto start=std::chrono::steady_clock::now();u64 friends=0;
    try{for(u64 i=0;i<cases;++i){
        const int rival=t.integer(0,30),talk=t.integer(0,21),wet=t.integer(0,1),car=t.integer(0,34),course=t.integer(0,8);
        for(u32 o=364;o<520;o+=4)m.w32(kSelf+o,kObject);m.w32(kSelf+12,kMethods);m.w32(kFlags,t.rng());m.w32(kStack,u32(car));
        auto& whole=overlay<idas3::RivalSceneInMemory>(m,kSelf);auto& place=whole.place;
        if(!stage.same("place",i,kPlaceFields,none,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=u32(rival);r[6]=u32(talk);r[7]=u32(wet);t.cpu.call(0x0c0f8780,kStack);return 0u;},[&]{
            place=idas3::place_of_talk(rival,talk,wet,places);whole.scene.car=car;m.w32(kFlags,(m.r32(kFlags)&~idas3::kSpecialRival)|(idas3::is_special_rival(rival)?idas3::kSpecialRival:0));return 0u;}))return 1;
        // the files of a rival's talk, in any place
        place={t.chance(10)?31:rival,talk,t.integer(0,40),course,t.integer(0,1),t.integer(0,1)};if(t.chance(15))place.rival=29;const int lot=t.integer(0,32767);calls.returns(kRandom,u32(lot));files.clear();expected.clear();
        if(!stage.same("files",i,{{kFriend,1,"friend"}},kScene,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c0f8b00,kStack);return 0u;},[&]{
            const auto along=idas3::draw_friend(place.rival,lot);friends+=along.seen;m.w8(kFriend,u8(along.who));idas3::TalkFiles f;idas3::name_talk_files(f,place,place.rival<31?text(m.r32(0x0c31abe4+4*u32(place.rival))).c_str():"",along);
            expected={f.driver,f.view};if(f.along[0])expected.push_back(f.along);
            calls.made(kPictures,place.rival,place.view);calls.made(kText,place.rival,place.talk);calls.made(kFirst,kObject);calls.made(kChoose,kObject,u32(exchange.first));calls.made(kShow,kObject);
            if(const int c=idas3::extra_colours(place.rival);c>=0)calls.made(kColours,c,0);return 0u;}))return 1;
        if(files!=expected){std::printf("other files in case %llu:",(unsigned long long)i);for(const auto* l:{&files,&expected}){std::printf("\n ");for(const auto& f:*l)std::printf(" %s",f.c_str());}std::puts("");return 1;}
        // Bunta's
        calls.allow(0x0c0f9a00,false);
        if(!stage.same("Bunta's place",i,kPlaceFields,none,[&]{auto& r=t.cpu.r;r[4]=kSelf;r[5]=u32(talk);r[6]=u32(course);r[7]=u32(car);t.cpu.call(0x0c0f88c0,kStack);return 0u;},[&]{place=idas3::place_of_bunta_talk(talk,course);whole.scene.car=car;return 0u;}))return 1;
        calls.allow(0x0c0f9a00,true);
        files.clear();expected.clear();
        if(!stage.same("Bunta's files",i,{},kScene,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c0f9a00,kStack);return 0u;},[&]{
            idas3::TalkFiles f;idas3::name_talk_files(f,place,"",{});expected={f.driver,f.view};
            calls.made(kPictures,place.rival,place.view);calls.made(kText,place.rival,place.talk);calls.made(kFirst,kObject);calls.made(kChoose,kObject,u32(exchange.first));calls.made(kShow,kObject);return 0u;}))return 1;
        if(files!=expected){std::printf("other files for Bunta in case %llu: %s %s\n",(unsigned long long)i,files[0].c_str(),files[1].c_str());return 1;}
        // from one talk to another
        const int step=t.integer(1,2);exchange.first=t.integer(0,30);calls.returns(kFirst,u32(exchange.first));auto& scene=overlay<idas3::RivalSceneInMemory>(m,kSelf).scene;auto& memory=overlay<idas3::PictureMemory>(m,kMemory);
        scene.phase=t.integer(0,3);scene.hurry=1;scene.pictures=t.chance(80)?kObject:0;scene.talk=t.chance(80)?kObject:0;
        if(!stage.same("exchange",i,{{kSelf+372,4,"talk"},{kSelf+420,4,"phase"},{kSelf+508,4,"hurry"},{kMemory,8,"picture memory"}},none,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=u32(step);t.cpu.call(0x0c0faa40,kStack);return 0u;},[&]{
            idas3::exchange_talk(place,scene,memory,place.talk+step,exchange);return 0u;}))return 1;
        t.cpu.r[4]=u32(talk);if((t.cpu.call(0x0c0f4640,kStack)!=0)!=idas3::talk_exists(talk)){std::printf("talk %d\n",talk);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("a friend came along %llu times\n",(unsigned long long)friends);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu talks begun and exchanged",(unsigned long long)cases);t.report(0x0c0f4640,0x0c0fac00,summary,start);
}
