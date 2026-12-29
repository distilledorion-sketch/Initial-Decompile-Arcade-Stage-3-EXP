// The computer-driven car (original routine 0C15B0A0) and everything it reads.
#pragma once
#include "../driving/car_snapshot.h"
#include "../road/road.h"

namespace idas3 {

enum class Pace : std::int32_t {CatchUp=-1,Normal=0,Wait=1};

struct RoadContact {float normal_x,height,normal_z;};   // height of the road, and its slope sideways and lengthways

// The rival's own state: 716 bytes each from 0C901C6C. There is room for 30, but a race only ever runs number 1.
struct RivalCar {
    std::int32_t active;                //   0
    std::int32_t updates;               //   4
    std::int32_t unknown_8;             //   8
    std::int32_t line_point;            //  12  nearest point on the driving line
    std::int32_t reached_end;           //  16  has passed the last point of the line
    std::int32_t line;                  //  20  which line to follow; reset to 0 every update, so there is only one
    std::int32_t unknown_24[5];         //  24
    float wall_push_x,wall_push_z;      //  44  (?) named after the player's pushes, which are laid out the same way.
    float car_push_x,car_push_z;        //  52  (?) Nothing found so far ever sets these four for the rival.
    std::int32_t unknown_60;            //  60
    float bend;                         //  64  how sharply the road turns ahead; 1 = 120 degrees within ten points
    float speed;                        //  68  km/h
    float speed_ratio;                  //  72  speed / 200
    std::int32_t unknown_76[3];         //  76
    Pace pace;                          //  88
    std::int32_t unknown_92[20];        //  92
    float travel;                       // 172  direction the car moves, radians
    float travel_turn_rate;             // 176
    float turn_step;                    // 180
    float turn_rate;                    // 184  how fast the body turns
    float slide;                        // 188  smoothed angle between travel and facing, plus the wobble
    std::int32_t unknown_192;           // 192
    float wobble_phase;                 // 196
    Vec3 position;                      // 200
    Vec3 movement;                      // 212
    float pitch,facing,roll;            // 224  facing is the body's direction, half a turn away from travel
    float pitch_rate;                   // 236
    std::int32_t unknown_240;           // 240
    float roll_rate;                    // 244
    std::int32_t unknown_248[32];       // 248
    Vec3 previous_drive_step;           // 376
    Vec3 drive_step;                    // 388  movement from speed alone
    Vec3 drive_change;                  // 400  difference between the two: acceleration
    Vec3 wheel_arm[4];                  // 412  from the car's centre to the road under each wheel
    float suspension_ratio[4];          // 460  suspension / 0.07
    float suspension[4];                // 476  limited to +/-0.07 m
    float weight_shift[4];              // 492  how far each corner has been pushed by accelerating and braking, metres
    float weight_shift_step[4];         // 508
    std::int32_t unknown_524[4];        // 524
    Vec3 unknown_540[4];                // 540  only y is touched here: kept within +/-0.5
    RoadContact previous_road[4];       // 588  (?) second copy of the same readings
    RoadContact road[4];                // 636
    std::int32_t wheel_turns[4];        // 684  rolling angle, 65,536 = one turn
    std::int32_t unknown_700[4];        // 700
};
static_assert(sizeof(RivalCar)==716);
IDAS3_AT(RivalCar,bend,64);IDAS3_AT(RivalCar,pace,88);IDAS3_AT(RivalCar,travel,172);IDAS3_AT(RivalCar,position,200);
IDAS3_AT(RivalCar,pitch_rate,236);IDAS3_AT(RivalCar,previous_drive_step,376);IDAS3_AT(RivalCar,wheel_arm,412);IDAS3_AT(RivalCar,suspension,476);
IDAS3_AT(RivalCar,unknown_540,540);IDAS3_AT(RivalCar,previous_road,588);IDAS3_AT(RivalCar,wheel_turns,684);

struct RivalTuning {                    // 12 bytes per opponent
    float brake_light_step;             // brake lights come on when speed falls faster than this per update
    float early_pace;                   // multiplies the pace for 779 updates from the grid on: the first 5 seconds after GO
    float pace;                         // the opponent's basic strength
};
struct PaceWindow {std::int32_t ahead,behind;};             // in line points, relative to the player
struct PaceSection {std::int32_t after,before;float pace;}; // a stretch of course where this opponent is faster or slower
struct CourseLength;

// Read-only tables in the program image. They are Sega's data: documented here, not included.
struct RivalTables {
    const std::int32_t (*line_speed_kmh)[1000];  // 0C2724A4  by course direction and line point
    const CourseLength* course_length;           // 0C271618
    const CarShape* shapes;                      // 0C2716A8  by car model
    const RivalTuning* tuning;                   // 0C271CAC  by opponent
    const PaceWindow* windows;                   // 0C271E2C
    const PaceSection (*sections)[2];            // 0C271F2C
    const float* past_results_pace;              // 0C27222C  by past_results
    const float* bunta_easiest;                  // 0C27230C  by course direction
    const float* bunta_hardest;                  // 0C272354
    const std::int32_t* bunta_level_slot;        // 0C27239C
    const float* difficulty_pace;                // 0C2723E4  by difficulty
};

enum Opponent : std::int32_t {kTakumiAkina=13,kKaiIrohazaka=16,kNobuhiko=21,kWataru=23,kBuntaChallenge=31};

struct RivalSettings {
    std::int32_t opponent;              // 0CAA9868
    std::int32_t car_model;             // 0C9015F8
    std::int32_t course_direction;      // 0C9015CC  course * 2 + direction
    std::int32_t difficulty;            // 0C9015D0  times the story was finished, 0..7: 1.4% faster each time. At most 5 on Myogi and on Usui one way
    std::int32_t past_results;          // 0C901644  the saved record against this opponent, of which the low four bits count:
                                        //           how often the player has lost. From the second loss on 1% slower each time
    const std::int32_t* bunta_levels;   // 0C901604  0..15 for each course
    const Vec3* line;                   // 0C901728  the driving line
};

struct RivalDriving {
    RivalCar& car;
    CarSnapshot& shown;                 // 0C90172C + 168 * number
    const PlayerCar& player;
    const CarSnapshot& player_shown;
    RoadProbe* probes;                  // 0CAA9764  one under each wheel
    std::int32_t& last_probe_found;     // 0CAA9864
    std::int32_t& race_updates;         // 0CAA986C
    const RivalSettings& settings;
    const RivalTables& tables;
    const RoadMesh& road;
};

// Advance the rival by one update (1/60 second).
void update_rival(RivalDriving& d);

}   // namespace idas3
