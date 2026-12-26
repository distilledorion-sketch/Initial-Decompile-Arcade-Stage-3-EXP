// needs: panels/questions.cpp
// Compares panels/questions.cpp: the questions between two races with their answers and clock, and the row of opponents' faces.
//   panels_questions_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/questions.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kWords=0x0d011100,kClockSheet=0x0d011200,kBright=0x0d012000,kDark=0x0d012100,kModels=0x0d013000,kCopy=0x0d014000,kFaces=0x0d015000,kFaceTable=0x0d016000,kResources=0x0d017000,
    kFresh=0x0c1d5400,kPaint=0x0c1b8240,kTicks=0x0c134680,kCount=0x0c1341a0,kSelect=0x0d0f0400,kDrawPicture=0x0c128f80,kDrawFace=0x0c128fa0,kChannels=0x0c0d28c0,kRival=0x0c133b40;
struct Screen final:idas3::QuestionScreen,idas3::FaceScreen{
    CallLog& calls;explicit Screen(CallLog& c):calls(c){}
    void put(u32 sheet,int n,idas3::Spot at,float size,u32 colour){calls.made(Drawing::kMoved,sheet,n,as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(size),colour);}
    void words(int n,idas3::Spot at)override{put(kWords,n,at,1,0);}void answer(int n,idas3::Spot at,float size,bool bright)override{put(kWords,n,at,size,bright?kBright:kDark);}
    void dark_cover(int n)override{calls.made(Drawing::kShow,kClockSheet+8,n);}void clock(int n,idas3::Spot at)override{put(kClockSheet,n,at,1,0);}
    void picture(int n,idas3::Spot at,float size)override{calls.made(kDrawPicture,n,as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(size));}
    void face(int sheet,bool selected,int n,int frame,idas3::Spot at,float size)override{const u32 face=kFaces+0x100*u32(sheet+(selected?0:2));calls.made(kSelect,face+8,n);calls.made(kDrawFace,frame,as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(size),face);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_questions_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;t.regions={{kSelf+520,4,"shown"}};t.scratch.push_back({kSelf+228,12,"place"});t.scratch.push_back({0x0c380780,64,"error handling"});t.scratch.push_back({0x0cb53400,0x100,"error handling"});t.scratch.push_back({kStack,16,"arguments"});t.prepare();
    CallLog calls{t.cpu};Screen screen{calls};auto& watches=t.cpu.watches;const auto on=[&](u32 a,std::function<void(Cpu&)> f){watches.push_back({a,f});};const auto word=[&](u32 a){return m.r32(a);};
    const auto note=[&](CallLog::Call c){calls.original.push_back(c);};
    // sheets: as in sheets.h, but with the size and the colour of a picture noted when it is drawn
    for(u32 e:{40u,56u}){m.w16(Drawing::kTable+e,8);m.w32(Drawing::kTable+e+4,e==40?Drawing::kShow:Drawing::kMoved);}
    calls.replace(Drawing::kShow,2);calls.replace({Drawing::kMoved,Drawing::kSize,kFresh,kPaint,kTicks,kCount,kChannels,kDrawPicture,kDrawFace,kRival},-1);calls.replace(kSelect,2);
    std::map<u32,float> sizes;std::map<u32,u32> colours;on(Drawing::kSize,[&](Cpu& c){sizes[c.r[4]]=as_float(c.fr[4]);});on(kFresh,[&](Cpu& c){calls.returns(kFresh,c.r[4]|0x800000);});on(kPaint,[&](Cpu& c){colours[c.r[5]]=c.r[4];});
    on(Drawing::kMoved,[&](Cpu& c){const u32 s=c.r[4]-8;note({Drawing::kMoved,s,c.r[5],word(c.r[6]),word(c.r[6]+4),word(c.r[6]+8),as_bits(sizes[s]),c.r[7]?colours[c.r[7]]:0});});
    for(u32 s:{kWords,kClockSheet}){m.w32(s,Drawing::kTable);m.w32(s+16,kModels);}for(u32 k=0;k<32;++k)m.w32(kModels+4*k,kCopy+16*k);
    // the matrix routines: a place and a size. When one is stored, both go into its first words
    struct At{float x,y,z,size;};std::vector<At> stack{{0,0,0,1}};calls.replace({0x0c1fcc60,0x0c1f6610,0x0c1f65c0,0x0c1f6ac0,0x0c1f69d0,0x0c1fbd60,0x0c1fc5a0},-1);
    on(0x0c1fcc60,[&](Cpu&){stack.push_back({0,0,0,1});});on(0x0c1f6610,[&](Cpu&){stack.push_back(stack.back());});on(0x0c1f65c0,[&](Cpu&){stack.pop_back();});
    on(0x0c1f6ac0,[&](Cpu& c){auto& s=stack.back();s.x+=as_float(c.fr[4]);s.y+=as_float(c.fr[5]);s.z+=as_float(c.fr[6]);});on(0x0c1f69d0,[&](Cpu& c){stack.back().size*=as_float(c.fr[4]);});
    on(0x0c1fbd60,[&](Cpu& c){const auto& s=stack.back();for(u32 k=0;k<4;++k)m.w32(c.r[4]+4*k,as_bits(k==0?s.x:k==1?s.y:k==2?s.z:s.size));});on(0x0c1fc5a0,[&](Cpu& c){auto& s=stack.back();s={m.rf(c.r[4]),m.rf(c.r[4]+4),m.rf(c.r[4]+8),m.rf(c.r[4]+12)};});
    on(kDrawPicture,[&](Cpu& c){note({kDrawPicture,c.r[5],word(c.r[6]),word(c.r[6]+4),word(c.r[6]+8),word(c.r[6]+12)});});
    on(kDrawFace,[&](Cpu& c){note({kDrawFace,c.r[5],word(c.r[6]),word(c.r[6]+4),word(c.r[6]+8),word(c.r[6]+12),c.r[7]&~0x800000u});});on(kChannels,[&](Cpu& c){calls.returns(kChannels,c.r[4]);});
    s32 rivals[5];on(kRival,[&](Cpu& c){calls.returns(kRival,u32(rivals[c.r[5]]));});m.w16(kFaceTable+16,8);m.w32(kFaceTable+20,kSelect);for(u32 k=0;k<4;++k)m.w32(kFaces+0x100*k,kFaceTable);
    const auto* face_of=reinterpret_cast<const s32*>(m.at(0x0c265828,4));
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,7);bool same;const char* what;sizes[kWords]=sizes[kClockSheet]=1;stack.assign(1,{0,0,0,1});const auto w=[&](u32 o,u32 v){m.w32(kSelf+o,v);};const auto call=[&](u32 a){t.cpu.call(a,kStack);return 0u;};
        idas3::Question q{t.integer(0,1),t.chance(50),t.integer(0,40),t.integer(0,99*60+59)};calls.returns(kTicks,u32(q.clock));
        w(96,kWords);w(228,0);w(232,0);w(236,0);w(248,u32(q.selected));w(504,u32(q.confirmed_for));w(508,kBright);w(512,kDark);w(516,kClockSheet);auto& shown=overlay<s32>(m,kSelf+520);shown=t.chance(70)?t.integer(0,600):t.pick({238,239,240,241,269,270,271});
        if(which==0){w(108,q.confirmed?102:101);same=t.compare(what="continue after a loss",i,[&]{r[4]=kSelf;return call(0x0c0f0c00);},[&]{idas3::draw_continue_after_loss(q,screen);return 0u;});}
        else if(which==1){w(108,q.confirmed?204:200);same=t.compare(what="continue after a win",i,[&]{r[4]=kSelf;return call(0x0c0f1bc0);},[&]{idas3::draw_continue_after_win(q,screen);return 0u;});}
        else if(which<4){const bool lost=which==2;w(108,q.confirmed?(lost?106:208):0);same=t.compare(what="who next",i,[&]{r[4]=kSelf;return call(lost?0x0c0f0f20:0x0c0f1ec0);},[&]{idas3::draw_who_next(q,lost,shown,screen);return 0u;});}
        else if(which==4){
            w(108,q.confirmed?2:1);w(88,kWords);w(228,u32(q.selected));w(500,u32(q.confirmed_for));w(492,kBright);w(496,kDark);
            same=t.compare(what="continue a time attack",i,[&]{r[4]=kSelf;return call(0x0c080da0);},[&]{idas3::draw_continue_time_attack(q,screen);return 0u;});
        }else{
            const auto n=[&]{return t.integer(0,40);};idas3::FaceRow f{{n(),n()},{n(),n()},n(),n(),t.integer(-1,40),t.integer(-1,40),t.real(0,1),t.real(0,1),t.real(0,6),t.real(-4,0),t.real(0.3f,1.2f),t.real(-0.2f,0)};if(t.chance(20))f.frame[1]=f.frame_selected[1];
            for(u32 k=0;k<4;++k)w(4+4*k,kFaces+0x100*k);const s32 frames[]={f.frame_selected[0],f.frame_selected[1],f.frame[0],f.frame[1],f.frame_met,f.over_met,f.sign,f.second_sign};for(u32 k=0;k<8;++k)w(24+4*k,u32(frames[k]));
            const float places[]={f.step_selected,f.step,f.x,f.y,f.size};for(u32 k=0;k<5;++k)w(56+4*k,as_bits(places[k]));w(80,kResources);w(92,as_bits(f.z));
            const int course=t.integer(0,8),selected=t.integer(0,4);const u32 states=u32(t.rng())&0x3ff;const bool shifted=t.chance(50);for(auto& v:rivals)v=t.integer(0,30);
            same=t.compare(what="faces",i,[&]{r[4]=kSelf;r[5]=u32(course);r[6]=u32(selected);r[7]=states;m.w32(kStack,shifted);return call(0x0c111da0);},[&]{idas3::draw_faces(f,face_of,rivals,course,selected,states,shifted,screen);return 0u;});
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu questions and rows of faces",(unsigned long long)cases);t.report(0x0c0f0600,0x0c112a00,summary,start);
}
