// The rules of a race: progress, time limit, checkpoints, goal, wrong way, and who is in front.
#pragma once
#include "course_path.h"
#include "../driving/car_snapshot.h"

namespace idas3 {

// Time is counted in 6,000ths of a second: one update is 100, one second 6,000.
constexpr int kSecond=6000;

struct RaceClock {std::int32_t step,time;};                 // step is -100 for the time limit and +100 for the race time

struct RaceTimes {                                          // 44 bytes; each list holds up to four
    std::int32_t checkpoint[4],checkpoints;
    std::int32_t section[4],sections;
    std::int32_t goal;
};

struct Travelled {std::int32_t segments;float along;std::int32_t unknown_8;};     // since the start, across laps
struct PlaceRecord {Place place;std::int32_t unknown_8;};
struct PositionSample {Vec3 position;std::int32_t unknown_12;};

// Part of the race object, from +570 (hexadecimal, like all offsets here).
struct RaceProgress {
    std::int32_t time_before_extension; // 570
    std::uint8_t extending,unknown_575[3];                  // 574  the time limit display is counting up
    std::int32_t unknown_578[2];        // 578
    std::int32_t sample;                // 580  0 or 1: which entry of each pair below is the newest
    PlaceRecord player_place[2];        // 584
    PlaceRecord rival_place[2];         // 59C
    Travelled player;                   // 5B4
    Travelled rival;                    // 5C0
    PlaceRecord player_now;             // 5CC
    PlaceRecord rival_now;              // 5D8
    PositionSample player_position[2];  // 5E4
    std::int32_t sample_time[2];        // 604
    std::int32_t phases_done;           // 60C
    std::int32_t next_checkpoint;       // 610
    std::int32_t next_extension;        // 614
    std::int32_t next_section;          // 618
    std::int32_t course;                // 61C  course * 3 + variant
    std::int32_t course_direction;      // 620  course * 2 + direction
    std::uint8_t finished,rival_finished,unknown_626[2];    // 624
    std::uint32_t times;                // 628  game address of the RaceTimes
    std::int32_t unknown_62c;           // 62C
    std::int32_t sign;                  // 630  the big sign on the screen, a Sign; 1 and 2 have to be asked for again every update
    std::uint32_t notice;               // 634  which new record sign 7 announces
    std::int32_t outcome;               // 638  an Outcome (finish.h)
    std::int32_t unknown_63c[2];        // 63C
    std::int32_t running;               // 644  0 when the race is made, 1 at the end of loading it (load_race, 0C061B00)
    std::int32_t time_up;               // 648
    std::uint8_t challenger,unknown_64d[3];                 // 64C  someone joined on the other cabinet: the race stops
    std::int32_t unknown_650[6];        // 650
    std::int32_t mode;                  // 668  0 against the computer, 1 two cabinets, 2 time attack and the Bunta challenge, 3 the attack on four passes: only HRaceBunta::Create (0C1871C0) asks for it, for course 9, and nothing calls that routine, so 3 never happens
    std::int32_t player_behind;         // 66C
    std::int32_t wrong_way_updates;     // 670
    std::int32_t course_number;         // 674  0 to 8, from 0C31C99C+4; in mode 3 half of 0C31C99C+28 (0C062480), because +4 is then 9 for "all courses"
    std::int32_t unknown_678;           // 678
    std::int32_t direction;             // 67C
    std::int32_t night,wet;             // 680
    std::int32_t unknown_688;           // 688
    std::int32_t start_held,view_held;  // 68C  updates each button has been held so far
    std::int32_t start_was_held,view_was_held;              // 694  how long it was held when it was let go
    std::int32_t unknown_69c[8];        // 69C
    std::int32_t lights_held;           // 6BC  updates START has been held, for the headlights
    std::int32_t lights_beam;           // 6C0  the beam in front of the car is drawn
    std::int32_t rival_close;           // 6C4  updates Takumi has stayed close, for his blind attack
    std::int32_t unknown_6c8;           // 6C8
    std::int32_t auras;                 // 6CC  made only with two cabinets (0C068C80); the standby switches a car's glow on if its driver's versus level is above 10
};
static_assert(sizeof(RaceProgress)==0x6d0-0x570);
enum RaceMode : std::int32_t {kVersusComputer=0,kVersusCabinet=1,kTimeAttack=2,kAllCourseAttack=3};
enum Sign : std::int32_t {kNoSign=0,kWrongWaySign=1,kCheckpointSign=2,kGoalSign=3,kWonSign=4,kLostSign=5,kTimeUpSign=6,kRecordSign=7};        // 2: the time extension event asks for it (events.h); only the small time-attack display looks for it
static_assert(offsetof(RaceProgress,player)==0x44&&offsetof(RaceProgress,next_checkpoint)==0xa0&&offsetof(RaceProgress,time_up)==0xd8&&offsetof(RaceProgress,start_held)==0x11c);

// Per course variant (27 of them), counted in path segments from the start line. -1 = not used.
struct CourseMarks {
    const std::int32_t* start;          // 0C29E254  the segment the race starts in
    const std::int32_t* goal;           // 0C29E2C0
    const std::int32_t (*checkpoint)[6];// 0C29E32C  times shown on the split display
    const std::int32_t (*extension)[6]; // 0C29E5B4  more time
    const std::int32_t (*section)[4];   // 0C29E83C  times kept for records
};

struct RaceMessages {                                       // things the player sees or hears, left to other code
    virtual void section_time()=0;
    virtual void time_extended()=0;
    virtual void goal()=0;
    virtual void last_seconds_beep()=0;
protected:
    ~RaceMessages()=default;
};

struct RaceRules {
    RaceProgress& race;
    RaceClock& limit;
    RaceClock& elapsed;
    RaceTimes& times;
    const CoursePath& path;
    const CourseMarks& marks;
    const std::int32_t* extension_seconds;                  // 0C2F4BD8  six, copied from a table when the race starts
    CarSnapshot& player_shown;
    const Vec3& player_position;
    const Vec3& player_facing;
    const Vec3* rival_position;                             // null when there is no other car
    std::uint8_t& race_ending;                              // 0C2F4DE0  set wherever the player's car gets flag 0x2000 (controls cut), cleared wherever it loses it; only the engine sound reads it (0C0C4A00)
    std::uint32_t& result_flags;                            // 0C31CE38
    bool may_give_up;                                       // 0C31CE41
    int clock_option;                                       // two bits of the test-mode settings: 1 or 2 stop the time limit,
                                                            // and 2 also removes the goal
    RaceMessages& messages;
    const CarSnapshot* player_seen=nullptr;     // two linked cabinets: the own car as it came back over the cable. The rules look at this one, but cut the controls of the real one
    const CarSnapshot& seen()const{return player_seen?*player_seen:player_shown;}
};
enum ResultFlags : std::uint32_t {kGaveUp=0x20000};

void update_rules(RaceRules& r);                            // one update; for two cabinets see update_linked_rules() in versus/linked_race.h
// Its parts, which a race of two cabinets uses as well:
struct LinesCrossed {bool section,checkpoint,extension,goal;};
void update_progress(RaceRules& r);                         // 0C0680C0
void watch_direction(RaceRules& r);                         // 0C069C40
void cross_lines(RaceRules& r,const LinesCrossed& l);       // 0C0688A0, 0C068620, 0C068680, 0C068520
bool player_ahead(const RaceProgress& race);                // 0C068BA0
float gap_in_metres(const CoursePath& path,const RaceProgress& race);      // 0C06A420, positive = player in front

}   // namespace idas3
