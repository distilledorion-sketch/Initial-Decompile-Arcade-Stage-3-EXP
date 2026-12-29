// The car on the page: the one that turns slowly while you choose it, enter your name or decide about your old card, and the one in the ranking that stands on a
// mirror. It is the same model as in a race. The page only says where the camera stands and turns the car.
#pragma once
#include "../driving/car_snapshot.h"
#include "../models/matrices.h"

namespace idas3 {

struct ShowroomView {Vec3 eye,target;};                     // metres; the car stands in the middle. The view is 45 degrees high
constexpr ShowroomView kCardView{{-1.5324f,1.49418f,4.95721f},{0.19915f,0.98933f,-0.558f}};       // name (0C128500) and the old card (0C124C80): from the front, a little to the right side of the car as it stands before it begins to turn (its nose points along +z)
constexpr ShowroomView kChoiceView{{-2.0256f,0.98608f,6.057f},{-0.294f,1.2065f,-0.558f}};         // choosing a car (0C12EB20): lower and further away
void turn_shown_car(CarSnapshot& car);                      // 0C10F420  once per update

struct ShowroomScreen {
    virtual void car(const Pose& at)=0;
    virtual void shadow(const Pose& at,const Vec3& size)=0; // a flat dark shape on the floor, a square with round corners, without a picture
protected:
    ~ShowroomScreen()=default;
};
// `axle_height`: 0C2F4ED8, by car. `on_floor`: how far the origin of the car is above the floor.
void draw_shown_car(const Pose& view,const CarSnapshot& car,float axle_height,ShowroomScreen& out);                   // 0C10F8C0
void draw_shown_shadow(const Pose& view,const CarSnapshot& car,const CarShape& shape,ShowroomScreen& out);            // 0C10FA00

// What the three pages have in common. 0C128500, 0C12EB20, 0C124C80
struct ShowroomPage {bool turns;ShowroomView view;bool covered;int darkness,darkest;};                 // darkest: how long the fade takes, 0C192560
struct ShowroomPageOutput : virtual ShowroomScreen {
    virtual void look()=0;                                  // 0C1D09E0, 0C1D0880
    virtual void cover(std::uint32_t colour)=0;             // 0C0C5200
    virtual void menu()=0;                                  // 0C1BBCC0  the three-dimensional menu in front of it
protected:
    ~ShowroomPageOutput()=default;
};
void draw_showroom_car(const ShowroomPage& p,CarSnapshot& car,const CarShape& shape,float axle_height,ShowroomPageOutput& out);
void draw_showroom_cover(const ShowroomPage& p,ShowroomPageOutput& out);

// Your data is being taken over from an old card: a sign that says so (still in Japanese on the export disc), and a glow over it, three times a second. Only on the page for the name.                 part of 0C128500
struct OldCardSign {virtual void sign(int picture,const Vec3& moved)=0;protected:~OldCardSign()=default;};
void draw_old_card_sign(int updates,OldCardSign& out);

// ---- The ranking -----------------------------------------------------------------------------------------------------------------------------
struct RankingScreen : virtual ShowroomScreen {
    virtual void light()=0;                                 // 0C053480
    virtual void mirrored(bool on)=0;                       // 0C1FB440  shapes that are turned inside out by a mirror have to be drawn the other way round
    virtual void without_reflections(bool on)=0;            // the car's `layers` word (224): 0 for the mirrored copy, 2 afterwards, which is the tunnel-light layer alone; in the showroom that layer holds the room's picture (0C029DA0). The reflections (bit 0) are off in both (0C02EA60)
    virtual void floor(const Pose& at)=0;
protected:
    ~RankingScreen()=default;
};
constexpr int kRankingTurn=-80;                             // 65,536 is a full turn: one in 14 seconds
void draw_ranking_car(const Pose& view,int& turned,bool there,const CarShape& shape,float axle_height,RankingScreen& out);                  // 0C02F8E0
void draw_ranking_floor(const Pose& view,RankingScreen& out);                       // 0C02FA60
}   // namespace idas3
