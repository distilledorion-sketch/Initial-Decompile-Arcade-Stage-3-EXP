// Finding the road under a point, and the wall in front of it. Original routines: 0C022580 to 0C022E00 and 0C023960 to
// 0C024000. Everything except the final height works in plan view: x and z only.
#include "road.h"
#include <cfloat>
#include <cmath>

namespace idas3 {
namespace {

constexpr int kNone=-1;
constexpr int kMostTriangles=100;       // give up after this many steps from triangle to triangle

// Which side of the line a->b is the point on? Corners are ordered so that inside is zero or positive.
float side_of(const Vec3& a,const Vec3& b,const Vec3& point){
    return (b.z-a.z)*(point.x-a.x)-(b.x-a.x)*(point.z-a.z);
}

// ---- Coarse layer ---------------------------------------------------------------------------------------------------

// Height above the section's floor, or negative if the point is under it or outside its triangle.
float height_in_section(const RoadSection& s,const Vec3& p){
    const float height=std::fma(s.plane[2],p.z,std::fma(s.plane[0],p.x,s.plane[1]*p.y))+s.plane[3];
    if(height<0)return height;
    const Vec3* previous=&s.corner[2];
    for(const Vec3& corner:s.corner){if(side_of(*previous,corner,p)<0)return -1;previous=&corner;}
    return height;
}

int find_section(const RoadMesh& road,int last_known,const Vec3& p){
    if(last_known<0){
        // No idea where we are: take the section whose floor is closest below. This is what separates a bridge from the
        // road under it, and it is only decided here; afterwards the probe stays on the level it is on.
        int best=kNone;float lowest=FLT_MAX;
        for(int i=0;i<road.section_count;++i){
            const float height=height_in_section(road.sections[i],p);
            if(height>=0&&height<lowest){lowest=height;best=i;}
        }
        return best;
    }
    // Otherwise try the last one, then its neighbours in the list, one further each way every time.
    int forward=last_known,backward=last_known;
    for(;;){
        if(height_in_section(road.sections[forward],p)>=0)return forward;
        if(++forward>=road.section_count)forward=0;
        if(forward==backward)return kNone;
        if(--backward<0)backward=road.section_count-1;
        if(height_in_section(road.sections[backward],p)>=0)return backward;
        if(forward==backward)return kNone;
    }
}

// ---- Fine layer -----------------------------------------------------------------------------------------------------

// Walk from triangle to triangle: if the point is outside one of the edges, cross that edge and look again.
int walk_to_triangle(const RoadMesh& road,int triangle,const Vec3& p){
    int came_from=-2;                   // not a valid neighbour, so every edge of the first triangle is tested
    for(int visited=1;;++visited){
        const RoadTriangle& t=road.triangles[triangle];
        int crossed=kNone;
        const Vec3* previous=&road.vertices[t.corner[2]].position;
        for(int edge=0;edge<3&&crossed<0;++edge){
            const Vec3* corner=&road.vertices[t.corner[edge]].position;
            if(t.neighbour[edge]!=came_from&&side_of(*previous,*corner,p)<0)crossed=edge;
            previous=corner;
        }
        if(crossed<0)return triangle;
        came_from=triangle;
        triangle=t.neighbour[crossed];
        if(triangle<0||visited>=kMostTriangles)return kNone;
    }
}

void forget_position(RoadProbe& probe){
    probe.section=probe.triangle=kNone;
    probe.normal={0,1,0};
    probe.distance=0;
}

bool locate(const RoadMesh& road,RoadProbe& probe){
    std::uint32_t reason=0x80000001;                        // outside every section
    const int section=find_section(road,probe.section,probe.position);
    if(section>=0){
        if(section!=probe.section||probe.triangle<0){
            probe.section=section;
            probe.triangle=road.sections[section].first_triangle;
        }
        reason=0x80000003;                                  // the section has no starting triangle
        if(probe.triangle>=0){
            probe.triangle=walk_to_triangle(road,probe.triangle,probe.position);
            if(probe.triangle>=0)return true;
            reason=0x80000002;                              // walked off the mesh
        }
    }
    forget_position(probe);
    probe.surface=reason;
    return false;
}

void normalize_plainly(Vec3& v){                            // 0C023960; divides, unlike the driving code's normalize()
    const float scale=1.0f/std::sqrt(std::fma(v.z,v.z,std::fma(v.x,v.x,v.y*v.y)));
    v.x*=scale;v.y*=scale;v.z*=scale;
}

// Height and slope inside the triangle, from how close the point is to each corner.
//
// The height formula is a cubic patch, the kind used for smoothly curved surfaces, with ten control heights. But the
// control heights are all placed on the flat triangle, so the result is just the flat height. There is also a hook for
// looking up prepared patches (0C023A00), which always answers "none". Smooth roads were apparently planned and left out.
// The formula is kept because its rounding is part of the result.
void stand_on(const RoadMesh& road,RoadProbe& probe){
    const RoadTriangle& t=road.triangles[probe.triangle];
    const RoadVertex& va=road.vertices[t.corner[0]];
    const RoadVertex& vb=road.vertices[t.corner[1]];
    const RoadVertex& vc=road.vertices[t.corner[2]];
    const Vec3 &a=va.position,&b=vb.position,&c=vc.position,&p=probe.position;

    const float ab_x=b.x-a.x,ab_z=b.z-a.z,bc_x=c.x-b.x,bc_z=c.z-b.z,ca_x=a.x-c.x,ca_z=a.z-c.z;
    const float area=(bc_x*ab_z-ab_x*bc_z)*0.5f;
    const float scale=0.5f/area;
    const float near_a=((p.x-b.x)*bc_z-(p.z-b.z)*bc_x)*scale;      // these three add up to 1
    const float near_b=((p.x-c.x)*ca_z-(p.z-c.z)*ca_x)*scale;
    const float near_c=((p.x-a.x)*ab_z-(p.z-a.z)*ab_x)*scale;

    const float aab=(a.y+a.y+b.y)/3.0f,aac=(a.y+a.y+c.y)/3.0f,abb=(a.y+(b.y+b.y))/3.0f,abc=(a.y+b.y+c.y)/3.0f;
    const float acc=(a.y+(c.y+c.y))/3.0f,bbc=(b.y+b.y+c.y)/3.0f,bcc=(b.y+(c.y+c.y))/3.0f;
    const float a3=near_a*3.0f,b3=near_b*3.0f,c3=near_c*3.0f;
    const float part_a=std::fma(c3,aac,std::fma(near_a,a.y,aab*b3));
    const float part_b=std::fma(c3,bbc,std::fma(a3,abb,b.y*near_b));
    const float part_c=std::fma(near_c,c.y,std::fma(a3,acc,b3*bcc));
    float height=near_b*near_b*part_b;
    height=std::fma(near_a*near_a,part_a,height);
    height=std::fma(near_c*near_c,part_c,height);
    height=std::fma(6.0f*near_a*near_b*near_c,abc,height);

    const auto blend=[&](float na,float nb,float nc){return std::fma(nc,near_c,std::fma(near_a,na,nb*near_b));};
    probe.normal={blend(va.normal.x,vb.normal.x,vc.normal.x),blend(va.normal.y,vb.normal.y,vc.normal.y),
        blend(va.normal.z,vb.normal.z,vc.normal.z)};
    normalize_plainly(probe.normal);
    probe.distance=p.y-height;
    probe.surface=static_cast<std::uint16_t>(t.surface);
    probe.contact={p.x,height,p.z};
}

struct Wall {float normal_x,normal_z,plane,overshoot;};

// Follow the path across the mesh. A wall is any edge whose far side is missing or marked as closed to cars.
bool find_wall(const RoadMesh& road,int triangle,const Vec3& start,const Vec3& end,Wall& wall){
    const float path_x=end.x-start.x,path_z=end.z-start.z;
    int came_from=road.triangle_count;                      // again, not a valid neighbour
    for(int step=0;step<kMostTriangles;++step){
        const RoadTriangle& t=road.triangles[triangle];
        const Vec3* previous=&road.vertices[t.corner[2]].position;
        int next=kNone;bool left_through_edge=false;
        for(int edge=0;edge<3&&!left_through_edge;++edge){
            const Vec3 &a=*previous,&b=road.vertices[t.corner[edge]].position;
            previous=&b;
            if(t.neighbour[edge]==came_from)continue;
            const float edge_x=b.x-a.x,edge_z=b.z-a.z;
            const float crossing=edge_z*path_x-edge_x*path_z;
            const float along_edge=((a.x-start.x)*path_z-path_x*(a.z-start.z))/crossing;
            if(along_edge<0||along_edge>1)continue;         // the path passes beside this edge
            const float beyond=(end.z-a.z)*edge_x-(end.x-a.x)*edge_z;
            if(!(beyond>0))continue;                        // the path stops before it, or is coming in through it
            left_through_edge=true;
            next=t.neighbour[edge];
            if(next>=0&&road.triangles[next].surface>=0)break;
            const float scale=1.0f/std::sqrt(std::fma(edge_x,edge_x,edge_z*edge_z));
            wall.normal_x=edge_z*scale;
            wall.normal_z=-edge_x*scale;
            wall.plane=-std::fma(wall.normal_x,a.x,wall.normal_z*a.z);
            wall.overshoot=beyond/crossing;                 // share of the movement that lies past the wall (negative)
            return true;
        }
        if(!left_through_edge)return false;                 // the path ends inside this triangle
        came_from=triangle;
        triangle=next;
    }
    return false;
}
}   // namespace

bool probe_road(const RoadMesh& road,RoadProbe& probe){
    if(!locate(road,probe))return false;
    stand_on(road,probe);
    return true;
}

bool probe_path(const RoadMesh& road,RoadProbe& probe){
    if(!locate(road,probe))return false;
    const Vec3 &start=probe.previous_position,&end=probe.position;

    const int first=walk_to_triangle(road,road.sections[probe.section].first_triangle,start);
    const float dx=end.x-start.x,dz=end.z-start.z;
    if(first<0||std::fma(dx,dx,dz*dz)<FLT_MIN){forget_position(probe);return false;}

    Wall wall;
    if(!find_wall(road,first,start,end,wall)){stand_on(road,probe);return true;}

    probe.normal={wall.normal_x,0,wall.normal_z};
    probe.distance=-(std::fma(wall.normal_x,end.x,wall.normal_z*end.z)+wall.plane);
    probe.surface=static_cast<std::uint16_t>(road.triangles[probe.triangle].surface)|kHitWall;
    probe.contact={end.x-wall.overshoot*(start.x-end.x),end.y-wall.overshoot*(start.y-end.y),end.z-wall.overshoot*(start.z-end.z)};
    return true;
}
}   // namespace idas3
