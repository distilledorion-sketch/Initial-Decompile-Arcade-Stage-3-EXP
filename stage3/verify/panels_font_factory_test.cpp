// needs: panels/text.cpp
// Compares how a Japanese font is made with panels/text.cpp: which letters of a text it loads, in which order, their sizes and the shape of a letter. The text is made up.
//   panels_font_factory_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../panels/text.h"
using namespace verify;
namespace {
constexpr u32 kFont=0x0d010000,kText=0x0d011000,kFile=0x0d012000,kNumbers=0x0d020000,kLists=0x0d030000,kListSize=0x1000,kWork=0x0d040000,kWorkSize=0x8000,kShapes=0x0d050000,kShapeSize=0x80,kContext=0x0d060000,
    kTextures=0x0c2f4b94,kMake=0x0c0c5420,kLoad=0x0c0c5c20,kAllocate=0x0c021960,kRelease=0x0c021980,kBytes=0x0c1d07e0,kStart=0x0c1d0260,kCorner=0x0c1d04c0,kCornerUV=0x0c1d0560,kMaterial=0x0c1d05e0,kModel=0x0c1cf360,
    kUse=0x0c1f6f80,kPending=0x0c212960;
constexpr int kLetters=9300,kMost=40;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_font_factory_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kFont+4,72,"font factory"},{kLists,5*kListSize,"lists"},{kTextures,4,"textures used"}};
    t.scratch={{kFont,4,"methods"},{kWork,kWorkSize,"letters seen"},{kShapes,kMost*kShapeSize+0x100,"shapes"},{kContext,0x100,"error handling"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"},{kStack-64,128,"arguments"}};t.prepare();
    CallLog calls{t.cpu};auto& original=calls.original;auto& r=t.cpu.r;auto& fr=t.cpu.fr;
    const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    calls.replace({0x0c0219a0u,0x0c1436a0u,kLoad,kAllocate,kRelease,kStart,kCorner,kCornerUV,0x0c055d60u,0x0c030760u},-1);calls.replace(kBytes,-1,kShapeSize);calls.replace(kMaterial,3);calls.replace(kModel,2);calls.replace(kUse,1);calls.replace(kPending,0);
    calls.replace(0x0c221fc0,-1,kContext);m.w32(kContext+4,kContext+32);m.w32(kContext+32,kContext+64);
    // Memory in the order the original asks for it: the numbers, the letters seen, four lists, then one piece for every letter.
    u32 asked=0;std::vector<u32> sizes;
    on(kAllocate,[&](Cpu& c){const u32 n=asked++;sizes.push_back(c.r[5]);calls.returns(kAllocate,n==0?kLists:n==1?kWork:n<6?kLists+kListSize*(n-1):kShapes+kShapeSize*(n-6));});
    on(kStart,[&](Cpu& c){calls.returns(kStart,c.r[4]);});on(kModel,[&](Cpu& c){calls.returns(kModel,c.r[4]+0x1000000);});
    on(kCorner,[&](Cpu& c){original.push_back({kCorner,c.r[4],c.r[5],c.r[6],c.fr[4],c.fr[5],c.fr[6],c.fr[7],c.fr[8],c.fr[9]});});on(kCornerUV,[&](Cpu& c){original.push_back({kCornerUV,c.r[4],c.r[5],c.fr[4],c.fr[5]});});
    s32 in_font=0,textures=0;u32 first_texture=0;
    const auto loaded=[&]{m.w32(kFont+36,kNumbers);m.w32(kFont+64,u32(in_font));m.w32(kFont+16,first_texture);m.w32(kFont+40,0);m.w32(kFont+44,0);m.w32(kFont+48,0);};
    on(kLoad,[&](Cpu&){loaded();});
    auto& font=overlay<idas3::FontFactoryInMemory>(m,kFont);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        // a font file with few letters, so that the text meets some twice and some that are missing
        textures=t.integer(60,200);in_font=t.integer(kLetters,kLetters+40);first_texture=u32(t.integer(0,900));m.w32(kTextures,first_texture);
        for(u32 k=0;k<u32(kLetters+40);++k)m.w16(kNumbers+2*k,0xffff);
        std::vector<std::pair<u8,u8>> known;const int different=t.integer(1,30);
        for(int k=0;k<different;++k){const u8 a=u8(t.integer(0xa1,0xfe)),b=u8(t.integer(0xa1,0xfe));known.push_back({a,b});m.w16(kNumbers+2*u32(idas3::letter_code(char(a),char(b))),u16(t.integer(0,textures-1)));}
        u32 length=0;const int wanted=t.integer(0,kMost);std::vector<u32> codes;
        for(int k=0;k<wanted&&length<300;++k){
            const int kind=t.integer(0,9);
            if(kind==0)m.w8(kText+length++,10);                                             // a new line
            else if(kind==1)m.w8(kText+length++,u8(t.integer(1,0x7f)));                     // a stray byte
            else{const auto p=kind==2?std::pair<u8,u8>{u8(t.integer(0xa1,0xfe)),u8(t.integer(0xa1,0xfe))}:known[u32(t.integer(0,different-1))];m.w8(kText+length++,p.first);m.w8(kText+length++,p.second);}
        }
        m.w8(kText+length,0);m.w8(kText+length+1,0);
        for(u32 k=0;k<76;k+=4)m.w32(kFont+k,t.rng());font.textures=textures;font.font_file=kFile;m.w16(kFile,u16(t.integer(8,64)));m.w16(kFile+2,u16(t.integer(8,64)));
        for(u32 k=0;k<5*kListSize;k+=4)m.w32(kLists+k,0);
        for(u32 k=0;k<u32(kMost)+2;++k){const u32 a=kShapes+kShapeSize*k;for(u32 o=0;o<kShapeSize;o+=4)m.w32(a+o,t.rng());m.w32(a+12,a+0x40);m.w32(a+16,a+0x60);}
        const idas3::LetterSizes asked_sizes{t.chance(50)?t.real(0.01f,64):t.pick({0.0f,-1.0f}),t.chance(50)?t.real(0.01f,64):0.0f,t.chance(50)?t.real(0.01f,64):0.0f,t.chance(50)?t.real(0.01f,64):-2.0f};const u32 colour=t.rng();
        asked=0;sizes.clear();
        if(!t.compare("font",i,[&]{
            r[4]=kFont;r[5]=kText;r[6]=kText;r[7]=kText;fr[4]=as_bits(asked_sizes.width);fr[5]=as_bits(asked_sizes.height);fr[6]=as_bits(asked_sizes.cell_width);fr[7]=as_bits(asked_sizes.cell_height);m.w32(kStack,colour);
            t.cpu.call(kMake,kStack);return 0u;
        },[&]{
            loaded();font.colour=colour;font.letter_models=0;font.numbers=0;
            font.sizes=idas3::letter_sizes(asked_sizes,overlay<idas3::FontHeader>(m,kFile));
            const auto need=idas3::letters_needed(reinterpret_cast<const char*>(m.at(kText,1)),s32(length),reinterpret_cast<const u16*>(m.at(kNumbers,2)));
            const u32 made=u32(need.numbers.size());
            font.numbers=kLists;font.letters_in_text=need.in_text;font.letters_made=s32(made);font.letter_shapes=kLists+kListSize;font.letter_memory=kLists+2*kListSize;font.letter_models=kLists+3*kListSize;font.place_of_number=kLists+4*kListSize;
            const auto shape=idas3::letter_shape(font.sizes.width,font.sizes.height);
            for(u32 k=0;k<made;++k){
                const u32 piece=kShapes+kShapeSize*k,number=u32(need.numbers[k]);
                m.w32(font.numbers+4*k,number);m.w32(font.letter_memory+4*k,piece);m.w32(font.letter_shapes+4*k,piece);m.w32(font.letter_models+4*k,piece+32+0x1000000);m.w32(font.place_of_number+4*number,k);
                for(u32 c=0;c<4;++c){const auto& p=shape.corner[c];
                    calls.readable.push_back({kCorner,piece,c,p.kind,as_bits(p.x),as_bits(p.y),as_bits(0.0f),as_bits(0.0f),as_bits(0.0f),as_bits(1.0f)});calls.readable.push_back({kCornerUV,piece,c,as_bits(p.u),as_bits(p.v)});}
                calls.made(kMaterial,piece,number,kFile);calls.made(kModel,piece+32,0);
            }
            m.w32(kTextures,first_texture+u32(textures));calls.made(kUse,first_texture+u32(textures));calls.made(kPending);
            return 0u;
        })||!calls.same("font",i))return 1;
        // the memory it asked for: room for a number per letter of the text, a mark per letter of the file, four lists of the letters made (the last by texture)
        const u32 made=u32(font.letters_made);const std::vector<u32> expected{4*u32(font.letters_in_text),u32(in_font),4*made,4*made,4*made,4*u32(textures)};
        if(sizes.size()!=6+made||!std::equal(expected.begin(),expected.end(),sizes.begin())){std::printf("other memory asked for in %llu\n",(unsigned long long)i);return 1;}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu fonts made",(unsigned long long)cases);t.report(kMake,kLoad,summary,start);
}
