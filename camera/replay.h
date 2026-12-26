// What a replay is made of: 60 times a second the game writes down the two cars as drawn. No inputs, no physics: a replay cannot go
// differently, and it can be watched from any camera.
#pragma once
#include "../driving/car_snapshot.h"

namespace idas3 {

// In a recording, bits 17 and up of CarSnapshot::flags hold the course segment the car is in.
struct ReplayFrame {CarSnapshot cars[2];};                                  // 336 bytes. One minute is 1.2 megabytes

// The part of the frames that belongs together. Frame numbers wrap round at the end of the memory, so `last` can be below `first`.
struct ReplaySegment {std::int32_t recorded_first,recorded_last,first,last,unknown_16[2];};  // 24 bytes. Only the second pair is played

struct RecordingCursor {                // 36 bytes
    std::uint32_t methods;
    std::int32_t frame;                 //  4
    std::int32_t frame_in_segment;      //  8
    std::int32_t segment;               // 12
    std::int32_t highest_segment;       // 16
    std::int32_t segment_length,frames,segments;                            // 20  the limits, see the three kinds below
    std::uint32_t segment_table;        // 32
};
static_assert(sizeof(RecordingCursor)==36);
struct TapeKind {int segment_length,frames,segments;};

struct Tape {RecordingCursor& cursor;ReplaySegment* segments;ReplayFrame* frames;std::int32_t cars_that_fit;};
void write_down(const Tape& t,const CarSnapshot (&cars)[2]);                // 0C0E0720
void rewind_all(const Tape& t,const TapeKind& kind);                        // 0C0DFDE0, 0C0DFFE0, 0C0E01E0
void start_segment(const Tape& t);      // 0C0DFB20, 0C0DFB40
void end_segment(const Tape& t);        // 0C0E0780

// Always keeps the last 60 seconds. Every race runs this one, and the attract mode plays it: that is the replay of the last race.
constexpr TapeKind kLastMinute{3600,3600,1};
void record_last_minute(const Tape& t,const CarSnapshot (&cars)[2]);         // 0C0E0C60

// Starts when the player passes a point of the course and stops after 83 seconds, when it is full. Every race runs this one too. The ending
// plays it: the film behind it is the race you have just won.
constexpr TapeKind kFromAPoint{5000,5000,1};
enum class GateState : std::int32_t {Waiting=0,Recording=2,NextSegment=3,Finished=4};
struct RecordingGate {float progress;std::int32_t lap;};                    // progress: the player's point on the course divided by the course's last point, 0 to 1 (0C067000)
void start_gate(RecordingGate& gate,GateState& state);                      // 0C0E11C0  43 percent of the first lap
void record_after_gate(const Tape& t,const RecordingGate* gates,GateState& state,const CarSnapshot (&cars)[2],float progress,int lap);  // 0C0E1200

// Twelve shots of 7.5 seconds, one after the other. Left over: nothing calls or points at the routine that makes this recorder (iRecMgrAdv, 0C0E1340).
constexpr TapeKind kShots{450,5400,12};
enum class ShotState : std::int32_t {First=0,Next=1,Recording=2,Finished=3};
void record_shots(const Tape& t,ShotState& state,const CarSnapshot (&cars)[2]);             // 0C0E17C0

// ---- Playing back -------------------------------------------------------------------------------------------------------------------

struct ReplayPlayer {                   // 32 bytes
    std::uint32_t methods,segment_table,frames;
    std::int32_t segment,segments,frame,frames_that_fit,unknown_28;
};
static_assert(sizeof(ReplayPlayer)==32);
enum class Played : std::int32_t {SameSegment=0,NextSegment=1,StartedAgain=2};
void load(ReplayPlayer& p,std::uint32_t frames,int frames_that_fit,std::uint32_t segment_table,const ReplaySegment* segments,int count);   // 0C157520
Played next_frame(ReplayPlayer& p,const ReplaySegment* segments);           // 0C157640
constexpr int kNotTheLastSegment=9999;
int frames_left(const ReplayPlayer& p,const ReplaySegment* segments);       // second half of 0C1576A0

// The attract mode's replay of the last race. 0C0E8F60
struct ReplayShow {
    ReplayPlayer& player;const ReplaySegment* segments;
    float& darkness;                    // 0 to 255
    virtual void finish()=0;            // go on with the next part of the attract mode
    virtual bool music_is_on()=0;
    virtual void fade_out_music()=0;
    virtual void draw_black(std::uint32_t opacity)=0;
    virtual float distance_driven()=0;  // of the first car, along the course
    virtual float course_length()=0;
    virtual void set_progress(float progress)=0;                            // the cameras beside the course go by this, see director.h
    virtual void draw()=0;
protected:
    ~ReplayShow()=default;
    ReplayShow(ReplayPlayer& p,const ReplaySegment* s,float& d):player(p),segments(s),darkness(d){}
};
void update_replay(ReplayShow& s);
}   // namespace idas3
