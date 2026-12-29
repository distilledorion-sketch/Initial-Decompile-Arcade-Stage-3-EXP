// The cards of the first two versions of the game, field by field. This version still contains the routines that wrote them, but nothing calls those any more.
// old_cards.h takes only a few fields from such a card; this is everything they held, for whoever has one and wonders what is on it.
//
// What the third version changed: 36 course variants instead of 24, twelve tuned places more finely, and room for Bunta on eight courses instead of four.
#pragma once
#include "card.h"

namespace idas3 {

constexpr int kFirstRivals=18,kSecondRivals=26,kSecondCourses=6,kSecondVariants=24;         // variants: six courses, two directions, dry and wet
constexpr int kSecondSections[kSecondCourses]={3,4,4,4,4,4};                // 0C28A448

#pragma pack(push,1)
struct FirstCardData {                  // "BFF7", 196 bytes, written by 0C164B80
    std::uint32_t points,name;          //   0  the name: five letters 0 to 77, the first counts 1, the second 78, and so on (0C1658A0)
    std::uint8_t rivals[5],unused_13[3];                    //   8  two bits each: 1 beaten, 2 lost against
    std::uint32_t fitted_0_to_6:14,wheels:3,engine:5,sticker:2,retired:1,tuning_done:1,maintenance_done:1,shop_visits:2,shop_offer:3;     // 16, 0C165A80
    std::int32_t best_time[4][2];       //  20  by course and direction, in clock units: nothing is packed yet
    std::int32_t all_courses;           //  52  best time for all courses in a row
    std::uint16_t wins,losses,level,unused_62;              //  56  against other players
    std::uint32_t course_printed:4,manual:1,colour:3,round:3,tuning_course:2,tuning_step:6,car:5,at_night:8;       //  64  night: one bit per course and direction
    std::uint32_t ero:1,player_number:10,outside_view:1,unused_68:20;       //  68
    std::uint8_t uses_left,unused_73[3];                    //  72
    std::int32_t section_time[22];      //  76  course 0: two per direction, the others three
    std::int32_t unknown_164[7];        // 164  PlayerData::unknown_932, 4 to 10
    std::uint32_t unused_192;
};
struct SecondCardData {                 // "BFS0", 196 bytes, written by 0C165E20
    std::uint32_t points;               //   0  999,999,999 at most
    std::uint8_t name[5],rivals[7];     //   4  rivals as today: 0 not met, 1 lost only, 2 beaten once, 3 more often
    std::uint32_t course_printed:6,manual:1,outside_view:1,unused_16:1,colour:3,tuning_course:3,tuning_step:6,player_number:10,unused_16b:1;  //  16
    std::uint32_t night:24,car:5,ero:1,retired:1,tuning_done:1;             //  20
    std::uint32_t maintenance_done:1,shop_visits:2,unused_24:3,uses_left:6,wins:10,losses:10;                      //  24
    std::uint32_t level:7,run:7,round:3,music_set:2,music:4,navigator:2,steering:4,time_display:1,may_give_up:1,tuning_off:1;     //  28
    std::uint32_t fitted_0_to_7:24,engine:5,sticker:3;      //  32  three bits for each of the first eight places
    std::uint32_t bunta_level:20,stars:5,versus_points:7;   //  36  five bits for each of four courses
    std::uint32_t times[38];            //  40  a stream of bits, see below
    std::uint32_t best_level:5,table:3,extras:2,uses_left_64:1,engine_32:1,round_8:1,shop_offer:5,local_version:4,unused_192:10;    // 192  what no longer fitted elsewhere
};
#pragma pack(pop)
static_assert(sizeof(FirstCardData)==196&&sizeof(SecondCardData)==196&&offsetof(FirstCardData,section_time)==76&&offsetof(SecondCardData,times)==40);

// The times of the second version, 1,190 bits: the number 8 and the eight variants driven last, five bits each; then for every variant, those eight first, its time
// in 19 bits; behind the time of each of the first eight its section times in 17 bits each, packed as today (0C1669E0); at the end the two times for all courses in
// a row in 22 bits. A time is counted from the shortest one that was thought possible, and 0 means none. 0C1666A0 writes them, 0C166BA0 reads them.
// 19 bits are 87.38 seconds, so a time of 2:57.38 or more does not fit and comes back too short.
//
// The leftover routines could not handle a real old card any more: they take the number of a variant apart as today, with nine courses in a row instead of six.
struct TimeRange {std::uint32_t shortest,longest;};         // clock units, 6,000 a second
constexpr TimeRange kOldTimes={540000,1560000},kOldTimesForAll={2880000,5760000};           // 1:30 to 4:20, 8:00 to 16:00. 0C31FFAC, set by 0C168280
constexpr std::uint32_t old_code(std::uint32_t time,TimeRange r){           // 0C166B20, 0C166B60. The very shortest time also becomes 0
    return time==0?0:time<r.shortest?1:(time>r.longest?r.longest:time)-r.shortest;
}
constexpr std::uint32_t old_time(std::uint32_t code,TimeRange r){return code==0?0:code+r.shortest;}         // 0C1671E0, 0C167200
struct SectionParts {float part[kSecondCourses][2][5];};    // 0CAAE0A4: where a section usually ends. Made by 0C165CE0 from the same kind of table as today
}   // namespace idas3
