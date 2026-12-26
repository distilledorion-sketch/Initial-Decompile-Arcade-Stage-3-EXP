// needs: road/old_path.cpp
// The older road, a line with two edges: finding a point on it. Random courses, open and closed, forwards and backwards, with and without edges.
//   road_old_path_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../road/old_path.h"
using namespace verify;
using namespace idas3;
namespace {constexpr u32 kPath=0x0d010000,kPlace=0x0d010100,kPoint=0x0d010200,kCentre=0x0d011000,kLeft=0x0d012000,kRight=0x0d013000,kRanges=0x0d014000,kMeasures=0x0d014800,kRegions=0x0d015000,kPart=0x0d010300;}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: road_old_path_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;Cpu& c=t.cpu;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kPlace,sizeof(PathPlace),"place"},{kPart,4,"part"}};t.scratch={{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    auto& path=overlay<RoadPath>(m,kPath);auto& place=overlay<PathPlace>(m,kPlace);auto& point=overlay<Vec3>(m,kPoint);auto* centre=&overlay<Vec3>(m,kCentre);auto* left=&overlay<Vec3>(m,kLeft);auto* right=&overlay<Vec3>(m,kRight);auto* ranges=&overlay<PathRange>(m,kRanges);auto* measures=&overlay<PathMeasure>(m,kMeasures);auto* regions=&overlay<PathRegion>(m,kRegions+4);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(i%50==0){
            const int count=t.integer(4,40),fields=t.integer(1,6);float x=0,z=0,a=t.real(0,6),y=0;
            for(int k=0;k<count;++k){centre[k]={x,y,z};const float wl=t.real(2,6),wr=t.real(2,6);left[k]={x+std::sin(a)*wl,y,z-std::cos(a)*wl};right[k]={x-std::sin(a)*wr,y,z+std::cos(a)*wr};measures[k]={t.real(0,1),float(k)/float(count)};const float step=t.real(5,20);x+=std::cos(a)*step;z+=std::sin(a)*step;y+=t.real(-2,2);a+=t.real(-.6f,.6f);}
            for(int k=0;k<fields;++k){const float cx=t.real(-60,60),cz=t.real(-60,60),r=t.real(20,300);const int turn=t.chance(85)?1:-1;for(int e=0;e<5;++e){const float b=float((e%4)*turn)*1.5707963f;regions[k].corner[e]={cx+r*std::cos(b),cz+r*std::sin(b)};}ranges[k]={t.integer(0,count-1),t.integer(0,count-1)};}
            path={0x0c383944,kCentre,t.chance(90)?kLeft:0,t.chance(90)?kRight:0,count,t.integer(0,1),t.integer(0,1),0,kRanges,0,kMeasures,t.chance(97)?kRegions:0};m.w32(kRegions,u32(fields));
        }
        const int near=t.integer(0,path.count-1);point={centre[near].x+t.real(-15,15),centre[near].y+t.real(-3,3),centre[near].z+t.real(-15,15)};if(t.chance(8)&&path.regions){const auto& edge=regions[t.integer(0,int(m.r32(kRegions))-1)].corner[t.integer(0,4)];point.x=edge.x;point.z=edge.z;}for(u32 o=0;o<sizeof(PathPlace);o+=4)m.w32(kPlace+o,t.rng());
        const int from=t.integer(0,path.count-2);
        if(!t.compare("distance",i,[&]{c.r[4]=kPath;c.r[5]=kPoint;c.r[6]=kCentre+12*u32(from);c.r[7]=kCentre+12*u32(from+1);m.w32(kStack-4,kPart);c.call(0x0c071d60,kStack-4);return c.fr[0];},[&]{return as_bits(distance_squared(point,centre[from],centre[from+1],overlay<float>(m,kPart)));}))return 1;
        const PathData d{centre,path.left?left:nullptr,path.right?right:nullptr,ranges,measures,regions,path.regions?int(m.r32(kRegions)):0};
        // A region whose range is one single point before the first gives no piece at all; the game's own data has none (?).
        const int region=[&]{for(int k=0;k<d.region_count;++k)if(is_inside(regions[k],point.x,point.z))return k;return -1;}();if(region>=0){int n=ranges[region].first-1;if(n<0)n+=path.count;if(n==ranges[region].last||((n+1)%path.count==0&&!path.closed&&ranges[region].last==0))continue;}
        if(!t.compare("place",i,[&]{c.r[4]=kPath;c.r[5]=kPlace;c.r[6]=kPoint;c.call(0x0c0726e0,kStack);return 0u;},[&]{find_place(path,d,point,place);return 0u;}))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",c.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu points on random courses",(unsigned long long)cases);t.report(0x0c071d00,0x0c072e40,summary,start);
}
