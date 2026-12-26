// The little language the rivals' dialogue is written in.
#pragma once
#include "rivals.h"

namespace idas3 {

// A script is a list of rows. A row starting with a letter below is a command, any other row is a line of text.
//
//   C n   speaker n: new name plate, empty text box, all pictures away
//   P n   show picture n              P     go on with the next picture, if one was shown already
//   K n   take picture n away and empty the text box
//   R     from here on, the next picture may move once the text up to here has been read out
//   W n   stay for n updates          W 0   stay for as long as the text deserves: 40 updates and 4 per letter
//   D     normal letter size          N     go on at the next update          E   the end
//   M     the name of the player's car     U   the player's name     _   how many times you jumped
//
// Conditions come in groups. Every row that is true switches the group on; a row with only the letter closes the group, and if
// nothing was true the script jumps to the row with the closing letter.
//
//      B 5        if the car is number 5
//      B 7        or number 7
//      B          then
//      ...        these rows
//      b          up to here
//
//   B b  the player's car is n              X    (closed by B) any car except those listed
//   V v  rival n was beaten before          Y y  never beaten
//   L l  lost to rival n before             H h  raced rival n before          F f  never raced
//   T t  tuning level is n                  O o  at least n
//   [ ]  tuning course is n                 ( )  colour is n
//            (the course kept on the card as "partsCrs": 0C31CA34 is what write_card stores there)
//   G g  the friend who has come along is n S s  in the last race the rival was 25 m behind (1) or not (0)
//            (0 to 6, drawn by lot when the talk is loaded, and only seen before and after Takumi's second race: ../panels/talk_files.h)
//   I i  light wall hits are n              < >  at least n
//   A a  blind attack: 1 yes, 0 no          $ #  oil and then a wall: 1 yes, 0 no
//   @ !  course n is cleared                { }  not cleared
//   / |  Bunta level 15 on course n         + -  below 15
//   Q q  at least n rivals beaten           Z z  exactly n
//   J n  0: only if you did not jump, 1: only if you did. This one has no group: it applies up to j.
struct Conditions {std::int32_t car,beaten,lost,raced,tuning,cheer,far_behind,never_raced,exactly_beaten,at_least_beaten,never_beaten,
    tuning_at_least,wall_hits,tuning_course,colour,cleared,wall_hits_at_least,top_level,below_top,blind_attack,oil_crash;};     // object + 180

struct DialogueState {                  // part of the dialogue object
    std::int32_t row;                   // object +  40
    std::uint8_t ended;                 // object +  50
    std::int32_t speaker;               // object +  54
    std::int32_t showing[10];           // object + 14C  pictures
    std::int32_t may_move,letters_first;// object + 178  set by R
    Conditions on;                      // object + 180
    std::int32_t player_car,picture;    // object + 1D4
    float letter_size;                  // object + 22C
    std::uint8_t picture_changed,next_picture;              // object + 258
};
struct DialogueFacts {
    const RivalRecords& records;
    const FinishNotes& last_race;
    const std::int32_t* bunta_level;
    std::uint32_t flags;
    int tuning_level,tuning_course,colour,name_length;      // 0C31CA40, 0C31CA34, 0C31C9DC, 0C31C9E8
};
struct DialogueBox {
    virtual void new_speaker(int speaker)=0;
    virtual void empty_text()=0;
    virtual void empty_name()=0;
    virtual void start_line(int speaker)=0;                 // before the first text after the script was entered
    virtual void text(int row)=0;
    virtual void car_name(int car)=0;
    virtual void player_name()=0;
    virtual void no_player_name()=0;
    virtual void jump_count(int jumps)=0;
    virtual void stay(int updates)=0;
    virtual void normal_size()=0;
    virtual int letters()=0;                                // in the text box so far
protected:
    ~DialogueBox()=default;
};
enum class ScriptRun {Play,FindFirstPicture};
// Reads rows until something has to be shown. FindFirstPicture reads on until it meets a picture and returns its number, or -1.
int run_script(DialogueState& d,const char* const* rows,const DialogueFacts& facts,DialogueBox& box,ScriptRun mode);     // 0C0F6D40
}   // namespace idas3
