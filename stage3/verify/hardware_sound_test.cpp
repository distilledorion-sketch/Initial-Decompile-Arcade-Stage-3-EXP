// needs: hardware/sound.cpp
// Compares banks of effects, tunes, streams, fades and the change between sets of sounds with hardware/sound.cpp. The sound chip and the files are replaced.
//   hardware_sound_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/sound.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kSlots=0x0c8ff1ec,kPortsBusy=0x0c8ff274,kBank=0x0d010000,kTune=0x0d010040,kStream=0x0d010080,kList=0x0d010100,kRepeats=0x0c31eb34,kBankFiles=0x0c31ed30,kTuneFiles=0x0c31df04,kStreamFiles=0x0c31f250;
constexpr u32 kPorts=0x0cae85f8,kPool=0x0cae86b8,kFree=0x0cae8ab8,kFreeCount=0x0cae8b38,kFadeRoutine=0x0c1cfb60;
constexpr u32 kStart=0x0c1ed9c0,kSend=0x0c1ed340,kStep=0x0c1ecf40,kLoad=0x0c1ec7a0,kSlowly=0x0c1eca60,kUnload=0x0c1ed200,kExists=0x0c04c860,kFile=0x0c04e480,kRelease=0x0c021aa0,kPicture=0x0c1db8c0,kRandom=0x0c1f9e60;
constexpr u32 kReset=0x0c1cfde0,kSource=0x0c04ce00,kPrepare=0x0c1cf960,kBegin=0x0c1cf9a0,kStop=0x0c1cfa00,kReleasePort=0x0c1cfa40,kVolume=0x0c1cfa80,kFade=0x0c1cfbe0,kLevel=0x0c1ea260;
constexpr u32 kSets=0x0c31de94,kTuneObject=0x0c31de08,kStreamObject=0x0c31de0c,kBankObjects=0x0c8ff1cc,kCurrent=0x0c31de58,kEngine=0x0c31de44,kReleaseEngine=0x0c142680,kNoTune=0x0c142ea0,kNoBank=0x0c143280,kNoStream=0x0c14dca0,kNew=0x0c021ee0,kLoadBank=0x0c143440;
u32 hash(const char* s){u32 h=7;for(;*s;++s)h=(h^u8(*s))*16777619u;return h;}
struct Chip final:ChipCommands,StreamHelp{
    CallLog& calls;bool loading=false,busy=false,exists=false,prepared=false;u32 data=0,address=0;int number=0;explicit Chip(CallLog& c):calls(c){}
    void start(u32 c)override{calls.made(kStart,c);}void send(int slot,int what,int value)override{calls.made(kSend,slot,what,value);}bool still_loading()override{calls.made(kStep);return loading;}
    void load(u32 d,int slot)override{calls.made(kLoad,d,slot);}void load_slowly(u32 d,int slot,int pace)override{calls.made(kSlowly,d,slot,pace);}bool unload(int slot)override{calls.made(kUnload,slot);return !busy;}
    bool file_exists(const char* p)override{calls.made(kExists,hash(p));return exists;}u32 load_file(const char* p)override{calls.made(kFile,hash(p));return data;}void release(u32 d)override{calls.made(kRelease,d);}
    void wait_for_picture()override{calls.made(kPicture);}int random()override{calls.made(kRandom);return number;}
    void forget_all()override{calls.made(kReset);}u32 address_of(const char* p)override{for(int twice=0;twice<2;++twice)calls.made(kSource,hash(p));return address;}      // the second time only to print it
   bool prepare(int port,u32 a,int repeat)override{calls.made(kPrepare,port,a,repeat);return prepared;}
    void begin(int port)override{calls.made(kBegin,port);}void stop(int port)override{calls.made(kStop,port);}void release(int port)override{calls.made(kReleasePort,port);}void set_volume(int port,int v)override{calls.made(kVolume,port,v);}
    void fade(int port,int from,int to,int wait)override{calls.made(kFade,port,from,to,wait);}
};
struct Manager final:SoundManager{
    Memory& m;CallLog& calls;u32 made=0;Manager(Memory& a,CallLog& c):SoundManager(overlay<std::int32_t>(a,kCurrent)),m(a),calls(c){}
    void drop(u32 at,u32 routine){if(m.r32(at))calls.made(routine,m.r32(at),3);m.w32(at,0);}u32 room(){return 0x0c900000+0x100*made++;}
    void release_engine()override{if(m.r32(kEngine))calls.made(kReleaseEngine);}void remove_tune()override{drop(kTuneObject,kNoTune);}void remove_bank(int n)override{drop(kBankObjects+4*u32(n),kNoBank);}void remove_stream()override{drop(kStreamObject,kNoStream);}
    void quiet_tyres()override{m.w32(0x0c8ff1e4,0);m.w8(0x0c8ff1c8,0);m.w32(0x0c8ff1c4,as_bits(127.0f));m.w32(0x0c8ff1e8,0);m.w32(0x0c31de5c,0);m.w32(0x0c31de60,0);}
    void add_bank(int n,int file)override{const u32 at=room();m.w32(kBankObjects+4*u32(n),at);calls.made(kLoadBank,at,file);calls.made(kSend,5,0x10a0,127);}void add_tune()override{m.w32(kTuneObject,room());}void add_stream()override{m.w32(kStreamObject,room());}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_sound_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kSlots,8,"slots"},{kPortsBusy,16,"ports"},{kBank,52,"bank"},{kTune,40,"tune"},{kStream,16,"stream"},{kRepeats,4,"times sent"},{kPorts,8*24,"stream ports"},{kPool,32*32,"fades"},{kFree,128,"free fades"},{kFreeCount,4,"how many"},
        {kTuneObject,8,"objects"},{kBankObjects,32,"banks"},{kCurrent,12,"set"},{0x0c8ff1c4,8,"tyres"}};t.scratch={{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x100,"exceptions"},{0x0c900000,0x1000,"objects"}};t.prepare();
    CallLog calls{t.cpu};auto& cpu=t.cpu;Chip chip(calls);Manager manager(m,calls);const auto run=[&](u32 routine,u32 a,u32 b=0,u32 c=0,u32 d=0){cpu.r[4]=a;cpu.r[5]=b;cpu.r[6]=c;cpu.r[7]=d;return cpu.call(routine,kStack);};
    cpu.call(kReset,kStack);const auto named=[&](u32 routine,int text,bool only_packs){cpu.stubs.push_back({routine,0});cpu.watches.push_back({routine,[&calls,&m,routine,text,only_packs](Cpu& c){const char* p=reinterpret_cast<const char*>(m.at(c.r[text],1));if(!only_packs||std::strstr(p,"/pack/"))calls.original.push_back({routine,hash(p)});}});};
    named(kExists,5,true);named(kFile,4,false);named(kSource,5,false);calls.replace({kStart,kUnload,kRelease,kBegin,kStop,kReleasePort},1);calls.replace({kLoad,kVolume,kNoTune,kNoBank,kNoStream},2);calls.replace({kSend,kSlowly,kPrepare},3);calls.replace(kFade,4);
    calls.replace({kStep,kPicture,kRandom,kReset,kReleaseEngine},0);calls.replace({0x0c1eddc0,0x0c055d60,0x0c030760,0x0c04cda0,0x0c226980,0x0c1ec820},-1);calls.replace(kLevel,2);
    u32 made=0;cpu.stubs.push_back({kNew,0});cpu.watches.push_back({kNew,[&](Cpu&){calls.returns(kNew,0x0c900000+0x100*made++);}});calls.replace(kLoadBank,2);cpu.watches.push_back({kLoadBank,[&](Cpu& c){m.w32(c.r[4],5);m.w8(c.r[4]+44,1);}});
    auto& bank=overlay<EffectBank>(m,kBank);auto& tune=overlay<Tune>(m,kTune);auto& stream=overlay<Stream>(m,kStream);auto& slots=overlay<SlotsInUse>(m,kSlots);auto& ports=overlay<StreamPorts>(m,kPortsBusy);auto& repeats=overlay<std::int32_t>(m,kRepeats);
    const auto* tunes=&overlay<TuneFile>(m,kTuneFiles);const auto* streams=&overlay<StreamFile>(m,kStreamFiles);const auto* list=&overlay<EffectSound>(m,kList);const u32 real_count=m.r32(kFreeCount);
    const auto start=std::chrono::steady_clock::now();u64 fades=0;
    try{for(u64 i=0;i<cases;++i){
        for(u32 at=kBank;at<kBank+0xa0;at+=4)m.w32(at,t.rng());for(u32 at=0;at<30*12;at+=4)m.w32(kList+at,t.rng());for(auto& u:slots.used)u=u8(t.pick({0,0,1,1,1,2}));if(t.chance(10))std::memset(slots.used,1,8);m.w8(kSlots+8,0);
        bank.sounds=kList;bank.slot=t.integer(-1,7);bank.loaded=t.chance(70);bank.pause=t.integer(-2,3);tune.slot=t.integer(-1,7);tune.playing=u8(t.pick({0,1,1,2}));tune.loading=t.chance(30);tune.loaded=t.chance(80);tune.wants_start=t.chance(50);tune.repeat_volume=t.chance(50);
        tune.delay=t.integer(-1,3);repeats=t.integer(-3,7);chip.loading=t.chance(50);chip.busy=t.chance(20);chip.exists=t.chance(50);chip.data=t.chance(85)?0x0c800000+(t.rng()&0xfffe0):0;chip.number=t.integer(0,32767);chip.prepared=t.chance(80);chip.address=t.rng();
        calls.returns(kStep,chip.loading);calls.returns(kUnload,chip.busy?u32(-3):0);calls.returns(kExists,chip.exists);calls.returns(kFile,chip.data);calls.returns(kRandom,u32(chip.number));calls.returns(kSource,chip.address);calls.returns(kPrepare,chip.prepared?1:u32(-1));
        const int which=t.integer(0,17),number=t.integer(0,9),volume=t.pick({0,1,127,-1,0x10000,t.integer(-300,300)});const bool now=t.chance(40);tune.which=t.chance(30)?which:t.integer(-1,17);stream.port=t.integer(-1,7);stream.playing=u8(t.pick({0,1,1,2}));
        m.w16(kTuneFiles+80*u32(which)+76,t.rng());m.w32(kTuneFiles+80*u32(which)+72,u32(t.pick({0,3})));m.w8(kStreamFiles+72*u32(which)+68,t.chance(50));m.w32(kBankFiles+12*2+4,kList);
        for(auto& u:ports.busy)u=u8(t.pick({0,1,1,1,2}));for(int k=0;k<8;++k)ports.stereo[k]=t.chance(50)?u8(k>3):u8(t.integer(0,1));std::memset(m.at(kPortsBusy+16,1),2,8);std::memset(m.at(kPortsBusy+24,1),streams[which].stereo,8);   // where the original's search ends for certain
        const auto step=[&](const char* name,std::function<u32()> a,std::function<u32()> b){return t.compare(name,i,a,b)&&calls.same(name,i);};
        bool ok=true;
        switch(t.integer(0,22)){
        case 0:{const EffectBankFile file{reinterpret_cast<const char*>(m.at(m.r32(kBankFiles+24),1)),kList,list,m.r32(kBankFiles+32)};calls.allow(kLoadBank,true);
            ok=step("load effects",[&]{run(kLoadBank,kBank,2);return 0u;},[&]{load_effects(bank,file,slots,chip);return 0u;});calls.allow(kLoadBank,false);break;}
        case 1:ok=step("play",[&]{run(0x0c1435c0,kBank,u32(number),now);return 0u;},[&]{play_effect(bank,list,number,now,chip);return 0u;});break;
        case 2:ok=step("effect volume",[&]{run(0x0c143400,kBank,u32(volume));return 0u;},[&]{set_effect_volume(bank,std::int16_t(volume),chip);return 0u;});break;
        case 3:ok=step("stop effects",[&]{run(0x0c1433c0,kBank);return 0u;},[&]{stop_effects(bank,chip);return 0u;});break;
        case 4:ok=step("unload effects",[&]{run(0x0c143340,kBank);return 0u;},[&]{unload_effects(bank,slots,chip);return 0u;});break;
        case 5:ok=step("choose tune",[&]{return run(0x0c142a60,kTune,u32(which),0);},[&]{return u32(choose_tune(tune,which,tunes,slots,chip));});break;
        case 6:ok=step("load tune",[&]{run(0x0c142b00,kTune,u32(which));return 0u;},[&]{load_tune(tune,which,tunes,slots,chip);return 0u;});break;
        case 7:ok=step("start tune",[&]{run(0x0c142fc0,kTune);return 0u;},[&]{start_tune(tune);return 0u;});break;
        case 8:ok=step("stop tune",[&]{run(0x0c143140,kTune);return 0u;},[&]{stop_tune(tune,slots,chip);return 0u;});break;
        case 9:ok=step("tune volume",[&]{run(0x0c143100,kTune,u32(volume));return 0u;},[&]{set_tune_volume(tune,volume,chip);return 0u;});break;
        case 10:ok=step("unload tune",[&]{run(0x0c142f00,kTune);return 0u;},[&]{unload_tune(tune,slots,chip);return 0u;});break;
        case 11:case 12:ok=step("update tune",[&]{run(0x0c143060,kTune);return 0u;},[&]{update_tune(tune,repeats,slots,chip);return 0u;});break;
        case 13:ok=step("choose stream",[&]{run(0x0c14da20,kStream,u32(which));return 0u;},[&]{choose_stream(stream,which,streams,ports,chip);return 0u;});break;
        case 14:ok=step("begin stream",[&]{run(0x0c14dce0,kStream);return 0u;},[&]{begin_stream(stream,chip);return 0u;});break;
        case 15:ok=step("stop stream",[&]{run(0x0c14dd40,kStream);return 0u;},[&]{stop_stream(stream,chip);return 0u;});break;
        case 16:ok=step("release stream",[&]{run(0x0c14dc40,kStream);return 0u;},[&]{release_stream(stream,ports,chip);return 0u;});break;
        case 17:ok=step("replace stream",[&]{run(0x0c14d9e0,kStream,u32(which));return 0u;},[&]{replace_stream(stream,which,streams,ports,chip);return 0u;});break;
        case 18:ok=step("stream volume",[&]{run(0x0c14dd80,kStream,u32(volume));return 0u;},[&]{set_stream_volume(stream,volume,chip);return 0u;});break;
        case 19:ok=step("fade out",[&]{run(0x0c14de40,kStream,u32(number));return 0u;},[&]{fade_stream_out(stream,number,chip);return 0u;});break;
        case 20:ok=step("fade back",[&]{run(0x0c14dda0,kStream);return 0u;},[&]{fade_stream_back(stream,chip);return 0u;});break;
        case 21:{       // another set of sounds
            const u32 set=u32(t.integer(0,6));m.w32(kCurrent,t.chance(15)?set:u32(t.integer(-1,6)));for(u32 k=0;k<6;++k)m.w32(kBankObjects+4*k,t.chance(50)?0x0c980000+0x100*k:0);m.w32(kTuneObject,t.chance(50)?0x0c990000:0);m.w32(kStreamObject,t.chance(50)?0x0c9a0000:0);m.w32(kEngine,t.chance(50));for(u32 at:{0x0c8ff1c4u,0x0c8ff1c8u,0x0c8ff1e4u,0x0c8ff1e8u,0x0c31de5cu,0x0c31de60u})m.w32(at,t.rng()|1);
            made=manager.made=0;const auto& c=overlay<SoundSetContents[7]>(m,kSets)[set];ok=step("change sounds",[&]{run(0x0c1416a0,set);return 0u;},[&]{change_sounds(manager,Sounds(set),c,c.banks?&overlay<std::int32_t>(m,c.banks):nullptr);return 0u;});break;}
        case 22:{       // a few fades on one port, with everything around them
            ++fades;const u32 port=u32(t.integer(0,7)),at=kPorts+24*port;auto& p=overlay<StreamPort>(m,at);calls.allow(kReset,true);cpu.call(kReset,kStack);calls.allow(kReset,false);calls.original.clear();if(m.r32(kFreeCount)!=real_count)return 1;p.address=1;p.playing=1;p.volume=t.integer(0,127);calls.allow(kFade,true);
            for(int n=t.integer(1,3);n>0&&ok;--n){
                const int from=t.pick({-1,-1,t.integer(0,127)}),to=t.integer(0,127),wait=t.integer(0,3);
                ok=step("start fade",[&]{run(kFade,port,u32(from),u32(to),u32(wait));return 0u;},[&]{const u32 left=m.r32(kFreeCount)-1;m.w32(kFreeCount,left);const u32 f=m.r32(kFree+4*left);auto& fade=overlay<StreamFade>(m,f);fade.previous=at+8;fade.next=m.r32(at+12);fade.routine=kFadeRoutine;m.w32(at+12,f);m.w32(fade.next,f);start_fade(fade,p,from,to,wait);return 0u;});
                for(int k=t.integer(0,300);k>0&&ok;--k)ok=step("fades",[&]{cpu.call(0x0c1cffe0,kStack);return 0u;},[&]{
                    for(u32 f=m.r32(at+12);f!=at+8;){auto& fade=overlay<StreamFade>(m,f);const u32 next=fade.next;if(update_fade(fade,p)){m.w32(fade.previous+4,fade.next);m.w32(fade.next,fade.previous);const u32 c=m.r32(kFreeCount);m.w32(kFree+4*c,f);m.w32(kFreeCount,c+1);}f=next;}
                    if(p.changed&1){calls.made(kLevel,port,p.volume);p.changed&=~1u;}return 0u;});
            }
            calls.allow(kFade,false);break;}
        }
        if(!ok)return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu steps, %llu of them long fades",(unsigned long long)cases,(unsigned long long)fades);t.report(0x0c1412e0,0x0c14de80,summary,start);
}
