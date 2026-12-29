#include "course.h"
#include <cstdio>
#include <initializer_list>

namespace idas3 {
namespace {
constexpr std::size_t kLongest=128;
struct Name {
    char text[kLongest];
    Name(const char* name,const char* ending){std::snprintf(text,sizeof text,"%s%s",name,ending);}
};
constexpr const char* kPart[3]={"_a","_b","_c"};
}   // namespace

// ---- Which files ----------------------------------------------------------------------------------------------------------------------

void ground_file(const CourseFileNames& n,int direction,FileList& out){out.file(Name(n.road[direction],".bin.nz").text);}

void driving_line_files(const char* name,FileList& out){
    for(int number=0;number<2;++number){
        char ending[16];
        std::snprintf(ending,sizeof ending,"i_%d.bin",number);out.file(Name(name,ending).text);
        std::snprintf(ending,sizeof ending,"o_%d.bin",number);out.file(Name(name,ending).text);
    }
}

void path_files(const char* name,FileList& out){
    for(const char* ending:{".bin","_l.bin","_r.bin"})out.file(Name(name,ending).text);
}

// ---- Reading them ---------------------------------------------------------------------------------------------------------------------

namespace {
void start_part(const CourseFileNames& n,int parts,int number,int textures_from,CourseLoader& loader){
    if(number==parts)loader.start_models(number,n.sky_shapes,n.sky_textures);
    else if(parts==1)loader.start_models(number,n.shapes,n.textures);
    else{
        // The textures are named every time but only read once: the later parts find them already there.
        if(number)loader.share_textures_of(textures_from);
        loader.start_models(number,Name(n.shapes,kPart[number]).text,n.textures);
    }
}
}   // namespace

// Step by step: start one file of shapes, wait until it is there, start the next one. The ground comes last.
bool continue_loading(CourseLoading& l,const CourseFileNames& n,int direction,bool in_three_parts,CourseLoader& loader){
    const int parts=in_three_parts?3:1,last_models=parts+1,ground=last_models+1,waiting=ground+1;
    if(l.done||l.step>waiting)return true;
    if(l.step==0){start_part(n,parts,0,0,loader);++l.step;}
    else if(l.step<=last_models){
        if(!loader.models_ready(l.step-1))return false;
        ++l.step;
        if(l.step<=last_models)start_part(n,parts,l.step-1,l.step-2,loader);
    }else if(l.step==ground){
        loader.start_ground(n.path,n.road[direction],n.driving_line);
        ++l.step;
    }else if(loader.ground_ready()){l.done=true;++l.step;}
    return false;                                           // even when the last file has just come: the course is shown from the next update on
}

void load_models_now(const CourseFileNames& n,bool in_three_parts,CourseLoader& loader){
    const int parts=in_three_parts?3:1;
    for(int number=0;number<=parts;++number)start_part(n,parts,number,0,loader);
}

bool ground_is_ready(GroundFiles& g){
    if(g.done)return true;
    if(!g.mesh)return false;
    if(!g.lines_done)for(bool there:g.line)if(!there)return false;
    if(!g.path_done)for(bool there:g.row)if(!there)return false;
    return g.done=true;                                     // now the mesh becomes the road that all wheels ask (cSetCurrentRoad)
}
}   // namespace idas3
