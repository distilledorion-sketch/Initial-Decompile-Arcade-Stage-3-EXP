// A race from the loading screen to the end: five phases, one after the other.
#pragma once
#include "finish.h"
#include "lights.h"
#include "rules.h"
#include <cstddef>

namespace idas3 {

enum class Phase : std::int32_t {Standby=0,Countdown=1,Race=2,Finish=3,FadeOut=4};

// What the phases ask of the rest of the game.
struct RaceStage {
    virtual void draw_shared_view()=0;
    virtual void draw_mirror()=0;                           // ABackView: only in the driver's view, and only if there is somebody to see in it
    virtual void draw_player_view()=0;
    virtual void publish_cars()=0;                          // 0C067000  pass both cars' positions on to the renderer
    virtual void rules()=0;                                 // rules.h, then finish line animation
    virtual void view_and_line_buttons()=0;                 // 0C0683C0
    virtual bool challenger_waiting()=0;                    // someone paid on the linked cabinet
    virtual void meet_challenger()=0;
    virtual void lights(bool on)=0;                         // 0C035120, 0C035200
    virtual void race_not_under_way()=0;                    // sets this cabinet's switch 1 (kMayBeChallenged, versus/versus.h; 0C16D440), which the countdown clears
    virtual void rain_sound()=0;
    virtual void aura_sound()=0;
    virtual void next_start_camera()=0;                     // next_camera() in camera/director.h
    virtual void draw_start_scene()=0;
    virtual void play_music(int track)=0;
    virtual void keep_result()=0;                           // finish.h
    // Sega's mistake: in a time attack there is no rival, and this reads his position all the same, from address 9A8, where the console has its start-up chip. The place found for him is nonsense; the
    // game does not stop. A port has to leave the rival out here, or it crashes at the goal of every time attack.
    virtual void find_both_places()=0;
    virtual void stop_voice()=0;
    virtual void leave_race()=0;                            // 0C061A80
    virtual void phase_done()=0;
protected:
    ~RaceStage()=default;
};

inline bool has_rival(const RaceProgress& race){return static_cast<std::uint32_t>(race.mode-2)>1;}

struct PhaseObject {std::uint8_t unknown_0[16];Phase phase;std::uint8_t unknown_20[8],done,unknown_29[3];};
// Everything that happens in one update of a race, in this order. 0C05FDC0
struct RaceLoop {
    virtual void follow_course()=0;                         // the course camera and guide follow the player's car
    virtual void animations()=0;                            // 0C061660  countdown numbers, GOAL and so on
    virtual void display()=0;                               // 0C0654E0  display.h
    virtual void phase()=0;                                 // the current phase, below
    virtual PhaseObject& current()=0;                       // asked after the step: at GO the countdown has given way to the race in the meantime
    virtual void enter(Phase next)=0;
    virtual void race_over()=0;                             // tells the owner: outcome, times and the gap at the end
    virtual void move_cars()=0;                             // 0C062DE0 driving, contact and the rival (see race/); 0C063CE0 the 3D cars
    virtual void smoke_and_sparks()=0;                      // 0C066840
    virtual void textures()=0;                              // 0C069020
    virtual void network()=0;                               // 0C069E40
    virtual void note_driving()=0;                          // 0C190D00  time attack only: samples for the advice afterwards. There is no ghost car
protected:
    ~RaceLoop()=default;
};
void update_race(RaceProgress& race,std::uint8_t buttons_held,RaceLoop& loop);

struct Standby {RaceProgress& race;std::int32_t& updates;std::int32_t &hold_accelerator;std::uint8_t held;int own_level,other_level;std::uint32_t& flags;RaceStage& stage;};
constexpr int kStandbyUpdates=240;
void update_standby(Standby& s);                            // 0C05B760; for two cabinets, which wait for each other, see versus/linked_race.h
void standby_sounds(Standby& s);                            // its two halves
void standby_pictures(Standby& s,int updates,bool done);

void update_countdown_phase(const RaceProgress& race,bool outside_view,std::int32_t& music_delay,int music,RaceStage& stage);   // 0C05BE00

struct Driven {RaceProgress& race;bool outside_view,lights_on;std::uint8_t held,pressed;std::int32_t& rival_layers;std::uint8_t& race_ending;std::uint32_t& player_flags;RaceStage& stage;};
void update_race_phase(Driven& d);                          // 0C05C040

// ---- Finish -----------------------------------------------------------------------------------------------------------
// The name is six letters: four in `name`, two in the low half of `car`, whose top six bits are the car.
struct TimeRecord {std::int32_t time,name;std::uint32_t car;std::uint32_t flags;std::uint32_t car_model()const{return car>>26;}};
struct CourseRecords {                                      // kept by the cabinet; 740 bytes
    TimeRecord best[10],by_car[35];
    std::int32_t best_section[4],car_look;                  // three sections are used. car_look: how the record holder's car is painted and fitted
};
static_assert(sizeof(CourseRecords)==740);
struct AttackRecord {TimeRecord total;std::int32_t after_course[4];};
struct AttackRecords {AttackRecord best[10],by_car[35];std::int32_t best_section[16],unknown_1504;};
static_assert(sizeof(AttackRecords)==1508);

enum Notice : std::uint32_t {kCourseRecord=0x10000000,kCarRecord=0x20000000,kPersonalBest=0x40000000};
struct FinishPhase {                                        // part of the finish screen object, from +4C
    std::int32_t updates;               // 4C
    std::uint32_t race,network;         // 50
    std::uint8_t result_kept,has_notices,unknown_5a[2];     // 58
    std::int32_t notices;               // 5C
    std::uint32_t notice[3];            // 60
};
struct FinishStage {
    FinishPhase& phase;
    RaceProgress& race;
    int goal_time;                      // this course
    int attack_time;                    // 0C4008E8  the courses before it, in an all-course attack
    int car_model;
    bool has_card,outside_view,start_pressed;
    const std::int32_t* personal_best;  // 0C31CA4C  on the card; see personal_best_slot()
    const CourseRecords& records;       // for this course, direction and weather
    const AttackRecords& attack_records;
    const CarSnapshot& player_shown;
    int goal_sign_updates,longest;      // 0C2F4BCC = 120, 0C2F4BD0 = 600
    RaceStage& stage;
};
inline int personal_best_slot(int course,int direction,int wet){return course*2+direction+wet*18;}
void update_finish(FinishStage& f);                         // 0C05C4A0; two cabinets compare results first, see versus/linked_race.h
void draw_views(const RaceProgress& race,bool outside_view,RaceStage& stage);

struct AttackTotals {std::int32_t &time_left,&time,&behind_record,&unknown;};            // 0C2F4BD4, 0C4008E8, 0C4008B8, 0C4008A8
void carry_over(RaceProgress& race,int time_limit,int goal_time,const AttackRecords& records,AttackTotals& totals);      // 0C05CC60

bool skip_fade(const RaceProgress& race);
bool update_fade(const RaceProgress& race,std::int32_t& updates);   // 0C05D180; true when done

// The object of the standby as it lies in memory.
struct StandbyInMemory {                // ARaceStandby, 448 bytes
    std::uint32_t unknown_0[19];
    float view[16];                     //  76  the camera's matrix, copied here every update
    std::uint32_t unknown_140[44];
    std::int32_t updates;               // 316  Standby::updates
    std::int32_t link_count;            // 320  two cabinets, in the standby: starts when all cabinets share the tag "RSTB", then one more every update; the countdown goes on above 9
    std::uint32_t unknown_324[24];
    std::uint32_t race;                 // 420  ARace
    std::uint32_t unknown_424[6];
};
static_assert(sizeof(StandbyInMemory)==448&&offsetof(StandbyInMemory,updates)==316&&offsetof(StandbyInMemory,race)==420);
}   // namespace idas3
