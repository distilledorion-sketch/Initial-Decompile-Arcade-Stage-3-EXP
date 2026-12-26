#include "text.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace idas3 {
namespace {
constexpr int kNewLine=10,kLastLetter=96*96;                // 96 rows of 96 letters
int number_of(const char* text){                            // row and column of a two-byte letter
    const auto part=[](char c){return static_cast<std::uint8_t>(c-0xA0);};
    return part(text[0])*96+part(text[1]);
}
void add(Font& f,Letter* written,const FontFiles& files,int code){
    const std::uint16_t number=files.numbers[code];
    if(number!=0xffff)written[f.letters++]={number,f.x,f.y,f.z-0.014f};              // a letter the file lacks leaves a gap
}
void step(Font& f,float part){                              // 0C0C6D20, 0C0C6D60
    if(f.top_to_bottom)f.y=std::fma(f.line_step,part,f.y);else f.x=std::fma(f.letter_step,part,f.x);
}
Spot on_screen(const Letter& l){return {(l.x-320.0f)/100.0f,(-l.y+240.0f)/100.0f,l.z};}
}

void place_text(Font& f,float x,float y){f.start_x=f.x=x;f.start_y=f.y=y;f.line_start=f.top_to_bottom?y:x;}
void empty_text(Font& f){f.letters=f.shown=0;f.x=f.start_x;f.y=f.start_y;}

void new_line(Font& f){
    if(f.top_to_bottom){f.x-=f.letter_step*f.size;f.y=f.line_start;}
    else{f.x=f.line_start;f.y=std::fma(f.line_step,f.size,f.y);}
}

// A byte that begins no letter is passed over, but in a text with ordinary one-byte letters it takes the next byte for the second half.
void write_text(Font& f,Letter* written,const FontFiles& files,const char* text){
    const int length=static_cast<int>(std::strlen(text));
    for(int i=0;i<length;){
        if(text[i]==kNewLine){new_line(f);++i;continue;}
        const int code=number_of(text+i);
        if(code>kLastLetter){++i;continue;}
        add(f,written,files,code);step(f,f.size);i+=2;
    }
}

float narrower(const FontFiles& files,Spacing spacing,const char* letter){
    const int list=static_cast<int>(spacing);
    if(spacing==Spacing::SixSevenths)return 0;
    for(int i=0;i<files.narrower_count[list];++i)
        if(!std::strncmp(files.letter(files.narrower[list][i].letter),letter,2))return files.narrower[list][i].by;
    return 0;
}

void write_text(Font& f,Letter* written,const FontFiles& files,const char* text,Spacing spacing){
    const int length=static_cast<int>(std::strlen(text));
    for(int i=0;i<length;){
        if(text[i]==kNewLine){new_line(f);++i;continue;}
        const int code=number_of(text+i);
        if(code>kLastLetter){++i;continue;}
        add(f,written,files,code);
        float part=spacing==Spacing::SixSevenths?f.size*6.0f/7.0f:0;
        if(part==0)part=1.0f-narrower(files,spacing,text+i);                         // these forget the size of the letters
        step(f,part);i+=2;
    }
}

void draw_text(const Font& f,const Letter* written,LetterScreen& screen){
    for(int i=0;i<f.shown;++i)screen.letter(written[i].number,on_screen(written[i]),f.size);
}
void draw_text_in_colour(const Font& f,const Letter* written,LetterScreen& screen){
    for(int i=0;i<f.shown;++i)screen.letter(written[i].number,on_screen(written[i]),1);
}

int find_letter(const AlphabetFiles& files,char c){
    constexpr int kLetters=62;
    for(int i=0;i<kLetters;++i)if(files.character(files.letters[i].character)==c)return i;
    return -1;
}

float text_width(const Alphabet& a,const AlphabetFiles& files,const char* text){
    float width=0;
    for(;*text;++text){const int l=find_letter(files,*text);width=std::fma(l<0?a.unknown_letter:files.letters[l].width,a.width,width);}
    return width;
}

void draw_line(const Alphabet& a,const AlphabetFiles& files,const char* text,const AlphabetLine& l,AlphabetScreen& screen){
    constexpr float kLineStep=24;
    constexpr int kColours=4;
    const auto darker=[&](std::uint32_t c){
        std::uint32_t result=0;
        for(int shift=0;shift<32;shift+=8){
            const int part=static_cast<int>(c>>shift&255);
            if(part>l.darker)result|=static_cast<std::uint32_t>((part-l.darker)&255)<<shift;
        }
        return result;
    };
    const std::uint32_t colour=darker(l.colour<kColours?files.colours[l.colour]:0xff000000u);
    const int count=std::min(l.count,static_cast<int>(std::strlen(text)));
    float from_left=0;
    for(int i=0;i<count;++i){
        const int letter=find_letter(files,text[i]);
        const float x=l.x+from_left;
        from_left=std::fma(letter<0?a.unknown_letter:files.letters[letter].width,a.width,from_left);
        if(letter<0||i<l.first)continue;
        const float texture=a.width<1?0.9f:1.0f;            // compressed letters leave out the last tenth of their picture
        screen.letter(a.first_picture+letter,x,std::fma(kLineStep,static_cast<float>(l.line),l.y),a.width,a.height,texture,colour);
    }
}
}   // namespace idas3

namespace idas3 {

LettersNeeded letters_needed(const char* text,std::int32_t length,const std::uint16_t* number_of_letter){
    LettersNeeded out{0,{}};std::vector<bool> seen(kLastLetterCode+1,false);
    for(std::int32_t at=0;at<length;){
        const int code=letter_code(text[at],text[at+1]);
        if(text[at]==10||code>kLastLetterCode){++at;continue;}
        if(number_of_letter[code]!=kNotInFont){
            ++out.in_text;
            if(!seen[static_cast<std::size_t>(code)]){seen[static_cast<std::size_t>(code)]=true;out.numbers.push_back(number_of_letter[code]);}
        }
        at+=2;
    }
    return out;
}
LetterShape letter_shape(float width,float height){
    const float right=width*0.01f,bottom=-(height*0.01f);
    return {{{0,0,0,0,0},{0,bottom,0,-1,0},{right,0,1,0,0x60000000},{right,bottom,1,-1,0xa0000000}}};
}
LetterSizes letter_sizes(const LetterSizes& asked,const FontHeader& file){
    const float width=static_cast<float>(file.width),height=static_cast<float>(file.height);
    return {asked.width>0?asked.width:width,asked.height>0?asked.height:height,asked.cell_width>0?asked.cell_width:width,asked.cell_height>0?asked.cell_height:height};
}
}   // namespace idas3
