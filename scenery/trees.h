// The trees beside the road. One object for each side of the road and each size of tree.
#pragma once
#include "../sequence/address.h"
#include "course_view.h"
#include <cstddef>
#include <vector>

namespace idas3 {

struct Tree {                           // 40 bytes in the file
    std::int32_t kind;
    Vec3 place;
    std::int32_t turned,tilted;         // 65,536ths of a turn
    float size;
    std::int32_t by_section,point;      // by_section: shown together with the section of the course that `point` lies in, not by distance
    std::uint32_t next;                 // the original links trees that belong together; here TreeMap says it
};
static_assert(sizeof(Tree)==40);

struct TreeMap {                        // made once when the course is loaded. 0C084780
    float shown_within;                 // metres
    float cell_width,cell_depth;
    std::int32_t columns,rows;
    std::int32_t near_x,near_z,far_x,far_z;                 // cells around the car that are surely near enough, and that have to be looked at
    Pose place;                         // from the world to the map
    std::vector<int> cell_of,section_of;                    // for each tree; -1: none
};
struct TreeLand {float right,left,far_end,near_end;std::int32_t columns,rows;};              // x and z of the area with trees, and how it is divided
TreeMap map_of_trees(const Tree* trees,int count,const TreeLand& land,float shown_within,bool sections_used,const std::int32_t* cuts);

struct TreeOutput {
    virtual void place(const Tree& tree)=0;
    virtual bool can_see(int model)=0;
    virtual void draw(int model)=0;
protected:
    ~TreeOutput()=default;
};
// `sections`: only for courses that use them, which is Akagi. 0C084320
void draw_trees(const Tree* trees,int count,const TreeMap& map,const TreeRange* sections,int first_model,const Vec3& car,TreeOutput& out);

// The whole object as it lies in memory.
struct NearCell {std::int16_t surely_near,step;};           // one of the cells around the car. step: how far its number is from that of the car's own cell
struct TreesInMemory {                  // ATreePath, 312 bytes
    std::uint32_t methods;
    std::int32_t count;                 //   4  the size of the file first
    Address<Tree> trees;                //   8
    std::uint32_t unknown_12;
    Address<Tree> first_in_section[32]; //  16  the others follow by Tree::next
    TreeRange sections;                 // 144
    std::uint32_t models;               // 160  the course's own models
    std::int32_t first_model;           // 164
    std::uint32_t unknown_168;
    float to_map[16];                   // 172  TreeMap::place
    float shown_within,looked_at_within;                    // 236  squared, once the map is made
    std::int32_t columns,rows;          // 244
    float cell_width,cell_depth;        // 252
    std::int32_t near_x,near_z,far_x,far_z;                 // 260
    float half_view;                    // 276  the cosine of an angle. Stored once (0C084000 page); no routine of the game reads it
    Address<std::int16_t> first_in_cell;                    // 280  number of a tree or -1
    Address<NearCell> near_cells;       // 284
    std::uint32_t near_places;          // 288  the same cells as places on the map
    Vec3 car;std::uint32_t car_methods; // 292
    std::int32_t choice;                // 308  2: this course shows some trees by section
};
static_assert(sizeof(TreesInMemory)==312&&offsetof(TreesInMemory,shown_within)==236&&offsetof(TreesInMemory,car)==292);
}   // namespace idas3
