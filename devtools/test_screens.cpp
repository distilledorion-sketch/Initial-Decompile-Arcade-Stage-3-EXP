#include "test_screens.h"

namespace idas3 {
namespace {
constexpr int kLoudest=127,kCars=35;
int within(int v,int low,int high){return v<low?low:v>high?high:v;}
int part_of(std::uint16_t slider,float most){return static_cast<int>(static_cast<float>(slider>>8)/255.0f*most);}
}   // namespace

void update_engine_test(EngineTest& e,const Desk& d,std::uint16_t fourth_lever,EngineTestHelp& h){
    switch(e.step){
    case kChoosing:
        if(d.first.hits(kUp))--e.car;
        if(d.first.hits(kDown))++e.car;
        if(e.car<0)e.car=kCars-1;
        if(e.car>=kCars)e.car=0;
        if(d.second.hits(kLeft))--e.engine_level;
        if(d.second.hits(kRight))++e.engine_level;
        if(d.second.hits(kUp))--e.tuning_course;            // the gear lever of a cabinet
        if(d.second.hits(kDown))++e.tuning_course;
        e.engine_level=within(e.engine_level,0,5);e.tuning_course=within(e.tuning_course,0,5);
        if(d.first.hits(kStart))e.step=kStartingRace;else h.show_cars(e.car);
        break;
    case kStartingRace:h.start_race(d.first.holds(kShot2),d.first.holds(kShot1));e.step=kDrivingTest;break;
    case kDrivingTest:h.update_race();h.set_music(part_of(fourth_lever,kLoudest));break;
    }
}

void update_sound_test(SoundTest& s,const Desk& d,SoundTestHelp& h){
    const bool tunes=s.tunes!=0;
    std::int32_t& number=tunes?s.tune:s.recording;std::int32_t& volume=tunes?s.tune_volume:s.recording_volume;
    const auto send=[&]{if(tunes)h.set_tune_volume(volume);else h.set_recording_volume(volume);};
    const auto start_tune=[&]{h.play_tune(s.tune);s.tune_volume=h.volume_of(true,s.tune);s.just_changed=1;};
    if(d.first.hits(kShot2)){                               // "SHOT2:Change Mode(Stream <-> MIDI)"
        s.tunes=(s.tunes+1)&1;
        if(s.tunes){h.stop_recording();start_tune();}
        else{h.stop_tune();h.set_recording_volume(h.volume_of(false,s.recording));h.start_recording();}
        return;
    }
    if(s.just_changed){send();s.just_changed=0;}
    const int before=volume,played=number;
    if(d.first.hits(kUp))--volume;                          // "U / D:Change Volume", but up makes it quieter
    if(d.first.hits(kDown))++volume;
    volume=within(volume,0,kLoudest);
    if(volume!=before){send();h.volume_of(tunes,number)=static_cast<std::int16_t>(volume);}
    if(d.first.hits(kLeft))--number;                        // "L / R:Change Track"
    if(d.first.hits(kRight))++number;
    const int last=(tunes?kTunes:kRecordings)-1;
    if(number>last)number=0;
    if(number<0)number=last;
    if(number==played)return;
    if(tunes){h.stop_tune();start_tune();}
    else{volume=h.volume_of(false,number);h.play_recording(number);h.start_recording();h.set_recording_volume(volume);}
}

EngineSoundInput read_sliders(const std::uint16_t (&s)[8],int gears){
    constexpr float kMostRpm=9100,kFull=64;
    return {static_cast<float>(s[0]>>8)/255.0f*kMostRpm,{part_of(s[1],kFull),part_of(s[2],kFull)},part_of(s[3],kLoudest),{part_of(s[4],kLoudest),part_of(s[5],kLoudest)},part_of(s[6],static_cast<float>(gears))};
}

void update_engine_sound_test(EngineSoundTest& s,const Desk& d,const EngineSoundInput& in,EngineSoundHelp& h){
    constexpr int kFirstGameCars=22;                        // the list of the first version of the game is still used here, with its numbers of gears
    h.set_music(in.music);
    switch(s.step){
    case 0:h.load(s.car);++s.step;break;
    case 1:
        h.play(in);
        if(d.first.hits(kShot1)){++s.step;if(++s.car>=kFirstGameCars)s.car=0;}
        break;
    case 2:h.unload();s.step=0;break;
    }
}

void update_test_run(std::int32_t& step,const Desk& d,TestRunHelp& h){
    const bool start=d.first.hits(kStart);
    h.set_progress();
    switch(static_cast<TestRunStep>(step)){
    case TestRunStep::FirstMoment:h.play();h.follow_with_camera();if(start){++step;h.remember_cars();}break;
    case TestRunStep::SecondMoment:h.play();if(start){h.start_blending();++step;}break;
    case TestRunStep::Blending:{const int now=h.blend();if(now==1)h.next_exposure();else if(now==2)++step;break;}
    case TestRunStep::Page:h.show_page();if(start)h.grab_screen();break;
    }
}

void browse_pictures(PictureBrowser& b,const Desk& d,bool folders_open){
    if(d.second.hits(kShot1))b.one_by_one=b.one_by_one==1?0:1;                // or all of them at their places
    if(folders_open)return;
    if(d.second.hits(kLeft)&&++b.item>=b.count[b.list]){if(++b.list>1)b.list=0;b.item=0;}
    if(d.second.hits(kRight)&&--b.item<0){if(--b.list<0)b.list=1;b.item=b.count[b.list]-1;}
}

void update_talk_scene(const Desk& d,TalkHelp& h){
    if(d.first.hits(kStart))h.hurry();
    h.update();
    if(h.said_everything())h.end_talk();
    if(h.gone())h.next_screen();
}
}   // namespace idas3
