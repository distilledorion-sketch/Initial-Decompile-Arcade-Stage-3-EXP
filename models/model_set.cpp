#include "model_set.h"

namespace idas3 {
namespace {
template<class T>T* list(ModelLoader& l,std::uint32_t address){return static_cast<T*>(l.at(address));}

// The disc may hold a file packed or not.
std::string data_file(const std::string& name,ModelLoader& l){
    const std::string path=name+".bin";
    return l.exists(path)?path:path+".nz";
}
void read_shape_table(ModelSet& s,const std::string& shapes,ModelLoader& l){
    s.shape_table=l.read_table(shapes+".tbl",&s.count);
    s.count/=4;s.list_length=s.count;
    s.models=l.allocate((s.count*4+31)&~31);
}
void read_texture_table(ModelSet& s,const std::string& textures,ModelLoader& l){
    s.texture_table=l.read(textures+".tbl",&s.textures);
    s.textures/=static_cast<int>(sizeof(TextureEntry));
    place_textures(list<TextureEntry>(l,s.texture_table),s.textures,s.pixels);
}
// The textures first: compiling copies their place into every strip.
void compile_all(ModelSet& s,ModelLoader& l){
    l.colour_mode(0);
    for(int i=0;i<s.count;++i){
        const std::uint32_t shape=list<std::uint32_t>(l,s.shape_table)[i];
        const bool missing=l.prepare_textures(shape,s.texture_table);       // no room or an impossible texture: the model is left out. "can't load tex"
        list<std::uint32_t>(l,s.models)[i]=missing?0:l.compile(shape);
    }
}
void number_textures(ModelSet& s,std::int32_t& next_texture,ModelLoader& l){
    s.first_texture=next_texture;next_texture+=s.textures;
    l.next_textures(next_texture);
    while(l.still_copying()){}
    l.discard_files(s);
}
}   // namespace

void load_models(ModelSet& s,const std::string& shapes,const std::string& textures,std::int32_t& next_texture,ModelLoader& l){
    l.forget(s);s.ready=1;
    read_shape_table(s,shapes,l);
    s.shapes=l.read(data_file(shapes,l),nullptr);
    place_shapes(list<std::uint32_t>(l,s.shape_table),s.count,s.shapes);
    s.pixels=l.read(data_file(textures,l),nullptr);
    read_texture_table(s,textures,l);
    if(s.models)compile_all(s,l);
    number_textures(s,next_texture,l);
}

void begin_loading(ModelSet& s,const std::string& shapes,const std::string& textures,ModelLoader& l){
    l.forget(s);
    read_shape_table(s,shapes,l);
    s.shape_job=l.begin_read(data_file(shapes,l));
    s.shapes=list<FileJob>(l,s.shape_job)->target;           // known before the file is there, so the tables can be filled in now
    place_shapes(list<std::uint32_t>(l,s.shape_table),s.count,s.shapes);
    s.pixel_job=l.begin_read(data_file(textures,l));
    s.pixels=list<FileJob>(l,s.pixel_job)->target;
    read_texture_table(s,textures,l);
}

bool finish_loading(ModelSet& s,std::int32_t& next_texture,ModelLoader& l){
    if(s.ready)return true;
    // "POL NOTFOUND", "TEX LD ERROR" and so on are printed for the developers; the player waits for ever.
    if(list<FileJob>(l,s.shape_job)->state!=FileJob::kDone||list<FileJob>(l,s.pixel_job)->state!=FileJob::kDone)return false;
    if(s.models)compile_all(s,l);
    number_textures(s,next_texture,l);
    s.ready=1;
    return true;
}
}   // namespace idas3
