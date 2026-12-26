// What the cabinet itself remembers with the power off: best times, the bookkeeping for the operator, and when the card reader was cleaned.
#pragma once
#include "card.h"
#include "../records/ranking.h"

namespace idas3 {

struct Counter {std::uint32_t count,overflow;};             // bit 0 of `overflow` stays set once the count has wrapped

struct CabinetMemory {
    std::uint32_t game,revision;        // 0000  "BHRA", 0
    CabinetTimes times;                 // 0008
    AttackRecords attack[2][2];         // D028  by wet and card. Unused: nothing in the program calls the routine that would fill it
    // Bookkeeping, shown in test mode. The names are the ones used there.
    Counter card_games,cards,network_games,games;            // E7B8
    Counter play_time,shortest,longest; // E7D8  seconds
    Counter length[14];                 // E7F0  games by length, in steps of 30 seconds
    Counter rival[31];                  // E860  story games, by opponent
    Counter time_attack[9][2];          // E958
    Counter network[9],bunta[8];        // E9E8  by course
    Counter automatic,manual;           // EA70
    Counter car[35];                    // EA80
    Counter unknown_eb98[70];
    Counter other[5];                   // EDC8  1, 2 and 4 are used, see note_game(); 0 counts games started (0C077BC0)
    std::int32_t highest[8];            // EDF0  the most seen on any card: games, points, races against people, wins, losses, level, run, second run
    std::uint32_t cards_since_cleaning; // EE10
    std::uint8_t cleaned_at[10],unknown_ee1e[2];             // EE14  date and time
};
static_assert(sizeof(CabinetMemory)==0xee20&&offsetof(CabinetMemory,attack)==0xd028&&offsetof(CabinetMemory,length)==0xe7f0&&offsetof(CabinetMemory,car)==0xea80
    &&offsetof(CabinetMemory,other)==0xedc8&&offsetof(CabinetMemory,cards_since_cleaning)==0xee10);
constexpr std::uint32_t kGameName=0x42485241;               // BHRA

// ---- Bookkeeping ----------------------------------------------------------------------------------------------------------------------
struct Game {                           // one credit, from start to game over
    std::uint32_t started;              // a timer that counts steps of 1.28 microseconds: note_game multiplies the difference by 128/100 and divides by a million to get seconds
    std::int32_t kind;                  // 0 story, 1 network, 2 time attack, 5 Bunta; 3 and 4 are not counted by course
    std::uint8_t bought_card,has_card,unknown_10[2];
    std::int32_t rival,course,direction,wet;                 // filled in by ARace::Init (0C05FAE0) from the race; wet is -1 until then, so other[4] counts network races in the rain and those never set up
    std::uint8_t automatic,unknown_29[3];
    std::int32_t car;
};
static_assert(sizeof(Game)==36);
struct GameEnd {bool boost_off,was_challenged;};             // other[1]: network races with the boost voted off (D2S_NetMgr::getBoostOff, 0C16DE40). other[2]: games in which the screen "a challenger" came up (mode flag 8, set by D2S_SelChallenge::Init)
void note_game(CabinetMemory& c,Game& g,std::uint32_t now,const PlayerData& p,GameEnd e,SaveRange& save);          // 0C077980
void note_length(CabinetMemory& c,std::uint32_t seconds,SaveRange& save);        // 0C032780

bool cleaning_due(const CabinetMemory& c,bool cleaned_since_start,bool asked_for);                                // part of 0C035960

// ---- Defaults -------------------------------------------------------------------------------------------------------------------------
struct FirstTimes {                     // the made-up times of an empty cabinet
    struct Entry {std::uint32_t name;std::int32_t car;};    // name: address of five two-byte letters, EUC
    const Entry *drivers,*cars;         // 0C29FF64: 360 drivers, ten for each course variant.   0C2A0BD8: 35, by car
    const std::int32_t (*seconds)[4];   // 0C2EF2AC: by course: after each section, and the total
};
struct DefaultsHelp {
    virtual int letter(std::uint32_t name,int place)=0;     // letter code; -1 at the end of the name
    virtual int random()=0;
protected:
    ~DefaultsHelp()=default;
};
void set_defaults(CabinetMemory& c,const FirstTimes& f,DefaultsHelp& help);      // 0C031860

// ---- Storage --------------------------------------------------------------------------------------------------------------------------
// The memory with a battery is too small for all of this, so every bit that is always the same is left out.
void kept_bits(std::uint8_t (&mask)[sizeof(CabinetMemory)]);                                                       // 0C032E60
int packed_size(const std::uint8_t* mask,int bytes);                             // 0C177340
void pack(std::uint8_t* to,const std::uint8_t* from,const std::uint8_t* mask,int bytes);                           // 0C177400
void unpack(std::uint8_t* to,const std::uint8_t* from,const std::uint8_t* mask,int bytes);                         // 0C1774A0
void number_cars(CabinetMemory& c);                                              // 0C032DA0  puts back the car numbers left out by kept_bits()

std::uint32_t checksum(const std::uint8_t* data,int bytes);                      // 0C1FEB40
struct TwoCopies {                      // everything is stored twice
    struct Header {std::uint32_t checksum;int bytes,padded;};
    virtual Header header(int copy)=0;
    virtual void read(int copy,std::uint8_t* to,int bytes)=0;
    virtual void write(int copy,const Header& h,const std::uint8_t* from)=0;
protected:
    ~TwoCopies()=default;
};
enum class Restored {Both=0,First=1,Second=2,Neither=3};    // which copies were good
Restored restore(TwoCopies& s,std::uint8_t* to,int bytes);                       // 0C201120, 0C2014C0

struct PowerOnHelp : SaveRange {
    virtual Restored read(std::uint8_t* packed,int bytes)=0;                     // restore()
    virtual void set_defaults()=0;      // the function above, and then save everything
    virtual void reset_settings()=0;    // 0C0500C0  the test mode settings
protected:
    ~PowerOnHelp()=default;
};
void power_on(CabinetMemory& c,PowerOnHelp& help);          // 0C031DE0
}   // namespace idas3
