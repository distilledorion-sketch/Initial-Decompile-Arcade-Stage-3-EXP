// Changing a compiled model while the game runs. The original's file was called mdledit.cc (one of its error messages says so), its classes iMdlEdit and iMdlEditVtx.
//
// A model is a list of commands for the graphics chip (model_file.h). To change its colour is easy: the first material. To move its corners is not, because a corner
// that several strips share stands in the list several times. So models that are bent, such as the light of the headlights on the road (cars/headlights.h), come with
// two more files, /driveA/binary/NAME.bin and NAME.tbl: every corner once, with the number of its first place in the list, and all the places.
#pragma once
#include "model_file.h"

namespace idas3 {

struct ModelEdit {                      // iMdlEdit, 12 bytes
    std::uint32_t methods,colour,model;
};
Material* first_material(Model& m);                         // 0C0D7D60  a model without one: "[ mdledit.cc Error: Can't search block! 1 ]", and then the end of the list is changed
std::uint32_t colour_of(Model& m);                          // 0C0D7DE0
void set_colour_of(Model& m,std::uint32_t argb);            // 0C0D7E80  both sets of colours, though the chip only uses the first

struct MovableCorner {std::int32_t first_place;float value[7];};                     // NAME.bin. x, y, z, u, v, and for format 74 the corner's two colours behind them (the file always has room for them: the light meshes k_light_test*.bin hold 0xffffffff or 0xffb2b2b2 twice there)
struct ModelPlaces {                    // iMdlEditVtx, from +12
    std::int32_t corners;               // in the model's list, repeated ones too
    std::uint32_t format;               // of the last strip: 10 has five numbers for each corner, 74 has seven. Others cannot be moved
    std::uint32_t moved,original;       // the file is loaded twice, so that the movement can start from the undisturbed shape
    std::int32_t different;             // corners in the file
    std::uint32_t places;
};
void look_at_corners(Model& m,ModelPlaces& p);              // 0C0D8400
// `places`: NAME.tbl, how far from the beginning of the model each corner of the list is. False: not one of the two formats.                          0C0D84A0
bool write_corners(Model& m,const ModelPlaces& p,const MovableCorner* corners,const std::uint32_t* places);

// For pictures in a rival's talk: the texture is moved up by its whole height and holds its last row beyond the edge. Why is not known (?).         0C16EA20
void move_texture_up(Model& m);
}   // namespace idas3
