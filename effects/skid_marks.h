// The mark one wheel leaves on the road: a band 20 cm wide, made of short pieces. tyre_effects.h decides when a wheel draws and how dark.
#pragma once
#include "../driving/car_state.h"
#include "../driving/game_math.h"
#include <deque>
#include <vector>

namespace idas3 {

struct SkidPoint {Vec3 place,up;std::uint32_t colour;};      // colour: darkness in the top byte, then red, green, blue
struct SkidCut {SkidPoint left,right;};                      // one cut across the band
struct SkidPiece {
    std::vector<SkidCut> cuts;                               // at most 10
    int updates_since_cut=0;
    float most_x=-3.4028235e38f,most_z=most_x,least_x=-most_x,least_z=-most_x;                // measured along the left edge only
    Vec3 middle{};float reach_squared=0;                     // where the piece is, to leave out what cannot be seen
};
struct SkidMark {
    std::deque<SkidPiece> pieces;                            // the newest first, at most 20
    bool wheel_down=false,drawing=false,has_edge=false;      // drawing: the newest piece is not full yet
    Vec3 last{};SkidCut edge{};
};
// `on_dirt`: a wheel of the player's car stands on a kind of road with bit 3 set. `up` comes from the car.
void extend_skid_mark(SkidMark& m,const Vec3& wheel,const Vec3& up,int darkness,bool on_dirt);                      // 0C150B80

// A piece is drawn if it is in the picture and less than 80 metres away, or if the camera is right above it. At most 20 per mark.     0C151120
struct SkidView {
    virtual float depth(const Vec3& middle,float reach)=0;   // 0C1D0B60  metres in front of the camera, negative if it cannot be seen
    virtual void draw(const SkidPiece& piece)=0;
    Vec3 camera;
protected:
    ~SkidView()=default;
};
void draw_skid_mark(const SkidMark& m,SkidView& view);
}   // namespace idas3
