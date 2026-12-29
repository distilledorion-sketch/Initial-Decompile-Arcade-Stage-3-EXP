// Text on the screen. There are two kinds of lettering, and neither breaks lines by itself: every line break is a character in the text.
//
// 1. iFont: Japanese lettering, for everything a rival says, for names, parts and messages. The text is in EUC-JP: two bytes a letter, both from A1
//    to FE, and the byte 10 for a new line. Latin letters are the wide Japanese ones. So that English does not look stretched, there are five lists
//    of letters that need less room, one for each lettering: a list says by how much the step to the next letter is shortened, between an eighth and
//    seven eighths. A font loads only the letters it was told it would need (iFontFactory gets a text with all of them), because each letter is a
//    texture of its own. Lines can also run from top to bottom, for Japanese; nothing in this version asks for it: all ten callers of the switch (0C0C6DA0) pass 0.
//    The rivals' talks use the Latin file `alphabet` for it, and a table (0C31B684) turns every byte of the script into two. Four small letters are signs of their own:
//    b, c, d become the pictures III, IV, VII and f the sign for infinity; the picture II (e) is only reached by enSprite. All other small letters become a space.
// 2. enSprite: a Latin alphabet of 62 characters with a width for each, for the lesson after a time attack and one more screen. One byte a letter.
//
// Positions of letters are in pixels from the top left corner; pictures use units of 100 pixels from the middle (pictures.h).
//
// In the program, but never used: a second player for the rivals' talk, made for enSprite and English, which shows subtitles by the clock and not
// letter by letter (0C1CB940 to 0C1CD4A0; nothing calls them). It has a script of its own at 0C36A600 to 0C378690, 3,373 lines. That is not another translation but
// another story: a draft of the talks of the second version, with 26 rivals; that game holds it too and does not show it (story/SECOND_SCRIPT.md). ("THE EVO C" in it should have a small c, the sign IV; four lines have it wrong.)
#pragma once
#include "pictures.h"
#include <cstddef>
#include <vector>

