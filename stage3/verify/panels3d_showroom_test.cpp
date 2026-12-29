// needs: panels3d/showroom.cpp models/matrices.cpp
// Compares the car on the pages of the menus and in the ranking with panels3d/showroom.cpp: where it stands as seen by the camera, its shadow and its mirror image.
//   panels3d_showroom_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../panels3d/showroom.h"
using namespace verify;using idas3::Pose;using idas3::Vec3;
namespace {
constexpr u32 kPage=0x0d010000,kBank=0x0d012000,kModels=0x0d012040,kRecords=0x0d012100,kCar=0x0d014000,kCarTable=0x0d015000,kShadow=0x7000,kSheet=0x0d016000,kSheetTable=0x0d016100,kPlaceOf=0x0d0f0000,kDrawCar=0x0d0f0010,
    kModel=0x0c1d7120,kHeight=0x0c029ec0,kWhichCar=0x0c133aa0,kCover=0x0c0c5200,kMenu=0x0c1bbcc0,kLook=0x0c1d0880,kLight=0x0c053480,kPart=0x0c05a8e0,kMirror=0x0c1fb440,kSign=0x0c128f80,kSigns=0x0c129040,kFadeLength=0x0c192560;
std::array<float,16> matrix(const Pose& p){return {p.right.x,p.right.y,p.right.z,0,p.up.x,p.up.y,p.up.z,0,p.ahead.x,p.ahead.y,p.ahead.z,0,p.origin.x,p.origin.y,p.origin.z,1};}
struct Screen final:idas3::ShowroomPageOutput,idas3::RankingScreen,idas3::OldCardSign{
    CallLog& calls;Memory& m;Screen(CallLog& c,Memory& mm):calls(c),m(mm){}
    void drawn(u32 what,const Pose& p){CallLog::Call c{what};const auto a=matrix(p);for(int k:{0,1,2,4,5,6,8,9,10,12,13,14})c.push_back(as_bits(a[std::size_t(k)]+0.0f));calls.readable.push_back(c);}
    void car(const Pose& p)override{drawn(kDrawCar,p);}void shadow(const Pose& p,const Vec3&)override{drawn(kModel+kShadow,p);}void floor(const Pose& p)override{drawn(kModel+kShadow-3,p);}
    void look()override{calls.made(kLook,kPage+148);}void cover(u32 c)override{calls.made(kCover,0x4444,c,0);}void menu()override{calls.made(kMenu,0x3333);}
    void light()override{calls.made(kLight,0x2222);}void mirrored(bool on)override{calls.made(kMirror,on);}void without_reflections(bool on)override{m.w32(kCar+224,on?0:2);}
    void sign(int n,const Vec3& by)override{calls.made(kSign,kSheet,n,as_bits(1+by.x),as_bits(2+by.y),as_bits(3.0f+by.z));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels3d_showroom_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRecords,3*168,"cars"},{kPage+140,8,"turned"},{kCar+224,4,"reflections"}};t.scratch={{kPage+300,4,"angle of the view"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    {const u32 context=t.cpu.call(0x0c221fc0,kStack),chain=0x0d080000;t.scratch.push_back({chain,64,"exception records"});if(m.r32(context+4)==0)m.w32(context+4,chain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,chain+32);}
    CallLog calls{t.cpu};auto& r=t.cpu.r;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    const auto drawn=[&](Cpu& c,u32 what){CallLog::Call k{what};for(int i:{0,1,2,4,5,6,8,9,10,12,13,14})k.push_back(as_bits(as_float(c.xf[i])+0.0f));calls.original.push_back(k);};
    calls.replace({kDrawCar,kModel,kHeight,kWhichCar,kCover,kSign,kPart,0x0c1d09e0,0x0c10f460,kPlaceOf,kSigns},-1);calls.replace(kMenu,1);calls.replace(kLook,1);calls.replace(kLight,1);calls.replace(kMirror,-1);
    bool ranking=false;on(kMirror,[&](Cpu& c){if(ranking)calls.original.push_back({kMirror,c.r[4]});});on(kDrawCar,[&](Cpu& c){drawn(c,kDrawCar);});on(kModel,[&](Cpu& c){drawn(c,kModel+c.r[4]);});on(kPart,[&](Cpu& c){calls.returns(kPart,kShadow-3+c.r[5]);});
    float height=0;int kind=0;on(kHeight,[&](Cpu& c){c.fr[0]=as_bits(height);});on(kCover,[&](Cpu& c){calls.original.push_back({kCover,c.r[4],c.r[5],c.r[6]});});on(kWhichCar,[&](Cpu&){calls.returns(kWhichCar,u32(kind));});
    on(kSign,[&](Cpu& c){calls.original.push_back({kSign,c.r[4],c.r[5],m.r32(c.r[6]+48),m.r32(c.r[6]+52),m.r32(c.r[6]+56)});});on(kPlaceOf,[&](Cpu& c){m.wf(c.r[2],1);m.wf(c.r[2]+4,2);m.wf(c.r[2]+8,3);});
    m.w32(kBank+4,kModels);m.w32(kBank+12,kRecords);m.w32(kBank+16,kShadow);for(u32 k=0;k<3;++k)m.w32(kModels+4*k,kCar);m.w32(kCar+76,kCarTable);m.w16(kCarTable+8,0);m.w32(kCarTable+12,kDrawCar);
    m.w32(kSheet,kSheetTable);m.w32(kSheet+44,kSheet);m.w16(kSheetTable+72,0);m.w32(kSheetTable+76,kPlaceOf);
    m.w32(kSheet+40+4,kSheet);Screen screen{calls,m};const auto* shapes=&overlay<idas3::CarShape>(m,0x0c265af4);const auto* ranking_shapes=&overlay<idas3::CarShape>(m,0x0c23be08);const auto* heights=&overlay<float>(m,0x0c2f4ed8);
    const int kFadeTime=int(t.cpu.call(kFadeLength,kStack));
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<640;k+=4)m.w32(kPage+k,t.rng());auto* cars=&overlay<idas3::CarSnapshot>(m,kRecords);
        for(u32 k=0;k<3;++k){cars[k].position={t.real(-3,3),t.real(-1,1),t.real(-3,3)};cars[k].pitch=t.real(-0.3f,0.3f);cars[k].facing=t.real(-7,7);cars[k].roll=t.real(-0.3f,0.3f);}
        kind=t.integer(0,34);height=t.real(0.2f,0.4f);const int which=t.integer(0,2),updates=t.integer(0,200);const bool covered=t.chance(50);
        Pose view({t.real(-9,9),t.real(-9,9),t.real(-9,9)});idas3::yaw_turns(view,t.integer(0,65535));idas3::pitch_turns(view,t.integer(0,65535));
        const auto load=[&](const Pose& p){const auto a=matrix(p);std::memcpy(t.cpu.xf,a.data(),64);};
        const char* what="";bool same=true;ranking=i%8>=5;
        if(i%8<5){
            m.w32(kPage+416,0x2222);m.w32(kPage+420,kCar+0x800);for(u32 k:{436u,444u,448u})m.w32(kPage+k,k==436?kSheet:kBank);m.w32(kPage+480,u32(which));m.w32(kPage+572,u32(updates));
            const int darkness=t.integer(0,15);idas3::ShowroomPage page{false,idas3::kCardView,covered,darkness,15};
            if(i%8<2){
                page.turns=true;m.w32(kBank+8,1);m.w32(kPage+576,u32(darkness));m.w32(kPage+580,0x4444);m.w32(kPage+584,covered);m.w32(kPage+608,0x3333);const int card=t.integer(0,3);m.w8(0x0c31ce44,u32(card));
                same=t.compare(what="page for the name",i,[&]{load(Pose({0,0,0}));r[4]=kPage;t.cpu.call(0x0c128500,kStack);return 0u;},[&]{idas3::draw_showroom_car(page,cars[0],shapes[kind],height,screen);
                    idas3::draw_showroom_cover(page,screen);if(card==2)idas3::draw_old_card_sign(updates,screen);screen.menu();return 0u;});
            }else if(i%8==2&&t.chance(50)){                 // the old card. Its cover is as dark as the time that a fade takes: 0C192560
                m.w32(kPage+460,u32(darkness));m.w32(kPage+464,covered);m.w32(kPage+472,0x4444);m.w32(kPage+520,0x3333);page.darkest=kFadeTime;
                same=t.compare(what="page for the old card",i,[&]{load(Pose({0,0,0}));r[4]=kPage;t.cpu.call(0x0c124c80,kStack);return 0u;},[&]{idas3::draw_showroom_car(page,cars[0],shapes[kind],height,screen);idas3::draw_showroom_cover(page,screen);screen.menu();return 0u;});
            }else if(i%8==2){
                page.view=idas3::kChoiceView;page.darkest=t.integer(1,30);m.w32(kPage+464,u32(darkness));m.w32(kPage+468,u32(page.darkest));m.w32(kPage+472,covered);m.w32(kPage+460,0x4444);m.w32(kPage+688,0x3333);
                same=t.compare(what="choosing a car",i,[&]{load(Pose({0,0,0}));r[4]=kPage;t.cpu.call(0x0c12eb20,kStack);return 0u;},[&]{idas3::draw_showroom_car(page,cars[which],shapes[kind],height,screen);idas3::draw_showroom_cover(page,screen);screen.menu();return 0u;});
            }else{
                m.w32(kBank+8,3);
                if(i%8==3)same=t.compare(what="turning",i,[&]{r[4]=kBank;t.cpu.call(0x0c10f420,kStack);return 0u;},[&]{for(u32 k=0;k<3;++k)idas3::turn_shown_car(cars[k]);return 0u;});
                else same=t.compare(what="a car anywhere",i,[&]{load(view);r[4]=kBank;r[5]=u32(which);t.cpu.call(0x0c10f8c0,kStack);load(view);r[4]=kBank;r[5]=u32(which);r[6]=kPage;t.cpu.call(0x0c10fa00,kStack);return 0u;},
                    [&]{idas3::draw_shown_car(view,cars[which],height,screen);idas3::draw_shown_shadow(view,cars[which],shapes[kind],screen);return 0u;});
            }
        }else{
            const bool there=t.chance(80);int turned=t.integer(-70000,70000);const int number=t.chance(90)?kind:t.integer(34,60);m.w32(kPage+120,there?kCar:0);m.w32(kPage+128,u32(number));m.w32(kPage+136,0x1111);m.w32(kPage+140,0x2222);m.w32(kPage+144,u32(turned));
            if(i%8<7)same=t.compare(what="ranking",i,[&]{load(view);r[4]=kPage;t.cpu.call(0x0c02f8e0,kStack);return 0u;},[&]{const int c=std::min(number,34);idas3::draw_ranking_car(view,turned,there,ranking_shapes[c],heights[c],screen);m.w32(kPage+144,u32(turned));return 0u;});
            else same=t.compare(what="floor of the ranking",i,[&]{load(view);r[4]=kPage;t.cpu.call(0x0c02fa60,kStack);return 0u;},[&]{idas3::draw_ranking_floor(view,screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures with a car",(unsigned long long)cases);t.report(0x0c10f420,0x0c12ec00,summary,start);
}
