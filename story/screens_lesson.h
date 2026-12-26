// The lesson after a time attack: a page of statistics and three lines of advice. (The developers' "lecture".)
#pragma once
#include "../driving/driving.h"
#include "../garage/garage.h"

namespace idas3 {

struct LessonLimits {                   // 0C2909A4, one per course; 36 bytes
    float least_braking,most_braking;   // percent of the race with the brake down, weighted by how far
    float most_coasting;                // percent on neither pedal
    float steering;                     // the largest change of the wheel in one update has to reach this
    float light_wall_hit;               // shallower wall hits do not count as mistakes
    std::int32_t wall_hits,wall_hits_finished;                              // more than the first, at least the second
    std::int32_t mistakes;              // more wall hits than this, light ones left out, and the run was not a clean one
    std::int32_t unknown_32;
};
static_assert(sizeof(LessonLimits)==36);

struct SectionTimes {                   // 0C91FB54 and 0C91FB68: this run and the best one; the total first, then the sections or laps
    std::int32_t total,section[4];
};
struct Run {
    int course,car;
    bool manual;                        // 0C31C9E0
    bool six_speeds;                    // 0C26BA9C  by car
    bool out_of_time;
    bool has_best;                      // there is an earlier time to compare with
    SectionTimes now,best;
    int sections;
    int mistakes;                       // wall hits deeper than light_wall_hit. The very hardest are missing: see ../display/RACE_DISPLAY.md
};
enum class LessonKind {OutOfTime=0,Mistakes=1,Clean=2};
enum class Lesson {                     // three kinds with their own numbers, as in the original's lists of text
    UseSixGears=0,Downshift=1,TurnFaster=2,KeepFootDown=3,AvoidWalls=4,BrakeMore=5,BrakeLess=6,TryAnotherCourse=7,
    BrakeBeforeWalls=100,GutterTooTight=101,OneBadSection=102,
    NotBad=200,GoodLine=201,RelaxMore=202,FixMistakes=203,TweakLine=204,OneBadSectionClean=205
};
struct Advice {Lesson lesson;int section;};                                 // section: the one that lost the most time, for the first line
LessonKind lesson_kind(const Run& r,const LessonLimits& l);                 // 0C18BB80
int worst_section(const Run& r);                                            // 0C18D0E0
Advice choose_lesson(const Run& r,const DriveReport& d,const LessonLimits& l,RandomNumber& random);         // part of 0C18CA60
}   // namespace idas3
