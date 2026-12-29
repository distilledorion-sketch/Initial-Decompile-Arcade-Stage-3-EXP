// Typing the name on a new card.
#pragma once
#include "selection.h"
#include <cstddef>

namespace idas3 {

// The keys on the screen. 0 to 49 are letters. There are three pages: katakana, hiragana and Latin.
enum NameKey : std::int32_t {kSpaceKey=50,kEraseKey=51,kEndKey=52,kVoicedKey=59,kHalfVoicedKey=60,kHiraganaKey=998,kLatinKey=999};
constexpr int kKeysPerPage=61,kSpaceLetter=220,kLongestName=5;
struct KeyLetter {                      // 0C2690C8, 24 bytes
    std::int32_t letter;
    std::int32_t to_voiced,to_half_voiced;                                  // added for the letter with that mark
    std::int32_t has_voiced,has_half_voiced,unknown_20;
};
struct NameEntry {
    struct Letter {std::int32_t letter,key;};
    Letter (&letters)[kLongestName];
    std::int32_t &count,&page;          // page: 0 katakana, 1 hiragana, 2 Latin
    std::int32_t &key,&done,&phase;
    std::uint8_t& out_of_time;
};
struct NameWords {                      // the texts stay in the game
    virtual const char* letter(int letter)=0;                               // two bytes, EUC-JP
    virtual const char* banned(int i)=0;                                    // the list ends with an empty name
    virtual const char* instead(int i)=0;
protected:
    ~NameWords()=default;
};
struct NameInput {int key;bool accept,erase;};                              // key: the one under the cursor
constexpr std::uint32_t kNameReplaced=0x10000;                              // in the result flags; the developers' "ero"
struct NameScreenInMemory {             // iSelName, 620 bytes
    MenuScreenInMemory screen;
    std::uint32_t unknown_440[5];
    std::int32_t key;                   // 460  the one under the cursor
    std::uint32_t view;                 // 464  an iBoundSelect (Exit deletes it as one): the mark that slides from key to key, asked where the cursor is
    std::uint32_t unknown_468;
    std::int32_t done,unknown_476;      // 472
    NameEntry::Letter letters[kLongestName];                // 480
    std::uint32_t unknown_520[2];
    std::int32_t count;                 // 528
    std::uint8_t unknown_532[56];
    std::int32_t phase,unknown_592[2];  // 588
    std::int32_t page;                  // 600  0 katakana, 1 hiragana, 2 Latin
    std::uint8_t out_of_time,unknown_605[3];
    std::uint32_t unknown_608[3];
};
static_assert(sizeof(NameScreenInMemory)==620&&offsetof(NameScreenInMemory,letters)==480&&offsetof(NameScreenInMemory,page)==600);
void update_name_entry(NameEntry& n,const NameInput& in,bool clock_over,const KeyLetter* keys,NameWords& words,std::uint32_t& flags,MenuOutput& out);        // 0C1279C0
}   // namespace idas3
