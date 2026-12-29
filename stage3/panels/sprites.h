// The two kinds of picture sheet from the inside, and the numbers that are made of flat sprites.
//
// pictures.h says how a panel uses a sheet. Behind it are two classes. iSprPol: every picture is a small flat model in front of a camera. iSprSpr: every picture is
// a sprite, some corners in pixels, which the graphics chip draws without a camera. Menus and panels use the first, the display of a race mostly the second.
//
// Numbers in sprites (iSprNum and its family) differ from those in numbers.h in one thing: the digit is not another picture but the same one with another texture. The ten
// textures of a set follow each other, so "which texture" is simply the number of the first one plus the digit.
#pragma once
#include "../models/model_set.h"
#include "../sequence/address.h"
#include "pictures.h"
#include <cstddef>

namespace idas3 {

// ---- Sheets of models: iSprPol, 84 bytes ----------------------------------------------------------------------------------------------------
struct SheetView {float x,y,z,size;};   // first all of it is made `size` times as large, then moved to x, y, z
// A picture that is farther away has to be larger to look the same: 2.4 (half the height of the screen, in hundreds of pixels) fit into the view at a
// distance of 2.4 / tangent. `tangent`: of half the view's angle, as set by 0C1458C0.
float size_at_depth(float z,float tangent);
struct ModelScreen {
    virtual Spot place_of(int picture)=0;                   // 0C1466E0
    virtual std::uint32_t model_of(int picture)=0;
    virtual void model(std::uint32_t model,SheetView at,float width,float height)=0;              // 0C1D7120
protected:
    ~ModelScreen()=default;
};
void show_picture(int picture,int pictures,float tangent,ModelScreen& s);           // 0C145920  a number that the sheet does not have shows nothing
struct ShownSize {float width,height;};                     // 0C145900
void show_picture_moved(int picture,Spot by,std::uint32_t other_model,ShownSize size,float tangent,ModelScreen& s); // 0C145EC0  other_model: shown instead, 0 = none
void show_model_in_place_of(int picture,std::uint32_t model,float tangent,ModelScreen& s);           // 0C145B00  picture -1: the top left corner of the screen
void show_whole_sheet(int pictures,float tangent,ModelScreen& s);                   // 0C145DC0  all in the place of the first
SheetView stand_at(int picture,float tangent,ModelScreen& s);                       // 0C145A00  for other models that are drawn next to a picture

// ---- Sheets of sprites: iSprSpr -------------------------------------------------------------------------------------------------------------
enum SpriteSettings : std::uint32_t {   // read in 0C1E7E80 and 0C1E8500
    kLeftAtX=1,kMiddleAtX=2,kRightAtX=3,                    // which side of the picture x is
    kTopAtY=4,kMiddleAtY=8,kBottomAtY=12,                   // and y. None of the two at all: left and top
    kMirrored=16,kUpsideDown=32,
    kDepthTest=0x700,                   // the chip's comparison of depths; 0 stands for 4, "nearer than what is there"
    kFog=0x800,kSmoothed=0x1000,        // without them: no fog, and pixels are not blended when a picture is enlarged
    kGeneralColour=0x2000,              // the colour at 0C379C40 instead of white
    kInsideWindow=0x8000,kOutsideWindow=0xc000,             // only this side of the chip's clipping window
    kFiner=0x10000,                     // the chip's super sampling
    kOwnColour=0x20000
};
struct SpritePicture {                  // 80 bytes. What the graphics chip is given (0C1E7E80), with the values that a new one starts with
    std::uint32_t texture=0;
    float x=0,y=0,z=0;                  // pixels from the top left
    float width=1,height=1;             // 16   times the size of the texture
    float left=0,low=0,right=1,high=1;  // 24   which part of the texture: from (left, 1-low) to (right, 1-high)
    std::uint32_t turn=0;               // 40   65,536 to a full turn
    float opacity=1;                    // 44   below 1 it is drawn in the see-through pass
    std::int32_t pass=-1;               // 48   0 solid, 2 see-through, 4 with holes; -1: by opacity and texture
    std::uint32_t settings=kLeftAtX|kTopAtY;                // 52   SpriteSettings
    std::uint32_t colour=0,highlight=0; // 56   red, green, blue; only read with kOwnColour, or the sprite is white. The highlight is added to the picture
    std::uint32_t unknown_64[4]={0,0,0,0};                  // 64   not read by the library
};
static_assert(sizeof(SpritePicture)==80);
struct SpriteFileEntry {std::uint32_t texture;std::int32_t corners;std::uint32_t column,row;};          // .tbl  column, row: counted from 1 where a menu repeats one texture, else 0. Not read
// Of a corner only the place is read, and only of the top left one. The rest was found in the files (all 844 corners on the disc agree): u and v on the texture, v from the
// bottom up; white; and the entry once more: texture, row << 16, column << 24. So a sprite is always drawn as large as its whole texture, even where u and v name a part of it.
struct SpriteCorner {float x,y,z;float u,v;std::uint32_t colour,entry;};              // .bin, 28 bytes
// The artist's program leaves crooked numbers in the files. On loading, corners go to whole pixels, or the letters would be blurred, and the depth is squeezed into a
// thin layer. 0C143F40, 0C1566C0
void tidy_corner(SpriteCorner& c);
SpritePicture picture_from_corners(const SpriteFileEntry& e,const SpriteCorner* corners,std::uint32_t first_texture);
void put_sprite(SpritePicture& p,float x,float y,float z);  // 0C144600  a depth of 0 means "leave it"

struct SpriteScreen {virtual void sprite(const SpritePicture& p)=0;protected:~SpriteScreen()=default;};
SpritePicture with_texture_of(const SpritePicture& p,const SpritePicture& other);   // 0C1444A0

// ---- Numbers in sprites ---------------------------------------------------------------------------------------------------------------------
struct SpriteNumber {                   // iSprNum, 24 bytes. Digits from right to left, as everywhere
    const SpritePicture *zero,*dash;    // whose textures are used
    const SpritePicture* places;
    std::int32_t digits;
    float down;                         // moves the whole number
};
void draw_sprite_number(const SpriteNumber& n,std::uint32_t packed,SpriteScreen& s);                      // 0C0DACA0
void draw_sprite_dashes(const SpriteNumber& n,SpriteScreen& s);                                            // 0C0DAD20
void draw_part(const SpriteNumber& n,const SpritePicture& part,SpriteScreen& s);    // 0C0DB0C0, 0C0DB3C0: a decimal point, or the marks ' " . of a time. It moves with the number
struct SpriteRealNumber {               // iSprRealNum, 36 bytes
    std::int32_t digits,decimals;       // 24   one digit before the decimals stays, even if it is 0
    const SpritePicture* point;         // nullptr: none
};
void draw_sprite_real_number(SpriteNumber& n,const SpriteRealNumber& r,std::uint32_t packed,SpriteScreen& s);       // 0C0DB160
void draw_sprite_real_dashes(const SpriteNumber& n,const SpriteRealNumber& r,SpriteScreen& s);           // 0C0DB120
// iSprPlusMinus: a sign in the place to the left of the number. 0C0DB6C0
void draw_sprite_signed(SpriteNumber& n,const SpriteRealNumber& r,const SpritePicture& plus,const SpritePicture& minus,std::uint32_t packed,SpriteScreen& s);
void draw_sprite_time(const SpriteNumber& n,const SpritePicture* const (&marks)[3],std::uint32_t packed,SpriteScreen& s);           // 0C0DB480  iSprTime
void draw_sprite_no_time(const SpriteNumber& n,const SpritePicture* const (&marks)[3],SpriteScreen& s);  // 0C0DB440

// ---- The same objects as they lie in memory -------------------------------------------------------------------------------------------------
struct SheetInMemory {                  // iSprPol, 84 bytes
    std::uint32_t methods;
    ModelFiles files;                   //  4
    Address<Spot> places;               // 56  (-3.2, 2.4, -0.15) for every picture. The sheet makes, fills and releases the list (0C145220 and the routines that end the sheet) and none of its methods reads it: the places come out of the models
    std::uint32_t shown_models;         // 60  a list with a model for each picture
    std::int32_t view_angle;            // 64  half of it, 65,536 to a turn: 8192
    std::int32_t first_texture;         // 68
    ShownSize size;                     // 72
    float tangent;                      // 80
};
static_assert(sizeof(SheetInMemory)==84&&offsetof(SheetInMemory,size)==72);
struct SpriteSheetInMemory {            // iSprSpr, 44 bytes
    std::uint32_t methods,own_methods;
    std::int32_t textures;              //  8
    std::uint32_t unknown_12,pixels;
    Address<SpritePicture> pictures;    // 20
    std::int32_t picture_count,first_texture;               // 24
    Address<SpriteFileEntry> entries;   // 32
    std::int32_t entry_count;           // 36
    std::uint32_t corners;              // 40  a list with an address of SpriteCorners for each picture
};
static_assert(sizeof(SpriteSheetInMemory)==44);
struct SpriteNumberInMemory {           // iSprNum, 24 bytes
    std::uint32_t methods;
    Address<SpritePicture> zero,dash,places;                //  4
    std::int32_t digits;                // 16
    float down;                         // 20
};
struct SpriteRealNumberInMemory {       // iSprRealNum, 36 bytes
    SpriteNumberInMemory number;
    std::int32_t all_digits,decimals;   // 24
    Address<SpritePicture> point;       // 32
};
struct SpriteSignedInMemory {           // iSprPlusMinus, 44 bytes
    SpriteRealNumberInMemory real;
    Address<SpritePicture> plus,minus;  // 36
};
struct SpriteTimeInMemory {             // iSprTime, 36 bytes
    SpriteNumberInMemory number;
    Address<SpritePicture> marks[3];    // 24  ' " and the point
};
static_assert(sizeof(SpriteNumberInMemory)==24&&sizeof(SpriteRealNumberInMemory)==36&&sizeof(SpriteSignedInMemory)==44&&sizeof(SpriteTimeInMemory)==36);
}   // namespace idas3
