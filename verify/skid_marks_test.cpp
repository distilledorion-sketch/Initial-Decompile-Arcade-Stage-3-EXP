// needs: effects/skid_marks.cpp
// The mark of one wheel over many updates, the pieces compared cut by cut (0C150B80), and which pieces are drawn (0C151120).
//   skid_marks_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../effects/skid_marks.h"
using namespace verify;
namespace {
constexpr u32 kMark=0x0d010000,kEnd=0x0d010100,kView=0x0d010200,kPlayer=0x0d011000,kPieces=0x0d100000,kPieceBytes=0x1000,kAllocate=0x0c021960,kRemove=0x0c022400,kBuild=0x0c1d0c40,kPaint=0x0c1d0720,kDepth=0x0c1d0b60,kDraw=0x0c1506a0,kPlayerPointer=0x0c900954;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: skid_marks_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):2000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);t.prepare();CallLog calls{t.cpu};auto& r=t.cpu.r;
    calls.replace(kBuild,-1,0x0d0f0000);calls.replace(kPaint,-1);calls.replace(kAllocate,-1);calls.replace(kRemove,-1);calls.replace(kDraw,1);calls.replace(kDepth,-1);m.w32(kPlayerPointer,kPlayer);m.w32(0x0c8ff2d8,20);
    u32 given=0,part=0,piece=0;std::vector<u32> spare;             // memory: every piece asks for four blocks
    t.cpu.watches.push_back({kAllocate,[&](Cpu&){if(part==0){if(!spare.empty()){piece=spare.back();spare.pop_back();}else piece=kPieces+kPieceBytes*given++;}static constexpr u32 at[4]={0,0x100,0xc00,0xf00};calls.returns(kAllocate,piece+at[part]);part=(part+1)%4;}});
    t.cpu.watches.push_back({kRemove,[&](Cpu& c){const u32 node=c.r[5],before=m.r32(node),after=m.r32(node+4);m.w32(before+4,after);m.w32(after,before);spare.push_back(node-4);}});
    const auto vector=[&](u32 a){return idas3::Vec3{m.rf(a),m.rf(a+4),m.rf(a+8)};};const auto equal=[](const idas3::Vec3& a,const idas3::Vec3& b){return !std::memcmp(&a,&b,12);};
    struct View final:idas3::SkidView{CallLog& calls;std::vector<float> depths;std::size_t next=0;const idas3::SkidMark* mark=nullptr;std::vector<u32> pieces;explicit View(CallLog& c):calls(c){}
        float depth(const idas3::Vec3& p,float reach)override{calls.made(kDepth,as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(reach));return depths[next++];}
        void draw(const idas3::SkidPiece& p)override{for(std::size_t k=0;k<mark->pieces.size();++k)if(&mark->pieces[k]==&p)calls.made(kDraw,pieces[k]);}}view{calls};
    std::size_t asked=0;t.cpu.watches.push_back({kDepth,[&](Cpu& c){const auto p=vector(c.r[5]);calls.original.push_back({kDepth,as_bits(p.x),as_bits(p.y),as_bits(p.z),c.fr[4]});c.fr[0]=as_bits(view.depths[asked++]);}});
    u64 updates=0,cuts=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<108;k+=4)m.w32(kMark+k,0);m.w32(kMark+20,kEnd);m.w32(kMark+24,kEnd);m.w32(kEnd,kMark+20);m.w32(kEnd+4,0);m.wf(kMark+100,80);m.w32(kMark+104,20);given=0;part=0;spare.clear();
        idas3::SkidMark mark;idas3::Vec3 at{t.real(-900,900),t.real(-50,50),t.real(-900,900)};float heading=t.real(-3,3);const float speed=t.real(.05f,.9f);const int length=t.pick({30,60,300,1000});
        for(int n=0;n<length;++n){
            heading+=t.real(-.1f,.1f);at={at.x+std::sin(heading)*speed,at.y+t.real(-.02f,.02f),at.z+std::cos(heading)*speed};const idas3::Vec3 up{t.real(-.2f,.2f),t.real(.8f,1),t.real(-.2f,.2f)};const int dark=t.integer(0,255);
            bool dirt=false;for(u32 k=0;k<4;++k){const u32 code=u32(t.pick({0,0,0,0,1,2,8,10,16,7}));m.w8(kPlayer+116+k,u8(code));dirt|=(code&8)!=0;}
            r[4]=kMark;r[5]=as_bits(at.x);r[6]=as_bits(at.y);r[7]=as_bits(at.z);m.wf(kStack,up.x);m.wf(kStack+4,up.y);m.wf(kStack+8,up.z);m.w32(kStack+12,u32(dark));t.cpu.call(0x0c150b80,kStack);
            idas3::extend_skid_mark(mark,at,up,dark,dirt);++updates;++t.compared;
            if(length>100&&n%7&&n<length-30)continue;
            std::vector<u32> pieces;for(u32 node=m.r32(kMark+24);node!=kEnd;node=m.r32(node+4))pieces.push_back(node-4);
            bool same=pieces.size()==mark.pieces.size()&&(m.r32(kMark+56)!=0)==mark.drawing;
            for(std::size_t k=0;same&&k<pieces.size();++k){
                const auto& p=mark.pieces[k];const u32 o=pieces[k];const idas3::Vec3 most{p.most_x,m.rf(o+64),p.most_z},least{p.least_x,m.rf(o+76),p.least_z};const u32 right=m.r32(o+32),left=right;
                same=equal(most,vector(o+60))&&equal(least,vector(o+72))&&equal(p.middle,vector(o+84))&&as_bits(p.reach_squared)==m.r32(o+96)&&p.updates_since_cut==s32(m.r32(o+44));
                u32 strip=left;for(int side=0;side<2;++side,strip=m.r32(strip+8)){std::size_t n2=p.cuts.size();
                    for(u32 q=m.r32(strip+4);same&&q!=strip;q=m.r32(q+4)){if(n2==0){same=false;break;}const auto& point=side?p.cuts[n2-1].right:p.cuts[n2-1].left;--n2;++cuts;same=equal(point.place,vector(q+20))&&equal(point.up,vector(q+32))&&point.colour==m.r32(q+52)&&point.colour==m.r32(q+56);}
                    same=same&&n2==0;}
            }
            if(!same){std::printf("the mark differs in case %llu, update %d\n",(unsigned long long)i,n);return 1;}
            view.camera=t.chance(50)?idas3::Vec3{at.x+t.real(-3,3),at.y+2,at.z+t.real(-3,3)}:idas3::Vec3{t.real(-900,900),5,0};for(u32 k=0;k<3;++k)m.wf(kView+48+4*k,(&view.camera.x)[k]);
            view.depths.clear();for(std::size_t k=0;k<pieces.size();++k)view.depths.push_back(t.pick({t.real(0,100),t.real(0,79),-1.f,0.f,80.f}));view.next=asked=0;view.mark=&mark;view.pieces=pieces;
            r[4]=kMark;r[5]=kView;t.cpu.call(0x0c151120,kStack);idas3::draw_skid_mark(mark,view);++t.compared;if(!calls.same("drawing",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu marks, %llu updates, %llu points of the band",(unsigned long long)cases,(unsigned long long)updates,(unsigned long long)cuts);t.report(0x0c14fe00,0x0c151200,summary,start);
}
