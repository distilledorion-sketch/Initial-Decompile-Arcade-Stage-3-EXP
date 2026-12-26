#include "talk_files.h"
#include "../story/rivals.h"
#include <cstdio>

namespace idas3 {

int view_number(int course,bool night,bool wet){return course*4+night*2+wet;}

TalkPlace place_of_talk(int rival,int talk,bool wet,const TalkPlaces& places){
    const int course=places.course[rival];const bool night=places.night[rival]!=0;
    return {rival,talk,view_number(course,night,wet),course,wet,night};
}
TalkPlace place_of_bunta_talk(int talk,int course){
    constexpr int kBuntaViews=34;                           // only stored and printed ("bgID"); the file of the view is found by the course. The story's numbers go up to 35, so 34 is not past them
    return {kBuntaChallenger,talk,kBuntaViews+course,course,0,1};
}
bool is_special_rival(int rival){return rival==Kyoko||rival==Ryosuke2;}

FriendAlong draw_friend(int rival,int lot){
    const int who=lot%kFriends;
    return {static_cast<std::int8_t>(who),rival==kFinalTakumi&&who!=kNobody};
}

void name_talk_files(TalkFiles& f,const TalkPlace& p,const char* rival_name,FriendAlong along){
    if(p.rival==kBuntaChallenger)std::snprintf(f.driver,sizeof f.driver,"/driveA/model/rival/r_bunta_challenge/rival_bunta_challenge_");
    else std::snprintf(f.driver,sizeof f.driver,"/driveA/model/rival/r_%s/rival_%s_",rival_name,rival_name);
    if(p.course==AkinaSnow)std::snprintf(f.view,sizeof f.view,"/driveA/model/rival_bg/bg08/rival_bg08_");
    else std::snprintf(f.view,sizeof f.view,"/driveA/model/rival_bg/bg%02d/rival_bg%02d%c%c_",p.course,p.course,p.night?'n':'d',p.wet?'r':'f');
    f.along[0]=0;
    if(along.seen)std::snprintf(f.along,sizeof f.along,"/driveA/model/rival/rf%02d/rival_f%02d_",along.who,along.who);
}

int extra_colours(int rival){
    switch(rival){
    case Itsuki:return 15;
    case Nakazato:return 16;
    case Nobuhiko:return 17;
    case Kenta:return 18;
    case Keisuke1:return 19;
    default:return -1;
    }
}

void exchange_talk(TalkPlace& p,RivalScene& s,PictureMemory& memory,int next,TalkExchange& out){
    if(s.pictures)out.throw_away_pictures();
    if(s.talk)out.throw_away_text();
    s.phase=1;                                              // no fading: he goes on talking
    p.talk=next;
    out.make_pictures(p);out.make_text(p);
    const int picture=out.first_picture();
    out.choose_picture(picture);out.show_picture();
    memory.picture=picture;
    s.hurry=0;
}
}   // namespace idas3
