// How a car is put together: which files it has, what the 212 places of a car stand for, and how a chosen part, a colour or an opponent changes what is
// drawn. See ASSEMBLY.md. The game's own class for this is GACar, which is itself a set of models (AModel); ACar adds what a race needs.
#pragma once
#include "car_drawn.h"
#include "../garage/garage.h"
#include "../models/model_file.h"
#include "../road/road.h"
#include "../sequence/address.h"
#include <cstddef>
#include <string>

namespace idas3 {

// ---- Files ----------------------------------------------------------------------------------------------------------------------------

struct CarFiles {std::string shapes,textures,mounts,shadow;};               // the first two and the last without .bin and .tbl
struct CarName {char car[32],shadow[32];};                                  // 0C2EF410, for example toyota_ae86t and sdwtoy_ae86t
CarFiles car_files(const CarName& name);                                    // part of 0C036060 and 0C035AC0
constexpr bool has_yellow_plate(int car){return car==Cappuccino;}           // small cars have yellow number plates in Japan. 0C025CC0

// ---- Places ---------------------------------------------------------------------------------------------------------------------------
// A car's file holds about 105 models. A table per car (0C33B250) gives the number of the model for each of 212 places, or -1. Places with a version: + 0 to 5.

constexpr int kPlaces=212;
enum CarPlace : int {
    kBody=0,kLampsDark=1,kLampsDarkBraking=2,kLampsLit=3,kLampsLitBraking=4,
    kNose=5,kMirrors=11,
    kGrille=17,                         // the radiator grille with the maker's emblem. Cars without a separate one have a flat dummy here
    kPopUpShut=18,kPopUpMoving=19,kBonnet=20,kSticker1=26,kSticker2=27,kSkirts=28,kBumper=34,kWing=40,kMuffler=46,
    kWheel=52,                          // 7; these and the discs do not take the car's colour
    kCaliper=60,                        // 4
    kDiscGlow=65,                       // drawn on every disc, more or less transparent
    kTwoTone=66,                        // 2 times 6: body, two noses, two skirts and a bumper of the Silvia K's S13 in two colours
    kFirstReflection=80,kLastReflection=139,                                // the outside of the car again, for the reflections. A_PID_BODY_E00 in the program
    kReflectedWindows=81,kReflectedNose=82,kReflectedMirrors=100,kReflectedLamps=107,kReflectedBonnet=109,kReflectedWing=127,
    kMirrorGlass=88,                    // 12: the left mirror in the 6 versions, then the right one. (On the Evo VII the other way round.)
    kFirstTunnel=140,kLastTunnel=186,   // and again for the tunnel of Tsuchisaka: copies made while loading, not in the file. A_PID_BODY_T00
    kTunnelWindows=141,kTunnelMirrors=148,
    kNoseLamps=187,kWingLamps=193,
    kOwnPart=203,kOwnPart2=204,         // something else on every car: lettering, a roll bar, people, stripes. See ASSEMBLY.md
    kRivalsPart=209                     // what only an opponent's car has, mostly the team's sticker; some cars can have it from the shop too
};

// ---- What is fitted -------------------------------------------------------------------------------------------------------------------
// One word at 2D4. The names are those of the developers' car viewer (0C2EFDC0).

// nose, mirrors, bonnet, skirts, rear bumper, rear wing, muffler, wheels, the colour, stickers and two extras
enum Choice : int {FS,MR,BN,SS,RB,RW,MF,TI,kColour,ST,E1,E2,kChoices};
using VersionOrder=std::int32_t[6];     // 2D8  a car's file does not always have its versions in the order of the tuning courses
void standard_order(int car,VersionOrder& order);                           // part of 0C026360: only the RX-7 Type R differs
int version(std::uint32_t fitted,Choice what);
// Choice 0 is standard, 1 to 5 the tuning courses A to E.                  0C0283C0 to 0C028760
void fit(std::uint32_t& fitted,Choice what,int choice,const VersionOrder& order,int car);

struct RivalCar {std::int8_t fitted[12];};                                  // 0C2F4758, by Rival: FS MR .. BN SS RB RW MF TI colour E1 E2
struct RivalPlate {std::int32_t digits[5];};                                // 0C2F48CC, by Rival
struct PlateDigits {std::uint8_t digit[5];};                                // 6B4
PlateDigits plate_from_name(const std::int32_t (&letters)[5]);              // 0C057280  a player's number plate. 0 behind the end of the name
void fit_like_rival(std::uint32_t& fitted,PlateDigits& plate,const RivalCar& parts,const RivalPlate& number,const VersionOrder& order,int car);  // 0C035F00

// Every place shows its own model, another one, or none. Some cars have rules of their own.         part of 0C029040
constexpr std::int32_t kNothing=-1;     // and kDrawAnyway: show it too, although the normal order leaves it out
void choose_places(std::int32_t (&places)[kPlaces],std::uint32_t fitted,int car,int rival,bool& pop_up_lights);
// Tuned wheels stand further out. Which part decides depends on the car.
struct Track {float front,rear;};
Track wider_track(std::uint32_t fitted,int car,const Track* const* by_version);                     // 0CAAEA20  five per car

// ---- Models of a car ------------------------------------------------------------------------------------------------------------------

struct CarModels {
    int number;                         // 34C  a Car
    Model* const* file;                 // in the order of the file
    const std::int32_t* numbers;        // by place
    Model* tunnel[kLastTunnel-kFirstTunnel+1];                              // 898
    Model* at(int place)const;          // 0C026100. Null if this car has nothing there
};
struct CarPaint {
    Material* layer[kLastTunnel-kFirstReflection+1];                        //  E8  the first material of every place from 80 to 186
    std::uint32_t takes_colour[8];      // 294  a bit per material of places 0 to 79 without wheels, counted in the order of the file
    Material* same[100];int count;      // 6E0  all materials of the car's paint, for its gloss
    std::uint32_t gloss;                // 874
    std::int32_t red,green,blue;        // 878
    std::int32_t highlight;             // 884
    int reflections,tunnel_light;       // 6AC  the textures that are painted over while the game runs
    bool colour_changed;                // 6B9
};
struct CarLoading {
    virtual Model* copy(Model& m)=0;                        // 0C1CF360
    virtual void prepare_textures(Model& m)=0;              // 0C1D8A60, with textures numbered from this car's first one
protected:
    ~CarLoading()=default;
};
// Once, when the files have arrived.                                       0C0267C0
void prepare_car(CarModels& car,CarPaint& paint,int first_texture,CarLoading& loading);

void set_colour(const CarModels& car,CarPaint& paint,std::uint32_t rgb);    // 0C028DA0
void set_highlight(const CarModels& car,CarPaint& paint,std::uint32_t brightness);                  // 0C028EC0
// How strong the reflections are, 0 to 1. `place` -1 means all. The second one is for the tunnel.  0C028B80, 0C028C80
void set_reflection(const CarModels& car,CarPaint& paint,int place,float strength);
void set_tunnel_light(const CarModels& car,CarPaint& paint,int place,float strength);
std::uint32_t gloss_code(float sharpness);                                  // 2.5 to 640: 8 octaves with 32 steps each

// Everything that has to be done after parts or the colour changed.        0C029040
struct Appearance {
    std::uint32_t fitted;
    int rival;                          // 350  -1: a player's car
    int scene;                          // 6A8  course * 2 + night
    bool wet;                           // 0C31C9BC
};
struct AppearanceTables {               // by car
    const std::uint8_t (*const* colours)[36];               // 0C33B1A0  by colour: red, green, blue. Eight more numbers per colour are never read, see ASSEMBLY.md
    const std::int32_t* pop_up_angle;                       // 0C298320  0: this car has no pop-up lights
    const Track* const* wider;                              // 0CAAEA20
};
struct AppearanceResult {std::int32_t places[kPlaces];bool pop_up_lights;Track wider;float strength[4];};
void refresh_car(const Appearance& a,const AppearanceTables& t,const CarModels& car,CarPaint& paint,AppearanceResult& out);

// ---- The whole object in memory -------------------------------------------------------------------------------------------------------
// For reading memory, a debugger's window. What the numbers do is explained above and in car_drawn.h.

struct FittedParts {                    // one word, see fit()
    std::uint32_t front_spoiler:3,mirrors:3,unknown_6:1,bonnet:3,side_skirts:3,rear_bumper:3,rear_wing:3,muffler:3,wheels:3,colour:3,stickers:2,extra_1:1,extra_2:1;
};
struct CarMounts {Mount at[23];};       // a file of its own, see MountIndex
struct CarInMemory {                    // GACar, 2,388 bytes. The beginning is a set of models (AModel)
    std::uint8_t unknown_0[80];
    std::uint8_t braking,lights_on,unknown_82[2];           //  80
    float reflections_matrix[16],tunnel_matrix[16];         //  84  where the two extra layers are drawn if the byte below is 0, but it is always 1
    std::uint8_t reflections_in_place,tunnel_in_place,unknown_214[2];       // 212
    std::int32_t blend_from,blend_to;                       // 216  how the extra layers are mixed with what is behind them: 0 and 0
    std::uint32_t layers,shadows;                           // 224  bit 0: draw the reflections, bit 1: the light of the tunnel; bit 0: the shadow of the body, bit 1: of the wheels
    Address<Material> layer[107];                           // 232  CarPaint::layer
    std::uint32_t takes_colour[8],unknown_692[8];           // 660
    FittedParts fitted;                                     // 724
    VersionOrder order;                                     // 728
    Address<CarMounts> mounts;                              // 752
    float wheel_height[4],wheel_rolling[4],steering;        // 756  DrawnWheels
    Track wider;                                            // 792
    Vec3 shadow_direction;                                  // 800  (0, -1, 0)
    std::uint32_t shadow_shape,shadow_model;                // 812  ARamModel, AModel
    std::uint32_t glow_model,glow_colour;                   // 820  a copy of the model that glows on the discs, and where its colour lies in it
    float brake_glow[4];                                    // 828
    std::int32_t model,rival;                               // 844  a Car, a Rival or -1
    std::uint32_t numbers;                                  // 852  the car's row of 212 numbers in 0C33B250
    std::int32_t places[kPlaces];                           // 856  what every place shows now
    std::int32_t scene;                                     // 1704  course * 2 + night
    std::int32_t reflections,tunnel_light;                  // 1708
    PlateDigits plate;                                      // 1716
    std::uint8_t colour_changed,unknown_1722[2];
    std::uint32_t mounts_file;                              // 1724  AFileLoader
    std::uint8_t ready,unknown_1729[3];
    PopUpLights lights;                                     // 1732
    std::uint32_t unknown_1756;
    Address<Material> same[100];                            // 1760
    std::int32_t same_count;                                // 2160
    std::uint32_t gloss;std::int32_t red,green,blue,highlight;              // 2164
    float strength[4];                                      // 2184  AppearanceResult::strength
    std::uint32_t tunnel[47];                               // 2200  CarModels::tunnel
};
static_assert(sizeof(FittedParts)==4&&sizeof(CarInMemory)==2388&&offsetof(CarInMemory,fitted)==724&&offsetof(CarInMemory,places)==856&&offsetof(CarInMemory,lights)==1732&&offsetof(CarInMemory,same)==1760);
struct SceneCarInMemory {               // ACar, from +2396 on: what a car has besides when it stands somewhere
    std::uint32_t physics,shown_instead;                    // 2396  CarSnapshots: the car's own, and one that a scene can give it: in a race of two cabinets the own car as it came back over the cable, 0C4007EC (versus/linked_race.h)
    float matrix[16];std::uint32_t matrix_methods;          // 2404
    Vec3 position;std::uint32_t position_methods;           // 2472
    Vec3 angles;std::uint32_t angles_methods;               // 2488
    Vec3 way_ahead;std::uint32_t way_ahead_methods;         // 2504  the direction of the course's line where the car is: place_car (0C034840) hands it to the course's method 5 (direction_at) with the car's place on the line
    std::uint32_t course_line;                              // 2520  CAIniDCourse
    float line_place[2];std::uint32_t line_methods,unknown_2536;            // 2524  CAPathPos: where on it
    std::uint32_t lights_here;                              // 2540  ALightManagerArray
    std::uint32_t cone[23];                                 // 2544  ASpotLight (SpotLight in attract/scenes.h): the headlights as a light
    std::uint32_t pool_of_light,unknown_2640;               // 2636  iLightObj; another object that nothing makes: the word is only set to 0, and deleted if it is not 0
    std::int32_t unknown_2644;          // 2644  -1
    std::uint32_t unknown_2648[9];
    float reflection,reflection_windows;                    // 2684  how strong, for all places and for place 81: 0.2 and 0.5
    float tunnel_light,tunnel_light_windows;                // 2692  the same for the tunnel and place 141: 0.25 and 0.6
    std::int32_t unknown_2700[4];       // 2700  -1, ?, 0, 0
    float light;                        // 2716  how bright it is where the car stands, from the course; 1 at first
    RoadProbe road;                     // 2720  the road under the car, for standing on it and for the headlights
    std::int32_t direction;             // 2784  of the race: a recorded scene copies it from the title of its recording (0C0E1E00); read back by 0C0355A0
    std::uint32_t light_models;         // 2788  AModel, /driveA/model/lightobj
    std::uint8_t ready,unknown_2793[3]; // 2792
    std::uint32_t unknown_2796;
    GlowOverride glow;                  // 2800
};
static_assert(sizeof(SceneCarInMemory)==412&&offsetof(SceneCarInMemory,road)==2720-2396&&offsetof(SceneCarInMemory,glow)==2800-2396);     // ACar is 2,808 bytes
}   // namespace idas3
