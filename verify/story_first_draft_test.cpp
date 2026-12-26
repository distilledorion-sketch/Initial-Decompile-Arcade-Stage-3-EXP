// needs: story/first_draft.cpp
// Compares the unused text screens of the story with story/first_draft.cpp.
//   story_first_draft_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/first_draft.h"
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kMethods=0x0d010400,kOwner=0x0d010500,kLeave=0x0d020000,kStart=0x0c92ed00,kWheel=0x0c92f0e0;
constexpr u32 kText=0x0c075ea0,kColour=0x0c1faac0,kMove=0x0c1f6ac0,kPushStart=0x0c249e74,kYellow=0xffffff00,kWhite=0xffffffff;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: story_first_draft_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):50000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf+80,8,"screen"},{kOwner+92,8,"answer"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;
    calls.replace(kText,-1);t.cpu.watches.push_back({kText,[&](Cpu& c){original.push_back({kText,c.r[5]});if(c.r[5]==0x0c249ebc)original.back().push_back(c.r[6]);}});
    calls.replace({kColour,kLeave},1);calls.replace({0x0c1fa9e0,0x0c1d0880,0x0c1cf0a0,0x0c1f6610,0x0c1f69d0,0x0c1f65c0,0x0c1f7e40,0x0c1f6780,0x0c1f6770,0x0c1f6790},-1);
    u32 moves=0,below=0;calls.replace(kMove,-1);t.cpu.watches.push_back({kMove,[&](Cpu& c){if(++moves==2&&c.fr[4]==0&&c.fr[6]==0)below=c.fr[5];}});
    for(u32 o=0;o<256;o+=4)m.w32(kSelf+o,kMethods);m.w32(kMethods+44,kLeave);for(u32 o=0;o<0x100;o+=8)if(o!=40)m.w32(kMethods+o+4,0x0d020010);calls.replace(0x0d020010,-1);m.w32(kSelf+76,kOwner);
    auto& updates=overlay<s32>(m,kSelf+80);const auto text=[&](u32 at){calls.made(kText,at);};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        m.w8(kStart,t.chance(10)?0x80|u8(t.integer(0,127)):u8(t.integer(0,127)));const bool pressed=m.r8(kStart)&0x80;m.w16(kWheel,u16(t.rng()));const bool right=m.r16(kWheel)>=0x8000;
        static constexpr struct{u32 entry,text;} kText4[4]={{0x0c092a20,0x0c249e8c},{0x0c093380,0x0c249ec4},{0x0c094b00,0x0c249f10},{0x0c094f80,0x0c249f30}};const auto& k=kText4[i%4];
        updates=t.chance(70)?t.integer(290,310):t.integer(0,400);
        if(!t.compare("text",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(k.entry,kStack);return 0u;},[&]{text(k.text);text(kPushStart);if(idas3::update_text_screen(updates,pressed))calls.made(kLeave,kSelf);return 0u;})||!calls.same("text",i))return 1;
        // with a figure. START and the last update together leave twice, which is the same as once
        const int which=int(i%3);const s32 length=which==0?idas3::kAppearUpdates:idas3::kSceneUpdates;updates=t.chance(60)?length-1+t.integer(-2,2):t.integer(0,400);const s32 before=updates;const u32 entry=which==0?0x0c08f780:which==1?0x0c0939c0:0x0c0940c0;moves=below=0;
        if(!t.compare("figure",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(entry,kStack);if(original.size()>1&&original.back()==original[original.size()-2])original.pop_back();return which?0u:below;},[&]{
            if(which==0){text(0x0c249df0);text(0x0c249e00);}if(which==2){text(0x0c249ee4);text(kPushStart);}if(which){text(0x0c249ed4);text(kPushStart);}
            const u32 low=as_bits(idas3::figure_below(before));if(idas3::update_figure_screen(updates,length,pressed))calls.made(kLeave,kSelf);return which?0u:low;})||!calls.same("figure",i))return 1;
        // the questions
        for(int battle=0;battle<2;++battle){
            idas3::DraftQuestion q{t.chance(50),t.chance(40)?1:t.integer(1,600),false,0};const auto put=[&]{if(battle)m.w32(kSelf+80,q.yes?1:2);else m.w8(kSelf+80,q.yes);m.w32(kSelf+84,u32(q.updates_left));};put();
            m.w32(kOwner+92,0);m.w32(kOwner+96,0);const auto once=[&]{for(std::size_t a=1;a<original.size();++a)if(original[a][0]==kLeave&&original[a-1][0]==kLeave)original.erase(original.begin()+long(a));};
            if(!t.compare("question",i,[&]{t.cpu.r[4]=kSelf;t.cpu.call(battle?0x0c094600:0x0c092e80,kStack);once();return 0u;},[&]{
                const auto a=idas3::update_question(q,right,pressed,!battle);put();
                text(battle?0x0c249ef4:0x0c249ea4);if(q.shows_yes)calls.made(kColour,kYellow);text(0x0c249eb0);calls.made(kColour,kWhite);text(0x0c249eb4);if(!q.shows_yes)calls.made(kColour,kYellow);text(0x0c249eb8);calls.made(kColour,kWhite);
                calls.made(kText,0x0c249ebc,q.seconds);if(a!=idas3::DraftAnswer::None){const bool yes=a==idas3::DraftAnswer::Yes;if(battle)m.w32(kOwner+96,yes?1:2);else m.w8(kOwner+92,yes);calls.made(kLeave,kSelf);}return 0u;})||!calls.same("question",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the text screens, the figures and the questions",(unsigned long long)cases);t.report(0x0c08f780,0x0c095000,summary,start);
}
