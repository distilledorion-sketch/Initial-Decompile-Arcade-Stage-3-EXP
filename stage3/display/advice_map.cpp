#include "advice_map.h"
#include "../rules/rules.h"
#include <cmath>

namespace idas3 {
namespace {
bool in_bend(const Bends& b,int bend,int place){return place>=b.first[bend]&&place<=b.last[bend];}

// From half a unit for a hit that only just counts, one more for every 25 cm. (The original's numbers: 0.2 for every 5 cm.)
float mark_size(float depth,float light_wall_hit){return (depth-light_wall_hit)*0.2f/0.05f+0.5f;}

// A slip with consequences: a mark that would be larger than 2 is made 2, but then the counter stays where it is. So the hardest hits, more than 37.5 cm
// deeper than a light one, leave no mark at all, and since the number of marks is the number of mistakes, they do not count as mistakes either.
void keep(MapMark& mark,std::int32_t& count,float size){
    mark.size=size;
    if(mark.size>2.0f)mark.size=2.0f;else ++count;
}
bool inside(const Vec3& p,float edge){return std::fabs(p.x)<edge&&std::fabs(p.y)<edge;}
}   // namespace

int place_along_course(int segment,int segments,int course,int direction){
    if(direction==0)return segment;
    return segments-segment+(course==1&&direction==1?1400:0);                       // (?) the second circuit backwards
}

void note_sample(BendLog& log,DrivingSample* const (&store)[3],const Bends& bends,int place,const PlayerCar& car){
    for(int i=0;i<3;++i){
        if(!in_bend(bends,i,place))continue;
        store[i][log.next[i]]={car.position,car.pitch,car.facing,car.roll,car.accelerator,car.brake};
        log.next[i]=++log.samples[i]%kSamplesPerBend;
    }
}

void mark_mistakes(MistakeMarks& m,const DrivingLog& log,float light_wall_hit,const Bends& bends,LessonMaps& maps){
    constexpr float kEdge=0.475f;
    for(int i=0;i<log.hits&&i<100;++i)
        if(log.hit_depth[i]>light_wall_hit){
            MapMark& mark=m.mistake[m.mistakes];
            mark.at=maps.on_course_map(log.hit_place[i]);keep(mark,m.mistakes,mark_size(log.hit_depth[i],light_wall_hit));
        }
    for(int bend=0;bend<3;++bend)
        for(int i=0;i<log.hits&&i<100;++i)
            if(in_bend(bends,bend,log.hit_along[i])&&log.hit_depth[i]>light_wall_hit){
                const Vec3 at=maps.on_bend_map(bend,log.hit_place[i]);if(!inside(at,kEdge))continue;
                MapMark& mark=m.hit[bend][m.hits[bend]];
                mark.at=at;keep(mark,m.hits[bend],mark_size(log.hit_depth[i],light_wall_hit));
            }
    for(int bend=0;bend<3;++bend)
        for(int i=0;i<log.gutter_runs;++i)
            if(in_bend(bends,bend,log.gutter_along[i])){
                const Vec3 at=maps.on_bend_map(bend,log.gutter_place[i]);if(!inside(at,kEdge))continue;
                MapMark& mark=m.gutter_run[bend][m.gutter_runs[bend]];
                mark.at=at;keep(mark,m.gutter_runs[bend],1.0f);
            }
}

std::uint32_t line_colour(float accelerator,float brake){
    if(brake>0)return 0xff000f;                             // red: any braking, whatever the other foot does
    if(accelerator<0.75f)return 0x5bff28;                   // green: rolling, or only part of the accelerator
    return 0x00b1f8;                                        // blue: on the accelerator
}

void draw_driven_lines(DrivenLines& lines,const BendLog& log,const DrivingSample* const (&store)[3],LessonMaps& maps){
    for(int bend=0;bend<3;++bend){
        lines.steps[bend]=static_cast<int>(static_cast<float>(log.samples[bend])/45.0f);               // (?) how long it takes to draw the line
        LinePoint* out=lines.point[bend];
        const auto draw=[&](int from,int to){
            for(int i=from;i<to;++i){
                const DrivingSample& s=store[bend][i];
                const std::uint32_t colour=line_colour(s.accelerator,s.brake);const Vec3 at=maps.on_bend_map(bend,s.position);
                *out++={at,colour,static_cast<std::uint8_t>(inside(at,0.47f)),{0,0,0}};
            }
        };
        // Oldest first, if the store went round. A slip: the end should be 1800, not the number of samples. Whoever spends more than 30 seconds in one of the
        // bends gets points from behind the store, and the line runs over the end of its own list.
        draw(log.next[bend],log.samples[bend]);
        draw(0,log.next[bend]);
    }
}

bool marked_as_faster(int now,int best){return best!=0&&now!=0&&best/(kSecond/1000)>now/(kSecond/1000);}      // by at least what the screen can show
}   // namespace idas3
