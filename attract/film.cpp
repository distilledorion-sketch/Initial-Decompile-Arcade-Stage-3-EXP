#include "film.h"
#include <algorithm>

namespace idas3 {
namespace {
int share_of_255(int part,int whole){return static_cast<int>(static_cast<float>(part)/static_cast<float>(whole)*255.0f);}
int rest_of_255(int part,int whole){return static_cast<int>((1.0f-static_cast<float>(part)/static_cast<float>(whole))*255.0f);}

void follow_script(Film& f,bool sound_allowed,FilmOutput& out){
    switch(f.updates){
    case 0:
        if(sound_allowed)out.music();
        for(int i=0;i<2;++i){out.lights(i,false);f.lamps_on[i]=false;}
        break;
    case 500:out.lights(0,true);out.lights(1,true);break;   // eight seconds in the dark, then both cars switch on their lights
    case 535:f.lamps_on[0]=f.lamps_on[1]=true;break;
    case 5550:out.lights(1,false);f.lamps_on[1]=false;break;
    case 5720:out.lights(0,false);f.lamps_on[0]=false;break;
    }
}

void cut_to_next_shot(Film& f,const FilmTables& t,FilmOutput& out){
    out.next_camera();
    ++f.shot;
    f.part=t.parts[f.shot];
    out.show_cars(t.cast[f.shot]);
    out.play(f.part.first,f.shot);
    // Only the first four shots have leaves. Shots 16 to 24 are darker than the others.
    if(f.shot==4)out.remove_leaves();
    else if(f.shot==16)out.other_light(true,0.2f);
    else if(f.shot==25)out.other_light(false,0.5f);
    out.clear_leaves();
}

void draw_pictures(const Film& f,const FilmTables& t,FilmOutput& out){
    for(int i=0;i<t.picture_count;++i){
        const FilmPicture& p=t.pictures[i];const int now=f.updates;
        if(now<p.appears||now>=p.gone)continue;
        int opacity=255;
        if(now<p.fully_there)opacity=std::min(share_of_255(now-p.appears,p.fully_there-p.appears),255);
        else if(now>=p.starts_to_go)opacity=std::max(rest_of_255(now-p.starts_to_go,p.gone-p.starts_to_go),0);
        const float part=static_cast<float>(now-p.appears),whole=static_cast<float>(p.gone-p.appears);
        const auto between=[&](float from,float to){return from+(to-from)*part/whole;};
        // (0, 0) is the upper left corner of the screen, which is 6.4 by 4.8 units large.
        const Vec3 place{between(p.from.x,p.to.x)*0.01f-3.2f,between(p.from.y,p.to.y)*0.01f+2.4f,-(between(p.from.z,p.to.z)*0.01f)-0.15f};
        out.picture(p,opacity,place,between(p.size_from.x,p.size_to.x),between(p.size_from.y,p.size_to.y));
    }
}

void draw_fades(const Film& f,const FilmTables& t,FilmOutput& out){
    if(f.updates==0)out.cover_screen(0,255,-0.16f);
    for(int i=0;i<t.fade_count;++i){
        const FilmFade& c=t.fades[i];const int now=f.updates;
        if(now<=c.begins||now>=c.gone)continue;
        int opacity=255;
        if(now<=c.full)opacity=std::min(share_of_255(now-c.begins,c.full-c.begins),255);
        else if(now>c.goes)opacity=std::max(rest_of_255(now-c.goes,c.gone-c.goes),0);
        out.cover_screen(c.colour,opacity,c.depth);
    }
}
}   // namespace

void update_film(Film& f,const FilmTables& t,bool sound_allowed,FilmOutput& out){
    follow_script(f,sound_allowed,out);
    if(!f.recording_over){
        out.move_scene();
        std::int32_t frame=0;
        if(out.next_frame(frame)==Played::StartedAgain){out.clear_view();f.recording_over=true;}
        else if(frame>f.part.last)cut_to_next_shot(f,t,out);
    }else if(f.updates>5830)out.finish();                   // 97 seconds after the beginning
    draw_pictures(f,t,out);
    draw_fades(f,t,out);
    ++f.updates;
}
}   // namespace idas3
