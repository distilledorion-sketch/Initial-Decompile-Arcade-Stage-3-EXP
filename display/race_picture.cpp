#include "race_picture.h"

namespace idas3 {
namespace {bool has_opponent(const RacePicture& r){return r.mode!=2&&r.mode!=3;}}

void draw_race(const RacePicture& r,RacePictureScreen& s){
    if(r.night)s.spotlight_ahead(r.spot);
    s.light_from_course(true);
    if(has_opponent(r))s.light_from_course(false);
    if(r.outside_view)s.car(true);
    s.shadow(true);
    if(has_opponent(r)){s.car(false);s.shadow(false);}
    s.course();
    s.start_and_goal();
    if(!r.wet)s.leaves();
    s.smoke();
    if(r.unknown_1584<=2)s.skid_marks();
    if(r.night&&r.glare){
        const bool two=has_opponent(r)&&r.opponent_there;
        s.glare(true,two);
        if(two)s.glare(false,true);
        if(!r.no_flash)s.flash();
    }
}

void draw_main_view(const RacePicture& r,RaceCamera& camera,RacePictureScreen& s){
    s.look();
    const bool changed=camera.now!=camera.before;           // drops on the lens and streaks of rain must not jump from one camera to the next
    camera.before=camera.now;
    s.rain_and_effects(changed);
    draw_race(r,s);
}

void draw_mirror(const RacePicture& r,RacePictureScreen& s){
    if(has_opponent(r)){s.car(false);s.shadow(false);}
    s.mirror_course();
    s.start_and_goal();
    if(r.night&&has_opponent(r)&&r.opponent_there)s.glare(false,false);
}

void draw_flat_view(bool shown,BesideTheRace beside,RaceDisplayScreen& s){
    s.display();
    if(!shown)return;
    if(beside==BesideTheRace::Map)s.map();
    else if(beside==BesideTheRace::Cup)s.cup();
}
}   // namespace idas3
