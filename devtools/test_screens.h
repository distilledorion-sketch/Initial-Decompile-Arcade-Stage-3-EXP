// The small test screens of the developer menu. What they show and which button does what is in README.md; the names in brackets are the entries of the menu.
#pragma once
#include "desk.h"

namespace idas3 {

// ---- yEngineTest ("Yama EngineTest"): drive any car on the first course ----------------------------------------------------------------------------------
struct EngineTest {std::int32_t engine_level,tuning_course,car,step;};      // from 424 bytes into the object. Level and course: 0 to 5
enum EngineTestStep : std::int32_t {kChoosing,kStartingRace,kDrivingTest};
struct EngineTestHelp {
    virtual void show_cars(int chosen)=0;                   // the list of 35 names
    virtual void start_race(bool manual,bool own_look)=0;   // course 0, forwards, by day, dry. own_look: the car is drawn from the screen's own memory (?)
    virtual void update_race()=0;                           // without phases, clock or opponent
    virtual void set_music(int volume)=0;
protected:
    ~EngineTestHelp()=default;
};
void update_engine_test(EngineTest& e,const Desk& d,std::uint16_t fourth_lever,EngineTestHelp& h);           // 0C1BCB80

// ---- iUserTest9 ("Sound Test"): 18 recordings and 39 tunes -------------------------------------------------------------------------------------------------
struct SoundTest {                      // from 24 bytes into the object
    std::int32_t tunes;                 //  24  0 the recordings ("stream"), 1 the tunes ("MIDI")
    std::uint32_t unknown_28[6];
    std::int32_t tune,recording;        //  52
    std::uint32_t unknown_60[3];
    std::int32_t tune_volume,recording_volume;              //  72
    std::uint8_t just_changed;          //  80  the volume is sent once more in the next update
};
struct SoundTestHelp {
    virtual std::int16_t& volume_of(bool tune,int number)=0;                // in the program's own lists: a change stays until the power goes off
    virtual void play_tune(int number)=0;                   // 0C141EC0, 0C142FC0
    virtual void stop_tune()=0;                             // 0C143140
    virtual void set_tune_volume(int volume)=0;             // 0C143100
    virtual void play_recording(int number)=0;              // 0C141CC0
    virtual void start_recording()=0;                       // 0C141D40
    virtual void stop_recording()=0;                        // 0C141D80
    virtual void set_recording_volume(int volume)=0;        // 0C141E40
protected:
    ~SoundTestHelp()=default;
};
constexpr int kRecordings=18,kTunes=39;
void update_sound_test(SoundTest& s,const Desk& d,SoundTestHelp& h);        // 0C1522A0

// ---- iUserTestD ("Engine Test"): the engine's sound by hand, with seven sliders ------------------------------------------------------------------------------
struct EngineSoundTest {std::int32_t step,car;};                            // from 28 bytes into the object. step: 0 load, 1 play, 2 the next car
struct EngineSoundInput {float rpm;int volume[2],music,turbo[2],gear;};     // what seven of the sliders mean
EngineSoundInput read_sliders(const std::uint16_t (&sliders)[8],int gears);
struct EngineSoundHelp {
    virtual void load(int car)=0;
    virtual void play(const EngineSoundInput& in)=0;        // 0C0C4360, see sound/. turbo ("tb0", "tb1") goes to an empty routine
    virtual void unload()=0;
    virtual void set_music(int volume)=0;
protected:
    ~EngineSoundHelp()=default;
};
void update_engine_sound_test(EngineSoundTest& s,const Desk& d,const EngineSoundInput& in,EngineSoundHelp& h);                 // 0C1531E0

// ---- iTestRun ("Test Run"): a recorded race, and the manga picture (manga.h) ----------------------------------------------------------------------------------
enum class TestRunStep : std::int32_t {FirstMoment,SecondMoment,Blending,Page};
struct TestRunHelp {
    virtual void set_progress()=0;                          // for the cameras beside the road
    virtual void play()=0;                                  // the next frame of the recording; from the beginning when it is over
    virtual void follow_with_camera()=0;                    // 0C0D6DA0
    virtual void remember_cars()=0;                         // 0C0D6920
    virtual void start_blending()=0;                        // 0C0D6BC0
    virtual int blend()=0;                                  // 0C0D6EA0  0 waits, 1 the next exposure, 2 finished
    virtual void next_exposure()=0;                         // 0C0D6E40
    virtual void show_page()=0;                             // 0C0D76A0
    virtual void grab_screen()=0;                           // 0C0D7700  takes what is on the screen and makes it grey
protected:
    ~TestRunHelp()=default;
};
void update_test_run(std::int32_t& step,const Desk& d,TestRunHelp& h);      // 0C14F9C0

// ---- CSpriteViewer ("Sprite Viewer"): every folder with pictures, and the shapes that belong to them -----------------------------------------------------------
struct PictureBrowser {std::int32_t count[2],item,list,one_by_one;};        // from 568 bytes into the object. list and count: 0 pictures, 1 shapes
void browse_pictures(PictureBrowser& b,const Desk& d,bool folders_open);    // part of 0C1473C0. SHOT1 opens the list of folders (window_menu.h)

// ---- TestUserSeq ("Rom Data Check"): what is on the cartridge board -----------------------------------------------------------------------------------------------
// Reads 32 bytes at eight places behind the disc image's beginning (0, 64, 128, 192 MB, and just before and after 240 MB and 242.8 MB) and shows them as they come
// and with the bytes turned round. The last two places are the end of the image: 124,314 sectors. 0C176D20 reads, 0C176DE0 shows.
constexpr std::uint32_t turned_round(std::uint32_t v){return v<<24|(v&0xff00)<<8|(v>>8&0xff00)|v>>24;}

// ---- AiRivalScene: the talk before and after a race as "Rival Scene Test" uses it, and the story too ------------------------------------------------------------
enum TalkScene {kFirstMeeting=0,kAfterADefeat=7,kAfterAVictory=14};         // the first of seven scenes each: FIRST_MEET .., LOST_MEET .., WON_MEET ..; 21 to 23 are TIMEUP
constexpr TalkScene first_scene(int wins,int defeats){return wins?kAfterAVictory:defeats?kAfterADefeat:kFirstMeeting;}               // in 0C051CE0
struct TalkHelp {
    virtual void hurry()=0;                                 // 0C0FAD20
    virtual void update()=0;
    virtual bool said_everything()=0;
    virtual void end_talk()=0;                              // also fades the tune
    virtual bool gone()=0;
    virtual void next_screen()=0;
protected:
    ~TalkHelp()=default;
};
void update_talk_scene(const Desk& d,TalkHelp& h);                          // 0C051EE0
}   // namespace idas3
