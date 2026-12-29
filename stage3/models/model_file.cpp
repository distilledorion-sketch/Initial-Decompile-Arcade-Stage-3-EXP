#include "model_file.h"
#include <cstring>

namespace idas3 {

int corner_bytes(std::uint32_t format){                      // position 16 (with the control word), the rest 8 or 16 each
    static constexpr int kBytes[10]={0,16,16,8,8,8,8,8,16,16};
    int bytes=0;
    for(int bit=0;bit<10;++bit)if(format>>bit&1)bytes+=kBytes[bit];
    return bytes;
}

// ---- Walking --------------------------------------------------------------------------------------------------------------------------

void ModelWalk::open(int which){
    pass=which;Section& s=model.sections[which];
    position=s.offset?reinterpret_cast<std::uint8_t*>(&s)+s.offset:nullptr;
    end=s.offset?position+s.bytes:nullptr;
}

Packet ModelWalk::next(){
    if(corners>0){--corners;void* corner=position;position+=stride;return {Packet::kCorner,corner};}
    if(position>=end){
        if(pass==kPasses-1)return {Packet::kEnd,nullptr};
        open(pass+1);return {Packet::kNextPass,nullptr};
    }
    std::uint8_t* const at=position;std::uint32_t command;std::memcpy(&command,at,4);
    switch(command>>8&15){
    case 5:position+=sizeof(Material);return {Packet::kMaterial,at};
    case 7:{
        const Strip& s=*reinterpret_cast<Strip*>(at);
        position+=sizeof(Strip);stride=corner_bytes(s.corner_format);corners=s.count;return {Packet::kStrip,at};
    }
    default:position+=8;return {Packet::kEmpty,at};
    }
}

// ---- Compiling ------------------------------------------------------------------------------------------------------------------------

namespace {
constexpr std::uint32_t kEmptyPacket=0x08000000;

template<class T>T read(const void* at){T v;std::memcpy(&v,at,sizeof v);return v;}
int pass_of(const ShapeMaterial& m){return m.polygon>>24&7;}
bool drawn_in(const ShapeMaterial& m,int pass){return pass_of(m)==pass||(pass_of(m)==pass-1&&m.shading!=kBumps);}     // volumes come with the pass after them

// Goes over the corners of one strip, follows references, and returns the next strip.
template<class F>const ShapeStrip* each_corner(const ShapeStrip& strip,std::int32_t shading,F f){
    auto at=reinterpret_cast<const std::uint8_t*>(&strip+1);
    const int count=strip.flags&kTriangles?strip.count*3:strip.count;
    for(int i=0;i<count;++i){
        const std::uint8_t* corner=at;
        if(shading==kBumps)at+=sizeof(BumpCorner);
        else if(read<std::uint32_t>(at)&1)at+=sizeof(ShapeCorner);
        else{corner=at+8+read<std::int32_t>(at+4);at+=8;}
        f(corner,i,count);
    }
    return reinterpret_cast<const ShapeStrip*>(at);
}
bool goes_on(const ShapeStrip& s){return static_cast<std::int32_t>(s.flags)>0;}
template<class T>T* after(T& m){return reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(&m+1)+m.bytes);}
template<class F>void each_material(ShapeHead& shape,F f){
    if(static_cast<std::int32_t>(shape.format)<0)return;
    for(auto* m=reinterpret_cast<ShapeMaterial*>(&shape+1);m->polygon!=0;m=after(*m))f(*m);
}

std::uint32_t colour_word(const float (&c)[4]){              // opacity, red, green, blue
    std::uint32_t word=0;
    for(float part:c){const int v=static_cast<int>(part*255.0f);word=word<<8|static_cast<std::uint32_t>(v<0?0:v>255?255:v);}
    return word;
}
std::uint32_t direction_word(const Vec3& d){                 // three signed bytes, 127 = 1
    const auto byte=[](float v){return static_cast<std::uint32_t>(static_cast<int>(v*127.0f))&255u;};
    return byte(d.x)|byte(d.y)<<8|byte(d.z)<<16;
}

struct Compiler {
    std::uint8_t* out;float bump_strength;const std::uint32_t* gloss_codes;

