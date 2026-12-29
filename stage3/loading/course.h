// A course as files: which ones belong together, in what order they are read, and how the game knows that they are there. See README.md.
#pragma once
#include <cstdint>

namespace idas3 {

// ---- Which files ----------------------------------------------------------------------------------------------------------------------

// All names without their endings. There is one of these for every course, day or night, dry or wet: 0C2EFF40, and three for the attract film: 0C23E6E3.
struct CourseFileNames {                 // 512 bytes
    char shapes[64],textures[64];       // the road and the landscape
    char sky_shapes[64],sky_textures[64];                   // "etc_f", "etc_r": the sky, a dome 4 to 7 km across, for fine weather and for rain. Start and goal are in the course's own file
    char path[64];                      // the course as a strip, see rules/course_path.h
    char road[2][64];                   // the ground under the wheels, one for each direction; the two rings have only one
    char driving_line[64];              // for the opponent
};
static_assert(sizeof(CourseFileNames)==512);
constexpr int kFilmCourses=18;          // course models from here on belong to the film: Akina, Irohazaka, Akina
inline const CourseFileNames& files_of_course(const CourseFileNames (*race)[2],const CourseFileNames* film,int course_model,bool wet){
    return course_model>=kFilmCourses?film[course_model-kFilmCourses]:race[course_model][wet];
}

struct FileList {
    virtual void file(const char* name)=0;
protected:
    ~FileList()=default;
};
// Everything but the pictures, in the order in which it is asked for
void ground_file(const CourseFileNames& n,int direction,FileList& out);     // 0C03A380  the road mesh
void driving_line_files(const char* name,FileList& out);                    // 0C046F40  four: two lines there, two lines back
void path_files(const char* name,FileList& out);                            // 0C0998E0  three: the middle and both edges

// ---- Reading them while something else is shown ---------------------------------------------------------------------------------------

// Myogi and Usui have one file of shapes (ACourseM, ACourseM21), the longer courses three, _a, _b and _c (ACourseL, ACourseL21).
struct CourseLoading {std::int32_t step;bool done;};
struct CourseLoader {
    virtual void start_models(int number,const char* shapes,const char* textures)=0;        // 0C057920
    virtual bool models_ready(int number)=0;                // the original asks its class ACheckLdBG_IF: "check: loaded in the background?" (?)
    virtual void share_textures_of(int number)=0;           // 0C1F6F80
    virtual void start_ground(const char* path,const char* road,const char* driving_line)=0;   // 0C03A380
    virtual bool ground_ready()=0;                          // 0C03A860
protected:
    ~CourseLoader()=default;
};
// One update of loading in the background. Tells whether the course can be shown.
bool continue_loading(CourseLoading& l,const CourseFileNames& n,int direction,bool in_three_parts,CourseLoader& loader);     // 0C03B120, 0C19B8C0, 0C03BE80, 0C19C660
// The same for a race: one after the other, and the game stands still until the last one is there. 0C03AE60, 0C19C020
void load_models_now(const CourseFileNames& n,bool in_three_parts,CourseLoader& loader);

// The ground is ready when all eight files are: the mesh, four driving lines, three rows of points.
struct GroundFiles {bool done,lines_done,path_done;bool mesh,line[4],row[3];};
bool ground_is_ready(GroundFiles& g);                       // 0C03A860, 0C047520, 0C09A300
}   // namespace idas3
