#include "diagnostics.h"

namespace idas3 {

bool show_board_numbers(BoardNumbers& b,const CodeInput& in){
    constexpr int kHalf=128,kTenSeconds=600,kLength=sizeof(kBoardCode)-1;
    if(b.updates_left!=0){--b.updates_left;b.right_so_far=0;return true;}
    const bool ready=(in.brake>>8)>kHalf&&(in.accelerator>>8)<=kHalf&&in.desk.first.held==0&&!in.other_shot3;
    if(!ready){b.right_so_far=0;return false;}
    const int lever=in.desk.second.pressed&255;
    if(lever!=0){
        const char pushed=lever==kDown?'D':lever==kUp?'U':'E';                // anything else, or both at once, is wrong
        b.right_so_far=kBoardCode[b.right_so_far]==pushed?b.right_so_far+1:0;
    }
    if(b.right_so_far==kLength)b.updates_left=kTenSeconds;
    return false;
}

void update_frame_gate(FrameGate& g,std::uint8_t& frozen,DeskPanel k){
    const bool left=k.holds(kLeft),right=k.holds(kRight);
    if(left&&!g.left_was_held)frozen^=1;
    g.run=!frozen||(right&&!g.right_was_held);
    g.left_was_held=left;g.right_was_held=right;
}

Loads measure_loads(int microseconds,std::uint32_t texture_bytes,std::uint32_t texture_bytes_free,int drawing_microseconds){
    constexpr float kPicture=16666;
    // Large numbers are halved before they are changed, as the compiler does for numbers without a sign.
    const auto real=[](std::uint32_t v){if(v<0x80000000u)return static_cast<float>(static_cast<std::int32_t>(v));const float half=static_cast<float>(static_cast<std::int32_t>(v>>1|(v&1)));return half+half;};
    return {static_cast<float>(microseconds)/kPicture*100,real(texture_bytes-texture_bytes_free)/real(texture_bytes)*100,static_cast<float>(drawing_microseconds)/kPicture*100};
}

BoardCheck check_button_board(int number,const ButtonBoard& b){
    if(number==0)return BoardCheck::NotConnected;           // "I/O BD IS NOT CONNECTED TO NAOMI BD."
    const auto unsigned_of=[](std::int8_t v){return static_cast<std::uint32_t>(static_cast<std::int32_t>(v));};
    if(unsigned_of(b.players)>1&&unsigned_of(b.buttons)>12&&b.levers!=0)return BoardCheck::Fine;
    return BoardCheck::NotGoodEnough;                       // "I/O BD CONNECTED TO NAOMI BD" "DOES NOT FULFILL THE GAME SPECS."
}
}   // namespace idas3