    template<class T>T& put(){T& t=*reinterpret_cast<T*>(out);out+=sizeof(T);return t;}
    void word(std::uint32_t v){std::memcpy(out,&v,4);out+=4;}
    void number(float v){std::memcpy(out,&v,4);out+=4;}

    void material(const ShapeMaterial& m,std::uint32_t flags){
        if(m.shading<kPaintedCorners)return;                 // never seen
        Material& p=*reinterpret_cast<Material*>(out);out+=32;
        p.command=0x08000500;
        p.gloss=m.shading>0?(gloss_codes[m.shading]&255u)*0x101u:255u;
        p.lighting=(flags&kMirror?0x1800u:0u)|(m.shading==kNoHighlights?0x6ffu:m.shading==kPaintedCorners?0x200u:0xffu);
        p.colour=p.colour_2=m.shading==kPaintedCorners?0:m.shading==kBumps?colour_word(m.colour)&0xff000000u:colour_word(m.colour);
        p.highlight=p.highlight_2=m.shading>0?colour_word(m.highlight):0;
    }
    void pictures(const ShapeMaterial& m){
        for(int i=0;i<2;++i)put<Material::Picture>()={kEmptyPacket,m.texture,kEmptyPacket,read<std::int32_t>(&m.highlight[0])};
    }
    Strip& strip(const ShapeMaterial& m,std::uint32_t flags,int pass){
        std::uint32_t polygon=(m.polygon&~2u)|(flags&kSmooth?2u:0u),texturing=m.texturing;
        Strip& s=put<Strip>();
        s.texturing[0].place=m.texture_place;s.texturing[1]={0,0};s.count=0;
        if(pass_of(m)!=pass){                                // a volume: only positions count
            polygon=((polygon&0xf8ffffffu)|static_cast<std::uint32_t>(pass)<<24)&~0xc8u;
            s.surface=(m.surface&0x07ffffffu)|0x08000000u;
            s.corner_format=2;
        }else{
            if(polygon&0xc0)polygon=(polygon&~0xc0u)|0x80u;  // never a second set of settings inside a volume
            s.surface=(m.surface&0xe7ffffffu)|(flags&kVisibleSide)<<27;
            if(m.shading==kBumps)texturing=(texturing&0x03ffffffu)|0xb0000000u;                       // blending: the relief darkens what is there already
            s.corner_format=m.shading==kBumps?266:m.shading<kNoHighlights?74:10;
        }
        s.command=polygon|0x08000700u;s.texturing[0].control=texturing;
        return s;
    }
    void corner(const std::uint8_t* at,const ShapeMaterial& m,bool volume,std::uint32_t flags,int index,int count){
        const auto& c=*reinterpret_cast<const ShapeCorner*>(at);
        // Bits 29 and 30: how this corner makes a triangle with earlier ones. 0 not yet, 3 the first triangle, 1 strip, 2 fan. Bit 31: the last one.
        const bool single=(flags&kTriangles)!=0;const int n=single?index%3:index;
        std::uint32_t control=(n<2?0u:n==2?3u:flags&kStrip?1u:2u)<<29;
        if(single?n==2:index==count-1)control|=0x80000000u;
        const auto& painted=*reinterpret_cast<const PaintedCorner*>(at);
        if(!volume){
            if(m.shading==kPaintedCorners)control|=painted.normal[2]|static_cast<std::uint32_t>(painted.normal[1])<<8|static_cast<std::uint32_t>(painted.normal[0])<<16;
            else if(m.shading>=kBumps)control|=direction_word(c.normal);
        }
        if(!volume&&m.shading<kPaintedCorners)return;
        word(control);number(c.position.x);number(c.position.y);number(c.position.z);
        if(volume)return;
        if(m.shading==kBumps){
            const auto& b=*reinterpret_cast<const BumpCorner*>(at);
            number(b.u);number(b.v);
            const auto byte=[](float v){return static_cast<std::uint32_t>(static_cast<int>(v*255.0f))&255u;};
            word(byte(m.highlight[0])+(byte(bump_strength)<<8));
            word(direction_word(b.along_u));word(direction_word(b.along_v));out+=4;                    // the last word is left as it was
        }else{
            number(c.u);number(c.v);
            if(m.shading==kPaintedCorners){word(painted.colour[0]);word(painted.colour[1]);}
        }
    }
    void pass(ShapeHead& shape,Section& section,int which){
        std::uint8_t* const start=out;section={0,0};
        each_material(shape,[&](ShapeMaterial& m){
            if(!drawn_in(m,which))return;
            const bool volume=pass_of(m)!=which;
            auto* s=reinterpret_cast<const ShapeStrip*>(&m+1);
            if(!volume){material(m,s->flags);pictures(m);}
            m.unknown_40=1.0f;
            Strip* settings=&strip(m,s->flags,which);
            for(;;){
                const std::uint32_t flags=s->flags;
                settings->count+=flags&kTriangles?s->count*3:s->count;
                s=each_corner(*s,m.shading,[&](const std::uint8_t* at,int i,int count){corner(at,m,volume,flags,i,count);});
                if(!goes_on(*s))break;
                if(!(s->flags&kSameSettings))settings=&strip(m,s->flags,which);
            }
        });
        while((out-start)&31){word(kEmptyPacket);out+=4;}    // the second word of an empty packet keeps what was there
        if(out!=start)section={static_cast<std::int32_t>(start-reinterpret_cast<std::uint8_t*>(&section)),static_cast<std::uint32_t>(out-start)};
    }
};
}   // namespace

