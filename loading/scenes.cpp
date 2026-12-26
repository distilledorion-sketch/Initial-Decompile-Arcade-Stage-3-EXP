#include "scenes.h"
#include <algorithm>

namespace idas3 {

// ---- The loading screen ---------------------------------------------------------------------------------------------------------------

// Half a second to fade in, then the race is loaded in one go, then half a second to fade out.
void update_loading_screen(LoadingScreen& s,int stay,LoadingScreenOutput& out){
    constexpr int kLoadAt=33;                               // three updates after the picture is clear, so that it is surely on the screen before everything stops
    const auto share=[](int updates){return static_cast<int>(static_cast<float>(updates)/static_cast<float>(kFadeUpdates)*255.0f);};
    int darkness=0;
    if(!s.loaded){
        if(s.updates<=kFadeUpdates)darkness=255-share(s.updates);
        else if(s.updates==kLoadAt){out.load_race();s.loaded=true;s.updates=0;}
    }else{
        darkness=share(std::min(s.updates,kFadeUpdates));
        if(s.updates>stay)out.leave();
    }
    out.draw(darkness);
    ++s.updates;
}

int loading_picture(int wanted){
    if(wanted<0||wanted>=kLoadingPictures)wanted=0;
    return wanted==9?10:wanted;
}

int random_loading_picture(int random){
    const int picture=random%(kLoadingPictures-2);          // without number 9 and the special one
    return picture>8?picture+1:picture;
}

// ---- A race from a recording ----------------------------------------------------------------------------------------------------------

bool continue_scene(SceneLoading& s,int cars,SceneLoader& loader){
    enum Step {StartCourse,Course,StartCar,Car,Dress,StartReflections,Reflections};
    switch(s.step){
    case StartCourse:loader.start_course();++s.step;break;
    case Course:
        if(loader.course()==FileStatus::Here){loader.choose_direction();++s.step;}
        break;
    case StartCar:loader.start_car(s.car);++s.step;break;
    case Car:                                               // one car after the other, never two at a time
        if(loader.car(s.car)!=FileStatus::Here)break;
        if(s.car<=1)loader.keep_as_main_car(s.car);
        s.step=++s.car>=cars?Dress:StartCar;
        break;
    case Dress:loader.dress_cars();++s.step;break;
    case StartReflections:loader.start_reflections();++s.step;break;
    case Reflections:return loader.reflections();
    }
    return false;
}

// ---- Shared models --------------------------------------------------------------------------------------------------------------------

void SharedModels::acquire(int i,bool later,ModelStore& s){
    if(users[i]==0&&!later)model[i]=s.load(i);
    ++users[i];
}
std::uint32_t SharedModels::get(int i,ModelStore& s){
    if(!model[i])model[i]=s.load(i);
    return model[i];
}
void SharedModels::release(int i,ModelStore& s){
    if(--users[i]==0){s.unload(i);model[i]=0;}
}
// At the start of every scene all of them leave the memory, whoever still uses them. The counts stay, and get() fetches a model again when it is needed.
void SharedModels::delay_all(ModelStore& s){
    for(int i=0;i<kSharedModels;++i)if(model[i]){s.unload(i);model[i]=0;}
}
}   // namespace idas3
