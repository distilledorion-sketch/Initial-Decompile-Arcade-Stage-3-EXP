// The pages with a few large things to choose from: what to play, direction, weather, time of day, mission, maker, car and colour.
#pragma once
#include "stage.h"

namespace idas3 {

// What a few pages show besides models.
struct MenuPages : MenuStage {
    virtual void notice()=0;                                // 0C1BE520: the sign's own picture and model 524311 of menu set 8, both in a grey that rises and falls with the count of updates (opacity too)
protected:
    ~MenuPages()=default;
};

void draw_menu_background(MenuStage& out);                  // 0C1B0760, 0C1B1CA0: behind the pages for a tuning course and for the name

// ---- What to play: the story, time attack or the Bunta Challenge -------------------------------------------------------- class d3h_ModeSelectDisp
struct ModePage {
    std::int32_t selected;              // a GameMode, in the order of the screen: see ModeMenu::choice
    float confirmed;                    // 0 while choosing, 1 when the page is gone
    std::int32_t updates;               // since the selection changed
    std::int32_t shown_for[3];          // at most 20
    float level[3];                     // shown_for / 20. Nothing found that reads it
};
void select_mode_picture(ModePage& p,int mode);             // 0C1934A0
void draw_mode_page(ModePage& p,MenuStage& out);            // 0C193740, 0C193500

// ---- Time attack: one of two ------------------------------------------------------------------------------------------------------------------
struct TwoChoices {std::int32_t selected;float confirmed;std::int32_t updates;};
void draw_direction_page(TwoChoices& p,int course,MenuStage& out);                  // 0C197E00  d3h_TA_RouteSelectDisp
void draw_weather_page(TwoChoices& p,MenuStage& out);                               // 0C198880  d3h_TA_WeatherSelectDisp
void draw_time_of_day_page(TwoChoices& p,MenuStage& out);                           // 0C1992E0  d3h_TA_TimeZoneSelectDisp
// The three best times of the page before the race. A time without a car, or a car without a time, is shown as dashes.
struct BestTime {std::uint32_t time;std::int32_t car;};     // the time is packed, one digit in every four bits (records.h)
struct CarPictures {std::int32_t small_car,name,small_name;float name_width;};      // 0C2A7E14, by car. Three long names are squeezed to 90%
void draw_best_times_page(const BestTime* const best[3],const CarPictures* cars,MenuStage& out);     // 0C199B20, 0C199960, 0C199880  d3h_TA_BestTimeDisp

// ---- Mission: buy a new card or go on with the old one (?) -------------------------------------------------------------- class krMissionSelectDisp
void draw_mission_page(TwoChoices& p,bool notice,MenuPages& out);                   // 0C1B7CC0

// ---- A new car: the maker ----------------------------------------------------------------------------------- classes krMakerSelectDisp, krEmblemListDisp
void draw_maker_background(MenuStage& out);                 // 0C1B7100
struct MakerPage {
    std::int32_t selected;              // by place on the screen, 0..6
    std::uint8_t extra_for_subaru,unknown_5[3];             // 1 once the secret code has been entered (SecretCode::found, 0C31CE4C; iSelMaker::Draw 0C12CFA0 copies it in at every update). Maker 5 then shows one car more (iSelCar::Init 0C12DC60 leaves the last one out without it)
    float confirmed;std::int32_t updates;
};
void draw_maker_list(MakerPage& p,MenuStage& out);          // 0C1B68E0

// ---- A new car: which one ------------------------------------------------------------------------------------ classes krCarSelectDisp, krBodyColorChips
struct CarPage {                        // from +440
    std::int32_t maker;                 // a Maker, taken from the player's data for every picture
    std::int32_t selected,cars,place;   // place: where on the strip the selected car stands, 0..3. The strip has room for four
    float confirmed;std::int32_t updates;
    std::int32_t slide_mark,slide_strip;                    // counts to 0 in four pictures after a move: the mark moves (nothing found that reads it) or the strip does
    std::int32_t car;
};
struct RivalPictures {std::int32_t face,name;float unknown_8;};                     // 0C2A8044, by rival
struct CarPageData {
    std::int32_t maker;                 // 0C31C9C4
    const CarPictures* pictures;const RivalPictures* rivals;
    const std::int32_t* driver_of;      // 0C26B790, by car: the opponent who drives it, or -1
    const std::int32_t* const* cars;    // 0C31D88C, the cars of each maker
};
constexpr int kCarModels=35;
void move_on_car_strip(CarPage& p,int selected,const CarPageData& d);               // 0C1B5880, without the colour chips
void draw_car_page_front(MenuStage& out);                   // 0C1B49E0, the second object of this page
void draw_car_page(CarPage& p,const CarPageData& d,MenuStage& out);                 // 0C1B6020, 0C1B59E0, 0C1B5A60, 0C1B5B40, 0C1B5E20, 0C1B5F80
struct ColourChips {std::int32_t car,selected;};
struct Paint {std::uint8_t red,green,blue,unknown_3[33];};                          // the paints of a car, 36 bytes each
void draw_colour_chips(const ColourChips& c,const Paint* paints,int count,MenuStage& out);           // 0C1B4660
}   // namespace idas3
