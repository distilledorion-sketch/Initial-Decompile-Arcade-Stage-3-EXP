// needs: panels/text.cpp
// Compares panels/text.cpp: where every letter of a text goes, in both kinds of lettering. The texts are made up.
//   panels_text_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../panels/text.h"
using namespace verify;
namespace {
constexpr u32 kFont=0x0d010000,kWritten=0x0d011000,kText=0x0d012000,kNumbers=0x0d020000,kAlphabet=0x0d013000,kLoaded=0x0d040000,kTable=0x0d014000,kIndex=0x0d050000,
    kTables[]={0x0c33919c,0x0c3392b4,0x0c3393f4,0,0x0c339524,0x0c339714},kSubmit=0x0c1d7120,kCopy=0x0c1d5400,kSprite=0x0c1e7e80;
constexpr s32 kCounts[]={35,40,38,0,62,35};
struct Files final:idas3::FontFiles,idas3::AlphabetFiles{Memory& m;explicit Files(Memory& memory):m(memory){}
    const char* letter(u32 a)const override{return reinterpret_cast<const char*>(m.at(a,1));}char character(u32 a)const override{return char(m.r8(a));}};
struct Screen final:idas3::LetterScreen,idas3::AlphabetScreen{CallLog& calls;explicit Screen(CallLog& c):calls(c){}
    void letter(int n,idas3::Spot at,float size)override{calls.made(kSubmit,kLoaded+0x100*(u32(n)%50),as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(size));}
    void letter(int p,float x,float y,float w,float h,float t,u32 colour)override{calls.made(kSprite,p,as_bits(x),as_bits(y),as_bits(1e-5f),as_bits(w),as_bits(h),0,0,as_bits(t),as_bits(1.0f),0,as_bits(1.0f),0xffffffff,0x21005,colour,0);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_text_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    auto& r=t.cpu.r;auto& f=overlay<idas3::Font>(m,kFont);auto* written=reinterpret_cast<idas3::Letter*>(m.at(kWritten,4));auto& a=overlay<idas3::Alphabet>(m,kAlphabet);auto* text=reinterpret_cast<char*>(m.at(kText,1));
    t.regions={{kFont,100,"font"},{kWritten,0x400,"letters"}};t.scratch.push_back({kLoaded,0x4000,"colour"});t.scratch.push_back({kStack,16,"arguments"});t.prepare();
    Drawing d{t};auto& calls=d.calls;Files files{m};Screen screen{calls};calls.replace({kSubmit,kSprite,kCopy},-1);
    d.on(0x0c1f6ac0,[&](Cpu&){d.size[0]=d.size[1]=1;});     // the size before that only makes up for the distance
    d.on(kCopy,[&](Cpu& c){calls.returns(kCopy,c.r[4]-32);});d.on(kSubmit,[&](Cpu& c){d.note({kSubmit,c.r[4],as_bits(d.at[0]),as_bits(d.at[1]),as_bits(d.at[2]),as_bits(d.size[0])});});
    d.on(kSprite,[&](Cpu& c){CallLog::Call call{kSprite};for(u32 k=0;k<16;++k)call.push_back(m.r32(c.r[4]+4*k));d.note(call);});
    files.numbers=reinterpret_cast<const u16*>(m.at(kNumbers,2));for(int k=0;k<6;++k){files.narrower[k]=k==3?nullptr:reinterpret_cast<const idas3::Narrower*>(m.at(kTables[k],4));files.narrower_count[k]=kCounts[k];}
    files.letters=reinterpret_cast<const idas3::AlphabetLetter*>(m.at(0x0c3786a0,4));files.colours=reinterpret_cast<const u32*>(m.at(0x0c378890,4));
    for(u32 k=0;k<=96*96;++k)m.w16(kNumbers+2*k,t.chance(20)?0xffff:u32(t.integer(0,3000)));
    for(u32 k=0;k<50;++k){m.w32(kTable+4*k,kLoaded+0x100*k);m.w32(kLoaded+0x100*k+12,kLoaded+0x100*k+64);}for(u32 k=0;k<3001;++k)m.w32(kIndex+4*k,k%50);
    m.w16(kTable+0x200+32,0);m.w32(kTable+0x200+36,0x0c0c6cc0);
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int which=t.integer(0,9);bool same=true;const char* what="";const auto original=[&](u32 routine){t.cpu.call(routine,kStack);return 0u;};
        f.methods=kTable+0x200;f.letter_step=t.real(4,40);f.line_step=t.real(10,40);f.size=t.pick({1.0f,0.5f,0.0f,1.25f});f.top_to_bottom=t.chance(20);f.x=t.real(0,640);f.y=t.real(0,480);f.start_x=t.real(0,640);f.start_y=t.real(0,480);
        f.line_start=t.real(0,640);f.letters=t.integer(0,10);f.numbers=kNumbers;f.place_of_number=kIndex;f.shapes=f.coloured_shapes=kTable;f.written=kWritten;f.colour=u32(t.rng());f.z=t.real(-1,0);f.shown=t.integer(-1,20);
        for(int k=0;k<20;++k)written[k]={t.integer(0,3000),t.real(0,640),t.real(0,480),t.real(-1,0)};
        int n=0;const int length=t.integer(0,14);
        if(which<6)for(int k=0;k<length;++k){
            if(t.chance(10))text[n++]=10;else if(t.chance(10))text[n++]=char(t.integer(1,127));else if(t.chance(20)){text[n++]=char(t.pick({0xff,0xfe,0xa0,0xa1}));text[n++]=char(t.chance(30)?t.integer(1,255):t.pick({0xff,0xa0,0xa1}));}
            else{const int list=t.pick({0,1,2,4,5});const char* l=files.letter(files.narrower[list][t.integer(0,kCounts[list]-1)].letter);text[n++]=l[0];text[n++]=l[1];}
        }else for(int k=0;k<length;++k)text[n++]=t.chance(80)?files.character(files.letters[t.integer(0,61)].character):char(t.integer(1,255));
        text[n]=0;
        if(which==0){const float x=t.real(0,640),y=t.real(0,480);same=t.compare(what="place",i,[&]{r[4]=kFont;t.cpu.fr[4]=as_bits(x);t.cpu.fr[5]=as_bits(y);return original(0x0c0c6c20);},[&]{idas3::place_text(f,x,y);return 0u;});}
        else if(which==1)same=t.compare(what="empty",i,[&]{r[4]=kFont;return original(0x0c0c64c0);},[&]{idas3::empty_text(f);return 0u;});
        else if(which<4)same=t.compare(what="text",i,[&]{r[4]=kFont;r[5]=kText;return original(0x0c0c68e0);},[&]{idas3::write_text(f,written,files,text);return 0u;});
        else if(which<6){const int s=t.integer(0,5);same=t.compare(what="spaced text",i,[&]{r[4]=kFont;r[5]=kText;r[6]=u32(s);return original(0x0c0c6a00);},[&]{idas3::write_text(f,written,files,text,idas3::Spacing(s));return 0u;});}
        else if(which==6){const bool coloured=t.chance(50);same=t.compare(what="drawn text",i,[&]{r[4]=kFont;r[5]=0x2000;return original(coloured?0x0c0c66e0:0x0c0c6560);},[&]{if(coloured)idas3::draw_text_in_colour(f,written,screen);else idas3::draw_text(f,written,screen);return 0u;});}
        else{
            a.first_picture=t.integer(0,99);a.width=t.pick({1.0f,0.8f,1.2f});a.height=t.real(0.5f,2);a.unknown_letter=t.real(0,20);
            if(which==7)same=t.compare(what="width",i,[&]{r[4]=kAlphabet;r[5]=kText;original(0x0c1cb420);return t.cpu.fr[0];},[&]{return as_bits(idas3::text_width(a,files,text));});
            else{
                const idas3::AlphabetLine l{t.integer(0,3),t.integer(0,5),t.pick({0,0,-1,40,255,300}),t.integer(0,4),t.integer(0,16),t.real(0,600),t.real(0,400)};
                same=t.compare(what="line",i,[&]{r[4]=kAlphabet;r[5]=u32(l.line);r[6]=kText;r[7]=u32(l.colour);t.cpu.fr[4]=as_bits(l.x);t.cpu.fr[5]=as_bits(l.y);m.w32(kStack,u32(l.darker));m.w32(kStack+4,u32(l.first));m.w32(kStack+8,u32(l.count));return original(0x0c1cb200);},
                    [&]{idas3::draw_line(a,files,text,l,screen);return 0u;});
            }
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& e){std::printf("original code stopped at %08X: %s\n",t.cpu.where,e.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu texts",(unsigned long long)cases);t.report(0x0c0c6400,0x0c0c6e00,summary,start);
}
