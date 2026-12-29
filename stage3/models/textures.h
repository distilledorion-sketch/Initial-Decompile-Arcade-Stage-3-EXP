// How textures are stored on the disc (NAME_tex.bin), and how the program keeps each of them once in the graphics memory, however many models use it.
#pragma once
#include "model_file.h"

namespace idas3 {

// ---- How the pixels are stored: TextureEntry::kind ------------------------------------------------------------------------------------
// Bits 0 to 7, the colours: 0 = 1 bit opacity and 5+5+5, 1 = 5+6+5, 2 = 4+4+4+4, 3 = two pixels share their hue (YUV), 4 = relief.
// Bits 8 to 15, the arrangement:
enum Arrangement : std::uint32_t {
    kSquare=1,kSquareSmaller=2,         // pixels in the chip's zigzag order. "Smaller": before it come ever smaller copies, for the distance
    kCodebook=3,kCodebookSmaller=4,     // 256 blocks of 2 by 2 pixels, then one byte per block
    kColours16=5,kColours16Smaller=6,kColours256=7,kColours256Smaller=8,    // numbers into a palette
    kRectangle=9,                       // row by row
    kWideRows=11,                       // row by row, but rows in memory are longer than the picture; no texture on the disc is of this kind
    kZigzagRectangle=13,kSquareTight=14,kSquareTightSmaller=15,             // the last two are treated like 1 and 2; no texture on the disc is of either kind
    kSmallCodebook=16,kSmallCodebookSmaller=17                              // fewer blocks: 16 to 128, or 256 with smaller copies
};
enum TextureLayout : std::uint32_t {kHasSmaller=1,kZigzag=4,kHasCodebook=8,kRowLength=16,kHasPalette=32};

struct StoredTexture {                  // 60 bytes, 0C9869E0
    std::uint32_t family;               //  0  3 with a small codebook, otherwise 2
    std::uint32_t colour_size;          //  4  1: two bytes; 3: four, only with a 32-bit palette
    std::uint32_t colours;              //  8  as the chip wants it, bits 27 to 29
    std::int32_t width,height;          // 12
    std::uint32_t bytes;                // 20  in the file and in the graphics memory
    std::uint32_t layout;               // 24  TextureLayout
    std::uint32_t place;                // 28  in the graphics memory
    std::uint32_t unknown_32[2];
    std::int32_t missing;               // 40  it did not fit or could not be read; the plain texture is shown instead
    std::int32_t users;                 // 44
    std::uint32_t size_code,place_code; // 48  what every strip that shows it needs
    std::int32_t slot;                  // 56  its own number, -1: free
};
bool describe_texture(StoredTexture& t,int width,int height,std::uint32_t kind,bool palette_32_bit);           // 0C2136A0, 0C213C20. False: not possible
void make_codes(StoredTexture& t);                                          // 0C1F7420

// ---- One texture, many users ----------------------------------------------------------------------------------------------------------
// Models number their textures from 0 in every file. While a file is prepared, `base` is added; the next file gets base + the number of textures in this one.

struct TextureUse {std::int32_t users,slot;};                               // 0C985DE4, by number + base
struct GraphicsMemory {
    virtual int create(StoredTexture& t,const TextureEntry& e)=0;           // 0C212AC0  0, or why it failed: 4 = size or kind not possible
    virtual void fill(StoredTexture& t,std::uint32_t pixels)=0;             // 0C212DC0
    virtual bool discard(StoredTexture& t)=0;                               // 0C2131E0  true: it failed
protected:
    ~GraphicsMemory()=default;
};
struct TextureStore {
    TextureUse* uses;
    StoredTexture* textures;
    std::uint32_t* taken;std::int32_t taken_words;                          // 0C985DE0, 0C37C744  one bit per slot
    const StoredTexture& plain;                                             // 0CB0F724  shown where a texture is missing
    std::int32_t base;                                                      // 0C989FC8
    std::uint32_t colour_mode;                                              // 0C37C754  written into every strip, 0 while loading
    GraphicsMemory& memory;
};
bool prepare_textures(Model& m,const TextureEntry* entries,TextureStore& s);                        // 0C1D8A60, 0C1D8480. True: something is missing
bool prepare_textures(ShapeHead& shape,const TextureEntry* entries,TextureStore& s);                // 0C1D8A60, 0C1DC380. The same for a shape before it is compiled
bool release_textures(Model& m,TextureStore& s);                            // 0C1D8F60, 0C1D8C20
// Give the strips of a model their textures again, for a copy of a model. `other_numbers` may be null.                0C1D9080. True: one is not loaded
bool rebind_textures(Model& m,const TextureEntry* other_numbers,TextureStore& s);
// Put other pixels of the same size and kind where a texture is. This is how the reflections on the paint get a new picture 30 times a second.
// `number` counts from `base`; with kFromStart added it does not. False: no such texture, or it is missing.
constexpr std::uint32_t kFromStart=0x80000000;
bool replace_picture(std::uint32_t number,std::uint32_t pixels,TextureStore& s);                    // 0C1F6FA0
}   // namespace idas3
