#include "replay.h"
#include <algorithm>

namespace idas3 {

// ---- Recording ----------------------------------------------------------------------------------------------------------------------

namespace {
enum class Step {Goes,SegmentFull,TapeFull};
Step advance(RecordingCursor& c){                           // 0C0DFBE0
    ++c.frame_in_segment;++c.frame;
    return c.frame_in_segment>=c.segment_length?Step::SegmentFull:c.frame>=c.frames?Step::TapeFull:Step::Goes;
}
bool in_last_segment(const RecordingCursor& c){return c.segment+1>=c.segments;}
void next_segment(RecordingCursor& c){                      // 0C0DFC60
    c.frame_in_segment=0;++c.segment;
    if(c.segment>c.highest_segment)++c.highest_segment;
}
void rewind(RecordingCursor& c){c.frame=c.frame_in_segment=c.segment=0;}    // 0C0DFC20
}   // namespace

void write_down(const Tape& t,const CarSnapshot (&cars)[2]){
    for(int i=0;i<2;++i)if(t.cursor.frame*2+i<t.cars_that_fit&&t.frames)t.frames[t.cursor.frame].cars[i]=cars[i];
}
void rewind_all(const Tape& t,const TapeKind& kind){
    rewind(t.cursor);t.cursor.highest_segment=0;
    t.cursor.segment_length=kind.segment_length;t.cursor.frames=kind.frames;t.cursor.segments=kind.segments;
}
void start_segment(const Tape& t){ReplaySegment& s=t.segments[t.cursor.segment];s.recorded_first=s.first=t.cursor.frame;}
void end_segment(const Tape& t){
    ReplaySegment& s=t.segments[t.cursor.segment];
    const int last=t.cursor.frame-1;
    s.recorded_last=s.last=last<0?t.cursor.frames-1:last;
}

void record_last_minute(const Tape& t,const CarSnapshot (&cars)[2]){
    RecordingCursor& c=t.cursor;
    write_down(t,cars);
    const Step step=advance(c);
    if(step==Step::SegmentFull&&in_last_segment(c)){next_segment(c);rewind(c);}
    else if(step==Step::TapeFull)rewind(c);
    // Once the tape has been full, the oldest frame is always the one that will be written over next.
    if(c.highest_segment>=c.segments)start_segment(t);
}

void start_gate(RecordingGate& gate,GateState& state){gate={0.43f,0};state=GateState::Waiting;}
void record_after_gate(const Tape& t,const RecordingGate* gates,GateState& state,const CarSnapshot (&cars)[2],float progress,int lap){
    RecordingCursor& c=t.cursor;
    if(state==GateState::NextSegment){end_segment(t);next_segment(c);state=GateState::Waiting;}
    if(state==GateState::Waiting){
        const RecordingGate& gate=gates[c.segment];
        if(lap==gate.lap&&progress>gate.progress){start_segment(t);state=GateState::Recording;}
    }
    if(state!=GateState::Recording)return;
    write_down(t,cars);
    const Step step=advance(c);
    if(step==Step::SegmentFull)state=in_last_segment(c)?GateState::Finished:GateState::NextSegment;
    else if(step==Step::TapeFull){state=GateState::Finished;end_segment(t);}
}

void record_shots(const Tape& t,ShotState& state,const CarSnapshot (&cars)[2]){
    RecordingCursor& c=t.cursor;
    if(state==ShotState::Next){end_segment(t);next_segment(c);}
    if(state==ShotState::First||state==ShotState::Next){start_segment(t);state=ShotState::Recording;}
    write_down(t,cars);                                     // also when it has finished: the last shot runs on to the end of the tape
    const Step step=advance(c);
    if(step==Step::SegmentFull)state=in_last_segment(c)?ShotState::Finished:ShotState::Next;
    else if(step==Step::TapeFull)rewind(c);
}

// ---- Playing back -------------------------------------------------------------------------------------------------------------------

void load(ReplayPlayer& p,std::uint32_t frames,int frames_that_fit,std::uint32_t segment_table,const ReplaySegment* segments,int count){
    p.segment_table=segment_table;p.frames=frames;p.frames_that_fit=frames_that_fit;
    p.segment=0;p.segments=count;p.frame=segments[0].first;p.unknown_28=0;
}
Played next_frame(ReplayPlayer& p,const ReplaySegment* segments){
    Played played=Played::SameSegment;
    if(p.frame==segments[p.segment].last){
        played=Played::NextSegment;
        if(++p.segment>=p.segments){p.segment=0;played=Played::StartedAgain;}
        p.frame=segments[p.segment].first;
    }else ++p.frame;
    if(p.frame>=p.frames_that_fit)p.frame=0;
    return played;
}
int frames_left(const ReplayPlayer& p,const ReplaySegment* segments){
    if(p.segment!=p.segments-1)return kNotTheLastSegment;
    const int last=segments[p.segment].last,left=last-p.frame;
    return last<p.frame?left+p.frames_that_fit:left;
}

void update_replay(ReplayShow& s){
    constexpr int kFade=90;                                 // updates: the last second and a half
    constexpr float kBlack=255;
    const Played played=next_frame(s.player,s.segments);
    const int left=frames_left(s.player,s.segments);
    if(played!=Played::SameSegment){s.darkness=kBlack;s.finish();}
    if(left==kFade&&s.music_is_on())s.fade_out_music();
    if(left<kFade)s.darkness=std::min(s.darkness+kBlack/kFade,kBlack);
    s.draw_black(static_cast<std::uint32_t>(s.darkness));

    const float progress=s.distance_driven()/s.course_length();
    s.set_progress(progress<0?0:progress>1?1:progress);
    s.draw();
}
}   // namespace idas3
