// needs: devtools/camera_tool.cpp devtools/camera_shots.cpp devtools/value_page.cpp camera/director.cpp camera/camera.cpp
// The camera tool: its first page, the hand camera's way along the course, the recorder, the editor and its stretches. The list of cameras, the tape and the cars
// behind them are replaced; every call, every number on a page and the memory of the tool are compared.
//   devtools_camera_tool_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../devtools/camera_tool.h"
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kTool=0x0d010000,kRowList=0x0d011000,kNumbers=0x0d012000,kValues=0x0d012800,kFields=0x0d013000,kFieldNumbers=0x0d013100,kPage=0x0d013800,kShot=0x0d014000,kTemp=0x0d014200,kSpare=0x0d014400,kManager=0x0d015000,kCurrent=0x0d015400,kHand=0x0d015500,
    kCourse=0x0d015600,kTrack=0x0d015700,kTape=0x0d015800,kPlayer=0x0d015900,kTables=0x0d016000,kNodes=0x0d017000,kNew=0x0d017800,kSegments=0x0d018000,kFrames=0x0d018100,kCopy=0x0d018200,kCarA=0x0d020000,kCarB=0x0d021000,kLooks=0x0d022000,
    kKeys=0x0c92ece0,kList=0x0c401a8c,kHandAt=0x0c401aac,kReport=0x0c8ff388,kOffer=0x0c2fb00c,kOwnState=0x0c900954,kRivalState=0x0c9017d4,kWhole=0x0c38771c,kReal=0x0c38780c;
constexpr u32 kCode=0x0c0ff000,kFollow=kCode,kLocate=kCode+16,kMeasure=kCode+32,kStartTape=kCode+48,kWrite=kCode+64,kStop=kCode+80,kSelect=kCode+96,kInsert=kCode+112,kRemove=kCode+128,kExport=kCode+144,kSetUp=kCode+160,kCapture=kCode+176,kHandShot=kCode+192,kPoints=kCode+208,kPoint=kCode+224;
constexpr u32 kInput=0x0c14e920,kDraw=0x0c14ec80,kAllocate=0x0c021960,kNewTape=0x0c0e07c0,kNewPlayer=0x0c1573a0,kLoad=0x0c157520,kSeek=0x0c157560,kRead=0x0c157580,kNext=0x0c157640,kWheelAt=0x0c1595c0,kLongCopy=0x0c222372,kBreak=0x0c156660,kLoadFile=0x0c0b4740,kSaveFile=0x0c0b46e0,
    kRows=0x0c0bc0c0,kRecreate=0x0c0bc080,kFixedUp=0x0c09dc80,kCut=0x0c09d020,kCameraAt=0x0c0a9220,kNewCamera=0x0c09cbc0,kEditor=0x0c0bc140,kEntry=0x0c0ac380,kGaps=0x0c0ac3c0,kLength=0x0c099440,kMusic=0x0c141cc0,kVolume=0x0c141e40,kOpen=0x0c0b8540,kPlace=0x0c0a1000;
