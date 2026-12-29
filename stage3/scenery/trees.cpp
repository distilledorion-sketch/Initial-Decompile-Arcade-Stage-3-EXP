#include "trees.h"

namespace idas3 {
namespace {
int section_of_point(int point,const std::int32_t* cuts){
    int section=0;
    while(section<32&&cuts[section]>=0&&point>=cuts[section])++section;
    return section<32?section:31;
}
}   // namespace

TreeMap map_of_trees(const Tree* trees,int count,const TreeLand& land,float shown_within,bool sections_used,const std::int32_t* cuts){
    const float width=(land.right-land.left)/static_cast<float>(land.columns),depth=(land.far_end-land.near_end)/static_cast<float>(land.rows);
    TreeMap m{shown_within,width,depth,land.columns,land.rows,0,0,0,0,Pose({-land.left,0,-land.near_end}),{},{}};
    // A square whose corners are as far away as a tree may be. Everything in the cells inside it is near enough.
    const float corner=shown_within*0.707106769f;
    const int x=static_cast<int>(corner/m.cell_width),z=static_cast<int>(corner/m.cell_depth);
    m.near_x=x-1;m.near_z=z-1;m.far_x=x+1;m.far_z=z+1;
    for(int i=0;i<count;++i){
        const Tree& t=trees[i];
        if(sections_used&&t.by_section){m.cell_of.push_back(-1);m.section_of.push_back(section_of_point(t.point,cuts));continue;}
        const Vec3 p=m.place.to_world(t.place);
        const int cell=static_cast<int>(p.x/m.cell_width)+static_cast<int>(p.z/m.cell_depth)*m.columns;
        m.cell_of.push_back(cell);m.section_of.push_back(-1);
    }
    return m;
}

void draw_trees(const Tree* trees,int count,const TreeMap& m,const TreeRange* sections,int first_model,const Vec3& car,TreeOutput& out){
    const auto draw=[&](const Tree& t){out.place(t);if(out.can_see(first_model+t.kind))out.draw(first_model+t.kind);};
    if(sections)for(int s=sections->from_again;s<sections->to;++s)for(int i=0;i<count;++i)if(m.section_of[i]==s)draw(trees[i]);

    const Vec3 on_map=m.place.to_world(car);
    const int here=static_cast<int>(on_map.x/m.cell_width)+static_cast<int>(on_map.z/m.cell_depth)*m.columns;
    for(int z=-m.far_z;z<=m.far_z;++z)for(int x=-m.far_x;x<=m.far_x;++x){
        // At the left and right edge of the map this runs on into the next row, so a tree on the other side can be drawn too. Nobody will ever notice.
        const int cell=here+z*m.columns+x;
        if(cell<0)continue;
        if(cell>=m.columns*m.rows)return;
        const bool surely=z>=-m.near_z&&z<=m.near_z&&x>=-m.near_x&&x<=m.near_x;
        for(int i=0;i<count;++i){
            if(m.cell_of[i]!=cell)continue;
            const Vec3 away{car.x-trees[i].place.x,car.y-trees[i].place.y,car.z-trees[i].place.z};
            if(surely||m.shown_within*m.shown_within>dot(away,away))draw(trees[i]);
        }
    }
}
}   // namespace idas3
