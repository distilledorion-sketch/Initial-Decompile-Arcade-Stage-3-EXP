#include "selection_name.h"
#include <cstring>

namespace idas3 {
namespace {

void type(NameEntry& n,int key,const KeyLetter* keys){                      // 0C127920
    key+=n.page*kKeysPerPage;
    if(n.count>=kLongestName)return;
    n.letters[n.count]={keys[key].letter,key};
    ++n.count;
}

// Compared as katakana, so a rude word cannot be hidden in hiragana. Every word on the list turns into the same harmless one.
void replace_rude_name(NameEntry& n,NameWords& words,std::uint32_t& flags){
    constexpr int kHiragana=81;
    char text[2*kLongestName+1];
    for(int i=0;i<n.count;++i){
        int letter=n.letters[i].letter;
        if(letter>=kHiragana&&letter-kHiragana<=80)letter-=kHiragana;
        std::memcpy(text+2*i,words.letter(letter),2);
    }
    text[2*n.count]=0;
    for(int i=0;*words.banned(i);++i){
        if(std::strcmp(text,words.banned(i)))continue;
        flags|=kNameReplaced;
        const char* instead=words.instead(i);
        n.count=0;
        for(;*instead;instead+=2){
            int letter=0;
            while(std::strncmp(words.letter(letter),instead,2))++letter;
            n.letters[n.count++].letter=letter;
        }
        return;
    }
}

void finish(NameEntry& n,NameWords& words,std::uint32_t& flags){
    if(n.count==0){                                         // nothing typed: SEGA
        constexpr int kName[4]={180,166,168,162};
        for(int i=0;i<4;++i)n.letters[i]={kName[i],kName[i]};
        n.count=4;
    }
    while(n.count>0&&n.letters[n.count-1].letter==kSpaceLetter)--n.count;
    replace_rude_name(n,words,flags);
    n.done=1;++n.phase;
}

void mark(NameEntry& n,const KeyLetter* keys,bool voiced){  // adds the mark to the last letter, if there is such a letter
    if(n.count==0)return;
    NameEntry::Letter& last=n.letters[n.count-1];
    const KeyLetter& k=keys[last.key];
    if(voiced?k.has_voiced:k.has_half_voiced)last.letter=k.letter+(voiced?k.to_voiced:k.to_half_voiced);
}
}   // namespace

// This version of the game opens the Latin page and has no keys for the kana pages and their marks. The code for them is still there.
// Accelerator or START presses the key, brake or VIEW CHANGE erases. After 60 seconds the name is taken as it is.
void update_name_entry(NameEntry& n,const NameInput& in,bool clock_over,const KeyLetter* keys,NameWords& words,std::uint32_t& flags,MenuOutput& out){
    constexpr int kKeySound=5;
    if(n.key!=in.key)out.sound(kKeySound);
    n.key=in.key;
    if(clock_over){n.out_of_time=1;n.key=kEndKey;}
    if(in.erase&&n.count>0){--n.count;return;}
    if(!in.accept&&!n.out_of_time)return;
    if(n.out_of_time)n.key=kEndKey;
    out.sound(n.key==kEndKey?kConfirmSound:kMoveSound);
    switch(n.key){
    case kHiraganaKey:n.page=n.page==1?0:1;break;
    case kLatinKey:n.page=n.page==2?0:2;break;
    case kVoicedKey:case kHalfVoicedKey:
        mark(n,keys,n.key==kVoicedKey);
        break;
    case kEraseKey:if(n.count>0)--n.count;break;
    case kEndKey:finish(n,words,flags);break;
    case kSpaceKey:                                         // not as the first letter; with five letters it erases one
        if(n.count==0)break;
        if(n.count<kLongestName)n.letters[n.count++]={kSpaceLetter,kSpaceKey};
        else --n.count;
        break;
    default:type(n,n.key,keys);
    }
}
}   // namespace idas3
