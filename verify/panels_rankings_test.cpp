// needs: panels/rankings.cpp panels/numbers.cpp
// Compares panels/rankings.cpp: the tables of the best times, row by row, with made-up records.
//   panels_rankings_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/rankings.h"
using namespace verify;
namespace {
constexpr u32 kTable=0x0d010000,kSheet=0x0d012100,kCars=0x0d012200,kRecords=0x0d020000,kShapes=0x0d030000,kPackets=0x0d040000,
    kOfPlace=0x0c032680,kOfCar=0x0c0326c0,kShape=0x0c1bdd40,kFresh=0x0c1d5400,kNext=0x0c1d4c40,kFirst=0x0c1d4be0;
struct Lists final:idas3::RankingLists{
    CallLog& calls;const idas3::RankedTime* records;explicit Lists(CallLog& c,Memory& m):calls(c),records(reinterpret_cast<const idas3::RankedTime*>(m.at(kRecords,4))){
        const auto at=[&](u32 a){return reinterpret_cast<const s32*>(m.at(a,4));};course_title=at(0x0c2aaf0c);direction_name=at(0x0c2aaf30);car_picture=at(0x0c2aae80);car_order=at(0x0c2aadbc);makers=reinterpret_cast<const s32(*)[2]>(at(0x0c2aae48));}
    const idas3::RankedTime& of_place(int c,int d,int w,int n)const override{calls.made(kOfPlace,c,d,w,n);return records[n];}
    const idas3::RankedTime& of_car(int c,int d,int w,int n)const override{calls.made(kOfCar,c,d,w,n);return records[n];}
};
struct Screen final:idas3::RankingScreen{
    Drawing& d;CallLog& calls;RecordedSheet sheet;explicit Screen(Drawing& x):d(x),calls(x.calls),sheet(x,kSheet){}
    void show(int n)override{sheet.show(n);}void show_moved(int n,idas3::Spot by)override{sheet.show_moved(n,by);}void put(int n,idas3::Spot a)override{sheet.put(n,a);}
    idas3::Spot place_of(int n)override{return sheet.place_of(n);}void set_size(float w,float h)override{sheet.set_size(w,h);}
    void draw(u32 at,int n,idas3::Spot p,u32 glow,const idas3::LetterBox* box){
        CallLog::Call c{kShape,at,u32(n),glow};for(int i=0;i<4;++i){c.push_back(box?as_bits(box->u[i]):0);c.push_back(box?as_bits(box->v[i]):0);}calls.readable.push_back(c);
        calls.made(Drawing::kMoved,at,n,as_bits(p.x),as_bits(p.y),as_bits(p.z),glow?u32(kPackets):0);
    }
    void piece(int n,idas3::Spot p,u32 glow,const idas3::LetterBox* box)override{draw(kSheet,n,p,glow,box);}
    void car_name(int n,idas3::Spot p,u32 glow)override{draw(kCars,n,p,glow,nullptr);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_rankings_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kTable,64,"table"}};t.scratch.push_back({kPackets,0x100,"shape"});t.scratch.push_back({kStack,16,"arguments"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Lists lists{calls,m};Screen screen{d};d.sheet(kSheet);d.sheet(kCars);
    calls.replace({kOfPlace,kOfCar,kFresh,kNext,kFirst,0x0c1d0880u},-1);for(u32 a:{kOfPlace,kOfCar})d.on(a,[&,a](Cpu& c){const u32 n=m.r32(c.r[15]+4);d.note({a,c.r[5],c.r[6],c.r[7],n});calls.returns(a,kRecords+16*n);});
    // A picture is one material and four corners. The original walks over them; afterwards the test notes colour and texture places.
    u32 mesh=0;int packet=0;calls.returns(kFresh,kPackets);d.on(kFresh,[&](Cpu& c){mesh=c.r[4];packet=0;for(u32 k=0;k<0x100;k+=4)m.w32(kPackets+k,0);});
    d.on(kNext,[&](Cpu& c){const int p=packet++;m.w32(c.r[5],p==0?1:p<5?3:0x80000000u);calls.returns(kNext,kPackets+32*u32(p));});
    // Before a picture is drawn, what was made of it. Pictures as they are have no shape of their own.
    for(u32 s:{kSheet,kCars}){m.w32(s+16,kShapes+(s==kCars?0x1000:0));for(u32 k=0;k<256;++k)m.w32(kShapes+(s==kCars?0x1000:0)+4*k,s<<8|k);}
    bool in_row=false;for(auto& w:t.cpu.watches)if(w.first==Drawing::kMoved){const auto usual=w.second;w.second=[&,usual](Cpu& c){
        if(in_row&&(c.r[4]-8!=kSheet||(c.r[5]!=0&&c.r[5]!=44))){const bool own=c.r[7]!=0;CallLog::Call call{kShape,c.r[4]-8,c.r[5],own?m.r32(kPackets+12):0};if(own&&mesh!=((c.r[4]-8)<<8|c.r[5]))call.push_back(mesh);
            for(u32 k=1;k<5;++k){call.push_back(own?m.r32(kPackets+32*k+16):0);call.push_back(own?m.r32(kPackets+32*k+20):0);}d.note(call);}
        usual(c);};}
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 k=0;k<35;++k){
            auto& q=overlay<idas3::RankedTime>(m,kRecords+16*k);q.time=u32(t.integer(0,t.chance(50)?6000000:40000000));q.car=u8(t.integer(0,34)*4+t.integer(0,3));q.kind=u32(t.rng());const int length=t.integer(0,5);
            for(int n=0;n<5;++n)q.name[n]=n==length?0xdd:t.chance(10)?0xd2:u8(t.integer(0,0xdc));
        }
        auto& updates=overlay<s32>(m,kTable+4);updates=t.chance(70)?t.integer(0,100):t.integer(0,400);m.w32(kTable+8,0x1234);m.w32(kTable+12,kSheet);m.w32(kTable+16,kCars);
        const int which=t.integer(0,9),course=t.integer(0,8),direction=t.integer(0,1),wet=t.integer(0,1);bool same;const char* what;const auto call=[&](u32 routine){t.cpu.call(routine,kStack);return 0u;};
        const auto set=[&](u32 a,u32 b,u32 c){r[4]=kTable;r[5]=a;r[6]=b;r[7]=c;};in_row=which<8;
        if(which<3){const int own=t.integer(-1,10);const bool lit=t.chance(50);
            same=t.compare(what="top ten",i,[&]{set(u32(course),u32(direction),u32(wet));m.w32(kStack,u32(own));m.w32(kStack+4,lit?0xffffffffu:0);return call(0x0c1bda20);},[&]{idas3::draw_top_ten(updates,lists,course,direction,wet,own,lit,screen);return 0u;});}
        else if(which<6){const int page=t.integer(0,4);
            same=t.compare(what="best by car",i,[&]{set(u32(course),u32(direction),u32(wet));m.w32(kStack,u32(page));return call(0x0c1bdc00);},[&]{idas3::draw_best_by_car(updates,lists,course,direction,wet,page,screen);return 0u;});}
        else if(which<8){const int since=t.integer(-2,14);const float y=t.real(-4,0);
            same=t.compare(what="row",i,[&]{set(kRecords,0xffffffff,u32(since));t.cpu.fr[4]=as_bits(y);return call(0x0c1bde80);},[&]{idas3::draw_ranking_row(lists.records[0],lists,since,y,screen);return 0u;});}
        else{const int page=t.integer(0,3);const bool shown=t.chance(80);same=t.compare(what="page marks",i,[&]{set(u32(page),shown,0);return call(0x0c1bd9a0);},[&]{idas3::draw_page_marks(page,shown,screen);return 0u;});}
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu tables of the best times",(unsigned long long)cases);t.report(0x0c1bd800,0x0c1be300,summary,start);
}
