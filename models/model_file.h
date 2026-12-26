// How a shape is stored on the disc (NAME_pol.bin), and what the program turns it into before it is drawn. README.md explains the format field by field.
#pragma once
#include "../driving/car_state.h"
#include <functional>

namespace idas3 {

// The graphics chip draws solid surfaces, then see-through ones, then those with holes. Lists 1 and 3 are invisible volumes.
enum Pass : int {kSolid=0,kSeeThrough=2,kCutOut=4,kPasses=3};

// ---- As delivered: one shape in _pol.bin ----------------------------------------------------------------------------------------------

struct ShapeHead {                      // 24 bytes, then materials; a material whose first word is 0 ends the shape
    std::uint32_t format;               //  0  0x100: already compiled, see Model. The highest bit set: empty. 1: some corners are references, 0: none; only shadows care
    std::uint32_t unknown_4;
    Vec3 centre;float radius;           //  8  the ball around the shape
};
enum Shading : std::int32_t {           // 0 or more: lit, with highlights; a higher number means smaller ones
    kNoHighlights=-1,                   // the loader leaves the highlights out of the light word (0x6ff becomes 0xff)
    kBumps=-2,                          // with a relief map; corners have two directions more
    kPaintedCorners=-3                  // no lamps: every corner brings two colours
};
struct ShapeMaterial {                  // 80 bytes, then its strips
    std::uint32_t polygon;              //  0  bits 24 to 26: the pass
    std::uint32_t surface;              //  4  depth test and which side is visible
    std::uint32_t texturing;            //  8  blending, filter, size of the texture
    std::uint32_t texture_place;        // 12  filled in while loading
    Vec3 centre;float radius;           // 16
    std::int32_t texture;               // 32  number in _tex.tbl, -1: none
    std::int32_t shading;               // 36
    float unknown_40;                   // 40  overwritten with 1 and not used
    float colour[4];                    // 44  opacity, red, green, blue
    float highlight[4];                 // 60  the same; with a palette texture the first is the palette's number instead
    std::uint32_t bytes;                // 76  of the strips
};
enum StripFlags : std::uint32_t {
    kVisibleSide=3,                     // copied to the chip: 0 and 1 both sides, 2 and 3 one side
    kTriangles=8,                       // single triangles, and `count` counts those
    kStrip=16,                          // each corner makes a triangle with the two before; without it: a fan, all triangles share the first corner
    kSmooth=64,                         // the chip's bit for colours that change smoothly between the corners
    kSameSettings=128,                  // goes on with the settings of the strip before
    kMirror=256                         // the texture is a picture of the surroundings, placed by the chip
};
struct ShapeStrip {std::uint32_t flags;std::int32_t count;};                // then `count` corners. Flags 0: no more strips
struct ShapeCorner {                    // 32 bytes
    Vec3 position;                      // A corner that exists already is only 8 bytes: a word whose lowest bit is 0, then how far away it is, counted from
    Vec3 normal;                        // the end of those 8 bytes. That is why the lowest bit of a real corner's x is always 1.
    float u,v;
};
struct BumpCorner {Vec3 position,normal,along_u,along_v;float u,v;};        // 56 bytes, never shared
struct PaintedCorner {Vec3 position;std::uint8_t normal[4];std::uint32_t colour[2];float u,v;};

// ---- Compiled: what the chip reads ----------------------------------------------------------------------------------------------------

struct Section {std::int32_t offset;std::uint32_t bytes;};                  // the offset counts from this record; 0: nothing in this pass
struct Model {                          // 96 bytes, then packets
    std::uint32_t format;               //  0  0x100
    std::uint32_t unknown_4;            //  4  bits: 1 always, 2 (?), 4 reflects the surroundings, 8 a picture with a palette, 16 a relief map
    Vec3 centre;float radius;           //  8
    std::uint32_t bytes;                // 24  all of it
    std::uint32_t unknown_28;           // 28  0 in every file
    std::uint32_t triangles,corners,materials,strips;       // 32  how many there are inside. Nobody was found who reads these or unknown_4
    std::uint32_t unknown_48[4];        // 48  0 in every file
    Section sections[4];                // 64  solid, see-through, with holes; the last is not used
};
constexpr std::uint32_t kCompiled=0x100;

// Packets. Bits 8 to 11 of the first word say what follows: 0 an empty one of 8 bytes, 5 a material, 7 a strip.
struct Material {                       // 64 bytes. The developers call it GMP
    std::uint32_t command;              //  0
    std::uint32_t gloss;                //  4  how small highlights are, twice; see gloss_code
    std::uint32_t lighting;             //  8  bits 11 and 12: mirror of the surroundings
    std::uint32_t colour,highlight;     // 12  opacity, red, green, blue, 8 bits each
    std::uint32_t colour_2,highlight_2; // 20  the same again, for a second set the game does not use
    std::uint32_t unknown_28;
    struct Picture {std::uint32_t empty;std::int32_t texture;std::uint32_t empty_too;std::int32_t palette;} picture[2];      // 32
};
struct Strip {                          // 32 bytes, then corners
    std::uint32_t command;              //  0
    std::uint32_t surface;              //  4
    struct Texturing {std::uint32_t control,place;} texturing[2];           //  8
    std::uint32_t corner_format;        // 24
    std::int32_t count;                 // 28
};
int corner_bytes(std::uint32_t format);                                     // 0C1D8440

// Goes through a model packet by packet.                                    0C1D4BE0, 0C1D4C40
struct Packet {
    enum Kind : std::uint32_t {kEmpty=0,kMaterial=1,kStrip=2,kCorner=3,kNextPass=0x40000000,kEnd=0x80000000} kind;
    void* at;
    Material& material()const{return *static_cast<Material*>(at);}
    Strip& strip()const{return *static_cast<Strip*>(at);}
};
class ModelWalk {
public:
    explicit ModelWalk(Model& m):model(m){open(0);}
    Packet next();
private:
    void open(int which);
    Model& model;int pass=0;std::uint8_t *position=nullptr,*end=nullptr;std::int32_t corners=0,stride=0;
};
template<class M,class S>void each_packet(Model& m,M material,S strip){     // most callers want only materials and strips
    ModelWalk walk(m);
    for(Packet p=walk.next();p.kind!=Packet::kEnd;p=walk.next()){if(p.kind==Packet::kMaterial)material(p.material());if(p.kind==Packet::kStrip)strip(p.strip());}
}

// ---- From one to the other ------------------------------------------------------------------------------------------------------------

int compiled_bytes(const ShapeHead& shape);                                 // 0C1D4FC0, 0C1D5720. 0: nothing to draw
// `bump_strength` 0 to 1 (0C98AAF8). `gloss_codes`: 0C37977C, by `shading`.  0C1D5160, 0C1D5960
void compile_model(ShapeHead& shape,Model& out,float bump_strength,const std::uint32_t* gloss_codes);

// ---- Small changes afterwards ---------------------------------------------------------------------------------------------------------

void set_opacity(Model& m,float opacity);                                   // 0C16E860
void set_opacity(Model& m,int part,int whole);                              // 0C16E820
void set_edge_mode(Model& m,int mode);                                      // 0C16E980  what lies beyond the texture's edges: 0 repeat, 1 to 3 hold the last point

// ---- Files ----------------------------------------------------------------------------------------------------------------------------
// A model called NAME is four files: NAME_pol.bin, NAME_pol.tbl, NAME_tex.bin and NAME_tex.tbl. The .tbl files say where things begin in the .bin files,
// as addresses of the computer the artists used, so only the distance from the first one matters.

struct TextureEntry {                   // 16 bytes, NAME_tex.tbl
    std::int16_t width,height;          // 8 to 1024
    std::uint32_t kind;                 // how it is stored, see textures.h
    std::uint32_t place;                // in NAME_tex.bin
    std::int32_t common_number;         // (?) number in a list shared by several files; 0 in every texture on the disc; only used by routines that are asked to
};
void place_shapes(std::uint32_t* table,std::int32_t count,std::uint32_t loaded_at);                 // part of 0C058860, 0C06C9C0, 0C0D8A80
void place_textures(TextureEntry* table,std::int32_t count,std::uint32_t loaded_at);
}   // namespace idas3
