#include "camera_shots.h"
#include <cstring>

namespace idas3 {

int shot_words(std::uint32_t kind){
    int words=0;
    for(int i=0;i<kShotFields;++i)if(fields_of(kind)>>i&1)words+=kNumbersOf[i];
    return words;
}
int write_shot(const ShotPage& p,std::uint32_t fields,std::uint32_t* out){
    int words=0;
    out[words++]=p.numbers[0][0];                           // the kind always comes first
    for(int i=1;i<kShotFields;++i)if(fields>>i&1)for(int k=0;k<kNumbersOf[i];++k)out[words++]=p.numbers[i][k];
    return words;
}
void read_shot(ShotPage& p,std::uint32_t fields,const std::uint32_t* in){
    p.numbers[0][0]=*in++;
    for(int i=1;i<kShotFields;++i)if(fields>>i&1)for(int k=0;k<kNumbersOf[i];++k)p.numbers[i][k]=*in++;
}

// ---- CCamMgr --------------------------------------------------------------------------------------------------------------------------------------

namespace {int size(const EditedCameras& l){return static_cast<int>(l.cameras.size());}}

std::uint32_t camera_at(const EditedCameras& l,int place){return place>=size(l)?0:l.cameras[place<0?0:place];}
void add_camera(EditedCameras& l,std::uint32_t camera){
    if(!l.active)l.active=camera;
    l.cameras.push_back(camera);
}
void add_in_front(EditedCameras& l,std::uint32_t camera){   // a slip: `current` stays as it is, so it now names the camera before the active one
    if(!l.active)l.active=camera;
    l.cameras.insert(l.cameras.begin(),camera);
}
void insert_after(EditedCameras& l,int place,std::uint32_t camera){
    if(!l.active){l.active=camera;l.cameras.push_back(camera);return;}
    if(!camera_at(l,place))return;
    l.cameras.insert(l.cameras.begin()+(place<0?0:place)+1,camera);
    if(place<l.current)++l.current;
}
void remove_camera(EditedCameras& l,int place){
    if(!l.active||!camera_at(l,place))return;               // the original does not check the place; the tool never asks for one that is not there
    l.cameras.erase(l.cameras.begin()+place);
    if(place<l.current)--l.current;
    else if(place==l.current){                              // the next one takes over, or the one before if it was the last
        if(place==size(l))--l.current;
        l.active=camera_at(l,l.current);
    }
    if(l.cameras.empty()){l.current=0;l.active=0;}
}

// ---- CLiveCamMgr ----------------------------------------------------------------------------------------------------------------------------------

namespace {
constexpr Stretch kNew{0,0};
void add_stretch(EditedStretches& l){l.stretches.push_back(kNew);if(l.on<0)l.on=static_cast<int>(l.stretches.size())-1;}
}   // namespace

void add_camera(EditedStretches& l,std::uint32_t camera){add_stretch(l);add_camera(l.list,camera);}
void add_in_front(EditedStretches& l,std::uint32_t camera){add_stretch(l);add_in_front(l.list,camera);}     // a slip: camera in front, its stretch at the end
void insert_after(EditedStretches& l,int place,std::uint32_t camera){
    if(l.on<0)add_stretch(l);
    else if(place<size(l.list)){
        const int behind=place<0?(l.film?l.list.current:0):place;
        l.stretches.insert(l.stretches.begin()+behind+1,kNew);                                             // empty: it is given a length by hand
        if(l.on>behind)++l.on;                              // still the same stretch
    }
    insert_after(l.list,place,camera);
}
void remove_camera(EditedStretches& l,int place){
    if(l.on<0)return;
    const int cameras=size(l.list);
    if(place>=cameras)l.on=-1;
    else{
        const int after=l.on>place?l.on-1:l.on;             // where the stretch that is on moves to
        l.stretches.erase(l.stretches.begin()+place);
        l.on=place==l.list.current?(place==cameras-1?place-1:place):after;
        if(cameras-1<=0)l.on=-1;
        else if(!l.film)close_gaps(l.stretches.data(),cameras-1);
    }
    remove_camera(l.list,place);
}

FilmCue as_saved(FilmCue c){
    for(std::int32_t& t:c.times)t-=c.begins;
    c.began=c.begins;c.begins=0;
    return c;
}

int write_camera_file(const EditedStretches& l,ShotWriter& w,std::uint32_t* out){
    std::uint32_t* at=out;
    *at++=static_cast<std::uint32_t>(l.list.cameras.size());
    for(const std::uint32_t camera:l.list.cameras){
        const int words=w.write(camera,at+1);
        *at++=static_cast<std::uint32_t>(words)*4;
        at+=words;
    }
    std::memcpy(at,l.stretches.data(),l.list.cameras.size()*sizeof(Stretch));
    return static_cast<int>(at-out)+static_cast<int>(l.list.cameras.size())*2;
}
}   // namespace idas3
