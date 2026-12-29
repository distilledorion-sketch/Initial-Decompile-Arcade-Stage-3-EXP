// A rival talks: the picture of the driver in front of a view of the course, the text below, the name that slides in. iRivalScene in the original.
// The words and what they depend on are in story/script.h; when the scene is on is in story/screens.cpp.
//
// From back to front: the view of the course, the driver, rain or snow, the text and the speaker's name, the name sign, a frame of two pictures,
// black for fading.
//
// Worth knowing:
// - Holding VIEW CHANGE lets the text run seven times as fast. START ends the talk.
// - The faces do not move. Another expression is another picture, and while it is exchanged the scene is empty for two updates: the memory for
//   pictures holds only one driver and one view, so the old one is thrown out first.
// - Of the 356 pictures 27 move up or down slowly while you read, for two to five seconds. Moving sideways is possible, but no picture does it. In
//   two pictures the view rushes past endlessly behind the driver. There the driver should stop after three seconds, but a mistake lets him drift on
//   as long as the picture stays.
// - Snow falls only on snowy Akina, 200 flakes. Rain is ten streaks at ten new random places in every update, and only in front of views that
//   have it noted. The original means to turn every streak by a random angle, but the routine that draws a picture starts afresh, so all stay as
//   they are.
// - Two leftovers of another design: ten boxes that unroll behind the text (iRivalScroll) are kept, moved out of sight in every step and never
//   drawn, and every picture still has a list of places for them.
#pragma once
#include "../story/script.h"
#include "pictures.h"

