// The film between the first two titles (the original's "demo"): six famous cars on Akina at night, in 39 shots, with pictures moving over them.
// Nothing in it is computed: cars, cameras and pictures come from files and tables.
#pragma once
#include "../camera/replay.h"
#include "scenes.h"
#include "../sequence/address.h"

namespace idas3 {

struct FilmPicture {                    // 0C30F27C, 206 of 68 bytes
    std::int32_t picture;
    std::int32_t appears,fully_there,starts_to_go,gone;      // updates since the film began
    Vec3 from,to;                       // hundredths of a unit: the picture moves in a straight line while it is there
    Vec3 size_from,size_to;
};
static_assert(sizeof(FilmPicture)==68);
struct FilmFade {                       // 0C312934, six of 24 bytes: the whole screen goes black or white
    std::uint32_t colour;
    std::int32_t begins,full,goes,gone;
    float depth;
};
struct FilmCast {std::int32_t first_car,second_car;};        // 0C30F144, one per shot

struct Film {
    std::int32_t updates;
    bool recording_over;
    std::int32_t shot;
    ReplaySegment part;                 // of the recording
    bool lamps_on[2];                   // of the two cars in the picture: how the scene remembers it, see follow_lamps()
};
struct FilmOutput {
    virtual void music()=0;             // only if the operator allows sound while nobody plays
    virtual void lights(int car,bool on)=0;                  // of the two cars in the picture
    virtual void next_camera()=0;       // 0C0A9DA0
    virtual void show_cars(const FilmCast& cast)=0;          // put them where the recording begins
    virtual void play(std::int32_t first_frame,std::int32_t shot)=0;         // 0C157560
    virtual void remove_leaves()=0;
    virtual void clear_leaves()=0;      // 0C0D4960
    virtual void other_light(bool dark,float brightness)=0;
    virtual void move_scene()=0;        // 0C0E3260
    virtual Played next_frame(std::int32_t& frame)=0;        // 0C157640
    virtual void clear_view()=0;
    virtual void picture(const FilmPicture& p,int opacity,const Vec3& place,float width,float height)=0;
    virtual void cover_screen(std::uint32_t colour,int opacity,float depth)=0;
    virtual void finish()=0;            // the next screen
protected:
    ~FilmOutput()=default;
};
struct FilmTables {
    const FilmPicture* pictures;std::int32_t picture_count;
    const FilmFade* fades;std::int32_t fade_count;
    const FilmCast* cast;
    const ReplaySegment* parts;
};
void update_film(Film& f,const FilmTables& t,bool sound_allowed,FilmOutput& out);         // 0C0E6FC0

// The whole object as it lies in memory.
struct FilmInMemory {                   // iAdvScene, 1,224 bytes
    SceneInMemory scene;
    std::uint32_t unknown_1048[2],player,unknown_1060[21];  // 1056 iVtr
    std::int32_t part_count,snapshot_count;                 // 1144 from the sizes of the two files. The second one counts both cars
    Address<ReplaySegment> parts;       // 1152
    Address<CarSnapshot> snapshots;
    ReplaySegment part;                 // 1160 Film::part
    std::int32_t shot,film_updates;     // 1184
    std::uint32_t sheet;                // 1192 iSprPol
    std::int32_t recording_over,picture_count,more_pictures;                // 1196 `more_pictures` is 0: a second list that is empty
    std::uint32_t shades,cover;         // 1208 a list of iSprPol or 0, one for each picture; iFader
    std::int32_t film,wanted_film;      // 1216
};
static_assert(sizeof(FilmInMemory)==1224&&offsetof(FilmInMemory,part)==1160&&offsetof(FilmInMemory,film)==1216);
}   // namespace idas3