int compiled_bytes(const ShapeHead& shape){
    if(shape.format==kCompiled)return static_cast<int>(reinterpret_cast<const Model&>(shape).bytes);
    int total=0;
    for(int pass=kSolid;pass<=kCutOut;pass+=2){
        int bytes=0;
        each_material(const_cast<ShapeHead&>(shape),[&](const ShapeMaterial& m){
            if(!drawn_in(m,pass))return;
            const bool volume=pass_of(m)!=pass;
            const int each=volume?16:m.shading>=kNoHighlights?24:m.shading==kBumps?40:32;
            bytes+=volume?32:96;
            for(auto* s=reinterpret_cast<const ShapeStrip*>(&m+1);;){
                s=each_corner(*s,m.shading,[&](const std::uint8_t*,int,int){bytes+=each;});
                if(!goes_on(*s))break;
                if(!(s->flags&kSameSettings))bytes+=32;
            }
        });
        total+=(bytes+31)&~31;
    }
    return total>0?total+static_cast<int>(sizeof(Model)):total;
}

void compile_model(ShapeHead& shape,Model& m,float bump_strength,const std::uint32_t* gloss_codes){
    Compiler c{reinterpret_cast<std::uint8_t*>(&m+1),bump_strength,gloss_codes};
    for(int i=0;i<kPasses;++i)c.pass(shape,m.sections[i],i*2);
    m.format=kCompiled;m.centre=shape.centre;m.radius=shape.radius;m.unknown_28=0;
    m.bytes=static_cast<std::uint32_t>(c.out-reinterpret_cast<std::uint8_t*>(&m));
}

// ---- Small changes afterwards ---------------------------------------------------------------------------------------------------------

void set_opacity(Model& m,float opacity){
    const float inside=opacity<0?0:opacity<1.0f?opacity:1.0f;
    const auto byte=static_cast<std::uint32_t>(inside*255.0f);
    each_packet(m,[&](Material& p){p.colour=(p.colour&0xffffffu)|byte<<24;},
                  [&](Strip& s){s.texturing[0].control|=0x1000c0u;});       // use the opacity, of the material and of the texture
}
void set_opacity(Model& m,int part,int whole){set_opacity(m,static_cast<float>(part)/static_cast<float>(whole<1?1:whole));}
void set_edge_mode(Model& m,int mode){
    each_packet(m,[](Material&){},[&](Strip& s){s.texturing[0].control=(s.texturing[0].control&~0x18000u)|static_cast<std::uint32_t>(mode)<<15;});
}

// ---- Files ----------------------------------------------------------------------------------------------------------------------------

void place_shapes(std::uint32_t* table,std::int32_t count,std::uint32_t loaded_at){
    const std::uint32_t first=table[0];
    for(int i=0;i<count;++i)table[i]+=loaded_at-first;
}
void place_textures(TextureEntry* table,std::int32_t count,std::uint32_t loaded_at){
    const std::uint32_t first=table[0].place;
    for(int i=0;i<count;++i)table[i].place+=loaded_at-first;
}
}   // namespace idas3
