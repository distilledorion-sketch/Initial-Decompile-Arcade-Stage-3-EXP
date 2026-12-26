// Two more pages made of models: choosing one of a car's tuning courses, and typing the name on a new card.
#pragma once
#include "choices.h"

namespace idas3 {

// ---- The tuning course ---------------------------------------------------------------------------------------------------- class d3t_PartsCrsDisp
struct TuningPage {                     // from +424
    std::int32_t courses,selected;      // the car has 3 to 5
    std::int32_t makers[3];             // whose parts the selected course has, -1 = none; numbers of the logos
    std::int32_t rival;                 // the opponent whose car is built like that, or -1
    std::int32_t unknown_24;
    float confirmed;std::int32_t updates;
    std::uint32_t notice,shade_colours;
    std::uint8_t kinds[14],unknown_58,last_kind;            // which of 15 kinds of parts are in it
};
struct TuningPageData {const std::int32_t *faces,*names;};  // 0C2A6EBC, 0C2A6F38, by rival. Somebody you meet twice has only one face here
void select_tuning_course(TuningPage& p,int course);        // 0C1AF560
void set_tuning_makers(TuningPage& p,int first,int second,int third);               // 0C1AF5A0
void set_tuning_rival(TuningPage& p,int rival);             // 0C1AF640
void set_tuning_confirmed(TuningPage& p,float confirmed);   // 0C1AF660
void draw_tuning_page(TuningPage& p,const TuningPageData& d,MenuPages& out);        // 0C1AF680
void place_tuning_marks(int courses,float places[5]);       // 0C1B0800  for an EntryMark on this page

// ---- The name -------------------------------------------------------------------------------------------------------------- class d3t_NameEntryDisp
struct Fader;
struct NamePage {                       // from +412
    std::int32_t key;                   // 0..62, the key under the cursor
    std::int32_t letters_shown;         // 0 katakana, 1 hiragana, 2 Latin
    std::uint32_t unknown_8[3];
    float unknown_20[3];
    std::int32_t letters[5],count;      // -1 = not typed yet
};
struct LetterPicture {int model;float left,top,right,bottom;};                      // of the picture, 0..1; the picture repeats
LetterPicture letter_picture(int letter);                   // 0C1B1820
struct NameStage : MenuStage {
    virtual void show_transparent(MenuModel m,Placement at,int opacity)=0;          // 0..255
    virtual void letter(const LetterPicture& p,Placement at)=0;                     // in the colour chosen for the name (iMdlEdit)
protected:
    ~NameStage()=default;
};
struct KeyPlace {float x,y,unknown;};                       // 0C33FCE0
void draw_name_page(NamePage& p,Fader& x,Fader& y,float& pulse,const KeyPlace* keys,NameStage& out);        // 0C1B1300
}   // namespace idas3
