// Parts and tuning: what the shop offers after a race, and what fitting it changes.
#pragma once
#include <cstdint>
#include "../story/rivals.h"

namespace idas3 {

// The 35 cars, in the game's order. Names as in its test menu.
enum Car : std::int32_t {
    TruenoAE86,LevinAE86,LevinAE85,MR2,MRS,Altezza,CelicaGTFour,GTR_R32,GTR_R34,SilviaKsS13,SilviaQsS14,SilviaKsS14,SilviaS15,Nissan180SX,Sileighty,
    CivicEK9,CivicEG6,IntegraDC2,S2000,EvoIII,EvoIV,EvoVII,RX7TypeR,RX7TypeA,RX7FC3S,RoadsterNA,RoadsterNB,ImprezaVI,ImprezaGDB,ImprezaV,
    Cappuccino,Skyline25GT,EvoV,EvoVI,RX8
};

enum PartKind : std::int32_t {          // the original prints them as fsp, bon, mir, sid, bmp, rsp, muf, whl, pow, stk (0C1AC680)
    FrontSpoiler,Bonnet,Mirrors,SideSkirts,RearBumper,RearWing,Muffler,Wheels,Engine,Sticker,Extra
};

struct Parts {                          // 0C31CA34, on the card
    std::uint8_t course;                // which list of tuning steps the car follows
    std::uint8_t step;                  // the next step in it, or the next engine level once the list is finished
    std::uint8_t offer;                 // the next dress-up part the shop will show
    std::uint8_t visits;                // times the shop had nothing, 0 to 2
    std::uint8_t fitted[11];            // 0C31CA38, by PartKind. 0 = standard; fitted[Engine] is the tuning level, 0 to 63
};
static_assert(sizeof(Parts)==15);

struct TuningStep {                     // 20 bytes
    std::int32_t part,number;           // number: the maker, or engine level 1 to 5
    std::int32_t points;                // total needed
    std::uint32_t name;
    std::int32_t rival;                 // the rival who drives this very model, or -1. 23 of them occur: Itsuki's AE85, Keisuke's FD, Ryosuke's FC and so on
};
struct DressUp {std::int32_t number,part,maker,cost;std::uint32_t name;std::int32_t rival;};     // 24 bytes
struct EngineLevel {std::int32_t level,points;std::uint32_t name;};                              // 12 bytes; 6 to 63
struct TuningCourse {std::uint32_t steps;std::int32_t count;};
struct CarCatalogue {                   // 0C30ECC0, 32 bytes per car; the lists are given as game addresses
    std::uint32_t courses;std::int32_t course_count;
    std::uint32_t dress_up;std::int32_t dress_up_count;
    std::uint32_t colours;std::int32_t colour_count;
    std::uint32_t levels;std::int32_t level_count;
};
static_assert(sizeof(TuningStep)==20&&sizeof(DressUp)==24&&sizeof(EngineLevel)==12&&sizeof(CarCatalogue)==32);
struct Shop {                           // the lists of one car
    int car;
    const TuningStep* const* courses;const std::int32_t* steps;int course_count;
    const DressUp* dress_up;int dress_up_count;
    const EngineLevel* levels;int level_count;
};
enum : std::uint32_t {kCourseFinished=0x400,kEngineFinished=0x800};         // in the result flags

struct RandomNumber {virtual std::uint32_t next()=0;protected:~RandomNumber()=default;};
enum class Offer {Nothing=-1,TuningStep=0,EngineLevel=1,DressUp=2};
struct OfferResult {Offer offer;std::int32_t goal;};                        // goal: total points for the next step, shown as a target
OfferResult choose_offer(Parts& parts,const Shop& shop,std::int32_t bank,std::uint32_t& flags,RandomNumber& random);    // part of 0C06FA00

void fit_tuning_step(Parts& parts,const Shop& shop,std::uint32_t& flags);   // 0C071300
void raise_engine(Parts& parts,const Shop& shop,std::uint32_t& flags);      // 0C0710E0
void buy_dress_up(Parts& parts,const Shop& shop,std::int32_t& bank);        // 0C071160
void show_next_dress_up(Parts& parts,const Shop& shop);                     // 0C0712C0

constexpr std::int32_t kMostPoints=999999999;
constexpr int kBuntaEntry=4000;                                             // points needed, with a card, to choose the Bunta Challenge
}   // namespace idas3
