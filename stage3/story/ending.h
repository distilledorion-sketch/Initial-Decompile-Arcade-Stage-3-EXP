// The ending after the race against Bunta: credits over two recorded drives, then the last picture.
#pragma once
#include <cstdint>

namespace idas3 {

// 0C0EB2C0. There is one ending. It plays when the race against Bunta was finished in time, whether you won or lost: see screens.cpp.
struct Ending {                         // from +1144
    std::int32_t elapsed,updates,phase;
    std::uint32_t unknown_1156[3];
    std::int32_t changes;
    std::uint32_t unknown_1172,overlay;
    float black;                        // 0 to 255
    std::int32_t recording;             // 0 the first drive, 1 the second, 2 over
};
enum class Playback {Running=0,NextPart=1,Over=2};
struct EndingOutput {
    virtual void full_volume()=0;
    virtual Playback advance(int recording)=0;                              // plays one update of a recorded drive
    virtual void next_part()=0;
    virtual void load_second()=0;
    virtual void fade_music()=0;
    virtual void cover(float black)=0;                                      // a black sheet over the picture
    virtual void last_picture()=0;
    virtual void leave()=0;
protected:
    ~EndingOutput()=default;
};
void update_ending(Ending& e,bool start_pressed,EndingOutput& out);
}   // namespace idas3
