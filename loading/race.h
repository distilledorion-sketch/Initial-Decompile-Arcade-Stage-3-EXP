// From the loading picture to 3-2-1: how a race is put together. README.md tells the whole story.
#pragma once
#include "../cards/player_data.h"
#include "../effects/reflection.h"
#include "../sound/engine_sound.h"
#include "../rules/race_flow.h"
#include "../sequence/lists.h"
#include <cstddef>
#include "../versus/link.h"

namespace idas3 {

// ---- The order of the work. 0C061B00 --------------------------------------------------------------------------------------------------
// Everything happens within one update of the game, while the loading picture stands still. The texts in quotes are the original's own; they went
// to the developers' screen after each step.

struct RaceBuilder {
    virtual void quiet()=0;                                 // 0C142100  no tyre squeal
    virtual void course()=0;                                // 0C062480  "[course loaded : DIR %d ]", see course.h
    virtual void cars_on_grid()=0;                          // 0C0625E0  place_on_grid() below
    virtual void cars()=0;                                  // 0C063CA0  own_look(), rival_look()
    virtual void lamplight()=0;                             // 0C063D20  the light that the cars' lamps throw on each other: only at night. "[car loaded]"
    virtual void views()=0;                                 // 0C063F80  "[camera set]"
    virtual void scenery_effects()=0;                       // 0C068C80  headlights, auras, reflections. "[ando-fx set]"
    virtual void display()=0;                               // 0C064820  "[2D set]"
    virtual void tyre_effects()=0;                          // 0C0661A0  "[tire effect set]"
    virtual void recordings()=0;                            // 0C066880  start_recordings()
    virtual void rules()=0;                                 // 0C0671A0  start_race() in rules/setup.h. "[race set]"
    virtual void events()=0;                                // 0C061520  "[event set]"
    // The picture shown during the standby. On two cabinets it has the other player's name, races and wins; record_title: the course's best time.
    virtual void versus_title(const CabinetState& other,bool host)=0;       // 0C14C4C0
    virtual void record_title()=0;                          // 0C14D760
    virtual void rival_title()=0;                           // 0C14B880
    virtual void move_cars()=0;                             // 0C062DE0
    virtual void show_cars()=0;                             // 0C063CE0
    virtual void forget_buttons()=0;                        // 0C159F40
    virtual void race_controls()=0;                         // 0C057700(2)
protected:
    ~RaceBuilder()=default;
};
constexpr int kSettlingUpdates=60;
struct RaceStartFlags {std::int32_t &boost_off,&unknown_c8ff36c;};          // 0C4004D8: two linked cabinets set it again when the race starts
void build_race(RaceBuilder& b,RaceProgress& race,RaceSetup& setup,const RaceStartFlags& flags,const CabinetState* other,bool host);

// ---- Where each car starts. 0C0625E0 --------------------------------------------------------------------------------------------------

struct GridTables {                     // by course, direction and place
    const Vec3 (*place)[2][2];          // 0C29EA34
    const Vec3 (*road)[2][2];           // 0C29EBE4  which way the road goes there
};
struct Grid {Vec3 own,other;float facing;};                 // radians; the other car's is the same
int own_grid_place(int mode,bool host,int host_cabinet,int guest_cabinet);
Grid place_on_grid(const GridTables& t,const RaceProgress& race,bool host,int host_cabinet,int guest_cabinet);

// The opponent's driving lines, from the files PATH_xx + i_0.bin, i_1.bin (one way) and o_0.bin, o_1.bin (the other way). Number 1 is for one man:
// the driver of the Evolution V, rival 26. Everybody else follows number 0.
struct LineFiles {std::uint32_t unknown_0[2],there[2],back[2];std::int32_t backwards;};
inline std::uint32_t line_file(const LineFiles& f,int number){return (f.backwards?f.back:f.there)[number];}

// What the driving code is told about the opponent. 0C159720
enum WhoElse : std::int32_t {kNoOpponent=-1,kOtherCabinet=-2};              // otherwise the model of his car
inline int opponent_for(int mode,int rival_car){return mode==kVersusComputer?rival_car:mode==kVersusCabinet?kOtherCabinet:kNoOpponent;}

// ---- What the cars look like ----------------------------------------------------------------------------------------------------------

struct CarLook {                        // 12 bytes, as in the table of the opponents' cars (0C2F4758) and in a recording
    std::uint8_t front_spoiler,mirrors,sticker,bonnet,side_skirts,rear_bumper,rear_wing,muffler,wheels,colour,extra_1,extra_2;
};
static_assert(sizeof(CarLook)==12);
CarLook own_look(const Parts& parts,int colour);
CarLook linked_look(const CabinetState& other);
CarLook story_look(const CarLook* rivals,int rival,int wet);                // 0C0634E0 and 0C066880 agree on this

struct NumberPlate {std::uint8_t digit[5];};
NumberPlate number_plate(const std::int32_t* name,int letters);             // 0C057280, for a player. An opponent has his own (0C2F48CC)

struct DressedCar {                     // part of the car object
    std::int32_t lighting;              // 6A8  course * 2 + night: which set of light and paint
    std::int32_t start_segment;         // 9DC
    std::int32_t direction;             // AE0
    std::int32_t gloss;                 //  E0  the body is drawn a second time, with the reflections. Not in the rain
};
DressedCar dress_car(const RaceProgress& race,const std::int32_t* start_segments);

// The four cars of an old demo that nothing creates (ADemo, attract/SHOW.md). 0C0448A0
constexpr int kOldDemoRivals[4]={Takumi1,Ryosuke1,Keisuke1,Sudo1};          // 0C23EFC0

// ---- What a recording has to know besides the cars' movements. 0C066880 ----------------------------------------------------------------

struct RecordingTitle {                 // 152 bytes, one for each of the two recordings (0C63D37C, 0C764968)
    std::int32_t course,course_model,night,wet,direction,game_mode,driver[2];     // driver: a rival from the story, whose car is known; -1 = look below
    std::int32_t unknown_32[4],cars,car[2],unknown_60[4];   // 48  how many cars, and which
    CarLook look[2];                    // 76  only used for a driver -1
    std::int32_t unknown_100[12];
    std::uint32_t flags;                // 148  1 = valid (?)
};
static_assert(sizeof(RecordingTitle)==152&&offsetof(RecordingTitle,cars)==48&&offsetof(RecordingTitle,look)==76&&offsetof(RecordingTitle,flags)==148);
// Leaves alone what the original leaves alone: bytes from the stack.
void write_title(RecordingTitle& t,const RaceSetup& setup,const PlayerData& player,const CarLook* rivals,const CabinetState* other);

// ---- Reflections and the engine -------------------------------------------------------------------------------------------------------

// The strips shown at the start line; without this the first metres would show walls sliding in. 0C069060
void set_first_strips(ReflectionPicture& p,const std::int8_t (*walls)[kWalls],int start_segment,int course_points,bool backwards);

// The engine. The 35 cars share 12 files: cars with the same family of engine sound the same. The AE86 with a racing engine has its own, and one more file has
// the turbo. 0C142580, 0C0C3E20
struct EngineSample {std::int32_t number,echo,unknown_8[7];};               // 36 bytes
struct EngineChannels {const EngineSample* samples;int count;};             // 24 bytes in the original, 0C2FB3D4 by car model: the engine, then what follows
struct SoundChip {
    virtual bool on_disc(const char* path)=0;               // 0C04C860
    virtual void load(int bank,const char* path)=0;         // 0C04E480, 0C1CF660. The game stops until the file is there
    virtual void channel(int channel,int code,int value)=0; // 0C1ED6A0  a5: sample, 20a5: loudness, 30a5: 127 once at the start (?), 40a5: echo, only used in tunnels, a6: pitch
    virtual void effect(int channel,int code,int value)=0;  // 0C1ED840  a4: effect number, 10a4 and 20a4: its strength (?)
    virtual void wait()=0;                                  // 0C1DB8C0
protected:
    ~SoundChip()=default;
};
constexpr int kTurboChannel=3,kTurboSample=0xc00;
// `file` is the name in the first row. first_channel gets the number of each row's first channel. Everything starts silent.
void load_engine(SoundChip& chip,const char* file,const EngineChannels* rows,int row_count,int engine_bank,int turbo_bank,std::int32_t* first_channel);

// ---- The first moment of each phase ---------------------------------------------------------------------------------------------------

struct PhaseStart {
    virtual void meet(std::uint32_t step)=0;                // 0C05A600  two cabinets: this one has reached the place with this name
    virtual void show_signal()=0;                           // 0C05AC20, 0C0616E0  3, 2, 1
    virtual void view(bool with_mirror)=0;                  // 0C064680, 0C0647A0
    virtual void start_sound()=0;                           // 0C1420C0(3, 1): number 3 of the bank with the countdown (4, 5) and the extension (1)
    virtual void tell_mode(int mode)=0;                     // 0C16DB80  what the other cabinet shows about this one
    virtual void not_interruptible()=0;                     // 0C16D500(6): clears mode flag 6 (kRaceShown, versus/versus.h), one of the two that let a challenger break in
    virtual void leave_race()=0;                            // 0C061A80
    virtual void next_phase(int phase)=0;                   // 0C06A520
protected:
    ~PhaseStart()=default;
};
constexpr int kMusicDelay=4;                                // updates between the start of the countdown and the music
struct CountdownStart {std::int32_t& music_delay;std::uint8_t &no_mirror,&unknown_6a8;std::int32_t *own_gloss,*rival_gloss;std::uint32_t flags;};
void enter_countdown(const RaceProgress& race,CountdownStart& c,PhaseStart& out);              // 0C05BBE0
void enter_race(const RaceProgress& race,std::uint32_t& own_flags,std::uint32_t* rival_flags,PhaseStart& out);          // 0C05BEE0  the cars may move
struct FinishStart {FinishPhase& phase;std::uint32_t& own_flags;std::uint8_t& race_ending;bool linked;};
void enter_finish(const RaceProgress& race,FinishStart& f,PhaseStart& out);                    // 0C05C280  the driver has no more say

// ---- The race object as it lies in memory -------------------------------------------------------------------
// Only what a test here uses or a header explains has a name; the rest is in the structs of rules/ and display/ that lie inside it.
struct RaceInMemory {                   // ARace, 1,760 bytes
    PartWithParts part;                 //    0  its parts: standby, effect, the phases
    std::uint32_t unknown_76[240];      //   76  the three views (AView, ABackView, A2DView) and more
    std::uint32_t course;               // 1036  ACourse
    std::uint32_t unknown_1040;
    std::uint32_t cameras;              // 1044  CCamMgr: the list of cameras, see camera/director.h
    std::uint32_t cars[2];              // 1048  ACar: the player's, the opponent's or 0
    std::uint32_t unknown_1056[4];
    std::uint32_t cup_of_water;         // 1072  display/cup_and_glow.h
    std::uint32_t unknown_1076[24];
    std::uint8_t outside_view,unknown_1173[3];              // 1172  VIEW CHANGE switches it; CountdownStart::no_mirror
    std::uint32_t unknown_1176[21];
    std::int32_t leaves_wait,opponent_leaves_wait;          // 1260  0C06A540 lets a car's wheels throw up leaves only while its word is 0 and counts it down otherwise. No routine found sets the first above 0
    std::uint32_t unknown_1268[31];
    RaceProgress progress;              // 1392
    std::uint32_t unknown_end[(368-sizeof(RaceProgress))/4+(sizeof(RaceProgress)==368)];
};
static_assert(offsetof(RaceInMemory,course)==1036&&offsetof(RaceInMemory,outside_view)==1172&&offsetof(RaceInMemory,progress)==1392);
}   // namespace idas3
