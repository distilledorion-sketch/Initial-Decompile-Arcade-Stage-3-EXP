// A talk with a rival begins: which place is behind him, which pictures are fetched, who has come along, and how one talk is exchanged for another.
// What happens then is in talk.h; which talk it is, in story/screens.h.
#pragma once
#include "talk.h"
#include <cstddef>
#include <cstdint>

namespace idas3 {

constexpr int kNoRival=-1,kFinalTakumi=29,kBuntaChallenger=31,kFriends=7,kNobody=5;

struct TalkPlace {                                          // iRivalScene, from +368
    std::int32_t rival,talk;                                // 368  a Talk
    std::int32_t view;                                      // 376  number of the view, see view_number()
    std::int32_t course;                                    // 380
    std::int32_t wet,night;                                 // 384
};
// Every rival talks at his own course, and by day or by night as the program's lists say: not as you will race him, but nearly always the same (?). Only the weather is handed in.
struct TalkPlaces {const std::int32_t *course,*night;};     // by rival; in the program 0C2637F8 and 0C263874
TalkPlace place_of_talk(int rival,int talk,bool wet,const TalkPlaces& places);        // part of 0C0F8780
TalkPlace place_of_bunta_talk(int talk,int course);         // part of 0C0F88C0  always at night and dry; has a set of views of its own
int view_number(int course,bool night,bool wet);            // four for each course
bool is_special_rival(int rival);                           // Kyoko and Ryosuke's second race: sets kSpecialRival (story/rivals.h) here, too

// Names of files without "pol" (models) and "tex" (pictures) at the end. All of them are fetched while the talk before is still on the screen.
struct TalkFiles {char driver[128],view[128],along[128];};  // along: empty if nobody has come along
// The driver has one set of pictures for all his talks. A view exists for day and night, dry and rain; the snow on Akina has only one.
// `lot` is a random number. It decides which of seven friends has come along to Takumi's second race, but five of them is nobody. It is drawn for every rival, and the
// scripts of the talks can ask for it (`G`); only here somebody is seen.
struct FriendAlong {std::int8_t who;bool seen;};
FriendAlong draw_friend(int rival,int lot);                 // part of 0C0F8B00; 0C31CE45, the developers' "RVLDAT_CHEER"
void name_talk_files(TalkFiles& f,const TalkPlace& p,const char* rival_name,FriendAlong along);              // 0C0F8B00, 0C0F9A00; 0C31ABE4
// Five drivers use one more bank of colours for their pictures: Itsuki, Kenta, Keisuke, Nakazato, Nobuhiko. -1 = none
int extra_colours(int rival);

// The next talk with the same rival: the pictures of driver and view stay loaded, only the row of pictures and the text start again.
struct TalkExchange {
    virtual void throw_away_pictures()=0;                   // the scene's list of pictures and the text
    virtual void throw_away_text()=0;
    virtual void make_pictures(const TalkPlace& p)=0;       // 0C0F4660
    virtual void make_text(const TalkPlace& p)=0;           // 0C0F5F40, reads the script up to its first picture
    virtual int first_picture()=0;                          // 0C0F8160
    virtual void choose_picture(int picture)=0;             // 0C0F4B40
    virtual void show_picture()=0;                          // 0C0F4BC0
protected:
    ~TalkExchange()=default;
};
void exchange_talk(TalkPlace& p,RivalScene& s,PictureMemory& memory,int next,TalkExchange& out);              // 0C0FA5E0, 0C0FAA40

// Talks come in sevens: first meeting, after a defeat, after a win (story/screens.h). The second of each seven, what he says if you do not want to race him, was never written.
// The whole scene as it lies in memory.
struct RivalSceneInMemory {             // iRivalScene, 512 bytes
    std::uint32_t unknown_0[5];
    std::uint32_t state;                //  20  of the part of the sequence; 8 = over
    std::uint32_t unknown_24[14];
    std::uint32_t view_front[38];       //  80  the view (iSelView)
    std::int32_t view_angle;            // 232  starts as 8192, an eighth of a turn. Also handed to the texts when they are drawn
    std::uint32_t view_back[28];
    std::uint32_t lights,spot_light,parallel_light,cameras; // 348  ALightManager, ASpotLight, AParallelLight, CCamMgr
    std::uint32_t common_methods;       // 364
    TalkPlace place;                    // 368
    std::uint32_t drivers;              // 392  the sheet with the driver's pictures
    std::int32_t unknown_396;
    std::uint32_t unknown_400,effects;  // 404  the sheet with rain, snow and the frame
    RivalScene scene;                   // 408
};
static_assert(sizeof(RivalSceneInMemory)==512&&offsetof(RivalSceneInMemory,view_angle)==232&&offsetof(RivalSceneInMemory,place)==368&&offsetof(RivalSceneInMemory,scene)==408);

constexpr bool talk_exists(int talk){return talk!=1&&talk!=8&&talk!=15;}                                       // 0C0F4640
}   // namespace idas3
