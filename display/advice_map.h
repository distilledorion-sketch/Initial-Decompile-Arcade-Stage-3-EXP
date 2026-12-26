// The maps of the lesson after a time attack: one of the whole course, and three bends drawn large with the line you drove through them. Which advice is
// given beside them is in story/screens_lesson.h.
#pragma once
#include "../driving/driving.h"
#include "../story/screens_lesson.h"

namespace idas3 {

// A place along the course is the number of its road segment. On a circuit it goes on counting from lap to lap, so the same bend has other numbers in every lap.
struct Bends {std::int32_t first[3],last[3];};              // 0C3390C4, one per course: the three bends that are recorded and drawn large

// ---- While you drive ------------------------------------------------------------------------------------------------------------------------
struct DrivingSample {Vec3 position;float pitch,facing,roll,accelerator,brake;};
constexpr int kSamplesPerBend=1800;                         // 30 seconds
struct BendLog {std::int32_t samples[3],next[3];std::uint32_t store[3];};            // 0C91FB7C. `samples` goes on counting when the store is full and starts over
int place_along_course(int segment,int segments,int course,int direction);            // 0C190D00, kept in 0C92DE30
void note_sample(BendLog& log,DrivingSample* const (&store)[3],const Bends& bends,int place,const PlayerCar& car);                     // 0C190DC0

// ---- Afterwards -----------------------------------------------------------------------------------------------------------------------------
struct MapMark {Vec3 at;float size;std::int32_t active;};
struct MistakeMarks {                                       // lesson object + 1AFA0
    std::int32_t mistakes;MapMark mistake[100];             // on the map of the course. `mistakes` is also the number that chooses the advice
    std::int32_t hits[3];MapMark hit[3][100];               // in the three bends
    std::int32_t gutter_runs[3];MapMark gutter_run[3][100];
};
struct LinePoint {Vec3 at;std::uint32_t colour;std::uint8_t visible,unused[3];};      // colour: red, green and blue in the lowest 24 bits
struct DrivenLines {std::int32_t steps[3];LinePoint point[3][kSamplesPerBend];};       // lesson object + 9AC

struct LessonMaps {
    virtual Vec3 on_course_map(const Vec3& place)=0;        // 0C1900A0, 0C190820
    virtual Vec3 on_bend_map(int bend,const Vec3& place)=0; // 0C190240: 0 is the middle of the picture, 0.5 its edge
protected:
    ~LessonMaps()=default;
};
struct DrivingLog {                                         // the lists behind the pointers of DriveReport
    int hits;const Vec3* hit_place;const float* hit_depth;const std::int32_t* hit_along;
    int gutter_runs;const Vec3* gutter_place;const std::int32_t* gutter_along;
};
void mark_mistakes(MistakeMarks& m,const DrivingLog& log,float light_wall_hit,const Bends& bends,LessonMaps& maps);                    // 0C18D140
std::uint32_t line_colour(float accelerator,float brake);   // 0C190600
void draw_driven_lines(DrivenLines& lines,const BendLog& log,const DrivingSample* const (&store)[3],LessonMaps& maps);                 // 0C18D6A0
bool marked_as_faster(int now,int best);                    // 0C18C1E0: the mark beside the total and each section
}   // namespace idas3
