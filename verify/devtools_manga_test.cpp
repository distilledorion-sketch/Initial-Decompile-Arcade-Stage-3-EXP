// needs: devtools/manga.cpp
// The manga page of "Test Run": stopping the cars, the fourteen exposures, and the smoke, puff by puff.
//   devtools_manga_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../devtools/manga.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kPage=0x0d010000,kScene=0x0d011000,kCarA=0x0d012000,kCarB=0x0d013000,kLooks=0x0d014000,kSmoke=0x0d015000,kBegin=0x0c0d7020,kEnd=0x0c0d70a0,kCourse=0x0c0d7340,kCars=0x0c0d70e0,kPicture=0x0c0d7540,
    kPush=0x0c1f6610,kPop=0x0c1f65c0,kMove=0x0c1fd060,kTurnX=0x0c1f6770,kTurnY=0x0c1f6780,kTurnZ=0x0c1f6790,kSize=0x0c1f69d0,kModel=0x0c1d7120,kRandom=0x0c1f9ea0;
Harness t;Memory& m=t.m;CallLog calls{t.cpu};
struct Drawing final:MangaDrawing{
    void begin(int side)override{calls.made(kBegin,kPage,side);}void end()override{calls.made(kEnd,kPage);}void draw_course()override{calls.made(kCourse,kPage);}void draw_cars()override{calls.made(kCars,kPage);}void draw_picture(int side,float d)override{calls.made(kPicture,kPage,side,as_bits(d));}
};
struct Dice final:RandomNumbers{std::mt19937 r;float next()override{return float(r()&0x7fff)/32768.0f;}};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_manga_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kPage+248,sizeof(MangaPage),"page"}};t.scratch={{kPage+8,64,"view"}};t.prepare();auto& scene=overlay<MangaSceneInMemory>(m,kPage);scene.race=kScene;m.w32(kScene+1048,kCarA);
    calls.replace(kBegin,2);calls.replace({kEnd,kCourse,kCars},1);for(u32 a:{0x0c063ce0u,0x0c0d6de0u})c.stubs.push_back({a,0});
    const auto note=[&](u32 routine,std::function<void(Cpu&)> f){c.stubs.push_back({routine,0});c.watches.push_back({routine,f});};note(kPicture,[&](Cpu& r){calls.original.push_back({kPicture,r.r[4],r.r[5],r.fr[4]});});
    Dice dice[2];note(kRandom,[&](Cpu& r){r.fr[0]=as_bits(dice[0].next());});for(u32 a:{kPush,kPop,kModel})c.stubs.push_back({a,0});note(kMove,[&](Cpu& r){calls.original.push_back({kMove,m.r32(r.r[4]),m.r32(r.r[4]+4),m.r32(r.r[4]+8)});});
    for(u32 a:{kTurnX,kTurnY,kTurnZ})note(a,[&calls=calls,a](Cpu& r){calls.original.push_back({a,r.fr[4]});});note(kSize,[&](Cpu& r){calls.original.push_back({kSize,r.fr[4],r.fr[5],r.fr[6]});});
    auto& page=scene.page;Drawing drawing;const auto random_car=[&](u32 at){for(u32 o=0;o<168;o+=4)m.w32(at+o,t.rng());auto& car=overlay<CarSnapshot>(m,at);for(Vec3* v:{&car.position,&car.movement})*v={t.real(-500,500),t.real(-50,50),t.real(-500,500)};
        for(float* a:{&car.pitch,&car.facing,&car.roll,&car.previous_rotation[0],&car.previous_rotation[1],&car.previous_rotation[2]})*a=t.real(-3.2f,3.2f);for(auto& e:car.slip_effect_a)e=u8(t.chance(30)?0:t.integer(1,255));};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%90==0){for(u32 o=0;o<sizeof(MangaPage);o+=4)m.w32(kPage+248+o,t.rng());page.phase=page.updates=page.exposures=page.side=0;page.moments=t.integer(0,2);if(t.chance(20))page.phase=t.integer(1,4);}
        if(i%90==0||t.chance(2)){
            random_car(kLooks);random_car(kLooks+0x100);const bool other=t.chance(60);m.w32(kCarA+2396,kLooks);m.w32(kCarA+2400,0);m.w32(kCarB+2396,kLooks+0x200);m.w32(kCarB+2400,kLooks+0x100);m.w32(kScene+1052,other?kCarB:0);
            if(!t.compare("stop",i,[&]{c.r[4]=kPage;c.call(0x0c0d6920,kStack);return 0u;},[&]{remember_cars(page,overlay<CarSnapshot>(m,kLooks),other?&overlay<CarSnapshot>(m,kLooks+0x100):nullptr);return 0u;}))return 1;
        }
        int news=0;if(!t.compare("page",i,[&]{c.r[4]=kPage;return c.call(0x0c0d6ea0,kStack);},[&]{news=update_manga_page(page,drawing);return u32(news);})||!calls.same("page",i))return 1;
        if(news==kNextExposure&&!t.compare("next",i,[&]{c.r[4]=kPage;c.call(0x0c0d6e40,kStack);return 0u;},[&]{next_exposure(page);return 0u;}))return 1;
        if(i%8==0){
            random_car(kLooks+0x300);const int puffs=t.integer(0,15);dice[0].r.seed(u32(i));dice[1].r.seed(u32(i));for(u32 o=0;o<64;o+=4)m.wf(kSmoke+o,t.real(-2,2));
            c.r[4]=kSmoke;c.r[5]=kLooks+0x300;c.r[6]=u32(puffs);c.call(0x0c0d5e40,kStack);
            const auto smoke=smoke_of(overlay<CarSnapshot>(m,kLooks+0x300),puffs,dice[1]);std::size_t k=0;const auto& original=calls.original;bool same=true;std::size_t at=0;
            // The original also moves to the car when no wheel smokes: such puffs are only skipped here.
            const auto is=[&](std::initializer_list<u32> call){same=same&&at<original.size()&&original[at]==CallLog::Call(call);++at;};
            while(at<original.size()&&same){
                const auto& place=original[at];const std::size_t begin=at;at+=4;
                while(at<original.size()&&same&&!(original[at][0]==kMove&&at+1<original.size()&&original[at+1][0]==kTurnX)){
                    if(k>=smoke.size()){same=false;break;}const Puff& p=smoke[k++];const u32 wheel=kSmoke+32+12*u32(p.wheel-2);
                    same=place==CallLog::Call{kMove,as_bits(p.car.x),as_bits(p.car.y),as_bits(p.car.z)}&&original[begin+1][1]==as_bits(p.car_angles.x)&&original[begin+2][1]==as_bits(p.car_angles.y)&&original[begin+3][1]==as_bits(p.car_angles.z);
                    is({kMove,m.r32(wheel),m.r32(wheel+4),m.r32(wheel+8)});is({kSize,as_bits(p.size.x),as_bits(p.size.y),as_bits(p.size.z)});is({kTurnX,as_bits(p.turn.x)});is({kTurnY,as_bits(p.turn.y)});is({kTurnZ,as_bits(p.turn.z)});
                }
            }
            if(!same||k!=smoke.size()){std::printf("the smoke differs in case %llu at puff %zu of %zu\n",(unsigned long long)i,k,smoke.size());return 1;}calls.original.clear();++t.compared;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the manga page",(unsigned long long)cases);t.report(0x0c0d5e40,0x0c0d7000,summary,start);
}
