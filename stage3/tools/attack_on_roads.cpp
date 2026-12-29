// The all-course attack on the real roads: Akagi, Akina, Happogahara and Irohazaka one after the other with the same car, in race mode 3 (kAllCourseAttack), which nothing in the game starts. The time that is
// left and the totals go from pass to pass through the same words as in the game (0C2F4BD4, 0C4008E8, 0C4008B8, 0C4008A8); Sega's code and the readable code have to agree in every update.
// The step from pass to pass is NOT the game's: its time attack loads "course 9" for every pass (time_attack/README.md). Here the course number is put where the race looks for it in this mode (0C31C9B8).
//   <image> <folder with the road files> <attack, 0 to 11> <f = both codes, t = the readable code alone> [seed]      Started by finish_drive.py with the word attack.
#define WITH_LINK
#include "phases_on_roads.cpp"
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static PhaseRig t;if(!t.m.load_image(v[1]))return 2;
    prepare_phases(t);t.all_courses=true;
    const int number=std::atoi(v[3]);const bool both=v[4][0]=='f';const u32 seed=argc>5?u32(std::atoi(v[5])):1;
    std::mt19937 choose(seed*1009+u32(number));const int car=int(choose()%35);const float push=number%4>1?14.0f:19.0f;
    const int spare=number%4==0?0:number%4==3?35:300,breaks_in=number==9?4:0;                   // seconds to begin with: none as in the game, or enough to see all four passes; one attack is broken into on the third
    std::memset(t.m.at(kTotals,4),0,kTotalsSize);t.m.w32(0x0c2f4bd4,u32(spare*6000));            // 0C050C60: a play begins with empty totals
    const auto* direction=&t.at<s32>(0x0c246cc4);int pass=2,record=0;bool same=true;
    std::printf("attack %d, %s, car %d, %d seconds to begin with\n",number,number&4?"wet":"dry",car,spare);
    for(;pass<=5;++pass){
        const int cd=pass*2+direction[pass];record=pass==5?s32(t.m.r32(0x0c4008e8))+1350000:3800000;     // near enough to the time that it is sometimes beaten
        same=one_race(t,v[2],cd,both,seed*131+u32(number),{-1,0,0,number&4?1:0,0,breaks_in==pass,car,push,record});
        std::printf("   after pass %d: %.3f s so far, %.2f s left for the next, sum of the passes %d%s\n",pass-1,s32(t.m.r32(0x0c4008e8))/6000.0,s32(t.m.r32(0x0c2f4bd4))/6000.0,s32(t.m.r32(0x0c4008a8)),t.race().sign?"":", no sign");
        if(!same||t.race().time_up||t.race().challenger||!t.race().finished)break;
    }
    std::printf("attack %d: %s, %s\n",number,both?(same?"THE SAME":"DIFFERENT"):"alone",pass>5?"all four passes":t.race().challenger?"broken into":t.race().time_up?"time up":"stopped");
}
