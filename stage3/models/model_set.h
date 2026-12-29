// From four files to models that can be drawn. The game's own name for this is AModel; nearly everything on the screen that has depth is one.
#pragma once
#include "model_file.h"
#include <string>

namespace idas3 {

struct ModelSet {                       // 76 bytes
    std::uint32_t methods;
    std::uint32_t models;               //  4  address of the list of compiled models, 0 where one could not be made
    std::int32_t list_length;           //  8
    std::uint32_t unknown_12[6];
    std::int32_t count;                 // 36
    std::int32_t textures;              // 40
    std::int32_t first_texture;         // 44  what is added to the texture numbers of these models, see TextureStore::base
    std::uint32_t shape_table;          // 48  NAME_pol.tbl. These four are only needed while loading
    std::uint32_t shapes;               // 52  NAME_pol.bin
    std::uint32_t pixels;               // 56  NAME_tex.bin
    std::uint32_t texture_table;        // 60  NAME_tex.tbl
    std::uint8_t ready;                 // 64
    std::uint32_t shape_job,pixel_job;  // 68
};
struct FileJob {                        // 104 bytes, reads a file while the game goes on
    std::uint32_t unknown_0[4];
    enum State : std::int32_t {kRunning,kDone,kNotFound,kFailed} state;     // 16
    std::uint32_t unknown_20[20];
    std::uint32_t target;               // 100  where the file will be
};

struct ModelFiles {                     // ARamModel, 52 bytes: the same four files, only read and not made into models. Used inside other objects
    std::uint32_t methods,own_methods;
    std::int32_t count;                 //  8
    std::uint32_t shapes;               // 12  NAME_pol.tbl: addresses, made to point into the next one
    std::uint32_t shape_data;           // 16  NAME_pol.bin
    std::int32_t textures;              // 20
    std::uint32_t texture_table;        // 24  NAME_tex.tbl
    std::uint32_t pixels;               // 28  NAME_tex.bin
    std::uint8_t ready,unknown_33[3];
    std::uint32_t shape_job,shape_table_job,pixel_job,texture_table_job;    // 36
};
static_assert(sizeof(ModelFiles)==52);

struct ModelLoader {
    virtual void* at(std::uint32_t address)=0;
    virtual void forget(ModelSet& s)=0;                                     // 0C058740, through the table of methods: gives the old models back
    virtual bool exists(const std::string& path)=0;                         // 0C04C860
    virtual std::uint32_t read(const std::string& path,std::int32_t* bytes)=0;                      // 0C04E480, unpacks .nz. Tables of shapes: 0C04E760
    virtual std::uint32_t read_table(const std::string& path,std::int32_t* bytes)=0;                // 0C04E760
    virtual std::uint32_t begin_read(const std::string& path)=0;            // 0C04D600, address of a FileJob
    virtual std::uint32_t allocate(std::int32_t bytes)=0;                   // 0C021960
    virtual void colour_mode(int mode)=0;                                   // 0C1F8420
    virtual bool prepare_textures(std::uint32_t shape,std::uint32_t texture_table)=0;               // 0C1D8A60
    virtual std::uint32_t compile(std::uint32_t shape)=0;                   // 0C1CF360
    virtual void next_textures(std::int32_t base)=0;                        // 0C1F6F80
    virtual bool still_copying()=0;                                         // 0C212960  textures on their way to the graphics memory
    virtual void discard_files(ModelSet& s)=0;                              // 0C058400
protected:
    ~ModelLoader()=default;
};

// `shapes` and `textures` are names without .bin, .tbl or .nz. `next_texture`: 0C2F4B94, counts through all files loaded so far.
void load_models(ModelSet& s,const std::string& shapes,const std::string& textures,std::int32_t& next_texture,ModelLoader& l);          // 0C0584A0
// The same without waiting: first this, then `finish_loading` every update until it says true.
void begin_loading(ModelSet& s,const std::string& shapes,const std::string& textures,ModelLoader& l);                                   // 0C058860
bool finish_loading(ModelSet& s,std::int32_t& next_texture,ModelLoader& l);                                                             // 0C058D20
}   // namespace idas3
