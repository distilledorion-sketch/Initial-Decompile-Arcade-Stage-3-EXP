#include "relay.h"
#include <algorithm>
#include <cmath>

namespace idas3 {

int other_cabinet(const CabinetState* const* cabinets,int count,int own){
    for(int i=0;i<count;++i)if(i!=own&&!cabinets[i]->absent)return i;
    return -1;
}

NameCodes name_codes(const CabinetState& other){
    NameCodes n{};
    for(int i=0;i<5&&other.name[i]!=0xdd;++i)n.code[i]=other.name[i];
    return n;
}

std::string level_text(int level,RelayGlyphs& glyphs){
    int digits=1,place=1;
    for(int rest=level;rest>9;rest/=10){place*=10;++digits;}
    std::string text;
    for(;digits>0;--digits,place/=10)text+=glyphs.of_digit(level/place%10);
    return text;
}

RelayText relay_text(RelayLabels& l,int letters,const NameCodes& name,int level,RelayGlyphs& glyphs){
    RelayText t;
    t.letter_width=16;
    l.updates=0;
    l.letters=letters;
    if(letters>0){
        for(int i=0;i<letters;++i)t.name+=glyphs.of_name(static_cast<unsigned>(name.code[i])<=kLastNameCode?name.code[i]:0);
    }else{                                                  // a player without a card has no name
        l.letters=glyphs.no_name_letters();
        t.name=glyphs.no_name();
        t.letter_width=13;
    }
    t.level=level_text(level,glyphs);
    t.letters_needed=t.name+t.level+"\xa3\xb1\xa3\xb2";     // and "12", for no reason that is left in the code
    return t;
}

void write_relay_text(const RelayLabels& l,const RelayText& t,RelayTextOutput& out){
    out.write(81,42,t.name);
    const int missing=std::max(5-l.letters,0);              // the second one stays in the middle of a field for five letters
    out.write(static_cast<float>(missing)*9.0f-4.0f+110.0f,123,t.name);
    out.write(270,42,t.level);
}

namespace {
constexpr int kSlide=20;                                    // updates a board needs to slide in or out

// Where a board is: 0 = in its place, 1 to 20 = on the way out to the left, -19 to -1 = on the way in from the right, 20 = outside.
int board_step(int updates){
    constexpr int kStays=180,kComesBack=380;
    const int t=updates%kStreakPictureTurn;
    if(t<kStays)return 0;
    if(t<kComesBack)return std::min(t-kStays,kSlide);
    return t-kComesBack+kSlide;
}
int comes_in_from_the_right(int step){return step>kSlide?step-2*kSlide:step;}

// A number inside a board. Digits go from right to left, and a 0 is not shown at all.
void board_digits(int value,const Spot* places,int count,float moved,RelayPanel& panel){
    constexpr int kZero=8;
    for(int i=0;value>0&&i<count;++i,value/=10)panel.show_moved(kZero+value%10,{moved+places[i].x,places[i].y,places[i].z});
}
}

void draw_relay_panel(RelayLabels& l,int streak,RelayPanel& panel){
    enum Picture {DriverWord=1,LevelWord=2,Accepting=3,IsAccepting=4,Board=5,Wins=6,Points=7};     // looked at. 0, the word LIVE, is not used here
    // "Accepting challengers" breathes: up and down within 100 updates, and fully there for most of the time.
    const int phase=l.updates%100,rising=std::min(phase,100-phase);
    panel.fade(Accepting,static_cast<float>(std::min(rising*3*256/50,255))/255.0f);
    panel.full_size();
    panel.show(DriverWord);panel.show(LevelWord);panel.show(Accepting);
    panel.show_moved(IsAccepting,{std::fma(static_cast<float>(l.letters),0.09f,-0.45000002f),0,0});                       // follows the end of the name
    panel.show(Board);

    // A single win is nothing to talk about.
    if(streak>1){
        static constexpr Spot kWins[2]={{2.74f,-3.7f,0},{2.55f,-3.7f,0}};
        Spot points_at[6];                                  // 0C244A24
        for(int i=0;i<6;++i)points_at[i]={static_cast<float>(3.1-0.19*i),-3.85f,0};
        const auto place=[](int step){return static_cast<float>(step)/static_cast<float>(kSlide)*-6.0f;};
        const int step=comes_in_from_the_right(board_step(l.updates));
        const float wins=place(step),points=place(comes_in_from_the_right(step+kSlide));
        panel.show_moved(Wins,{wins,0,0});
        board_digits(streak,kWins,2,wins,panel);
        panel.show_moved(Points,{points,0,0});
        board_digits(std::min(streak*kPointsPerWin,kMostStreakPoints),points_at,6,points,panel);
    }
    ++l.updates;
}
}   // namespace idas3