namespace idas3 {

struct RandomUnit {virtual float unit()=0;virtual int angle()=0;protected:~RandomUnit()=default;};                   // 0C1F9EA0 0 to 1, 0C1F9E60 0 to 32767

// ---- The text appears letter by letter
// --------------------------------------------------------------------------------------------------------------
struct TalkText {                                           // part of iFontTalk, from +52
    std::int32_t letters,unknown_56[10];                    //  52  in the box
    std::int32_t shown;                                     //  96
    std::int32_t updates_per_letter,unknown_104;            // 100
    std::int32_t updates;                                   // 108
    std::int32_t pause_after[30],pause_for[30];             // 112  "W n" in the script: after so many letters wait so long
    std::int32_t pause,pauses;                              // 352
};
static_assert(sizeof(TalkText)==308);
void read_out(TalkText& t,bool view_held);                  // 0C0C6FE0
bool still_reading(TalkText& t,bool view_held);             // 0C0C6FA0  one step, and whether anything is left

// ---- A talk
// ------------------------------------------------------------------------------------------------------------------------------------------
struct Talk {                                               // iTalkObj, 604 bytes
    std::uint32_t methods,boxes[10],rows,fonts,text,name,speaker_names;              // rows: the script. text and name: iFontTalk
    std::int32_t row,updates,all_updates,phase;             //  64
    std::uint8_t ended,unknown_81[3];                       //  80
    std::int32_t speaker;                                   //  84  "C n"
    float unknown_88,text_end[10][3],text_start[10][3];     //  88  around the text of each box, which takes its size from them
    std::int32_t showing[10],boxes_showing;                 // 332
    std::int32_t name_sign,letters_first;                   // 376  "R": slide the name sign in once this many letters are out
    Conditions met;                                         // 384  the groups of conditions that are on
    std::int32_t player_car;                                // 468
    std::int32_t picture;                                   // 472  "P n"
    std::int32_t box_x[10],box_y[10];                       // 476
    float letter_size;                                      // 556  1 = normal
    std::int32_t moving[10];                                // 560
    std::uint8_t picture_changed,next_picture,unknown_602[2];                       // 600
};
static_assert(sizeof(Talk)==604);
enum class TalkEvent {None,NameSign,NewPicture,Over,NextPicture};
struct TalkOut {
    virtual void run_script()=0;                            // run_script() in story/script.h: reads on until there is something to show
    virtual void put_box_away(int box)=0;                   // to pixel (3000, 3000)
    virtual bool box_still_moves(int box)=0;
    virtual bool still_reading()=0;
    virtual int letters_shown()=0;
    virtual void empty_text()=0;
    virtual void empty_name()=0;
protected:
    ~TalkOut()=default;
};
TalkEvent update_talk(Talk& t,TalkOut& out);                // 0C0F69E0

// ---- The pictures
// ------------------------------------------------------------------------------------------------------------------------------------
enum class Movement : std::int32_t {Still,Sideways,UpAndDown,EndlessSideways,EndlessUpAndDown};
struct TalkPicture {                                        // 44 bytes. 0C31A008 has a list for each of the 32 speakers
    std::int32_t driver,view;                               //  0  -1 = the first
    std::int32_t start,end;                                 //  8  updates between which it moves
    Movement movement;                                      // 16
    float driver_from,driver_to,view_from,view_to;          // 20  pixels, away from the usual place
    std::uint32_t box_places;std::int32_t box_place_count;  // 36  only read
};
struct ShownPicture {                                       // iRivalMove, 112 bytes
    std::uint8_t unknown_0[16];
    std::int32_t view,driver,rain;                          // 16
    std::uint32_t driver_sheet,view_sheet;                  // 28
    Spot driver_usual,driver_at,view_usual,view_at;         // 36
    std::int32_t updates,phase,start,end;                   // 84
    Movement movement;                                      // 100
    float driver_step,view_step;                            // 104
};
static_assert(sizeof(TalkPicture)==44&&sizeof(ShownPicture)==112);
struct PictureLists {                                       // which picture of a file belongs to a number in the script
    const std::int32_t *driver_numbers,*view_numbers;       // by speaker (0C31A6A8); by course, time and weather (0C31AA5C), can be null
    const std::uint8_t* rain_in_view;                       // 0C31AB88  null when it is dry
    std::uint32_t drivers,more_drivers,views;               // sheets. One speaker's pictures from 13 on are on a second sheet
};
void prepare_picture(ShownPicture& s,const TalkPicture& p,const PictureLists& lists,Sheet& drivers,Sheet& views);                     // 0C0F4D20
void update_movement(ShownPicture& s,Sheet& drivers,Sheet& views);                   // 0C0F53C0

// ---- The scene
// ---------------------------------------------------------------------------------------------------------------------------------------
struct RivalScene {                                         // iRivalScene from +408
    std::int32_t fade,black;                                // 408
    std::uint32_t black_cover;
    std::int32_t phase;                                     // 420  0 fades in, 1 talks, 2 over, 3 fades out
    std::uint32_t pictures;                                 // 424
    std::uint8_t name_sign_on,unknown_429[3];               // 428
    std::uint32_t unknown_432,name_font;char name[24];      // 432  "/driver's name", in two-byte letters
    float name_x,name_step;Spot flake;float name_brake;      // 464  flake: only used while drawing
    std::uint32_t unknown_488,talk,unknown_496[2];          // 488
    std::int32_t car;                                       // 504  the player's car
    std::int32_t hurry;                                     // 508  START was pressed
};
static_assert(sizeof(RivalScene)==104);
struct PictureMemory {std::int32_t delay,picture;};         // 0C31AC68
struct SceneOut {
    virtual TalkEvent update_talk()=0;
    virtual int wanted_picture()=0;                         // Talk::picture
    virtual void load_picture()=0;                          // 0C0F4BC0  throw out the old one, get the new one
    virtual void choose_picture(int picture)=0;             // 0C0F4B40
    virtual void move_picture()=0;                          // update_movement()
    virtual void leave()=0;                                 // the scene is over
protected:
    ~SceneOut()=default;
};
void update_rival_scene(RivalScene& s,PictureMemory& memory,SceneOut& out);          // 0C0FAD60

struct SceneScreen {
    virtual void picture()=0;                               // the driver and the view behind, unless they are being changed
    virtual void rain(Spot at)=0;
    virtual void snow(Spot at,float size)=0;
    virtual void text()=0;                                  // speaker's name and text
    virtual void name_sign(float pixel_x,float pixel_y)=0;
    virtual void frame()=0;
    virtual void black(int opacity)=0;
protected:
    ~SceneScreen()=default;
};
constexpr int kFlakes=200;
void scatter_snow(Spot flakes[kFlakes],RandomUnit& random);                          // 0C0FB360
void draw_rival_scene(const RivalScene& s,bool snowy_akina,bool raining,Spot flakes[kFlakes],RandomUnit& random,SceneScreen& out);   // 0C0FB0C0
}   // namespace idas3
