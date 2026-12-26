#include "textures.h"
#include <algorithm>

namespace idas3 {

// ---- How the pixels are stored --------------------------------------------------------------------------------------------------------

namespace {
bool possible(int side){return side>=8&&side<=1024&&(side&(side-1))==0;}
// Every copy has half the width and height of the one before, down to one point; `smallest` is what the last one takes.
int smaller_copies(int width,int height,int smallest){
    int total=0;
    for(;width>1&&height>1;width/=2,height/=2)total+=width*height;
    return total+(width==height?smallest:width*height);
}
int stored_bytes(const StoredTexture& t){
    const int w=t.width,h=t.height;const bool smaller=t.layout&kHasSmaller,sixteen=t.colours==5u<<27;
    if(t.layout&kHasCodebook){                               // the blocks, then a byte for each 2 by 2 pixels
        int bytes=w/2*(h/2);
        if(smaller)bytes+=smaller_copies(w/4,h/4,2)+10;
        if(t.family!=3)return bytes+(!smaller&&w==8&&h==8?16:0)+2048;
        const int side=std::min(w,h);
        return bytes+(side<=16?128:side==32?(smaller?512:256):(smaller?2048:1024));                     // small codebooks end at 64 by 64
    }
    if(t.layout&kHasPalette){                                // a byte or half a byte per pixel
        int bytes=w*h;
        if(smaller)bytes+=smaller_copies(w/2,h/2,1)+(sixteen?43:11);
        return sixteen?bytes/2:bytes;
    }
    return (w*h+(smaller?smaller_copies(w/2,h/2,4):0))*2;
}
}   // namespace

bool describe_texture(StoredTexture& t,int width,int height,std::uint32_t kind,bool palette_32_bit){
    const std::uint32_t arrangement=kind>>8&255,colours=kind&255;bool fits=true;
    t.family=arrangement==kSmallCodebook||arrangement==kSmallCodebookSmaller?3:2;
    t.colour_size=1;t.width=width;t.height=height;t.layout=0;
    if(arrangement>=kColours16&&arrangement<=kColours256Smaller){
        t.colour_size=palette_32_bit?3:1;
        t.colours=(arrangement<=kColours16Smaller?5u:6u)<<27;
        t.layout=kHasPalette|kZigzag;
    }else if(colours<=4)t.colours=colours<<27;
    else fits=false;
    const bool may_be_oblong=arrangement==kRectangle||arrangement==kWideRows||arrangement==kZigzagRectangle||arrangement==kColours16||arrangement==kColours256;
    if(!possible(width)||!possible(height)||(width!=height&&!may_be_oblong))fits=false;
    switch(arrangement){
    case kSquareSmaller:case kCodebookSmaller:case kColours16Smaller:case kColours256Smaller:case kSquareTightSmaller:case kSmallCodebookSmaller:t.layout|=kHasSmaller;
    }
    switch(arrangement){
    case kSquare:case kSquareSmaller:case kZigzagRectangle:case kSquareTight:case kSquareTightSmaller:t.layout|=kZigzag;break;
    case kCodebook:case kCodebookSmaller:case kSmallCodebook:case kSmallCodebookSmaller:t.layout|=kZigzag|kHasCodebook;break;
    case kWideRows:t.layout|=kRowLength;break;
    }
    t.bytes=static_cast<std::uint32_t>(stored_bytes(t));
    return fits;
}

void make_codes(StoredTexture& t){
    const auto size=[](int side){std::uint32_t code=0;while(8<<code<side)++code;return code;};              // 8, 16 .. 1024
    t.size_code=size(t.width)<<3|size(t.height);
    t.place_code=(t.colours&7u<<27)|t.place>>3|
        (t.layout&kHasSmaller?1u<<31:0)|(t.layout&kHasCodebook?1u<<30:0)|(t.layout&kZigzag?0:1u<<26)|(t.layout&kRowLength?1u<<25:0);
}

// ---- One texture, many users ----------------------------------------------------------------------------------------------------------

namespace {
constexpr std::uint32_t kSizeCode=0x3f,kPaletteBits=0x07e00000;

int take_slot(TextureStore& s){
    for(int slot=0;slot<s.taken_words*32;++slot)if(!(s.taken[slot/32]>>(slot%32)&1)){s.taken[slot/32]|=1u<<(slot%32);return slot;}
    return -1;
}
void show(Strip::Texturing& t,const StoredTexture& texture){t.control=(t.control&~kSizeCode)|texture.size_code;t.place=texture.place_code;}
void show_none(Strip::Texturing& t,const StoredTexture& plain){
    t.control=(t.control&~kSizeCode)|plain.size_code;t.place=(t.place&0xf8000000u)|plain.place_code;
}
// Materials with the strips that follow them. A pass that begins with a volume has no material to begin with; `volume_first` says what to do then.
enum class VolumeFirst {kStop,kNextPass};
template<class M,class S>void each_textured(Model& m,VolumeFirst volume_first,M material,S strip){
    ModelWalk walk(m);bool first=true,skip=false;
    for(Packet p=walk.next();p.kind!=Packet::kEnd;p=walk.next()){
        if(p.kind==Packet::kNextPass){first=true;skip=false;continue;}
        if(first&&p.kind!=Packet::kMaterial){if(volume_first==VolumeFirst::kStop)return;skip=true;}
        first=false;
        if(skip)continue;
        if(p.kind==Packet::kMaterial)material(p.material());
        if(p.kind==Packet::kStrip)strip(p.strip());
    }
}

// One more material shows texture `number`. The first one brings it into the graphics memory.
int use_texture(TextureStore& s,const TextureEntry* entries,int number,bool& missing){
    TextureUse& use=s.uses[number+s.base];
    if(use.users==0)use.slot=take_slot(s);
    ++use.users;
    StoredTexture& t=s.textures[use.slot];
    if(t.users==0){
        t.missing=s.memory.create(t,entries[number]);
        if(t.missing){missing=true;t.size_code=s.plain.size_code;t.place_code=s.plain.place_code;}
        else{s.memory.fill(t,entries[number].place);make_codes(t);}
        t.slot=use.slot;
    }
    ++t.users;
    return use.slot;
}
}   // namespace

bool prepare_textures(Model& m,const TextureEntry* entries,TextureStore& s){
    bool missing=false;int slot[2]={-1,-1};
    each_textured(m,VolumeFirst::kStop,[&](Material& material){                              // a slip of the original: the passes behind a volume get no textures
        for(int i=0;i<2;++i){
            const int number=material.picture[i].texture;
            slot[i]=number<0?-1:use_texture(s,entries,number,missing);
        }
    },[&](Strip& strip){
        strip.command=(strip.command&0xfffcffffu)|0x008c0000u|s.colour_mode<<16;
        if(strip.command&0x80)strip.command&=~0x40u;
        for(int i=0;i<2;++i){if(slot[i]>=0)show(strip.texturing[i],s.textures[slot[i]]);else show_none(strip.texturing[i],s.plain);}
    });
    return missing;
}

bool prepare_textures(ShapeHead& shape,const TextureEntry* entries,TextureStore& s){
    bool missing=false;
    if(static_cast<std::int32_t>(shape.format)<0)return false;
    for(auto* m=reinterpret_cast<ShapeMaterial*>(&shape+1);m->polygon!=0;m=reinterpret_cast<ShapeMaterial*>(reinterpret_cast<std::uint8_t*>(m+1)+m->bytes)){
        Strip::Texturing shown{m->texturing,m->texture_place};
        if(m->texture<0){m->polygon|=1;m->surface|=1u<<22;show_none(shown,s.plain);}
        else show(shown,s.textures[use_texture(s,entries,m->texture,missing)]);
        m->polygon=(m->polygon&0xfffcffffu)|0x008c0000u|s.colour_mode<<16;
        m->texturing=shown.control;m->texture_place=shown.place;
    }
    return missing;
}

bool release_textures(Model& m,TextureStore& s){
    bool failed=false;
    each_textured(m,VolumeFirst::kStop,[&](Material& material){
        for(const auto& picture:material.picture){
            if(picture.texture<0)continue;
            TextureUse& use=s.uses[picture.texture+s.base];
            if(use.users==0||--use.users!=0)continue;
            StoredTexture& t=s.textures[use.slot];
            if(!t.missing&&s.memory.discard(t))failed=true;
            t.users=0;t.slot=-1;s.taken[use.slot/32]&=~(1u<<(use.slot%32));use.slot=-1;
        }
    },[](Strip&){});
    return failed;
}

bool rebind_textures(Model& m,const TextureEntry* other_numbers,TextureStore& s){
    bool missing=false;int slot[2]={-1,-1};
    each_textured(m,VolumeFirst::kNextPass,[&](Material& material){
        for(int i=0;i<2;++i){
            const int number=material.picture[i].texture;slot[i]=-1;
            if(number<0)continue;
            const TextureUse& use=s.uses[(other_numbers?other_numbers[number].common_number:number)+s.base];
            if(use.users!=0)slot[i]=use.slot;else missing=true;
        }
    },[&](Strip& strip){
        for(int i=0;i<2;++i){
            const std::uint32_t palette=strip.texturing[i].place&kPaletteBits;
            if(slot[i]>=0)show(strip.texturing[i],s.textures[slot[i]]);else show_none(strip.texturing[i],s.plain);
            strip.texturing[i].place|=palette;
        }
    });
    return missing;
}

bool replace_picture(std::uint32_t number,std::uint32_t pixels,TextureStore& s){
    const TextureUse& use=s.uses[number&kFromStart?number&~kFromStart:number+static_cast<std::uint32_t>(s.base)];
    if(use.users==0||s.textures[use.slot].missing)return false;
    s.memory.fill(s.textures[use.slot],pixels);
    return true;
}
}   // namespace idas3
