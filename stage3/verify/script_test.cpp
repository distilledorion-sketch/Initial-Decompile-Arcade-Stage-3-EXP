// needs: story/script.cpp
// Runs made-up dialogue scripts through the original reader (0C0F6D40) and story/script.cpp. No text from the game is used.
//   script_test <idas3_main_0C020000.bin> [scripts] [seed]
#include "calls.h"
#include "compare.h"
#include "../story/script.h"
#include <cstring>
using namespace verify;
namespace {
constexpr u32 kSelf=0x0d010000,kTalk=0x0d011000,kNotice=0x0d011800,kRows=0x0d012000,kText=0x0d013000,kNames=0x0d018000,kTable=0x0d019000,kCode=0x0d01a000,kReset=kCode;
constexpr u32 kStyle=0x0c0c6dc0,kQueueMode=0x0c0c6a00,kQueue=0x0c0c68e0,kPosition=0x0c0c6c20,kLetterPosition=0x0c0c6c60,kOrigin=0x0c0c6ca0,kStay=0x0c0c70e0,kScale=0x0c0c6520,kConvert=0x0c0f6cc0;
constexpr u32 kStyles=0x0c31a108,kCarNames=0x0c31b5f8,kLetters=0x0c263e78,kParts=0x0c31c9c8,kBaseline=0x0c31abd8;
struct Box final:idas3::DialogueBox{
    Memory& m;CallLog& calls;explicit Box(Memory& a,CallLog& c):m(a),calls(c){}
    u32 style(int speaker){return m.r32(kStyles+4*u32(speaker));}
    void empty_text()override{calls.made(kReset,kTalk);calls.made(kOrigin,kTalk);}
    void empty_name()override{calls.made(kReset,kNotice);}
    void place(int speaker,float x){calls.made(kPosition,kTalk,as_bits(x),0x43d02000u);calls.made(kStyle,kTalk,style(speaker));empty_text();}
    void new_speaker(int s)override{
        calls.made(kStyle,kTalk,style(s));calls.made(kStyle,kNotice,style(s));empty_name();calls.made(kQueueMode,kNotice,m.r32(kNames+0x40+4*u32(s)),4);calls.made(kQueueMode,kNotice,0x0c2634c0u,4);empty_text();
        calls.made(kLetterPosition,kNotice,m.r32(kNotice+52)-1);m.w32(kBaseline,77);place(s,77);
    }
    void start_line(int s)override{place(s,float(s32(m.r32(kBaseline))));}
    void text(int row)override{calls.made(kConvert,kSelf,m.r32(kRows+4*u32(row)));calls.made(kQueueMode,kTalk,0,4);}
    void car_name(int car)override{calls.made(kQueueMode,kTalk,m.r32(kCarNames+4*u32(car)),4);}
    void player_name()override{for(u32 i=0;i<m.r32(kParts+32);++i)calls.made(kQueueMode,kTalk,m.r32(kLetters+4*m.r32(kParts+4*i)),4);}
    void no_player_name()override{calls.made(kQueueMode,kTalk,0x0c263524u,4);}
    void jump_count(int n)override{                       // "ten" and "tens ten" are separate words in the original's number text
        m.w32(0x0c31abdc,u32(n%10));m.w32(0x0c31abe0,u32(n/10));
        if(n<=98){if(n/10>1)calls.made(kQueue,kTalk,m.r32(0x0c31b5d0+4*u32(n/10)));if(n/10>=1)calls.made(kQueue,kTalk,0x0c263520u);}
        calls.made(kQueue,kTalk,0x0c263510u);
    }
    void stay(int updates)override{calls.made(kStay,kTalk,updates);}
    void normal_size()override{calls.made(kScale,kTalk);}
    int letters()override{return s32(m.r32(kTalk+52));}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: script_test <idas3_main_0C020000.bin> [scripts] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSelf,0x260,"dialogue"},{kBaseline,12,"text position and jump count"}};t.prepare();CallLog calls{t.cpu};
    m.w16(kReset,0x000b);m.w16(kReset+2,0x0009);m.w32(kTable+40,0);m.w32(kTable+44,kReset);m.w32(kTalk,kTable);m.w32(kNotice,kTable);
    calls.replace({kReset,kOrigin,kScale},1);calls.replace({kStyle,kQueue,kStay,kConvert},2);calls.replace(0x0c055d60,-1);
    for(u32 a:{kQueueMode,kPosition,kLetterPosition})calls.replace(a,-1);
    t.cpu.watches.push_back({kQueueMode,[&](Cpu& c){calls.original.push_back({kQueueMode,c.r[4],c.r[5]>=kStack-0x2000&&c.r[5]<kStack?0:c.r[5],c.r[6]});}});
    t.cpu.watches.push_back({kPosition,[&](Cpu& c){calls.original.push_back({kPosition,c.r[4],c.fr[4],c.fr[5]});}});
    t.cpu.watches.push_back({kLetterPosition,[&](Cpu& c){calls.original.push_back({kLetterPosition,c.r[4],c.r[5]});m.wf(c.r[2],77.25f);}});
    const char open[]="BVYLHFTOGSI<A$[(@{/+QZ",shut[]="bvylhftogsi>a#])!}|-qz";u64 rows_read=0;Box box(m,calls);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // ---- A random but well-formed script
        std::vector<std::string> rows;const auto number=[&](char c){
            const int n=std::strchr("VYLHF",c)?t.integer(0,30):std::strchr("@{",c)?t.integer(0,8):std::strchr("/+",c)?t.integer(0,7):std::strchr("QZ",c)?t.integer(0,29):std::strchr("BX",c)?t.integer(0,3):std::strchr("A$SG",c)?t.integer(0,1):t.integer(0,4);
            return std::string(1,c)+' '+std::to_string(n);};
        const std::function<void(int)> some_rows=[&](int depth){
            for(int k=t.integer(1,5);k--;){
                const int kind=t.integer(0,9);
                if(kind<=3&&depth<3){
                    const int which=t.integer(0,21);char c=open[which];const bool except=c=='B'&&t.chance(40);if(except)rows.push_back("X");
                    for(int n=t.integer(1,3);n--;)rows.push_back(number(except?'X':c));
                    rows.push_back(std::string(1,c));some_rows(depth+1);rows.push_back(std::string(1,shut[which]));
                }else if(kind==4&&depth<3){rows.push_back("J "+std::to_string(t.integer(0,1)));some_rows(depth+1);rows.push_back("j");}
                else rows.push_back(t.pick<std::string>({"C "+std::to_string(t.integer(0,5)),"P "+std::to_string(t.integer(0,9)),"P","K "+std::to_string(t.integer(0,9)),"R","W 0","W "+std::to_string(t.integer(1,90)),"D","N","M","U","_"," made up","0","","\x82\xa0"}));
            }};
        some_rows(0);some_rows(0);rows.push_back("E");
        std::vector<const char*> list;u32 at=kText;for(std::size_t r=0;r<rows.size();++r){if(at+rows[r].size()+1>kNames||r>1000)throw Fault("script too long");m.w32(kRows+4*u32(r),at);std::memcpy(m.at(at,1),rows[r].c_str(),rows[r].size()+1);list.push_back(reinterpret_cast<const char*>(m.at(at,1)));at+=u32(rows[r].size()+1);}
        // ---- What the player has done so far
        for(u32 r=0;r<31;++r)m.w8(0x0c31ca10+r,t.chance(50)?0:u32(t.pick({1,16,17,32})));
        if(t.chance(50)){const auto& c=idas3::kCourseRivals[t.integer(0,8)];for(int r=0;r<c.count;++r)m.w8(0x0c31ca10+u32(c.first+r),16);}for(u32 c=0;c<8;++c)m.w32(0x0c31cdd4+4*c,u32(t.integer(13,16)));
        m.w8(0x0c31ce45,u32(t.integer(0,1)));m.w8(0x0c31ce46,u32(t.integer(0,1)));m.w8(0x0c31ce47,u32(t.chance(50)?0:t.pick({1,9,10,11,19,20,45,98,99,100})));m.w8(0x0c31ce48,u32(t.integer(0,4)));
        m.w32(0x0c31ce38,t.rng()&(t.chance(30)?~3u:~0u));m.w8(0x0c31ca40,u32(t.integer(0,4)));m.w8(0x0c31ca34,u32(t.integer(0,4)));m.w32(0x0c31c9dc,u32(t.integer(0,4)));m.w32(kParts+32,u32(t.integer(0,4)));for(u32 k=0;k<8;++k)m.w32(kParts+4*k,u32(t.integer(0,9)));
        for(u32 o=0;o<0x260;o+=4)m.w32(kSelf+o,0);
        m.w32(kSelf+44,kRows);m.w32(kSelf+52,kTalk);m.w32(kSelf+56,kNotice);m.w32(kSelf+60,kNames);m.w32(kNames,kNames+0x40);for(u32 k=0;k<6;++k)m.w32(kNames+0x40+4*k,0x0d0f0000+k);m.w32(kTalk+52,u32(t.integer(0,40)));m.w32(kNotice+52,u32(t.integer(1,9)));
        m.w32(kSelf+468,u32(t.integer(0,3)));m.w32(kSelf+84,u32(t.integer(0,5)));for(u32 k=0;k<10;++k)m.w32(kSelf+332+4*k,u32(t.integer(0,1)));m.w32(kBaseline,u32(t.integer(0,300)));
        const idas3::RivalRecords records{m.at(0x0c31ca10,1)};const idas3::DialogueFacts facts{records,*reinterpret_cast<const idas3::FinishNotes*>(m.at(0x0c31ce45,1)),&overlay<s32>(m,0x0c31cdd4),m.r32(0x0c31ce38),s32(m.r8(0x0c31ca40)),s32(m.r8(0x0c31ca34)),s32(m.r32(0x0c31c9dc)),s32(m.r32(kParts+32))};
        const auto readable=[&](idas3::ScriptRun mode){
            idas3::DialogueState d{};const auto fields=[&](auto&& move){move(kSelf+64,&d.row,4);move(kSelf+80,&d.ended,1);move(kSelf+84,&d.speaker,4);move(kSelf+332,d.showing,40);move(kSelf+376,&d.may_move,8);move(kSelf+384,&d.on,sizeof d.on);move(kSelf+468,&d.player_car,8);move(kSelf+556,&d.letter_size,4);move(kSelf+600,&d.picture_changed,2);};
            fields([&](u32 a,void* p,std::size_t n){std::memcpy(p,m.at(a,1),n);});const int r=idas3::run_script(d,list.data(),facts,box,mode);fields([&](u32 a,void* p,std::size_t n){std::memcpy(m.at(a,1),p,n);});return u32(r);};
        // ---- Read it to the end, one stop at a time; then look for its first picture
        for(int step=0;!m.r8(kSelf+80)&&step<200;++step){
            m.w8(kSelf+600,0);m.w8(kSelf+601,0);++rows_read;
            if(!t.compare("script",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=0;return t.cpu.call(0x0c0f6d40,kStack);},[&]{return readable(idas3::ScriptRun::Play);})||!calls.same("script",i)){for(const auto& r:rows)std::printf("[%s] ",r.c_str());std::puts("");return 1;}
        }
        m.w32(kSelf+64,0);m.w8(kSelf+80,0);for(u32 o=384;o<468;o+=4)m.w32(kSelf+o,0);
        if(!t.compare("first picture",i,[&]{t.cpu.r[4]=kSelf;t.cpu.r[5]=1;return t.cpu.call(0x0c0f6d40,kStack);},[&]{return readable(idas3::ScriptRun::FindFirstPicture);})||!calls.same("first picture",i)){for(const auto& r:rows)std::printf("[%s] ",r.c_str());std::puts("");return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu made-up scripts read in %llu steps",(unsigned long long)cases,(unsigned long long)rows_read);t.report(0x0c0f6d40,0x0c0f8000,summary,start);
}
