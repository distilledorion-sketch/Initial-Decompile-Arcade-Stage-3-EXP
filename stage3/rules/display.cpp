#include "display.h"

namespace idas3 {
namespace {

// Extra time is not added at once: the clock runs up by a second per update, with a click every fifth update.
int show_time_limit(RaceDisplay& out,DisplayInputs& in){
    RaceProgress& race=in.race;int click=0;
    if(!race.extending){out.time_limit=in.time_limit;return 0;}
    if(in.extension_updates%5==0)click=1;
    ++in.extension_updates;
    race.time_before_extension+=kSecond;
    if(race.time_before_extension>=in.time_limit){race.time_before_extension=in.time_limit;race.extending=0;}
    out.time_limit=race.mode==kVersusCabinet?in.time_limit:race.time_before_extension;    // two cabinets share the plain limit
    return click;
}

void show_record_comparison(RaceDisplay& out,const DisplayInputs& in){
    const RaceProgress& race=in.race;
    out.unknown_72=in.unknown_400948;
    out.to_course_record=out.to_personal_best=0;
    out.no_section_yet=out.no_personal_best=1;
    const int section=race.next_section-1;
    if(section<0)return;
    out.no_section_yet=0;
    out.to_course_record=in.times.section[section]-in.records.best_section[section];
    const int slot=personal_best_slot(race.course_number,race.direction,race.wet);
    if(in.has_card&&in.personal_section[slot][section]>0&&in.personal_best[slot]!=0){
        out.no_personal_best=0;
        out.to_personal_best=in.times.section[section]-in.personal_section[slot][section];
    }
}

// Fall more than 5 m behind with the lights off, get past, pull 5 m clear, and win still in front. Switching the lights on
// before the last step starts it over.
void watch_blind_attack(BlindAttack& b,float gap,bool lights,int sign,std::uint32_t& result_flags){
    constexpr float kMetres=5.0f;
    if(b.state==0&&gap<-kMetres&&!lights)b.state=1;
    if(b.state==1){
        if(lights)b.state=0;
        else if(gap>-kMetres&&gap<kMetres)b.state=2;
    }
    if(b.state==2){
        if(lights)b.state=0;
        else if(gap<-kMetres)b.state=0;
        else if(!(gap<kMetres))b.state=3;
    }
    if(b.state==3){
        if(sign==kWonSign)result_flags|=kBlindAttack;
        if(gap<0)b.state=0;
    }
}

// All four wheels on the oil, and a wall within two seconds.
void watch_oil_crash(OilCrash& o,const CarSnapshot& car,int wall_hits,std::uint32_t& result_flags){
    constexpr int kOil=8;
    if(o.state==0&&(car.surface[0]&car.surface[1]&car.surface[2]&car.surface[3]&kOil)){o.state=1;o.updates_left=120;o.wall_hits=wall_hits;}
    if(o.state==1){
        if(--o.updates_left<0){o.state=0;o.updates_left=0;}
        if(wall_hits>o.wall_hits){o.state=2;result_flags|=kOilCrash;}
    }
}

void show_splits(RaceDisplay& out,const DisplayInputs& in){
    int before=0;
    for(int i=0;i<in.times.checkpoints;++i){out.split[i]=in.times.checkpoint[i]-before;before=in.times.checkpoint[i];}
    out.split[in.times.checkpoints]=in.race_time-before;
}

void choose_parts(RaceDisplay& out,const DisplayInputs& in){
    RaceProgress& race=in.race;std::uint32_t& show=out.show;
    const int course=race.course_number;                    // the first two courses are laps of a circuit, with fewer splits
    if(race.mode==kAllCourseAttack){if(course==0||course==1)show&=~(kShowSplit2|kShowSplit3|kShowSplit4);}
    else if(course==0)show&=~kShowSplit4;
    else if(course==1)show&=~(kShowSplit3|kShowSplit4);
    show&=~(kShowSectionsShort|kShowSectionsLong|kShowMirror|kShowSigns);
    show|=course>1?kShowSectionsLong:kShowSectionsShort;
    if(!in.outside_view)show|=kShowMirror;
    show|=kShowRace;
    if(race.sign>=1&&race.sign<=7){
        const std::uint32_t sign=1u<<(20+race.sign);
        show|=sign;
        if(race.sign>=kGoalSign)show&=sign|kShowMirror;  // the race is over: nothing else stays on the screen
        if(race.sign==kRecordSign)show|=race.notice;
    }
    if(race.sign<=2)race.sign=kNoSign;
}
}   // namespace

int update_display(RaceDisplay& out,DisplayInputs& in){
    const RaceProgress& race=in.race;
    const int click=show_time_limit(out,in);

    const float whole_course=in.path.distance[in.path.segments()];
    const auto progress=[&](const PlaceRecord& p){return distance_along(in.path,p.place)/whole_course;};
    out.total_time=in.attack_time+in.race_time;
    out.player_progress=progress(race.player_place[race.sample]);
    out.rival_progress=has_rival(race)?progress(race.rival_place[race.sample]):-1.0f;
    out.speed_kmh=in.speed*3.6f;
    out.tachometer=in.tachometer>0?in.tachometer:0;
    out.gear=in.gear;

    if(!has_rival(race))show_record_comparison(out,in);
    else{
        out.gap=gap_in_metres(in.path,race);
        out.player_behind=race.player_behind;
        // At night a driver behind you who has switched off the headlights also disappears from your progress bar.
        if(race.mode==kVersusCabinet&&race.night==1&&!in.rival_lights&&out.gap>0)out.rival_progress=-1;
    }
    watch_blind_attack(in.blind,out.gap,in.player_lights,race.sign,in.result_flags);
    watch_oil_crash(in.oil,in.player_shown,in.wall_hits,in.result_flags);
    show_splits(out,in);
    choose_parts(out,in);
    return click;
}
}   // namespace idas3
