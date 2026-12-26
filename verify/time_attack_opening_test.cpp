// needs: time_attack/opening.cpp
// Compares the first moment of the time attack's screens and the special result page with time_attack/opening.cpp.
//   time_attack_opening_test <idas3_main_0C020000.bin> [cases] [seed]
#include "build_stage.h"
#include "../time_attack/opening.h"
using namespace verify;
namespace {
constexpr u32 kSelf=BuildStage::kSelf,kObject=BuildStage::kObject,kClock=0x0c31ce34,kSetup=0x0c31c99c,kLast=0x0c31ce50,kFlags=0x0c31ce38;
constexpr u32 kList=0x0c1b3800,kRankingPage=0x0c1bd080,kPassword=0x0c12ef60,kTune=0x0c141ec0,kKind=0x0c18bb80,kSettled=0x0c04bfe0,kLeave=0x0d221000,kParent=0x0d230000,kFade=0x0d231000,kStart=0x0c92ed00;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: time_attack_opening_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    BuildStage stage{t};CallLog& calls=stage.calls;
    for(u32 r:{0x0c1375e0u,0x0c134760u,0x0c134780u,0x0c0de460u})stage.real.push_back({r,r+32});
    for(const auto& r:std::initializer_list<std::pair<u32,u32>>{{0x0c1375e0,0x0c137c40},{0x0c135300,0x0c135560},{0x0c18ace0,0x0c18b760},{0x0c07ee00,0x0c07f340},{0x0c07f860,0x0c07fa40},{0x0c0829e0,0x0c082ba0},{0x0c18a480,0x0c18a640}})stage.replace_calls(r.first,r.second);
    const auto word=[&](u32 a)->std::int32_t&{return overlay<std::int32_t>(m,a);};
    stage.note(kRankingPage,0);stage.note(kPassword,0);stage.note(kList,4);stage.note(kKind,0);
    t.cpu.stubs.push_back({kLeave,kObject});t.cpu.watches.push_back({kLeave,[&](Cpu& c){calls.original.push_back({kLeave,c.r[4]});}});
    const Region clock{kClock,4,"clock"};const std::vector<Region> none;u64 lessons=0,rankings=0,pages=0,ended=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<1700;o+=4)m.w32(kSelf+o,kObject);word(kClock)=t.integer(0,3000);
        // The course screen, first as two players get it, then as a time attack does, which makes the list of courses again
        auto& setup=overlay<idas3::RaceSetup>(m,kSetup);for(u32 o=0;o<36;o+=4)word(kSetup+o)=t.integer(0,3);setup.game_mode=t.pick({1,3});const bool two=setup.game_mode==3;
        const idas3::LastCourse last{t.integer(0,9),t.integer(0,1),t.integer(0,1),t.integer(0,1)};overlay<idas3::LastCourse>(m,kLast)=last;word(kFlags)=t.chance(50)?0x100:0;
        if(!stage.same("course screen",i,{{kSelf+440,53,"course screen"},{kSetup,36,"next race"},clock},{{kSelf+672,4,"unknown"},{kSelf+1568,16,"the best times on the page"}},[&]{t.cpu.r[4]=kSelf;t.cpu.call(two?0x0c1375e0:0x0c135300,kStack);return 0u;},[&]{
            auto& s=overlay<idas3::CourseScreenStart>(m,kSelf+440);s.overlay=s.list=kObject;idas3::open_course_screen(s,setup,word(kClock),last);for(int k=two||(m.r32(kFlags)&0x100)?1:2;k>0;--k)calls.made(kList,kObject,s.courses,s.place,1);return 0u;}))return 1;
        // The lesson
        const auto kind=idas3::LessonKind(t.integer(0,2));word(kSelf+120)=int(kind);const u32 flags=t.rng()&(t.chance(70)?~0x20000u:~0u);m.w32(kFlags,flags);word(kSetup+4)=t.integer(0,8);
        if(!stage.same("lesson",i,{clock},none,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c18ace0,kStack);return 0u;},[&]{
            const auto l=idas3::open_lesson(flags,kind);if(l.shown){word(kClock)=l.clock;calls.made(kKind);++lessons;}return 0u;}))return 1;
        // The own ranking
        m.w32(kSelf+80,kParent);const int outcome=t.integer(0,3),place=t.integer(0,12);word(kParent+92)=outcome;word(kParent+536)=place;word(kSelf+336)=0;
        if(!stage.same("own ranking",i,{{kSelf+332,12,"ranking"}},none,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c07ee00,kStack);return 0u;},[&]{
            const auto r=idas3::open_own_ranking(outcome,place);word(kSelf+332)=r.updates;word(kSelf+340)=r.car_delay;if(r.shown){word(kSelf+336)=r.row;calls.made(kRankingPage);++rankings;}return 0u;}))return 1;
        // The password
        const u32 time=u32(t.integer(0,2000000));m.w32(kParent+544,time);const int course=t.integer(0,9),wet=t.integer(0,1);word(kSetup+4)=course;word(kSetup+32)=wet;
        if(!stage.same("password",i,{},none,[&]{t.cpu.r[4]=kSelf;t.cpu.call(0x0c07f860,kStack);return 0u;},[&]{
            if(idas3::shows_password(time,overlay<const std::uint32_t[2][10]>(m,0x0c261648),course,wet)){calls.made(kPassword);++pages;}return 0u;}))return 1;
        // The special result page
        auto& r=overlay<idas3::SpecialResult>(m,kSelf+84);
        r={t.pick({t.integer(-1,250),239,240,241}),t.integer(0,3)};auto curtain=idas3::Curtain(t.integer(0,4));const bool gone=t.chance(50),pressed=t.chance(30);
        m.w32(kSelf+12,kParent+0x800);m.w16(kParent+0x800+40,0);m.w32(kParent+0x800+44,kLeave);calls.returns(kSettled,gone);m.w8(kStart,pressed?0x80:0x7f&t.rng());
        m.w32(kSelf+408,kFade);word(kFade+16)=int(curtain);
        for(u32 entry:{0x0c18a480u,0x0c0829e0u}){
            const auto before=r;
            if(!stage.same("special result",i,{{kSelf+84,8,"special result"},{kFade+16,4,"curtain"}},none,[&]{t.cpu.r[4]=kSelf;t.cpu.call(entry,kStack);return 0u;},[&]{
                auto now=curtain;if(idas3::update_special_result(r,now,gone,pressed)){calls.made(kLeave,kSelf);++ended;}word(kFade+16)=int(now);return 0u;}))return 1;
            r=before;word(kFade+16)=int(curtain);
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("%llu lessons, %llu rankings and %llu passwords shown, %llu special pages ended\n",(unsigned long long)lessons,(unsigned long long)rankings,(unsigned long long)pages,(unsigned long long)ended);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu times five screens",(unsigned long long)cases);t.report(0x0c07c000,0x0c18b760,summary,start);
}
