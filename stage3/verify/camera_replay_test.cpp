// needs: camera/replay.cpp
// Compares recording and playing back a race with camera/replay.cpp. The tapes are made short, so that they fill up often.
//   camera_replay_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../camera/replay.h"
using namespace verify;
namespace {
constexpr u32 kRecorder=0x0d010000,kStorage=0x0d010100,kCursor=0x0d010200,kSegments=0x0d010300,kPlayer=0x0d010500,kCars=0x0d010600,kFrames=0x0d011000,kScene=0x0d020000,kCode=0x0d021000,kTables=0x0d021100,kObjects=0x0d021400;
constexpr int kMostFrames=24;
struct Show final:idas3::ReplayShow{
    Memory& m;CallLog& calls;bool music;float distance,length;
    Show(Memory& a,CallLog& c,const idas3::ReplaySegment* s):ReplayShow(overlay<idas3::ReplayPlayer>(a,kPlayer),s,overlay<float>(a,kScene+1160)),m(a),calls(c),music(false),distance(0),length(1){}
    void finish()override{calls.made(kCode,kScene+1060);}
    bool music_is_on()override{return music;}
    void fade_out_music()override{calls.made(0x0c141dc0,1);}
    void draw_black(u32 opacity)override{calls.made(0x0c0c5200,m.r32(kScene+1156),opacity<<24,0);}
    float distance_driven()override{return distance;}
    float course_length()override{return length;}
    void set_progress(float p)override{m.w32(kObjects+352,as_bits(p));}
    void draw()override{calls.made(0x0c0e3260,kScene);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: camera_replay_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):3000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kRecorder,32,"recorder"},{kCursor,36,"cursor"},{kSegments,24*8,"segments"},{kPlayer,32,"player"},{kFrames,336*kMostFrames,"frames"},{kScene+1160,4,"darkness"},{kObjects+352,4,"progress"},{0x0c63d364,24,"segments"},{0x0c764938,24,"segments"},{0x0c4822b8,24,"segments"}};
    t.scratch.push_back({kScene+1144,12,"track position"});t.scratch.push_back({kObjects+0x1000+2524,8,"area"});t.scratch.push_back({kObjects+0x2000+2524,8,"area"});t.prepare();
    CallLog calls{t.cpu};calls.replace({kCode,0x0c141dc0,0x0c0e3260},1);calls.replace(0x0c0c5200,3);const u32 kLocate=kCode+8,kMeasure=kCode+16;calls.replace({kLocate,kMeasure,0x0c099440},-1);calls.replace(0x0c202140,-1,kObjects+0x300);
    auto& cursor=overlay<idas3::RecordingCursor>(m,kCursor);auto* segments=&overlay<idas3::ReplaySegment>(m,kSegments);Show show(m,calls,segments);
    t.cpu.watches.push_back({kMeasure,[&](Cpu& c){c.fr[0]=as_bits(show.distance);}});t.cpu.watches.push_back({0x0c099440,[&](Cpu& c){c.fr[0]=as_bits(show.length);}});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int kind=t.integer(0,2);constexpr idas3::TapeKind kinds[3]={idas3::kLastMinute,idas3::kFromAPoint,idas3::kShots};constexpr u32 tables[3]={0x0c387b9c,0x0c387b7c,0x0c387b5c},segment_tables[3]={0x0c63d364,0x0c764938,0x0c4822b8};
        for(u32 o=0;o<0x600;o+=4)m.w32(kRecorder+o,t.rng());m.w32(kRecorder+4,kStorage);m.w32(kRecorder+8,kCursor);m.w32(kCursor,tables[kind]);m.w32(kStorage+12,kFrames);
        // Starting: the tape rewound, for a race also the first segment opened.
        for(auto& s:{&cursor})s->segment_table=segment_tables[kind];
        idas3::Tape tape{cursor,&overlay<idas3::ReplaySegment>(m,segment_tables[kind]),&overlay<idas3::ReplayFrame>(m,kFrames),0};
        const u32 begin=kind==1?0x0c0e11c0:0x0c0e06e0;
        if(!t.compare("start",i,[&]{t.cpu.r[4]=kCursor;t.cpu.call(m.r32(tables[kind]+20),kStack);t.cpu.r[4]=kRecorder;t.cpu.call(begin,kStack);return 0u;},[&]{
            idas3::rewind_all(tape,kinds[kind]);if(kind==1)idas3::start_gate(overlay<idas3::RecordingGate>(m,kRecorder+12),overlay<idas3::GateState>(m,kRecorder+20));else idas3::start_segment(tape);return 0u;}))return 1;
        // Recording on a short tape.
        const int per_segment=t.integer(1,6),count=kind==2?t.integer(1,4):t.integer(1,2),frames=t.chance(50)?per_segment*count:t.integer(2,kMostFrames);tape.segments=segments;tape.cars_that_fit=t.chance(80)?frames*2:t.integer(1,2*kMostFrames);
        cursor.segment_length=per_segment;cursor.frames=frames;cursor.segments=count;cursor.segment_table=kSegments;cursor.highest_segment=t.integer(0,1);m.w32(kStorage+8,u32(tape.cars_that_fit));
        if(kind==1)for(u32 g=0;g<2;++g)if(g*8+12<20)m.w32(kRecorder+12+8*g,as_bits(t.real(0,1)));if(kind==2)m.w32(kRecorder+12,0);
        const auto& cars=overlay<idas3::CarSnapshot[2]>(m,kCars);
        for(int n=0;n<30;++n){
            for(u32 o=0;o<336;o+=4)m.w32(kCars+o,t.rng());const float progress=t.real(0,1);const int lap=t.integer(0,1);
            if(kind==1&&cursor.segment>0)break;             // only the first gate is ever set
            const u32 at=kind==0?0x0c0e0c60:kind==1?0x0c0e1200:0x0c0e17c0;
            if(!t.compare(kind==0?"last minute":kind==1?"from a point":"shots",i,[&]{auto& c=t.cpu;c.r[4]=kRecorder;c.r[5]=kCars;c.r[6]=as_bits(progress);c.r[7]=u32(lap);c.call(at,kStack);return 0u;},[&]{
                if(kind==0)idas3::record_last_minute(tape,cars);else if(kind==1)idas3::record_after_gate(tape,&overlay<idas3::RecordingGate>(m,kRecorder+12),overlay<idas3::GateState>(m,kRecorder+20),cars,progress,lap);
                else idas3::record_shots(tape,overlay<idas3::ShotState>(m,kRecorder+12),cars);return 0u;}))return 1;
            if(t.chance(5)&&!t.compare("stop",i,[&]{t.cpu.r[4]=kRecorder;t.cpu.call(0x0c0e0780,kStack);return 0u;},[&]{idas3::end_segment(tape);return 0u;}))return 1;
        }
        // Playing back.
        const int fit=t.integer(4,200),pieces=t.integer(1,4);for(int k=0;k<pieces;++k)segments[k]={0,0,t.integer(0,fit-1),t.integer(0,fit-1),{0,0}};
        if(!t.compare("load",i,[&]{auto& c=t.cpu;c.r[4]=kPlayer;c.r[5]=kFrames;c.r[6]=u32(fit);c.r[7]=kSegments;m.w32(kStack-4,u32(pieces));c.call(0x0c157520,kStack-4);return 0u;},[&]{idas3::load(show.player,kFrames,fit,kSegments,segments,pieces);return 0u;}))return 1;
        for(u32 o=0;o<1200;o+=4)m.w32(kScene+o,t.rng());m.w32(kScene+1056,kPlayer);m.w32(kScene+1160,0);m.w32(kScene+1060+12,kTables);m.w32(kTables+40,0);m.w32(kTables+44,kCode);
        m.w32(kScene+228,kObjects);m.w32(kObjects+24,kObjects+0x100);m.w32(kObjects+0x100,kTables+0x80);for(u32 s:{16u,24u})m.w32(kTables+0x80+s,0);m.w32(kTables+0x80+20,kLocate);m.w32(kTables+0x80+28,kMeasure);
        m.w32(kScene+636+8,kObjects);m.w32(kScene+672,kObjects+0x1000);m.w32(kScene+676,t.chance(50)?0:kObjects+0x2000);
        for(int n=0;n<30;++n){
            if(t.chance(5))show.player.frame=t.integer(0,fit-1);show.music=t.chance(50);m.w32(kObjects+0x304,show.music?1:u32(t.pick({0,2})));show.length=t.real(1000,9000);show.distance=t.real(-0.1f,1.1f)*show.length;
            if(!t.compare("replay",i,[&]{t.cpu.r[4]=kScene;t.cpu.call(0x0c0e8f60,kStack);return 0u;},[&]{idas3::update_replay(show);return 0u;})||!calls.same("replay",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    std::printf("finished %llu times, music faded %llu times\n",(unsigned long long)calls.seen[kCode],(unsigned long long)calls.seen[0x0c141dc0]);
    char summary[120];std::snprintf(summary,sizeof summary,"%llu tapes recorded and played, 30 updates each",(unsigned long long)cases);t.report(0x0c0df000,0x0c0e9200,summary,start);
}
