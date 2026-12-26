// needs: attract/demo.cpp
// Compares how long the still pictures of the attract mode stay, and how they fade, with attract/demo.cpp: every screen from beginning to end, again and again.
//   attract_show_screens_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/demo.h"
using namespace verify;
namespace {
constexpr u32 kScreen=0x0d010000,kTable=0x0d011000,kSprite=0x0d011100,kSpriteTable=0x0d011200,kSecond=0x0d011300,kOverlay=0x0d011400,kPlatform=0x0d011500,kParent=0x0d011600,kLink=0x0d011800,kPair=0x0d011900,kSession=0x0d011a00,kModels=0x0d011c00,
    kDone=0x0c0ff000,kPart=0x0c0ff100,kLogo=0x0c0ff200,kCover=0x0c0c5200,kSound=0x0c141cc0,kQuiet=0x0c141d80,kBackground=0x0c1f7e40,kModel=0x0c05a8e0,kLoaded=0x0c02e620,kWait=0x0c073f60,kClean=0x0c0b0b20,kReader=0x0c0b0ae0,kReady=0x0c0b3140;
struct Host final:idas3::SegaLogoHost{
    CallLog& calls;Memory& m;bool loaded=false,behind=false,reader=false,ready=false;Host(CallLog& c,Memory& x):calls(c),m(x){}
    bool next_screen_loaded()override{calls.made(kLoaded,kScreen);return loaded;}bool partner_is_behind()override{calls.made(kWait,kScreen);return behind;}
    void tell_partner(s32 v)override{m.w16(kSession+94,u32(v));}void begin_card_cleaning()override{calls.made(kClean);}
    bool card_reader_present()override{calls.made(kReader);return reader;}bool card_reader_ready()override{calls.made(kReady);return ready;}
    void finish()override{m.w32(kParent+84,0);calls.made(kDone,kScreen);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_show_screens_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kScreen+84,8,"time"},{kScreen+336,12,"phase and colour"},{kSession+92,4,"what the partner is told"},{kParent+84,4,"parent"}};t.prepare();CallLog calls{t.cpu};auto& original=calls.original;Host host{calls,m};
    calls.replace({kDone,kLoaded,kWait,kSound},1);calls.replace(kPart,2);calls.replace(kBackground,3);calls.replace({kQuiet,kClean,kReader,kReady},0);calls.replace(kModel,2);calls.replace(kLogo,2);calls.replace(0x0c202140,-1,kPlatform);calls.replace(0x0c05a300,-1,kLink);calls.replace(0x0c161b00,-1,kPair);
    for(u32 r:{0x0c1d0880u,0x0c055d60u,0x0c1d7120u,0x0c1f65c0u,0x0c1f6610u,0x0c1f6ac0u,0x0c1458c0u,kCover})calls.replace(r,-1);
    t.cpu.watches.push_back({kCover,[&](Cpu& c){original.push_back({kCover,c.r[4],c.r[5],c.fr[4]});}});
    m.w32(kScreen+12,kTable);m.w32(kTable+44,kDone);m.w32(kSprite,kSpriteTable);m.w32(kSecond,kSpriteTable);m.w32(kSpriteTable+44,kPart);m.w32(kSpriteTable+60,kLogo);m.w32(kPair,kSession);m.w32(kScreen+76,kParent);
    const auto cover=[&](u32 colour,int opacity,float depth){calls.made(kCover,kOverlay,colour|u32(opacity)<<24,as_bits(depth));};
    enum {Caution,Rating,Rating2,Title,Rosso,Sega};constexpr u32 kUpdate[6]={0x0c039bc0,0x0c1cdc80,0x0c1ce3e0,0x0c083dc0,0x0c073960,0x0c0746e0};static const char* const name[6]={"caution","rating","second rating","title","Rosso","Sega"};
    int screen=Rosso;u64 lasted=0,shown=0;const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(lasted==0){
            screen=(screen+1)%6;m.w32(kScreen+84,0);m.w32(kScreen+88,0);for(u32 k=324;k<348;k+=4)m.w32(kScreen+k,0);
            if(screen<=Rating2){auto& s=overlay<idas3::NoticeInMemory>(m,kScreen);s.sheet=kSprite;s.cover=kOverlay;}
            else if(screen==Title){auto& s=overlay<idas3::TitleInMemory>(m,kScreen);s.sheet=kSprite;s.second_sheet=kSecond;s.cover=kOverlay;}
            else if(screen==Rosso){auto& s=overlay<idas3::RossoLogoInMemory>(m,kScreen);s.models=kModels;s.sheet=kSprite;s.cover=kOverlay;}
            else{auto& s=overlay<idas3::SegaLogoInMemory>(m,kScreen);s.sheet=kSprite;s.cover=kOverlay;}
            // Rosso's screen keeps other things where the others have their phase
        }
        const u32 country=t.pick({1u,2u,4u});m.w32(kPlatform,country);m.w32(kPlatform+4,t.pick({0,1}));m.w32(kParent+84,5);const bool sound=m.r32(kPlatform+4)==1;
        host.loaded=t.chance(10);host.behind=t.chance(90);host.reader=t.chance(70);host.ready=t.chance(10);calls.returns(kLoaded,host.loaded);calls.returns(kWait,host.behind);calls.returns(kReader,host.reader);calls.returns(kReady,host.ready);
        bool finished=false;
        auto* notice=screen<=Rating2?&overlay<idas3::NoticeInMemory>(m,kScreen):nullptr;auto* title=screen==Title?&overlay<idas3::TitleInMemory>(m,kScreen):nullptr;auto* rosso=screen==Rosso?&overlay<idas3::RossoLogoInMemory>(m,kScreen):nullptr;auto* sega=screen==Sega?&overlay<idas3::SegaLogoInMemory>(m,kScreen):nullptr;
        if(!t.compare(name[screen],i,[&]{t.cpu.r[4]=kScreen;t.cpu.call(kUpdate[screen],kStack);return 0u;},[&]{
            s32 updates=s32(m.r32(kScreen+84));
            if(screen<=Rating2){
                idas3::NoticeScreen n{idas3::NoticeScreen::Phase(notice->phase),updates};const auto p=idas3::update_notice(n,screen==Caution?idas3::kCautionTiming:idas3::kRatingTiming);
                if(p.finished)calls.made(kDone,kScreen);
                if(p.shown){calls.made(kPart,kSprite,0);cover(0,p.darkness,-0.044f);}finished=p.finished;
                notice->updates=n.updates;notice->phase=n.phase;
            }else if(screen==Title){
                const auto p=idas3::update_title(updates);calls.made(kPart,kSprite,1);calls.made(kPart,kSprite,0);cover(0,p.darkness,0);if(country==4)calls.made(kPart,kSecond,45);if(p.finished)calls.made(kDone,kScreen);finished=p.finished;title->updates=updates;
            }else if(screen==Rosso){
                const auto p=idas3::update_rosso_logo(updates);if(p.logo)calls.made(kLogo,kSprite,0);if(p.white>=0)cover(0xffffff,p.white,0);if(p.background>=0){const u32 grey=u32(p.background)*0x01010101;calls.made(kBackground,grey,grey,grey);}
                calls.made(kModel,kModels,p.model);if(p.jingle&&sound)calls.made(kSound,17);if(p.finished){calls.made(kQuiet);calls.made(kDone,kScreen);}finished=p.finished;rosso->updates=updates;
            }else{
                calls.made(kBackground,~0u,~0u,~0u);idas3::SegaLogo s{idas3::SegaLogo::Phase(sega->phase),updates,sega->darkness,sega->colour};finished=s.phase==idas3::SegaLogo::Finished;idas3::update_sega_logo(s,host);
                calls.made(kPart,kSprite,0);cover(s.colour,s.darkness,0);sega->updates=s.updates;sega->phase=s.phase;sega->darkness=s.darkness;sega->colour=s.colour;
            }
            return 0u;})||!calls.same(name[screen],i))return 1;
        ++lasted;if(finished){if(shown++<6)std::printf("%s: %llu updates\n",name[screen],(unsigned long long)lasted);lasted=0;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of %llu still pictures",(unsigned long long)cases,(unsigned long long)shown);t.report(0x0c039bc0,0x0c1cea00,summary,start);
}
