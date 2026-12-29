// A flock of crows over Myogi. Only by day and in dry weather, because only that set of models has them. The flock
// follows a closed line through the air, one point per update, and pays no attention to the cars.
#pragma once
#include "../sequence/address.h"
#include "leaves.h"
#include <cstddef>

namespace idas3 {

struct PointList {std::int32_t count,unknown_4;Vec3 point[1];};          // a file
struct CrowFlock {
    const PointList* way;               // k_ez1_crow_fly.bin
    const PointList* flock;             // k_ez1_crow_grp.bin: the place of each crow in the flock
    std::int32_t at;                    // the point of the way where the flock is
    std::int32_t* wings;                // for each crow, 0 to 29: which of the thirty models of a crow in flight
};
void start_crows(CrowFlock& c,const std::int32_t* random);              // 0C042440  one random number for each crow, so that they do not flap together
void move_crows(CrowFlock& c);          // 0C0424C0

struct CrowOutput {
    virtual void flock(const Vec3& from,const Vec3& to)=0;               // the flock is at `from` and faces `to`
    virtual void crow(const Vec3& place_in_flock,int model)=0;
protected:
    ~CrowOutput()=default;
};
void draw_crows(const CrowFlock& c,CrowOutput& out);                     // 0C042520

// The whole object as it lies in memory.
struct CrowsInMemory {                  // ACrows, 40 bytes
    std::uint32_t methods,unknown_4;
    std::uint32_t models;               //  8  AModel: the thirty models of a crow in flight
    Address<PointList> way,flock;       // 12  the two files
    std::uint32_t unknown_20[2];        // 20  two file loaders (AFileLoader) that read the two files while the game goes on, if that was asked for; otherwise 0 and the files are read at once (0C041D20)
    std::uint8_t ready,unknown_29[3];   // 28
    std::int32_t at;                    // 32  CrowFlock::at
    Address<std::int32_t> wings;        // 36  CrowFlock::wings
};
static_assert(sizeof(CrowsInMemory)==40&&offsetof(CrowsInMemory,at)==32);
}   // namespace idas3