namespace idas3 {

struct Letter {std::int32_t number;float x,y,z;};
struct Font {                                               // iFont, 100 bytes
    std::uint32_t methods,unknown_4[3];
    float letter_step,line_step;                            //  16  pixels
    float size;                                             //  24  1 = as in the file
    std::int32_t top_to_bottom;                             //  28
    float x,y,start_x,start_y,line_start;                   //  32  where the next letter goes
    std::int32_t letters;                                   //  52
    std::uint32_t numbers;                                  //  56  game address: number of the letter for every pair of bytes, FFFF = not in the file
    std::uint32_t place_of_number,shapes,written;           //  60  place_of_number: which of the shapes a letter has, by its number. written: game address of the Letters
    std::int32_t room;                                      //  72  how many letters fit, never looked at while writing
    std::uint32_t coloured_shapes,unknown_80;               //  76  a second set, for draw_text_in_colour()
    std::uint32_t colour;                                   //  84
    float z;                                                //  88
    std::uint32_t unknown_92;
    std::int32_t shown;                                     //  96  the first so many letters are drawn. iFontTalk counts this up (talk.h)
};
static_assert(sizeof(Letter)==16&&sizeof(Font)==100);
struct Narrower {std::uint32_t letter;float by;};           // letter: game address of its two bytes
enum class Spacing {Lettering0,Lettering1,Lettering2,SixSevenths,Lettering4,Lettering5};                             // Lettering4: what the rivals say
struct FontFiles {                                          // what a font looks things up in
    const std::uint16_t* numbers;                           // Font::numbers
    const Narrower* narrower[6];std::int32_t narrower_count[6];
                                                            // 0C33919C, 0C3392B4, 0C3393F4, -, 0C339524, 0C339714 with 35, 40, 38, -, 62, 35 entries
    virtual const char* letter(std::uint32_t address)const=0;
protected:
    ~FontFiles()=default;
};
void place_text(Font& f,float x,float y);                   // 0C0C6C20
void empty_text(Font& f);                                   // 0C0C64C0
void new_line(Font& f);                                     // 0C0C6CC0
void write_text(Font& f,Letter* written,const FontFiles& files,const char* text);                                    // 0C0C68E0  every letter equally wide
void write_text(Font& f,Letter* written,const FontFiles& files,const char* text,Spacing spacing);                    // 0C0C6A00
float narrower(const FontFiles& files,Spacing spacing,const char* letter);                                            // 0C191060

struct LetterScreen {virtual void letter(int number,Spot at,float size)=0;protected:~LetterScreen()=default;};
void draw_text(const Font& f,const Letter* written,LetterScreen& screen);            // 0C0C6560
void draw_text_in_colour(const Font& f,const Letter* written,LetterScreen& screen);  // 0C0C66E0  letters whose colour can be changed. They ignore `size`

// ---- The Latin alphabet
// ----------------------------------------------------------------------------------------------------------------------------
struct AlphabetLetter {std::uint32_t character;float width;};                        // 0C3786A0, 62 of them
struct Alphabet {                                           // enSprite
    std::uint8_t unknown_0[20];
    std::int32_t first_picture;                             //  20
    std::uint8_t unknown_24[8];
    float width,height;                                     //  32  how much the letters are stretched
    float unknown_letter;                                   //  40  the room for a character it does not have
};
struct AlphabetFiles {
    const AlphabetLetter* letters;const std::uint32_t* colours;                      // colours 0C378890
    virtual char character(std::uint32_t address)const=0;
protected:
    ~AlphabetFiles()=default;
};
struct AlphabetScreen {
    virtual void letter(int picture,float x,float y,float width,float height,float texture_width,std::uint32_t colour)=0;
protected:
    ~AlphabetScreen()=default;
};
int find_letter(const AlphabetFiles& files,char c);         // 0C1CB160  -1 = not there
float text_width(const Alphabet& a,const AlphabetFiles& files,const char* text);     // 0C1CB420
struct AlphabetLine {
    int line,colour;
    int darker;                                             // taken off every part of the colour, for fading. Both callers, the lesson (0C18E102) and the petrol station page (0C0D10C6), pass -1 with colour 4: black 0xff000000 becomes 0x00010101
    int first,count;                                        // letters before `first` only take room
    float x,y;
};
void draw_line(const Alphabet& a,const AlphabetFiles& files,const char* text,const AlphabetLine& l,AlphabetScreen& screen);                   // 0C1CB200

// ---- Which letters a font loads: iFontFactory -------------------------------------------------------------------------------------------------
// A font is made with one text that holds every letter it will ever show. Each different letter becomes a small flat model of its own with the letter's
// texture on it. 0C0C5420
constexpr int kNotInFont=0xffff,kLastLetterCode=9216;
// The place of a pair of bytes in the font's list of numbers: 96 for every step of the first byte.
constexpr int letter_code(char first,char second){return static_cast<std::uint8_t>(second-160)+static_cast<std::uint8_t>(first-160)*96;}
struct LettersNeeded {
    std::int32_t in_text;               // letters of the text that the font has, repeats counted: how many a line of this font can hold
    std::vector<std::int32_t> numbers;  // the number of every different letter, in the order they first appear
};
// A byte that begins no letter of the list is skipped alone, so the next pair starts one byte later. That is how a new line (10) is passed over; the original
// also asks for it by name, which changes nothing.
LettersNeeded letters_needed(const char* text,std::int32_t length,const std::uint16_t* number_of_letter);
struct LetterCorner {float x,y,u,v;std::uint32_t kind;};    // in units of 100 pixels, from the top left corner of the letter
struct LetterShape {LetterCorner corner[4];};
LetterShape letter_shape(float width,float height);         // the same for every letter of a font
struct FontHeader {std::int16_t width,height;};             // the first four bytes of the font's texture file: the size if none is asked for
struct LetterSizes {float width,height,cell_width,cell_height;};            // all four are copied into every text the factory makes (16 bytes to Font +8, pages 0C0C4000.txt): the last two are its letter_step and line_step
LetterSizes letter_sizes(const LetterSizes& asked,const FontHeader& file);  // a size of 0 or less means: as the file says

struct FontFactoryInMemory {            // iFontFactory, 76 bytes
    std::uint32_t methods;
    std::int32_t textures;              //  4
    std::uint32_t font_file;            //  8  a FontHeader, then the textures
    std::uint32_t unknown_12;
    std::int32_t first_texture;         // 16
    LetterSizes sizes;                  // 20
    std::uint32_t number_of_letter;     // 36  the file with a number for every pair of bytes, kNotInFont where there is none
    std::uint32_t letter_memory,letter_shapes;              // 40  lists, one entry for each different letter
    std::uint32_t place_of_number;      // 48  a list by number of the texture: which of the letters made it is
    std::uint32_t letter_models;        // 52
    std::int32_t letters_made;          // 56
    std::int32_t letters_in_text;       // 60  LettersNeeded::in_text
    std::int32_t letters_in_font;       // 64  the size of the list at 36
    std::uint32_t numbers;              // 68  LettersNeeded::numbers
    std::uint32_t colour;               // 72
};
static_assert(sizeof(FontFactoryInMemory)==76&&offsetof(FontFactoryInMemory,letters_made)==56);
}   // namespace idas3
