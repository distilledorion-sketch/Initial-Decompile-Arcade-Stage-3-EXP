// Everything the game remembers about the player while the card is in the machine. The card holds a packed copy of most of it.
#pragma once
#include "../garage/garage.h"
#include "../rules/experience.h"
#include <cstddef>

namespace idas3 {

constexpr int kCourseVariants=36;       // number = (wet ? 18 : 0) + course * 2 + direction
constexpr int kStoryRivalCount=31;
constexpr int kBlank=220;               // the letter code for a space

struct PlayerData {                     // 0C31C99C
    std::int32_t unknown_0[4];          //    0  the race being set up, see story/rivals.h
    std::int32_t car;                   //   16
    std::int32_t unknown_20[5];
    std::int32_t maker;                 //   40
    std::int32_t name[5];               //   44  letter codes
    std::int32_t colour,manual;         //   64  manual: 0 = automatic
    std::uint32_t points;               //   72
    std::int32_t name_length;           //   76
    std::int32_t beaten_in_course[9];   //   80  rivals beaten without a gap, by course
    std::uint8_t rivals[31];            //  116  wins in the high half, losses in the low half
    std::uint8_t unknown_147;
    std::int32_t round;                 //  148  times the whole story was finished, 0 to 7
    Parts parts;                        //  152
    std::uint8_t unknown_167[9];
    std::int32_t best_time[36];         //  176  0C31CA4C
    std::int32_t at_night[36];          //  320  whether that time was driven at night
    PlayerRecord versus;                //  464
    std::int32_t star_rank;             //  496  0 to 30
    std::int32_t section_time[36][3];   //  500  0C31CB90
    std::int32_t unknown_932[28];
    std::uint8_t recent[36];            // 1044  0C31CDB0  course variants, the last ones driven first
    std::int32_t bunta_level[8];        // 1080  0C31CDD4
    std::int32_t unknown_1112[2];       // 1112  always 0. A race on the snow (course 8) reads the first as if it were a ninth bunta_level: loading/race.cpp, 0C182A60
    std::int32_t highest_bunta_level;   // 1120
    std::int32_t printing_star,more_stars;                  // 1124
    std::int32_t stars_printed;         // 1132  the stars on the front of the card
    std::int32_t unknown_1136;
    std::int32_t uses_left;             // 1140  0C31CE10
    std::uint8_t course_printed[9];     // 1144  0C31CE14  the course names on the front of the card
    std::uint8_t unknown_1153[7];
    std::int32_t player_number;         // 1160  0C31CE24  0 to 999, drawn when the card was made; the original calls it "key"
    std::int32_t maker_cars,maker_choice,maker_first_car;   // 1164  for choosing a car: how many this maker has, which one, the first
    std::int32_t menu_time;             // 1176  0C31CE34  updates left to choose something
    std::uint32_t flags;                // 1180  0C31CE38
    std::uint8_t options[7];            // 1184  0C31CE3C  see CardOption
    std::uint8_t unknown_1191;
    std::uint8_t renewal;               // 1192  0C31CE44  why the card is replaced: 1 = used up, 2 = it is from the second version
    std::uint8_t unknown_1193[27];
    std::int32_t local_version;         // 1220  0C31CE60
    std::int32_t unknown_1224;
};
static_assert(sizeof(PlayerData)==1228);
enum CardOption {kMusicSet,kMusic,kNavigator,kSteering,kTimeDisplay,kMayGiveUp,kTuningOff};
enum : std::uint32_t {                 // in `flags`, the ones that are kept on the card
    kOutsideView=0x80,                  // the view without the mirror. VIEW CHANGE in a race sets and clears it (0C068000 on); a new game clears it unless the operator's setting says otherwise (0C050000 on), so the view with the mirror is the default
    kRetired=0x200,                     // this card has been replaced by a new one and cannot be used any more
    kTuningDone=0x400,kMaintenanceDone=0x800,
    kEro=0x10000                        // the original's name: the driver's name was on the list of forbidden ones and has been replaced
};
#define IDAS3_PLAYER(member,offset) static_assert(offsetof(PlayerData,member)==offset)
IDAS3_PLAYER(name,44);IDAS3_PLAYER(rivals,116);IDAS3_PLAYER(round,148);IDAS3_PLAYER(parts,152);IDAS3_PLAYER(best_time,176);IDAS3_PLAYER(versus,464);
IDAS3_PLAYER(star_rank,496);IDAS3_PLAYER(section_time,500);IDAS3_PLAYER(recent,1044);IDAS3_PLAYER(bunta_level,1080);IDAS3_PLAYER(uses_left,1140);
IDAS3_PLAYER(course_printed,1144);IDAS3_PLAYER(player_number,1160);IDAS3_PLAYER(flags,1180);IDAS3_PLAYER(options,1184);IDAS3_PLAYER(renewal,1192);
IDAS3_PLAYER(local_version,1220);
#undef IDAS3_PLAYER

inline int variant_of(int course,int direction,int wet){return course*2+direction+wet*18;}   // 0C134820
}   // namespace idas3
