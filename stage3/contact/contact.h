// The player's car against the road and the walls (original routine 0C158200).
#pragma once
#include "../driving/driving.h"
#include "../driving/car_snapshot.h"
#include "../road/road.h"

namespace idas3 {

enum SoundEffect : int {kCarHitA=1,kCarHitB=2,kWallHit=2,kGutter=4,kLanding=6};
struct GameSounds {
    virtual void effect(int number)=0;                                  // 0C142460, unless sound is switched off
    virtual void engine(int gear,float rpm,float accelerator)=0;        // 0C142860
protected:
    ~GameSounds()=default;
};

// Working values that live from one update to the next: 0CAA94B4.
struct ContactWork {
    std::int32_t wheel_turns[4];        // rolling angle, 65,536 = one turn
    std::int32_t was_in_gutter;
    Vec3 wall_normal[4];                // for each corner of the body
    std::uint32_t wall_surface[4];
    float wall_depth[4];                // how far each corner is past a wall now, 0 = clear
    RoadProbe road_probe[4];            // under each wheel
    RoadProbe wall_probe[4];            // from the car's centre to each corner
};
static_assert(sizeof(ContactWork)==612);

// What happened this update, for sparks, dust and camera shake: 0C900E5C. "Plus" and "minus" are the car's two sides.
struct ContactEvents {
    float wall_hit_minus,wall_hit_plus;                 // depth of a new hit
    std::int32_t gutter_steering_plus,gutter_not_plus;  // a wheel just settled in the gutter; which way it was steered
    std::int32_t on_rumble_strip;                       // point 0 or 1 is on a surface whose code ends in 4: only 20 exists, the strips across the road. These two points are at the tail, see README.md
};

// Places noted during the race. The report holds the game address where the next entry goes; `add` turns it into a place
// in the list and moves it on.
template<class T>struct GameList {
    T* entries;std::uint32_t address;
    void add(std::uint32_t& next,const T& value)const{entries[(next-address)/sizeof(T)]=value;next+=sizeof(T);}
};
struct HitLog {GameList<Vec3> wall_place;GameList<float> wall_depth;GameList<std::int32_t> wall_segment;GameList<Vec3> gutter_place;GameList<std::int32_t> gutter_segment;};

struct Contact {
    PlayerCar& car;
    CarSnapshot& shown;
    ContactWork& work;
    ContactEvents& events;
    DriveReport& report;
    const HitLog& log;
    const CarShape& shape;              // 0C2700F4 + 44 * car
    std::int32_t path_segment;          // 0C92DE30  where on the course this happens
    const RoadMesh& road;
    GameSounds& sounds;
};

// Call after the car has been moved and `shown` holds the new position.
void update_contact(Contact& c);

}   // namespace idas3
