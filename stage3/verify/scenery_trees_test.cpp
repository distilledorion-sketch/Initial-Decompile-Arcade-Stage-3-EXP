// needs: scenery/trees.cpp
// Compares which trees are drawn with scenery/trees.cpp.
//   scenery_trees_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../scenery/trees.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kLand=0x0d011000,kTreesAt=0x0d012000,kModels=0x0d01f000,kTable=0x0d01f100,kCuts=0x0d01f200,kHeap=0x0d020000,
    kVisible=0x0c0ff000,kDraw=0x0c0ff100,kTo=0x0c1fd060,kTurnY=0x0c1f68a0,kScale=0x0c1f69d0,kCourseCuts=0x0c191ce0,kSmallAllocate=0x0c021960,kVectorAllocate=0x0c021f00;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: scenery_trees_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;
    u32 blind=0,heap=kHeap;const auto visible=[&](int n){return (u32(n)*2654435761u^blind)>>16&1;};
    for(u32 r:{kVisible,kDraw,kTo,kTurnY,0x0c1f67e0u,kScale,kSmallAllocate,kVectorAllocate,0x0c055d60u})calls.replace(r,-1);calls.replace(kCourseCuts,-1,kCuts);
    // Memory for the original's lists
    t.cpu.watches.push_back({kSmallAllocate,[&](Cpu& c){calls.returns(kSmallAllocate,heap);heap+=(c.r[5]+31)&~31u;}});t.cpu.watches.push_back({kVectorAllocate,[&](Cpu& c){calls.returns(kVectorAllocate,heap);heap+=(c.r[4]+31)&~31u;}});
    t.cpu.watches.push_back({kVisible,[&](Cpu& c){calls.returns(kVisible,visible(s32(c.r[5])));original.push_back({kVisible,c.r[5]});}});t.cpu.watches.push_back({kDraw,[&](Cpu& c){original.push_back({kDraw,c.r[5]});++calls.seen[kDraw];}});
    t.cpu.watches.push_back({kTo,[&](Cpu& c){original.push_back({kTo,c.r[4]-4});++calls.seen[kTo];}});
    m.w32(kModels,kTable);m.w16(kTable+24,0);m.w32(kTable+28,kVisible);m.w16(kTable+8,0);m.w32(kTable+12,kDraw);
    struct Out final:idas3::TreeOutput{CallLog& calls;Memory& m;std::function<bool(int)> visible;Out(CallLog& c,Memory& x):calls(c),m(x){}
        void place(const idas3::Tree& tree)override{calls.made(kTo,kTreesAt+u32(reinterpret_cast<const u8*>(&tree)-m.at(kTreesAt,4)));}
        bool can_see(int n)override{calls.made(kVisible,n);return visible(n);}void draw(int n)override{calls.made(kDraw,n);}}out{calls,m};out.visible=visible;
    const auto start=std::chrono::steady_clock::now();
    idas3::TreeMap map=idas3::map_of_trees(nullptr,0,{1,0,1,0,1,1},1,false,nullptr);int count=0;bool by_section=false;idas3::TreeLand land{};idas3::Vec3 car{};auto* const trees=&overlay<idas3::Tree>(m,kTreesAt);auto& self=overlay<idas3::TreesInMemory>(m,kSelf);const auto put=[&](u32 a,const idas3::Pose& p){const idas3::Vec3 rows[4]={p.right,p.up,p.ahead,p.origin};for(u32 k=0;k<4;++k){for(u32 j=0;j<3;++j)m.wf(a+16*k+4*j,(&rows[k].x)[j]);m.wf(a+16*k+12,k==3);}};
    try{for(u64 i=0;i<cases;++i){
        if(i%100==0){                                       // another course: the original sorts its trees
            count=t.integer(0,300);by_section=t.chance(40);land=t.chance(50)?idas3::TreeLand{574,-574,0,-2931,32,64}:idas3::TreeLand{t.real(100,2500),t.real(-600,0),t.real(0,2900),t.real(-2300,-100),t.integer(8,40),t.integer(8,64)};
            const float within=t.pick({180.0f,170.0f,160.0f,150.0f,120.0f,110.0f,100.0f,90.0f,40.0f});const int cuts=t.integer(0,34);s32 at=0;for(int k=0;k<cuts;++k){at+=t.integer(1,300);m.w32(kCuts+4*u32(k),u32(at));}m.w32(kCuts+4*u32(cuts),0xffffffff);
            car={t.real(land.left,land.right),0,t.real(land.near_end,land.far_end)};
            for(int k=0;k<count;++k){const float spread=t.pick({30.0f,200.0f,500.0f});trees[k]={t.integer(0,9),{car.x+t.real(-spread,spread),t.real(-20,20),car.z+t.real(-spread,spread)},t.integer(0,65535),t.integer(0,65535),t.real(0.5f,2),t.chance(50),cuts?t.integer(0,at+100):0,0};}
            put(kLand,idas3::Pose({0,0,0}));m.wf(kLand+64,land.right);m.wf(kLand+68,land.left);m.wf(kLand+72,land.far_end);m.wf(kLand+76,land.near_end);m.w32(kLand+80,u32(land.columns));m.w32(kLand+84,u32(land.rows));m.wf(kLand+88,within);m.wf(kLand+92,within);m.w32(kLand+96,0x2000);
            std::memset(m.at(kSelf,4),0,0x200);self.count=count;self.trees.at=kTreesAt;self.models=kModels;self.choice=by_section?2:0;heap=kHeap;
            t.cpu.r[4]=kSelf;t.cpu.r[5]=kLand;t.cpu.call(0x0c084780,kStack);original.clear();
            map=idas3::map_of_trees(trees,count,land,within,by_section,&overlay<s32>(m,kCuts));
            if(self.columns!=land.columns||self.rows!=land.rows||self.shown_within!=within*within||self.looked_at_within!=within*within||self.cell_width!=map.cell_width||self.cell_depth!=map.cell_depth||self.near_x!=map.near_x||self.near_z!=map.near_z||self.far_x!=map.far_x||self.far_z!=map.far_z){std::printf("DIFFERENT MAP in %llu\n",(unsigned long long)i);return 1;}
        }
        if(t.chance(50))car={car.x+t.real(-40,40),t.real(-10,10),car.z+t.real(-40,40)};else if(t.chance(10))car={t.real(land.left,land.right),0,t.real(land.near_end,land.far_end)};
        self.car=car;const int from=t.integer(0,31),to=t.integer(from,33);self.sections.from=t.integer(0,40);self.sections.from_again=from;self.sections.to=to;self.first_model=70;blind=t.rng();
        idas3::Pose view({t.real(-900,900),t.real(-20,20),t.real(-900,900)});view.yaw(t.real(-3,3));put(kLand+256,view);t.cpu.r[4]=kLand+256;t.cpu.call(0x0c1fc5a0,kStack);
        const idas3::TreeRange range{0,from,to,to};
        if(!t.compare("trees",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c084320,kStack);return 0u;},[&]{idas3::draw_trees(trees,count,map,by_section?&range:nullptr,70,car,out);return 0u;})||!calls.same("trees",i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu trees looked at, %llu drawn\n",(unsigned long long)calls.seen[kTo],(unsigned long long)calls.seen[kDraw]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures with trees",(unsigned long long)cases);t.report(0x0c084320,0x0c085400,summary,start);
}
