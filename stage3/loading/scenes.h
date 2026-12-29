// The loading screens, and how a scene is put together while something else is shown. See README.md.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

// ---- The loading screen before a race -------------------------------------------------------------------------------------------------
// The story (AVisit..., 0C090040), time attack (0C07C2E0) and the Bunta Challenge (HLoadBuntaCrs, 0C186C00) each have their own copy. Two cabinets also wait for
// each other there: update_linked_loading() in versus/link.h.

struct LoadingScreen {std::int32_t updates;bool loaded;};
struct LoadingScreenOutput {
    virtual void load_race()=0;                             // build_race() in race.h; the picture freezes until it is done
    virtual void leave()=0;                                 // the race begins with its standby
    virtual void draw(int darkness)=0;                      // the picture under a black sheet: 0 clear, 255 black
protected:
    ~LoadingScreenOutput()=default;
};
constexpr int kFadeUpdates=30;
constexpr int kStoryStay=30,kOtherStay=33;                  // the story leaves three updates earlier
void update_loading_screen(LoadingScreen& s,int stay,LoadingScreenOutput& out);

// The same screens as they lie in memory. The story's is four bytes ahead of the other two.
struct StoryLoadingInMemory {           // AVisitCourseLoading, 448 bytes
    std::uint8_t unknown_0[80];
    std::uint32_t race;                 //  80  what is told to build the race
    std::uint32_t pictures[2];          //  84  iSprPol
    std::uint32_t cover;                //  92  the black sheet
    std::uint8_t unknown_96[152];
    std::int32_t view_angle;            // 248  handed to the pictures by the routine that sets a sheet's angle of view (0C1458C0, panels/sprites.h)
    std::uint8_t unknown_252[84];
    std::int32_t updates;               // 336  LoadingScreen
    std::uint8_t loaded,unknown_341[107];
};
struct OtherLoadingInMemory {           // ALoadTACrs (352 bytes) and HLoadBuntaCrs
    std::uint8_t unknown_0[84];
    std::uint32_t race;                 //  84
    std::uint32_t pictures[2];          //  88
    std::uint32_t cover;                //  96
    std::uint8_t unknown_100[152];
    std::int32_t view_angle;            // 252  the same
    std::uint8_t unknown_256[84];
    std::int32_t updates;               // 340
    std::uint8_t loaded,unknown_345[7];
};
static_assert(sizeof(StoryLoadingInMemory)==448&&offsetof(StoryLoadingInMemory,updates)==336&&sizeof(OtherLoadingInMemory)==352&&offsetof(OtherLoadingInMemory,updates)==340);

// Thirteen pictures, /driveA/model/loading/load00 to load12. Number 9 is never shown; if it is asked for, number 10 comes instead (0C16CD80).
constexpr int kLoadingPictures=13,kTakumiPicture=12;        // 12: only before the last race against Takumi, rival 29
int loading_picture(int wanted);                            // 0C16CD80  what is really shown
int random_loading_picture(int random);                     // 0C16CD20
inline int story_loading_picture(int rival,int random){return rival==29?kTakumiPicture:random_loading_picture(random);}

// ---- A race from a recording ----------------------------------------------------------------------------------------------------------
// iADemo and everything built on it: the film, the replay of the last race (iReplayScene), the live picture of the linked cabinet (ARelay), the ending. 0C0E49A0

enum class FileStatus : std::int32_t {NotYet=0,Here=1};     // 2 and 3: an error. The original prints "BREAK" and goes on waiting, so the screen would stay as it is
struct SceneLoading {std::int32_t step,car;};
struct SceneLoader {
    virtual void start_course()=0;                          // from the title of the recording, RecordingTitle in race.h
    virtual FileStatus course()=0;
    virtual void choose_direction()=0;
    virtual void start_car(int car)=0;
    virtual FileStatus car(int car)=0;
    virtual void keep_as_main_car(int car)=0;               // the first two are the ones that the cameras and the recording mean
    virtual void dress_cars()=0;                            // 0C0E1E00
    virtual void start_reflections()=0;                     // AEnvMgr
    virtual bool reflections()=0;
protected:
    ~SceneLoader()=default;
};
bool continue_scene(SceneLoading& s,int cars,SceneLoader& loader);          // once per update; true: everything is there

// ---- Models that several menus share --------------------------------------------------------------------------------------------------
// The original's class is krSelMgr ("krSelMgr::unloadModel" and so on in its debug texts).

constexpr int kSharedModels=33;                             // names at 0C2A9648 and 0C2A9C78
struct ModelStore {
    virtual std::uint32_t load(int model)=0;                // 0C1BB480  the game waits for the disc
    virtual void unload(int model)=0;                       // 0C1BB640
protected:
    ~ModelStore()=default;
};
struct SharedModels {
    std::int32_t users[kSharedModels];                      // +4
    std::uint32_t model[kSharedModels];                     // +136  0 = not in memory
    void acquire(int i,bool later,ModelStore& s);           // 0C1BB720
    std::uint32_t get(int i,ModelStore& s);                 // 0C1BB6E0
    void release(int i,ModelStore& s);                      // 0C1BB780
    void delay_all(ModelStore& s);                          // 0C1BB860
};
}   // namespace idas3
