// What the cabinet shows while nobody plays. The screens themselves: SHOW.md.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

enum AttractScreen : std::int32_t {
    Warning,CardClean,FirstSync,SegaLogo,RossoLogo,Caution,Title1,Demo,Title2,Rating,Rating2,GasStand,Ranking,Title3,Replay,Title4,Relay,Waiting
    // The original's own list (A_ASEQ_...) lacks the two rating notices, so its names are two places off from there on. This is the order in
    // which 0C02ABC0 builds the screens.
};
constexpr std::int32_t kNextInList=-1;

// Which screen follows one that has just finished.
std::int32_t next_screen(std::int32_t finished,bool partner_is_ready,bool replay_recorded);

struct AttractInput {bool start_pressed,down_pressed;};     // 0C400670, bits 7 and 4
struct AttractHost {
    virtual void show(std::int32_t screen)=0;               // 0C02DF60
    virtual void describe_race_to_replay()=0;               // 0C0E1D40  course, cars and their parts
    virtual bool pay()=0;                                   // 0C202B60  takes a credit if there is one
    virtual void begin_game()=0;
protected:
    ~AttractHost()=default;
};
struct LinkedCabinet {                  // what the other cabinet last sent
    bool linked,taking_part;
    std::uint32_t doing;                // four letters, or the number of its attract screen
    bool racing()const{return doing==0x4c4f4144||doing==0x52535442||doing==0x52435444||doing==0x524d4149;}      // LOAD, RSTB, RCTD, RMAI
};
struct Attract {
    std::int32_t screen;
    bool screen_finished;
    bool replay_recorded;               // 0C2F4E24
    bool ranking_requested;             // with the gear lever
    std::int32_t coin;                  // 0C2EFF1C  a coin just went into slot 1 or 2; the continue screens restart their countdown for it
};
struct AttractInMemory {                // AAdvertise, 384 bytes, as it lies in memory. It begins with a part that has parts (sequence/lists.h): the screens
    std::uint8_t unknown_0[76];
    std::uint32_t unknown_76,unknown_80;
    std::uint32_t ticks;                //  84  one more with every update; decides which notice is shown
    std::uint32_t credit_sign;          //  88  iSprSpr: credits and the line at the bottom. 0: none
    std::int32_t unknown_92;            //  92  -1 to begin with
    std::uint8_t unknown_96[240];
    std::uint32_t card_error_sheet,intro_sheet;             // 336  two sheets for the notices: model/carderror and model/adv_intr (0C02D860)
    std::uint32_t replay;               // 344  AReplay
    std::uint32_t unknown_348;          // 348  set to 0 before every update in the test (?)
    std::int32_t ranking_requested;     // 352  Attract::ranking_requested
    std::uint32_t film,station;         // 356  iAdvScene, iGasStand
    std::uint8_t unknown_364[20];
};
static_assert(sizeof(AttractInMemory)==384&&offsetof(AttractInMemory,card_error_sheet)==336&&offsetof(AttractInMemory,ranking_requested)==352);
void update_attract(Attract& a,const AttractInput& input,bool free_play,bool partner_is_ready,const LinkedCabinet& other,AttractHost& host);

// ---- The line of text at the bottom ---------------------------------------------------------------------------------------------------

struct Clock {std::uint8_t hour,minute,weekday;};           // weekday 0 to 6
struct ClosingTimes {                   // set by the operator
    std::int32_t mode;                  // 0 never closes, 1 the same time every day, 2 a time for each weekday
    struct {std::int8_t hour,minute;} every_day,by_weekday[7];
};
bool closing_soon(const ClosingTimes& t,Clock now);         // from 15 minutes before
enum class Notice {None,RaceInProgress,ClosingSoon,NoCardsLeftA,NoCardsLeftB};
struct NoticeReasons {bool race_in_progress,closing_soon,cards_sold_out;};       // 0C2FAD4C for the last: the box of new cards is empty
Notice notice_to_show(const NoticeReasons& r,std::uint32_t ticks);

// All of the above in one routine: 0C02CA00.
}   // namespace idas3