Harness t;Memory& m=t.m;CallLog calls{t.cpu};int frame_no=0;float length=1;u32 spare=0;
u32 row(int number){return kRowList+48*u32(number);}
void method(u32 table,int slot,u32 routine){m.w32(table+u32(slot),0);m.w32(table+u32(slot)+4,routine);}
// The tape: frame number n of a car is filled with numbers made from n.
void tape_frame(u32 at,u32 car){std::mt19937 r(u32(frame_no)*2+car);for(u32 o=0;o<168;o+=4)m.w32(at+o,o<12?as_bits(float(r()%2000)-1000):r());}
void list_changed(u32 place,bool more){s32 n=s32(m.r32(kManager+300)),now=s32(m.r32(kManager+304));if(more){++n;if(s32(place)<now)++now;}else{if(s32(place)<now||(s32(place)==now&&now==n-1))--now;--n;if(n<=0)now=0;}m.w32(kManager+300,u32(n));m.w32(kManager+304,u32(now));}
u32 number(int r,int part=0){return m.r32(kValues+16*u32(r)+4*u32(part));}
void limit(int r,s32 upper,s32 lower){overlay<ValueRow>(m,row(r)).shows_numbers=1;set_limits(overlay<Numbers<s32>>(m,kNumbers+24*u32(r)),&overlay<s32>(m,kValues+16*u32(r)),1,upper,lower);}
struct Recorder final:RecorderHelp{
    void follow_course()override{const u32 x=m.r32(kCarA+2472);m.w32(kTool+436,x);calls.made(kFollow,x);}
    void new_tape()override{calls.made(kNewTape,kNew);calls.made(kNewPlayer,kNew);m.w32(kTool+68,kTape);m.w32(kTool+72,kPlayer);}
    void start_tape()override{calls.made(kStartTape);}void stop_tape()override{calls.made(kStop);}
    void write_down(const CarSnapshot (&c)[2])override{calls.made(kWrite,as_bits(c[0].position.x),c[0].flags,as_bits(c[1].position.x),c[1].flags);}
    CarSnapshot looks(int car)override{const u32 at=car?kCarB:kCarA,other=m.r32(at+2400);return overlay<CarSnapshot>(m,other?other:m.r32(at+2396));}
    void keep_first_run()override{calls.made(kLongCopy,kFrames,0x0c63d438);std::memcpy(m.at(kCopy,4),m.at(0x0c63d364,4),24);}
    void restore_first_run()override{calls.made(kLongCopy,0x0c63d438,kFrames);std::memcpy(m.at(0x0c63d364,4),m.at(kCopy,4),24);}
    void load_tape()override{calls.made(kLoad,kPlayer,kFrames,7200,kSegments);}
    void read_tape(CarSnapshot& into,int car)override{const u32 at=u32(reinterpret_cast<u8*>(&into)-m.ram.data())+kRamBase;calls.made(kRead,kPlayer,at,car);tape_frame(at,u32(car));}
    void next_frame()override{calls.made(kNext,kPlayer);++frame_no;}
    void take_wheel_at(const CarSnapshot& p)override{const u32 at=u32(reinterpret_cast<const u8*>(&p)-m.ram.data())+kRamBase;calls.made(kWheelAt,at,at+24);}
    void shows_tape(int car,bool tape)override{m.w32((car?kCarB:kCarA)+2396,tape?kTool+80+168*u32(car):car?kRivalState:m.r32(kOwnState));}
    void set_page(const ReplaySegment& a)override{limit(1,a.recorded_last,a.recorded_first);m.w32(kValues+16,u32(a.recorded_first));m.w32(kValues+20,u32(a.recorded_last));limit(2,a.last,a.first);m.w32(kValues+32,u32(a.first));m.w32(kValues+36,u32(a.last));}
    void page()override{calls.made(kInput,kTool);calls.made(kDraw,kTool);}
    int command()override{return int(m.r32(kTool+48));}
    void frames_on_page(int r,s32& a,s32& b)override{r=r==kSaveFrames?1:2;a=s32(number(r,0));b=s32(number(r,1));}
    void offer_for_saving(int bytes)override{m.w32(kOffer,0x0c63d438);m.w32(kOffer+4,u32(bytes));m.w32(kOffer+8,0x0c63d364);m.w32(kOffer+12,24);if(m.r8(kKeys)&m.r8(kKeys+64)&16)calls.made(kBreak);}
    void publish(const CarSnapshot (&c)[2])override{std::memcpy(m.at(kReport,4),c,336);}
};
struct Edit final:EditorHelp{
    void input()override{calls.made(kInput,kTool);}void draw()override{calls.made(kDraw,kTool);}int chosen_row()override{return int(m.r32(row(int(m.r32(kTool+36)))+28));}int command()override{return int(m.r32(kTool+48));}
    void numbers(int r,s32 (&out)[2])override{out[0]=s32(number(r,0));if(r==kCopyRow)out[1]=s32(number(r,1));}
    void set_highest(int r,int highest)override{limit(r,highest,0);}
    int cameras()override{return int(m.r32(kManager+300));}int current()override{return int(m.r32(kManager+304));}
    void load_file()override{calls.made(kLoadFile,kTool,0x1111,0x2222);}void save_file()override{calls.made(kSaveFile);}
    void add_fixed(int behind)override{calls.made(kHandShot);calls.made(kFixedUp,1,spare^4,spare^36,0x1111,0x2222);calls.made(kCut,kNew);calls.made(kInsert,behind,kNew);list_changed(u32(behind),true);}
    void remove(int place)override{calls.made(kRemove,place);list_changed(u32(place),false);}
    void copy(int from,int behind)override{calls.made(kCameraAt,kManager,from);calls.made(kCapture,kCurrent);calls.made(kInsert,behind,spare);list_changed(u32(behind),true);}
    void select(int place)override{calls.made(kSelect,place);m.w32(kManager+304,u32(place));}
    const u32* current_shot()override{calls.made(kExport,kCurrent);return &overlay<u32>(m,kSpare);}
    void recreate(u32 kind)override{calls.made(kRecreate,kTool,kind);}void show_rows(u32 kind)override{calls.made(kRows,kTool,kind);}
    void set_up(const u32* s)override{calls.made(kSetUp,kCurrent,s[0],s[5],0x1111,0x2222);calls.made(kCut,kCurrent);}
};
struct Stretches final:StretchHelp{
    void update_editor()override{calls.made(kEditor,kTool);}int command()override{return int(m.r32(kTool+48));}
    float measure(u32 x,u32 place){m.w32(place,x);return as_float(x)/length;}
    float progress_of_car()override{return measure(m.r32(kCarA+2472),kTool+484);}int nth=0;
    float progress_of(const Vec3& p)override{return measure(as_bits(p.x),kTool+496+12*u32(nth++));}
    void set_progress(float p)override{m.wf(kManager+352,p);}void follow(bool on)override{m.w8(kManager+356,on);}void hide_page(bool on)override{m.w8(kTool+76,on);}
    void set_run_row(int on)override{m.w32(kValues+16*6,u32(on));}int run_row()override{return int(number(6));}
    void area_row(Stretch& s,bool to)override{if(to){m.wf(kValues+16*5,s.start);m.wf(kValues+16*5+4,s.end);}else{s.start=as_float(number(5,0));s.end=as_float(number(5,1));}}
    void length_row(s32& a,s32& b)override{a=s32(number(7,0));b=s32(number(7,1));}int current()override{return int(m.r32(kManager+304));}
    Stretch& stretch(int place)override{return overlay<Stretch>(m,kNodes+0x40*u32(place)+20);}void close_gaps()override{calls.made(kGaps,kManager);}
    void load_tape()override{calls.made(kLoad,kPlayer,kFrames,7200,kSegments);}void seek(int f)override{calls.made(kSeek,kPlayer,f,0);frame_no=f;}
    void read_tape(CarSnapshot& into,int car)override{const u32 at=kTool+120+168*u32(car);(void)into;calls.made(kRead,kPlayer,at,car);tape_frame(at,u32(car));}
    void next_frame()override{calls.made(kNext,kPlayer);++frame_no;m.w32(kPlayer+20,u32(frame_no));}int frame()override{return int(m.r32(kPlayer+20));}
    void cars_show_tape(bool on)override{m.w32(kCarA+2396,on?kTool+120:m.r32(kOwnState));m.w32(kCarB+2396,on?kTool+288:kRivalState);}
};
struct Start final:CameraToolStart{
    void play_music()override{calls.made(kMusic,11);calls.made(kVolume,125);}void page()override{calls.made(kInput,kTool+28);calls.made(kDraw,kTool+28);}int chosen_row()override{return int(m.r32(row(int(m.r32(kTool+28+36)))+28));}
    int command()override{return int(m.r32(kTool+28+48));}int number(int r)override{return int(::number(r));}void open(int c,int d)override{calls.made(kOpen,kNew,c,d);m.w32(kTool+24,kNew);}void update_tool()override{calls.made(kFollow);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: devtools_camera_tool_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    static_assert(offsetof(CarRecorder,shown)==4&&sizeof(Editor)==24,"places");
    t.regions={{kTool,520,"tool"},{kRowList,36*48,"rows"},{kNumbers,9*24,"limits"},{kValues,9*16,"numbers"},{kPage,27*12,"shot on the page"},{kShot,172,"shot"},{kManager,360,"list"},{kNodes,0x400,"stretches"},{kSegments,24,"tape"},{kCopy,24,"copy of the tape"},{0x0c63d364,24,"tape"},{kCarA+2396,4,"car 0"},{kCarB+2396,4,"car 1"},{kReport,336,"report"},{kOffer,16,"offer"}};
    t.scratch={{kTemp,172,"temporary shot"},{kNew,0x100,"new camera"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{kSpare,172,"exported shot"},{kPlayer,32,"player"}};t.prepare();
    // Objects that only pass calls on: table 0 the recorder's tape, 1 the course, 2 the course line, 3 the list, 4 a camera, 5 the hand camera
    const auto table=[](int n){return kTables+0x100*u32(n);};m.w32(kTape,table(0));m.w32(kCourse,table(1));m.w32(kTrack,table(2));m.w32(kManager,table(3));m.w32(kCurrent,table(4));m.w32(kHand,table(5));
    method(table(0),16,kStartTape);method(table(0),24,kWrite);method(table(0),32,kStop);method(table(1),32,kFollow);method(table(2),16,kLocate);method(table(2),24,kMeasure);method(table(2),32,kPoints);method(table(2),40,kPoint);
    method(table(3),40,kSelect);method(table(3),56,kInsert);method(table(3),72,kRemove);method(table(4),56,kExport);method(table(4),64,kCapture);method(table(4),72,kSetUp);method(table(5),56,kHandShot);method(table(1),16,kFollow);
    m.w32(kCourse+24,kTrack);m.w32(kList,kManager);m.w32(kHandAt,kHand);m.w32(kOwnState,kLooks+0x300);
    calls.replace({kInput,kDraw,kNewTape,kNewPlayer,kNext,kEditor,kGaps,kCapture},1);calls.returns(kNewTape,kTape);calls.returns(kNewPlayer,kPlayer);calls.replace({kStartTape,kStop,kSaveFile,kBreak,kHandShot},0);calls.replace(kLoad,4);calls.replace({kSeek,kLoadFile},3);calls.replace({kWheelAt},2);calls.replace(kRows,2);
    calls.replace(kRead,3);calls.replace(kExport,1);calls.replace(kCut,1);calls.replace(kCameraAt,2,kCurrent);calls.replace({kAllocate,kLocate,kMeasure,kLength,kNewCamera,kPlace,0x0c021aa0,0x0c1fa9e0,0x0c1faae0},-1);calls.returns(kAllocate,kNew);calls.replace(0x0c021a60,-1,kTemp);calls.replace(0x0c021ee0,-1,kNew);
    calls.replace({kMusic,kVolume},1);calls.replace(kOpen,3,kNew);
    const auto note=[&](u32 routine,std::function<void(Cpu&)> f){c.stubs.push_back({routine,0});c.watches.push_back({routine,f});};const auto also=[&](u32 routine,std::function<void(Cpu&)> f){c.watches.push_back({routine,f});};
    bool starting=false;
    note(kFollow,[&](Cpu& r){if(starting)calls.original.push_back({kFollow});else calls.original.push_back({kFollow,r.r[5]});});also(kLocate,[&](Cpu& r){m.w32(r.r[6],m.r32(r.r[5]));});also(kMeasure,[&](Cpu& r){r.fr[0]=m.r32(r.r[5]);});also(kLength,[&](Cpu& r){r.fr[0]=as_bits(length);});
    note(kWrite,[&](Cpu& r){const auto& cars=overlay<CarSnapshot[2]>(m,r.r[5]);calls.original.push_back({kWrite,as_bits(cars[0].position.x),cars[0].flags,as_bits(cars[1].position.x),cars[1].flags});});
    note(kLongCopy,[&](Cpu& r){if(r.r[6]==151199)calls.original.push_back({kLongCopy,r.r[4],r.r[5]});else for(u32 o=0;o<(r.r[6]+1)*8;o+=4)m.w32(r.r[4]+o,m.r32(r.r[5]+o));});
    also(kRead,[&](Cpu& r){tape_frame(r.r[5],r.r[6]);});also(kNext,[&](Cpu&){++frame_no;m.w32(kPlayer+20,u32(frame_no));});also(kSeek,[&](Cpu& r){frame_no=int(r.r[5]);});
    note(kSelect,[&](Cpu& r){calls.original.push_back({kSelect,r.r[5]});m.w32(kManager+304,r.r[5]);});note(kInsert,[&](Cpu& r){calls.original.push_back({kInsert,r.r[5],r.r[6]});list_changed(r.r[5],true);});note(kRemove,[&](Cpu& r){calls.original.push_back({kRemove,r.r[5]});list_changed(r.r[5],false);});
    also(kExport,[&](Cpu& r){for(u32 o=0;o<172;o+=4)m.w32(r.r[5]+o,m.r32(kSpare+o));});also(kCapture,[&](Cpu& r){m.w32(r.r[5],spare);});also(kHandShot,[&](Cpu& r){for(u32 o=0;o<40;o+=4)m.w32(r.r[5]+o,spare^o);});
    note(kFixedUp,[&](Cpu& r){calls.original.push_back({kFixedUp,m.r32(r.r[5]),m.r32(r.r[5]+4),m.r32(r.r[5]+36),r.r[6],r.r[7]});});note(kSetUp,[&](Cpu& r){calls.original.push_back({kSetUp,r.r[4],m.r32(r.r[5]),m.r32(r.r[5]+20),r.r[6],r.r[7]});});
    note(kRecreate,[&](Cpu& r){calls.original.push_back({kRecreate,r.r[4],m.r32(kTool+68)});});note(kEntry,[&](Cpu& r){const u32 node=kNodes+0x40*r.r[5];for(auto& s:c.stubs)if(s.first==kEntry)s.second=node;});
    for(u32 i=0;i<27;++i){m.w32(kFields+4*i,kFieldNumbers+24*i);m.w32(kFieldNumbers+24*i,u32(kNumbersOf[i]));const u32 type=m.r32(0x0c25c618+24*i);m.w32(kFieldNumbers+24*i+4,type==2?kReal:type==3?0x0c387794:kWhole);m.w32(kFieldNumbers+24*i+8,kPage+12*i);}
    Recorder recorder;Edit edit;Stretches stretches;Start first;auto& car_recorder=overlay<CarRecorder>(m,kTool+76);auto& editor=overlay<Editor>(m,kTool+64);auto& stretch_editor=overlay<StretchEditor>(m,kTool+100);auto& tape=overlay<ReplaySegment>(m,kSegments);auto& page=overlay<ShotPage>(m,kPage);auto* shot=&overlay<u32>(m,kShot);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        for(u32 o=0;o<520;o+=4)m.w32(kTool+o,t.rng());for(u32 o=0;o<0x400;o+=4)m.w32(kNodes+o,t.rng());for(u32 o=0;o<0x600;o+=4)m.w32(kLooks+o,t.rng());for(u32 o=0;o<24;o+=4){m.w32(kSegments+o,u32(t.integer(0,3600)));m.w32(0x0c63d364+o,t.rng());m.w32(kCopy+o,t.rng());}
        const int what=t.integer(0,4);
        // Rows 0 to 8 with whole numbers, 9 to 35 for the shot; only what is asked for by number has to be right.
        m.w32(kTool,kTool+0x400);m.w32(kTool+4,kRowList);m.w32(kTool+28,kTool+0x400);m.w32(kTool+32,kRowList);
        for(int r=0;r<36;++r){const u32 at=row(r);m.w32(at+4,r<35?at+48:kTool+0x400);m.w32(at+24,u32(t.integer(0,1)));m.w32(at+28,u32(r));if(r<9){m.w32(at+40,kNumbers+24*u32(r));m.w32(kNumbers+24*u32(r),r==kCopyRow||r==kAreaRow||r==kLengthRow||(what==1&&r>0&&r<3)?2:1);m.w32(kNumbers+24*u32(r)+4,r==kAreaRow?kReal:kWhole);m.w32(kNumbers+24*u32(r)+8,kValues+16*u32(r));}}
        Desk d{};d.first.held=t.chance(40)?u16(1<<t.integer(0,15)):0;d.first.pressed=t.chance(45)?u16(1<<t.integer(0,15)):0;d.second.held=t.chance(20)?16:0;d.second.pressed=t.chance(10)?2:0;if(t.chance(20))d.first.held|=0x10;if(t.chance(25))d.first.pressed|=0x8000;
        m.w16(kKeys,d.first.held);m.w16(kKeys+32,d.first.pressed);m.w16(kKeys+64,d.second.held);m.w16(kKeys+96,d.second.pressed);
        m.w32(kCarA+2396,kLooks);m.w32(kCarA+2400,t.chance(50)?kLooks+0x100:0);m.w32(kCarB+2396,kLooks+0x200);m.w32(kCarB+2400,t.chance(50)?kLooks+0x400:0);m.wf(kCarA+2472,t.real(-900,900));length=t.real(10,4000);
        const int cameras=t.integer(0,6);m.w32(kManager+300,u32(cameras));m.w32(kManager+304,u32(cameras?t.integer(0,cameras-1):0));m.w32(kManager+4,kCurrent);spare=t.rng();for(u32 o=0;o<172;o+=4)m.w32(kSpare+o,t.rng());m.w32(kSpare,u32(t.integer(0,13)));
        const int frame=t.integer(0,3600);const auto same=[&](const char* name,const std::function<u32()>& a,const std::function<u32()>& b){return t.compare(name,i,[&]{frame_no=frame;m.w32(kPlayer+20,u32(frame));return a();},[&]{frame_no=frame;m.w32(kPlayer+20,u32(frame));return b();})&&calls.same(name,i);};
        for(int r=0;r<9;++r)for(u32 k=0;k<4;++k)m.w32(kValues+16*u32(r)+4*k,r==kAreaRow?as_bits(t.real(0,1)):u32(t.integer(0,what==2?std::max(0,cameras-1):3600)));
        starting=what==0;
        if(what==0){
            m.w32(kTool+80,u32(t.pick({0,0,0,1,2})));m.w32(kTool+28+36,u32(t.integer(0,3)));m.w32(kTool+28+48,u32(t.integer(0,2)));m.w32(kTool+24,kNew);m.w32(kNew+544,table(1));
            if(!same("first page",[&]{c.r[4]=kTool;c.call(0x0c0b4280,kStack);return 0u;},[&]{update_camera_setting(overlay<s32>(m,kTool+80),d,first);return 0u;}))return 1;
        }else if(what==1){
            m.w32(kTool+60,kCarA);m.w32(kTool+64,kCarB);m.w32(kTool+68,kTape);m.w32(kTool+72,kPlayer);car_recorder.phase=t.integer(0,4);m.w32(kTool+416,kFrames);m.w32(kTool+420,kSegments);m.w32(kTool+424,row(1));m.w32(kTool+428,row(2));m.w32(kTool+432,kCourse);m.w32(kTool+448,kFrames);m.w32(kTool+452,kCopy);m.w32(kTool+48,u32(t.integer(10,14)));
            if(!same("recorder",[&]{c.r[4]=kTool;c.call(0x0c0b5c60,kStack);return 0u;},[&]{update_recorder(car_recorder,tape,d,recorder);return 0u;}))return 1;
        }else if(what==2){
            for(u32 o=0;o<27*12;o+=4)m.w32(kPage+o,t.rng());m.w32(kTool+36,u32(t.chance(80)?t.integer(0,8):t.integer(9,35)));m.w32(kTool+48,u32(t.integer(0,8)));m.w32(kTool+56,kRowList);m.w32(kTool+60,kFields);m.w32(kTool+68,u32(t.integer(0,13)));m.w32(kTool+64,fields_of(m.r32(kTool+68)));m.w32(kPage,t.chance(70)?m.r32(kTool+68):u32(t.integer(0,13)));
            m.w32(kTool+72,kShot);m.w8(kTool+76,u8(t.chance(30)));m.w32(kTool+80,0x1111);m.w32(kTool+84,0x2222);if(cameras==0&&(m.r32(kTool+48)==5||m.r32(kTool+48)==6))m.w32(kTool+48,0);
            if(!same("editor",[&]{c.r[4]=kTool;calls.allow(kEditor,true);c.call(kEditor,kStack);calls.allow(kEditor,false);return 0u;},[&]{update_editor(editor,page,shot,d,edit);return 0u;}))return 1;
        }else if(what==3){
            m.w32(kTool+36,0);m.w32(kTool+48,u32(t.integer(5,10)));m.w32(kTool+80,kCarA);m.w32(kTool+84,kCarB);m.w32(kTool+88,row(5));m.w32(kTool+92,row(6));m.w32(kTool+96,row(7));m.w8(kTool+108,u8(t.integer(0,1)));m.w32(kTool+112,kPlayer);m.w32(kTool+116,kCourse);m.w32(kTool+472,kFrames);m.w32(kTool+476,kSegments);
            m.w8(kTool+480,u8(t.integer(0,1)));stretch_editor.last_frame=t.chance(50)?frame+1:t.integer(0,3600);stretch_editor.first_frame=t.integer(0,3600);m.w32(kValues+16*6,u32(t.integer(0,1)));stretches.nth=0;
            if(!same("stretches",[&]{c.r[4]=kTool;c.call(0x0c0bdbc0,kStack);return 0u;},[&]{stretches.nth=0;update_stretch_editor(stretch_editor,d,stretches);return 0u;}))return 1;
        }else{                                              // the hand camera: only which point of the line it is given
            int points=t.integer(1,40),point=t.integer(0,points-1);m.w32(kTool+60,kCourse);m.w32(kTool+56,u32(point));
            ++t.compared;const int expected=step_course_point(point,points,d);
            static bool ready=false;static int count=0;if(!ready){ready=true;note(kPoints,[&](Cpu&){for(auto& s:c.stubs)if(s.first==kPoints)s.second=u32(count);});note(kPoint,[](Cpu& r){m.w32(r.r[6],0);m.w32(r.r[6]+4,0);m.w32(r.r[6]+8,0);});note(0x0c09e380,[](Cpu&){});}
            count=points;c.r[4]=kTool;c.call(0x0c0b4bc0,kStack);calls.original.clear();if(int(m.r32(kTool+56))!=expected){std::printf("point %llu: original %d, readable %d\n",(unsigned long long)i,int(m.r32(kTool+56)),expected);return 1;}
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates of the camera tool",(unsigned long long)cases);t.report(0x0c0b4280,0x0c0be080,summary,start);
}
