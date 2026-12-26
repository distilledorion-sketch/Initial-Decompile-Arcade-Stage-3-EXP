// The data on a player's card (the third version, made by this game) and how it is read back.
//
// The field names in capitals or quotes are the original's own: a debugging routine that lists every field was left in the program.
#pragma once
#include "player_data.h"
#include "../rules/race_flow.h"

namespace idas3 {

#pragma pack(push,1)
struct Card {                           // 196 bytes; the last one is not written to the card
    std::uint32_t points;               //   0
    std::uint8_t name[5];               //   4
    std::uint8_t rivals[8];             //   9  two bits each: 0 not met, 1 lost only, 2 beaten once, 3 beaten more often
    std::uint8_t unused_17[3];
    std::uint32_t times[36];            //  20  a stream of bits, see course_times.cpp
    std::uint32_t bunta_level;          // 164  four bits for each of eight courses  "b_lv_ez", nm, hd, df, vh, uh, sy, tu
    // 168
    std::uint32_t course_printed:9;     //      "conqPrt"
    std::uint32_t outside_view:1;       //      "objeye"
    std::uint32_t colour:3;             //      "color"
    std::uint32_t tuning_course:3;      //      "partsCrs"
    std::uint32_t tuning_step:6;        //      "partsSeq"
    std::uint32_t player_number:10;     //      "key"
    // 172
    std::uint32_t night_dry:24;         //      "isNight_v3_1"  one bit per course variant: the best time was driven at night
    std::uint32_t car:6;                //      "carMdlID"
    std::uint32_t retired:1;            //      "unusable"
    std::uint32_t tuning_done:1;        //      "tunecomp"
    // 176
    std::uint32_t maintenance_done:1;   //      "maintcomp"
    std::uint32_t local_version:3;      //      "lcl_ver"
    std::uint32_t ero:1;                //      "ero"
    std::uint32_t versus_points:7;      //      "vs_exp"
    std::uint32_t wins:10;              //      "win"
    std::uint32_t losses:10;            //      "lose"
    // 180
    std::uint32_t level:7;              //      "level"
    std::uint32_t run:7;                //      "win_cont"
    std::uint32_t manual:1;             //      "isManual"
    std::uint32_t shop_visits:2;        //      "wheelcnt"
    std::uint32_t music_set:2;          //      "bgm"
    std::uint32_t music:4;              //      "bgm_num"
    std::uint32_t navigator:2;          //      "navi"
    std::uint32_t steering:4;           //      "steering"
    std::uint32_t time_display:1;       //      "timedisp"
    std::uint32_t may_give_up:1;        //      "forceend"
    std::uint32_t tuning_off:1;         //      "tunedoff"
    // 184
    std::uint32_t front_spoiler:3,bonnet:3,mirrors:3,side_skirts:3,rear_bumper:3,rear_wing:3,muffler:3,wheels:3,sticker:3;    // fsp bon mir ... stk
    std::uint32_t stars_printed:5;      //      "dr_level"
    // 188
    std::uint32_t best_level:5;         //      "vslv_max"
    std::uint32_t table:3;              //      "use_tbl"  always 1
    std::uint32_t extra_1:1,extra_2:1;  //      "e1" "e2"
    std::uint32_t uses_left:7;          //      "useNum"
    std::uint32_t engine:6;             //      "pow"
    std::uint32_t round:4;              //      "round"
    std::uint32_t shop_offer:5;         //      "wheelid"
    std::uint16_t night_rest;           // 192  "isNight_v3_2"  the last twelve course variants
    std::uint16_t reserved;             // 194
};
#pragma pack(pop)
static_assert(sizeof(Card)==196&&offsetof(Card,times)==20&&offsetof(Card,night_rest)==192);

struct SectionShares {const std::int32_t (*share)[2][4];};                      // 0C2A655C  by course and direction: how long each section usually is

void write_card(Card& c,PlayerData& p,const SectionShares& s);                   // 0C1AA3C0; also sorts p.recent
void choose_maker(PlayerData& p,int car);                                        // 0C133DE0, 0C1338C0
using CabinetTimes=CourseRecords[9][2][2][2];               // by course, direction, wet, and without or with a card
void read_card(PlayerData& p,Card& c,const SectionShares& s,const CabinetTimes& cabinet);           // 0C1AAA20

// ---- Times (course_times.cpp) -------------------------------------------------------------------------------------------------------
constexpr int kSections[9]={3,4,4,4,4,4,4,4,4};             // 0C2A6538
std::uint32_t pack_section(std::uint32_t value,std::uint32_t total,int sections,int bits);          // 0C1669E0
std::uint32_t unpack_section(std::uint32_t code,std::uint32_t total,int sections,int bits);         // 0C1670E0
void write_times(Card& c,PlayerData& p,const SectionShares& s);                  // 0C1AB140
void read_times(PlayerData& p,Card& c,const SectionShares& s);                   // 0C1AB9C0
void restore_section_times(PlayerData& p,const CabinetTimes& cabinet);           // 0C167220
}   // namespace idas3
