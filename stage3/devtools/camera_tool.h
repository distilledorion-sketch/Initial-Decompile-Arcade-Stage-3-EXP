// "Camera Setting" of the developer menu: the tool that made the cameras beside the road (iCamApl.. in the original). See README.md for how one works with it.
//
// It loads a course and two cars and has three modes, which 1P START changes in turn: a camera flown by hand, the editor of the shots, and a recorder in which one
// person drives both cars, one after the other.
#pragma once
#include "../camera/replay.h"
#include "camera_shots.h"
#include "value_page.h"

namespace idas3 {

// ---- The page before it: COURSE 0 to 17, DIRECT 0 or 1, EXIT ------------------------------------------------------------------------------------------
struct CameraToolStart {
    virtual void play_music()=0;                            // piece 11 of the race
    virtual void page()=0;                                  // input and drawing
    virtual int chosen_row()=0;                             // its number: EXIT is 0
    virtual int command()=0;
    virtual int number(int row)=0;
    virtual void open(int course,int direction)=0;          // 0C0B8540
    virtual void update_tool()=0;                           // 0C0B8300
protected:
    ~CameraToolStart()=default;
};
void update_camera_setting(std::int32_t& phase,const Desk& d,CameraToolStart& h);           // 0C0B4280

// Modes, in this order: the hand camera, the editor, the recorder. 0C0B84C0
constexpr int kToolModes=3;
inline int next_mode(int mode){return mode+1>=kToolModes?0:mode+1;}         // end of 0C0B8300

// ---- iCamAplModeCtrCam: the camera flown by hand -------------------------------------------------------------------------------------------------------
// It hangs at a point of the course line. While SHOT3 is held it runs on along the points, with SHOT4 back; the camera itself (iLCControl2, ../camera/by_hand.h) turns and
// moves with the joysticks. "ADD" in the editor puts a fixed camera where this one stands.
int step_course_point(int point,int points,const Desk& d);                  // 0C0B4BC0

// ---- iCamAplModeCarVTR: the recorder ------------------------------------------------------------------------------------------------------------------
enum class RunPhase : std::int32_t {Ready,FirstRun,ReadyAgain,SecondRun,Cutting};           // SHOT3 leads from each to the next
struct CarRecorder {std::int32_t phase;CarSnapshot shown[2];};              // from 76 bytes into the object. shown: what the two cars look like when the tape drives them
struct RecorderHelp {
    virtual void follow_course()=0;                         // tells the course where car 0 is
    virtual void new_tape()=0;                              // kLastMinute (replay.h): only the last 60 seconds are kept
    virtual void start_tape()=0;                            // 0C0E06E0
    virtual void stop_tape()=0;                             // 0C0E0780
    virtual void write_down(const CarSnapshot (&cars)[2])=0;                // 0C0E0C60
    virtual CarSnapshot looks(int car)=0;                   // as drawn now
    virtual void keep_first_run()=0;                        // copies the tape
    virtual void restore_first_run()=0;
    virtual void load_tape()=0;                             // 0C157520
    virtual void read_tape(CarSnapshot& into,int car)=0;    // 0C157580
    virtual void next_frame()=0;                            // 0C157640
    virtual void take_wheel_at(const CarSnapshot& place)=0; // 0C1595C0  the car that is driven goes there
    virtual void shows_tape(int car,bool tape)=0;           // drawn from `shown`, or from the driving again
    virtual void set_page(const ReplaySegment& all)=0;      // the rows SAVE and PLAY: first and last frame, up to the length of the tape
    virtual void page()=0;
    virtual int command()=0;
    virtual void frames_on_page(int row,std::int32_t& first,std::int32_t& last)=0;
    virtual void offer_for_saving(int frames)=0;
    virtual void publish(const CarSnapshot (&cars)[2])=0;   // 0C8FF388, 0C8FF430: what the rest of the game reads
protected:
    ~RecorderHelp()=default;
};
enum RecorderCommand {kSaveFrames=11,kPlayFrames=12,kBackToDriving=13};     // SAVE, PLAY, EXIT
void update_recorder(CarRecorder& r,ReplaySegment& tape,const Desk& d,RecorderHelp& h);     // 0C0B5C60

constexpr std::uint32_t kFixedKind=1;                                        // FIXED

// ---- iCamAplModeParam: one shot as a page of numbers, and the list ------------------------------------------------------------------------------------
enum EditorRow {kFileRow,kAddRow,kDeleteRow,kCopyRow,kCameraRow,kAreaRow,kRunRow,kLengthRow,kLineRow,kFirstNumberRow};
enum EditorCommand {kFileCommand=2,kAddCommand,kDeleteCommand,kCopyCommand,kSelectCommand,kAreaCommand,kRunCommand,kLengthCommand};
struct Editor {                         // from 64 bytes into the object
    std::uint32_t fields;               // the rows that are on the page, see fields_of
    std::uint32_t kind,shot;            //  68  shot: its memory, in the form of the file
    std::uint32_t hidden;               //  76  the page is not drawn
    std::uint32_t cars[2];
};
struct EditorHelp {
    virtual void input()=0;                                 // 0C14E920
    virtual void draw()=0;                                  // 0C14EC80
    virtual int chosen_row()=0;                             // its number
    virtual int command()=0;
    virtual void numbers(int row,std::int32_t (&out)[2])=0;
    virtual void set_highest(int row,int highest)=0;        // from 0 on
    virtual int cameras()=0;
    virtual int current()=0;
    virtual void load_file()=0;                             // 0C0B4740  from the memory at 0C2FB008
    virtual void save_file()=0;                             // 0C0B46E0  into it, 64 KB at most: "camera buffer overflow!"
    virtual void add_fixed(int behind)=0;                   // where the hand camera stands
    virtual void remove(int place)=0;
    virtual void copy(int from,int behind)=0;
    virtual void select(int place)=0;
    virtual const std::uint32_t* current_shot()=0;          // of the camera that is on
    virtual void recreate(std::uint32_t kind)=0;            // 0C0BC080  puts a camera of this kind in its place
    virtual void show_rows(std::uint32_t kind)=0;           // 0C0BC0C0  takes the old rows off the page, puts on those of the kind
    virtual void set_up(const std::uint32_t* shot)=0;       // and cut to it at once
protected:
    ~EditorHelp()=default;
};
void update_editor(Editor& e,ShotPage& page,std::uint32_t* shot,const Desk& d,EditorHelp& h);               // 0C0BC140

// ---- iCAMPRelay: the editor with the course: which stretch belongs to which camera ----------------------------------------------------------------------
struct StretchEditor {                  // from 100 bytes into the object
    float tape_begins,tape_ends;        // progress along the course. Written, but nothing we found reads them
    std::uint8_t plays_tape,unknown_109[3];
    std::uint32_t player,course;
    CarSnapshot shown[2];               // 120
    std::uint32_t unknown_456[2];
    std::int32_t first_frame,last_frame;                                    // 464
    std::uint32_t frames,segments;
    std::uint8_t running,unknown_481[3];                                    // 480
};
static_assert(sizeof(StretchEditor)==384);
struct StretchHelp {
    virtual void update_editor()=0;
    virtual int command()=0;
    virtual float progress_of_car()=0;
    virtual float progress_of(const Vec3& place)=0;
    virtual void set_progress(float progress)=0;            // 0C0AC320
    virtual void follow(bool on)=0;                         // the cameras change by themselves, see choose_by_progress
    virtual void hide_page(bool on)=0;
    virtual void set_run_row(int on)=0;
    virtual int run_row()=0;
    virtual void area_row(Stretch& s,bool to_page)=0;       // the row shows the beginning first
    virtual void length_row(std::int32_t& first,std::int32_t& last)=0;
    virtual int current()=0;
    virtual Stretch& stretch(int place)=0;                  // 0C0AC380
    virtual void close_gaps()=0;                            // 0C0AC3C0
    virtual void load_tape()=0;
    virtual void seek(int frame)=0;                         // 0C157560
    virtual void read_tape(CarSnapshot& into,int car)=0;
    virtual void next_frame()=0;
    virtual int frame()=0;
    virtual void cars_show_tape(bool on)=0;
protected:
    ~StretchHelp()=default;
};
void update_stretch_editor(StretchEditor& e,const Desk& d,StretchHelp& h);  // 0C0BDBC0
}   // namespace idas3
