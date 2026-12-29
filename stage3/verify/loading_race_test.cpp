// needs: loading/race.cpp scenery/course_view.cpp
// Compares how a race is put together with loading/race.cpp: the order, the grid, the look of the cars, recordings, reflections, engine, first moments.
//   loading_race_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../loading/race.h"
#include "../scenery/course_view.h"
#include <iterator>
using namespace verify;
namespace {
constexpr u32 kRace=0x0d010000,kSelf=0x0d012000,kCourse=0x0d013000,kTable=0x0d013100,kLines=0x0d013200,kPath=0x0d013300,kPathTable=0x0d013400,kCar[2]={0x0d014000,0x0d015000},kCarTable=0x0d016000,kFace=0x0d016100,kMethods=0x0d016200,
    kManagerAt=0x0d017000,kManager=0x0d017010,kPairs=0x0d017100,kPacket=0x0d018000,kPicture=0x0d01a000,kHeap=0x0d01b000,kWalls=0x0d01c000,kRows=0x0d01e000,kSamples=0x0d01e100,kName=0x0d01e800,kStore=0x0d01f000,kDone=0x0d01f100,kActor=0x0d020000,kSnapshots=0x0c8ff388,
    kSetup=0x0c31c99c,kLooks=0x0c2f4758,kTitle[2]={0x0c63d37c,0x0c764968},kFace0=0x0c0ff000,kFace1=0x0c0ff100,kFace2=0x0c0ff200,kLength=0x0c0ff300;
constexpr u32 kPlaceMethod[15]={0x0c19f440,0x0c19fd40,0x0c1a20e0,0x0c1a2ae0,0x0c1a0a00,0x0c1a1820,0x0c19dd40,0x0c19e9a0,0x0c041b60,0x0c1a5020,0x0c1a60e0,0x0c1a3640,0x0c1a4320,0x0c1a6dc0,0x0c1a7bc0};
constexpr u32 kSelect[9]={0x0c0283c0,0x0c028400,0x0c028480,0x0c0284c0,0x0c028500,0x0c028540,0x0c028580,0x0c0285c0,0x0c0286c0},kPaint=0x0c028660,kLighting=0x0c0286a0,kExtra1=0x0c028720,kExtra2=0x0c028760,kRefresh=0x0c029040,kModel=0x0c029000,kStory=0x0c035f00,kCreate=0x0c035ac0,kRival=0x0c133ca0;
constexpr u32 kQuiet=0x0c142100,kSteps[]={0x0c062480,0x0c0625e0,0x0c063ca0,0x0c063d20,0x0c063f80,0x0c068c80,0x0c064820,0x0c0661a0,0x0c066880,0x0c0671a0,0x0c061520,0x0c062de0,0x0c063ce0},kVersusTitle=0x0c14c4c0,kRecordTitle=0x0c14d760,kRivalTitle=0x0c14b880,kForget=0x0c159f40,kControls=0x0c057700,kDrivers=0x0c159720;
constexpr u32 kFile=0x0c04e480,kOnDisc=0x0c04c860,kBank=0x0c1cf660,kChannel=0x0c1ed6a0,kEffect=0x0c1ed840,kWait=0x0c1db8c0;
constexpr u32 kMeet=0x0c05a600,kMeetLinked=0x0c05a240,kSignal=0x0c05ac20,kInstall=0x0c0616e0,kMirror=0x0c064680,kNoMirror=0x0c0647a0,kStartSound=0x0c1420c0,kMode=0x0c16db80,kFlag=0x0c16d500,kLeave=0x0c061a80,kNext=0x0c06a520,kLinked=0x0c160160;

struct Builder final:idas3::RaceBuilder{
    CallLog& calls;Memory& m;Builder(CallLog& c,Memory& x):calls(c),m(x){}
    void step(int i){calls.made(kSteps[i],kRace);}
    void quiet()override{calls.made(kQuiet,0);}
    void course()override{step(0);}
    void cars_on_grid()override{step(1);}
    void cars()override{step(2);}
    void lamplight()override{step(3);}
    void views()override{step(4);}
    void scenery_effects()override{step(5);}
    void display()override{step(6);}
    void tyre_effects()override{step(7);}
    void recordings()override{step(8);}
    void rules()override{step(9);}
    void events()override{step(10);}
    void versus_title(const idas3::CabinetState& o,bool host)override{CallLog::Call c{kVersusTitle,o.letters};for(int i=0;i<o.letters;++i)c.push_back(o.name[i]);c.insert(c.end(),{u32(host),u32(o.wins+o.losses),u32(o.wins)});calls.readable.push_back(c);}
    void record_title()override{calls.made(kRecordTitle,m.r32(kSetup+4));}
    void rival_title()override{calls.made(kRivalTitle);}
    void move_cars()override{step(11);}
    void show_cars()override{step(12);}
    void forget_buttons()override{calls.made(kForget);}
    void race_controls()override{calls.made(kControls,2);}
};
struct Chip final:idas3::SoundChip{
    CallLog& calls;bool there=false;explicit Chip(CallLog& c):calls(c){}
    void text(u32 routine,std::vector<u32> before,const char* p){before.insert(before.begin(),routine);while(*p)before.push_back(u8(*p++));calls.readable.push_back(before);}
    bool on_disc(const char* p)override{text(kOnDisc,{},p);return there;}
    void load(int bank,const char* p)override{text(kFile,{},p);calls.made(kBank,bank);}
    void channel(int c,int code,int v)override{calls.made(kChannel,c,code,v);}
    void effect(int c,int code,int v)override{calls.made(kEffect,c,code,v);}
    void wait()override{calls.made(kWait);}
};
struct Start final:idas3::PhaseStart{
    CallLog& calls;bool linked=false;explicit Start(CallLog& c):calls(c){}
    void meet(u32 step)override{calls.made(linked?kMeetLinked:kMeet,step);}
    void show_signal()override{calls.made(kInstall,kRace);}
    void view(bool mirror)override{calls.made(mirror?kMirror:kNoMirror,kRace);}
    void start_sound()override{calls.made(kStartSound,3,1);}
    void tell_mode(int mode)override{calls.made(kMode,mode);}
    void not_interruptible()override{calls.made(kFlag,6);}
    void leave_race()override{calls.made(kLeave);}
    void next_phase(int p)override{calls.made(kNext,kRace,p);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: loading_race_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRace+0x494,4,"view"},{kRace+0x570,0x160,"race"},{0x0c4004d8,4,"boost off"},{0x0c8ff36c,4,"unknown"},{kSetup,36,"next race"},{kTitle[0],152,"title 1"},{kTitle[1],152,"title 2"},{kPicture+60,48,"strips"},{kActor+76,20,"finish"},{0x0ca9b334,4,"music delay"},
        {0x0c2f4de0,4,"race ending"},{kCar[0]+0x400,16,"own gloss, flags"},{kCar[1]+0x400,16,"rival gloss, flags"},{kDone,64,"channels"}};
    t.scratch={{kHeap,0x1000,"new objects"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{kSnapshots,0x400,"snapshots"},{0x0c9008a4,0x100,"snapshot"},{0x0c90172c,0x200,"snapshots"},{0x0c4007ec,0x100,"snapshot"},{0x0c2f4e24,4,"(?) music chosen"},{kRace+0x3f0,0x60,"parts of the race"},{kRace+0x4a0,0x90,"parts of the race"},{kRace+0x530,0x40,"title"},{kRace+0x6a0,0x20,"recorders"},{kPicture,60,"files"},{kCar[0],0x400,"car"},{kCar[0]+0x410,0xb00,"car"},{kCar[1],0x400,"car"},{kCar[1]+0x410,0xb00,"car"},
        {0x0ca9b4e8,0x60,"engine sound"},{0x0c2fb3a0,0x40,"engine sound"},{0x0c31c9b0,4,"rival car"},{kActor+84,4,"meeting"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;Builder builder{calls,m};Chip chip{calls};Start start_of{calls};
    const auto note=[&](u32 routine,std::function<std::vector<u32>(Cpu&)> what){calls.replace(routine,-1);t.cpu.watches.push_back({routine,[&original,&calls,routine,what](Cpu& c){std::vector<u32> call{routine};for(u32 v:what(c))call.push_back(v);original.push_back(call);++calls.seen[routine];}});};
    const auto text=[&](u32 a){std::vector<u32> s;while(m.r8(a))s.push_back(m.r8(a++));return s;};
    calls.replace({0x0c055d60,0x0c022940,0x0c054ca0,0x0c0364a0,kFace0,kFace1,0x0c021aa0,0x0c0c3c60,0x0c05a0a0,0x0c028b80},-1);calls.replace({0x0c021960,0x0c021ee0},-1,kHeap);calls.replace(0x0c05a300,-1,kManagerAt);calls.replace({0x0c161be0,0x0c0e07c0,0x0c0e0d40},-1,kStore);
    bool host=false;u32 host_at=0;int members=2;
    calls.replace(0x0c1641e0,-1);t.cpu.watches.push_back({0x0c1641e0,[&](Cpu&){calls.returns(0x0c1641e0,host);}});calls.replace(0x0c164240,-1);t.cpu.watches.push_back({0x0c164240,[&](Cpu&){calls.returns(0x0c164240,host_at);}});
    calls.replace(0x0c164260,-1);t.cpu.watches.push_back({0x0c164260,[&](Cpu& c){calls.returns(0x0c164260,s32(c.r[5])<members);}});calls.replace(0x0c161b20,-1);t.cpu.watches.push_back({0x0c161b20,[&](Cpu& c){calls.returns(0x0c161b20,kPairs+8*(c.r[5]&3));}});
    calls.replace(kQuiet,1);for(u32 s:kSteps)calls.replace(s,1);calls.replace({kForget,kRivalTitle},0,kHeap);calls.replace(kControls,1);note(kRecordTitle,[&](Cpu&){return std::vector<u32>{m.r32(kSetup+4)};});
    note(kVersusTitle,[&](Cpu& c){std::vector<u32> v{c.r[6]};for(u32 i=0;i<c.r[6];++i)v.push_back(m.r32(c.r[7]+4*i));for(u32 k=0;k<3;++k)v.push_back(m.r32(c.r[15]+4*k));return v;});
    note(kDrivers,[&](Cpu& c){const u32 s=c.r[15],own=m.r32(s+4),turn=m.r32(s+8),other=m.r32(s+16);return std::vector<u32>{c.r[4],c.r[6],c.r[7],m.r32(own),m.r32(own+4),m.r32(own+8),m.r32(turn+4),m.r32(other),m.r32(other+4),m.r32(other+8),m.r32(m.r32(s+20)+4),m.r32(s+12)};});
    for(u32 s:kSelect)calls.replace(s,2);calls.replace({kPaint,kLighting,kExtra1,kExtra2,kStory,kModel,kCreate},2,kCar[0]);calls.replace(kRefresh,1);calls.replace(kRival,1);
    note(kFile,[&](Cpu& c){return text(c.r[4]);});note(kOnDisc,[&](Cpu& c){return text(c.r[5]);});calls.replace({kBank},1);calls.replace({kChannel,kEffect},3);calls.replace(kWait,0);calls.replace(0x0c048500,-1,kPicture);calls.replace(kLength,-1);
    note(kMeet,[](Cpu& c){return std::vector<u32>{c.r[5]};});note(kMeetLinked,[](Cpu& c){return std::vector<u32>{c.r[5]};});calls.replace(kSignal,-1);calls.replace({kInstall,kMirror,kNoMirror,kMode,kFlag},1);calls.replace({kStartSound,kNext},2);calls.replace(kLeave,0);calls.replace(kLinked,-1);
    // The course and the cars
    m.w32(kManagerAt,kManager);overlay<idas3::RaceInMemory>(m,kRace).course=kCourse;m.w32(kCourse,kTable);m.w32(kCourse+28,kLines);m.w32(kCourse+24,kPath);m.w32(kPath,kPathTable);m.w32(kPathTable+36,kLength);m.w32(kCourse+40,kWalls);for(u32 a=0;a<0x400;a+=8){m.w32(kTable+(a&0xf8),0);}
    m.w32(kTable+116,kFace0);m.w32(kTable+20,kFace0);for(u32 c:kCar){m.w32(c,kCarTable);m.w32(c+0x958,kFace);}m.w32(kCarTable+44,kFace1);m.w32(kFace+12,kFace1);m.w32(kStore,kMethods);m.w32(kMethods+20,kFace0);
    for(u32 i=0;i<4;++i){m.w32(kPairs+8*i,kPacket+0x800*i);m.w32(kPairs+8*i+4,24);}
    const auto packet=[&](u32 i)->idas3::CabinetState&{return overlay<idas3::CabinetState>(m,kPacket+0x800*i+24);};
    auto& race=overlay<idas3::RaceProgress>(m,kRace+0x570);auto& setup=overlay<idas3::RaceSetup>(m,kSetup);auto& player=overlay<idas3::PlayerData>(m,kSetup);const auto* looks=&overlay<idas3::CarLook>(m,kLooks);const auto* segments=&overlay<s32>(m,0x0c29e254);
    const idas3::GridTables grid{reinterpret_cast<const idas3::Vec3(*)[2][2]>(m.at(0x0c29ea34,4)),reinterpret_cast<const idas3::Vec3(*)[2][2]>(m.at(0x0c29ebe4,4))};
    const auto select=[&](u32 car,const idas3::CarLook& l,bool sticker,bool bonnet_third){(void)bonnet_third;const u8 v[9]={l.front_spoiler,l.mirrors,l.bonnet,l.side_skirts,l.rear_bumper,l.rear_wing,l.muffler,l.wheels,l.sticker};for(int i=0;i<(sticker?9:8);++i)calls.made(kSelect[i],car,v[i]);};
    const auto call=[&](u32 routine,u32 a,u32 b=0){return [&,routine,a,b]{const bool step=std::count(std::begin(kSteps),std::end(kSteps),routine);if(step)calls.allow(routine,true);t.cpu.r[4]=a;t.cpu.r[5]=b;t.cpu.call(routine,kStack);if(step)calls.allow(routine,false);return 0u;};};
    const auto same=[&](const char* what,u64 i,const std::function<u32()>& o,const std::function<u32()>& r){return t.compare(what,i,o,r)&&calls.same(what,i);};
    // The four of the old demo
    {const u32 scene=0x0d021000;m.w32(scene+0x13c+8,kCourse);for(u32 k=0;k<4;++k)m.w32(scene+0x404+4*k,kCar[0]);t.scratch.push_back({scene,0x800,"station"});calls.replace(0x0c028b80,-1);
    if(!same("station",0,call(0x0c0448a0,scene),[&]{for(int who:idas3::kOldDemoRivals){calls.made(kRival,who);calls.made(kModel,kCar[0],setup.rival_car);const auto l=idas3::story_look(looks,who,0);select(kCar[0],l,false,false);
        calls.made(kPaint,kCar[0],l.colour);calls.made(kExtra1,kCar[0],l.extra_1);calls.made(kExtra2,kCar[0],l.extra_2);calls.made(kLighting,kCar[0],m.r32(0x0c2f4740)*2+m.r32(0x0c2f4744));calls.made(kRefresh,kCar[0]);}return 0u;}))return 1;}
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        overlay<idas3::RaceInMemory>(m,kRace);for(u32 a=0;a<0x160;a+=4)m.w32(kRace+0x570+a,t.rng());race.mode=t.integer(0,3);race.course_number=t.integer(0,8);race.direction=t.integer(0,1);race.course=race.course_number*3+(race.mode==3?2:race.direction);race.night=t.integer(0,1);race.wet=t.integer(0,1);race.challenger=u8(t.chance(40));race.auras=t.integer(0,2);
        setup.course=t.integer(0,8);setup.night=t.integer(0,1);setup.direction=t.integer(0,1);setup.course_model=setup.course*2+setup.night;setup.wet=t.chance(50);setup.rival=t.chance(20)?23:t.integer(0,30);setup.player_car=t.integer(0,34);setup.rival_car=t.integer(0,34);setup.game_mode=t.integer(0,3);
        host=t.chance(50);host_at=u32(t.integer(0,1));const u32 own_at=host?host_at:1-host_at,other_at=1-own_at;members=2;m.w32(kManager+12,2);m.w32(kManager+16,own_at);
        for(u32 k=0;k<2;++k){auto& c=packet(k);for(u32 a=0;a<720;a+=4)m.w32(kPacket+0x800*k+24+a,t.rng());c.absent=0;c.cabinet=t.integer(-2,2);c.letters=u8(t.integer(0,6));c.car=t.integer(0,34);for(s32& p:c.parts)p=t.integer(0,5);c.colour=t.integer(0,7);for(s32& e:c.extra)e=t.integer(0,1);c.wins=t.integer(0,999);c.losses=t.integer(0,999);}
        const idas3::CabinetState &other=packet(other_at),&of_host=packet(host_at),&of_guest=packet(1-host_at);
        for(int k=0;k<15;++k)reinterpret_cast<u8*>(&player.parts)[k]=u8(t.integer(0,k==12?63:3));for(s32& n:player.name)n=t.integer(0,255);player.colour=t.integer(0,7);player.name_length=t.integer(0,6);for(s32& l:player.bunta_level)l=t.integer(0,15);player.unknown_1112[0]=t.chance(50)?0:t.integer(0,15);

        // The order
        m.w32(0x0c4004d8,t.rng());m.w32(0x0c8ff36c,t.rng());
        if(!same("order",i,call(0x0c061b00,kRace),[&]{idas3::build_race(builder,race,setup,{overlay<s32>(m,0x0c4004d8),overlay<s32>(m,0x0c8ff36c)},&other,host);return 0u;}))return 1;
        // The grid
        const auto models=idas3::course_models(race.course_number,race.night,race.wet);m.w32(kTable+0x84,kPlaceMethod[models.model]);m.w32(kTable+0x8c,kPlaceMethod[models.model]+0x40);m.w32(kCourse+48,u32(race.direction));m.w32(kLines+24,t.chance(50));for(u32 a=0;a<24;a+=4)m.w32(kLines+a,t.rng());
        if(!same("grid",i,call(0x0c0625e0,kRace),[&]{const auto g=idas3::place_on_grid(grid,race,host,of_host.cabinet,of_guest.cabinet);const auto& f=overlay<idas3::LineFiles>(m,kLines);const auto b=[](float v){return as_bits(v);};
            calls.made(kDrivers,race.course_number*2+race.direction,idas3::line_file(f,0),idas3::line_file(f,1),b(g.own.x),b(g.own.y),b(g.own.z),b(g.facing),b(g.other.x),b(g.other.y),b(g.other.z),b(g.facing),idas3::opponent_for(race.mode,setup.rival_car));return 0u;}))return 1;
        // The cars: which parts are asked for, and what is written into the car
        for(int who=0;who<2;++who){
            const u32 car=kCar[0];m.w32(0x0c900954,0x0c9008a4);m.w32(0x0c9008a4+80,t.rng());for(u32 a:{0x6a8u,0x9dcu,0xae0u,0xe0u,0x6b4u,0x6b8u})m.w32(car+a,t.rng());m.w8(0x0c2f4de0,1);
            const auto state=[&]{std::vector<u32> v{m.r32(car+0x9dc),m.r32(car+0xae0),m.r32(car+0xe0)};for(u32 k=0;k<5;++k)v.push_back(m.r8(car+0x6b4+k));return v;};
            const bool alone=race.mode==2||race.mode==3;
            if(!same(who?"rival's car":"own car",i,[&]{call(who?0x0c0634e0:0x0c062fa0,kRace)();if(!(who&&alone)&&!(who&&race.mode==0)){auto v=state();v.insert(v.begin(),1);original.push_back(v);}else if(who&&!alone){auto v=state();v.resize(3);v.insert(v.begin(),1);original.push_back(v);}return 0u;},[&]{
                if(who&&alone)return 0u;
                m.w8(0x0c2f4de0,0);const auto d=idas3::dress_car(race,segments);std::vector<u32> v{1,u32(d.start_segment),u32(d.direction),u32(d.gloss)};idas3::NumberPlate plate;
                if(!who){const auto l=idas3::own_look(player.parts,player.colour);calls.made(kCreate,setup.player_car,0);calls.made(kModel,car,setup.player_car);select(car,l,true,false);calls.made(kPaint,car,l.colour);calls.made(kLighting,car,d.lighting);calls.made(kExtra1,car,l.extra_1);calls.made(kExtra2,car,l.extra_2);calls.made(kRefresh,car);plate=idas3::number_plate(player.name,player.name_length);}
                else if(race.mode==1){setup.rival_car=other.car;const auto l=idas3::linked_look(other);calls.made(kCreate,other.car,0);calls.made(kModel,car,other.car);select(car,l,true,false);calls.made(kPaint,car,l.colour);calls.made(kExtra1,car,l.extra_1);calls.made(kExtra2,car,l.extra_2);calls.made(kLighting,car,d.lighting);calls.made(kRefresh,car);s32 name[5]{};for(int k=0;k<5;++k)name[k]=other.name[k];plate=idas3::number_plate(name,other.letters);}
                else{calls.made(kCreate,setup.rival_car,0);calls.made(kStory,car,setup.rival);const auto l=idas3::story_look(looks,setup.rival,setup.wet);if(l.bonnet!=looks[setup.rival].bonnet){calls.made(kSelect[2],car,l.bonnet);calls.made(kExtra1,car,l.extra_1);}calls.made(kLighting,car,d.lighting);calls.made(kRefresh,car);calls.readable.push_back(v);race.rival_close=0;return 0u;}
                for(u8 digit:plate.digit)v.push_back(digit);calls.readable.push_back(v);if(who)race.rival_close=0;return 0u;}))return 1;
        }
        // Titles of the recordings
        for(u32 k:kTitle)for(u32 a=0;a<152;a+=4)m.w32(k+a,t.rng());
        const auto unknown=[&](u32 k){for(u32 a=32;a<48;a+=4)m.w32(k+a,0);for(u32 a=60;a<76;a+=4)m.w32(k+a,0);for(u32 a=100;a<148;a+=4)m.w32(k+a,0);m.w32(k+148,m.r32(k+148)&1);if(setup.game_mode==1)for(u32 a:{56u,88u,92u,96u})m.w32(k+a,0);};
        if(!same("titles",i,[&]{call(0x0c066880,kRace)();for(u32 k:kTitle)unknown(k);return 0u;},[&]{for(u32 k:kTitle){idas3::write_title(overlay<idas3::RecordingTitle>(m,k),setup,player,looks,&other);unknown(k);}m.w32(kRace+0x6ac,kStore);m.w32(kRace+0x6b0,kStore);return 0u;}))return 1;
        // The first strips of the reflections
        for(u32 a=0;a<0x1000;a+=4)m.w32(kWalls+a,t.rng());const int points=t.integer(1,1024);const s32 where=segments[race.course];const bool strips=where>=0&&where<1024&&points>where;calls.returns(kLength,u32(points));for(u32 a=60;a<108;a+=4)m.w32(kPicture+a,t.rng());
        if(strips&&!same("strips",i,call(0x0c069060,kRace),[&]{for(u32 k=0;k<4;++k){CallLog::Call c{kFile};for(u32 v:text(m.r32(0x0c2f4ca8+16*u32(race.course_number*2+race.night)+4*k)))c.push_back(v);calls.readable.push_back(c);}
            idas3::set_first_strips(overlay<idas3::ReflectionPicture>(m,kPicture),reinterpret_cast<const std::int8_t(*)[4]>(m.at(kWalls,4)),where,points,race.direction==1);race.unknown_650[0]=s32(kPicture);for(int k=1;k<5;++k)race.unknown_650[k]=0;return 0u;}))return 1;
        // The first moments of three phases
        m.w32(kActor+76,kRace);for(u32 a=84;a<96;a+=4)m.w32(kActor+a,t.rng());{auto& body=overlay<idas3::RaceInMemory>(m,kRace);body.cars[0]=kCar[0];body.cars[1]=kCar[1];}for(u32 c:kCar){m.w32(c+0x95c,c+0x400-0x4c);m.w32(c+0x404,t.rng());m.w32(c+0x404,t.rng());m.w32(c+0xe0,t.rng());}
        const bool two=t.chance(50);start_of.linked=false;calls.returns(kLinked,two);m.w32(0x0c31ce38,t.rng());m.w32(kCar[0]+0x408,m.r32(kCar[0]+0xe0));
        if(!same("countdown",i,[&]{call(0x0c05bbe0,kActor)();original.push_back({2,m.r32(kCar[0]+0xe0),m.r32(kCar[1]+0xe0)});return 0u;},[&]{
            s32 gloss[2]={s32(m.r32(kCar[0]+0xe0)),s32(m.r32(kCar[1]+0xe0))};idas3::CountdownStart c{overlay<s32>(m,0x0ca9b334),overlay<idas3::RaceInMemory>(m,kRace).outside_view,*m.at(kRace+0x6a8,1),&gloss[0],&gloss[1],m.r32(0x0c31ce38)};idas3::enter_countdown(race,c,start_of);calls.readable.push_back({2,u32(gloss[0]),u32(gloss[1])});return 0u;}))return 1;
        auto& finish=overlay<idas3::FinishPhase>(m,kActor+76);finish.updates=s32(t.rng());finish.race=kRace;u32 &own=overlay<u32>(m,kCar[0]+0x404),&rival=overlay<u32>(m,kCar[1]+0x404);
        if(!same("finish",i,call(0x0c05c280,kActor),[&]{start_of.linked=true;idas3::FinishStart f{finish,own,*m.at(0x0c2f4de0,1),two};idas3::enter_finish(race,f,start_of);if(two)finish.network=0;return 0u;}))return 1;
        start_of.linked=false;m.w32(kActor+76,kRace);
        if(!same("race",i,call(0x0c05bee0,kActor),[&]{idas3::enter_race(race,own,&rival,start_of);finish.has_notices=0;m.w32(kActor+80,0);m.w32(kActor+88,0);return 0u;}))return 1;
        // The engine: the original's own lists, or others
        const u32 model=u32(t.integer(0,35)),list=0x0c2fb3d4+4*model,kept=m.r32(list);const bool made_up=t.chance(70);chip.there=t.chance(50);calls.returns(kOnDisc,chip.there);
        if(made_up){for(u32 k=0;k<8;++k){m.w32(kSamples+36*k,t.rng()&0xffff);m.w32(kSamples+36*k+4,t.chance(50)?u32(t.integer(1,9)):0);}for(u32 k=0;k<3;++k){m.w32(kRows+24*k,m.r32(kept));m.w32(kRows+24*k+4,kSamples+36*k);m.w32(kRows+24*k+8,u32(t.integer(k?0:1,3)));}m.w32(list,kRows);}
        const u32 rows=m.r32(list);const int row_count=made_up?t.integer(1,3):2,engine_bank=t.integer(0,15),turbo_bank=t.integer(0,15);
        for(u32 a=0;a<64;a+=4)m.w32(kDone+a,0);
        if(!same("engine",i,[&]{t.cpu.r[4]=model;t.cpu.r[5]=u32(row_count);t.cpu.r[6]=u32(engine_bank);t.cpu.r[7]=0;m.w32(kStack-4,u32(turbo_bank));t.cpu.call(0x0c0c3e20,kStack-4);for(int k=0;k<row_count;++k)m.w32(kDone+4*u32(k),m.r32(0x0ca9b4f0+16*u32(k)));return 0u;},[&]{
            idas3::EngineChannels e[3];for(u32 k=0;k<u32(row_count);++k)e[k]={&overlay<idas3::EngineSample>(m,m.r32(rows+24*k+4)),s32(m.r32(rows+24*k+8))};
            idas3::load_engine(chip,reinterpret_cast<const char*>(m.at(m.r32(rows),1)),e,row_count,engine_bank,turbo_bank,&overlay<s32>(m,kDone));return 0u;}))return 1;
        m.w32(list,kept);
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu races put together",(unsigned long long)cases);t.report(0x0c061b00,0x0c0692e0,summary,start);
}
