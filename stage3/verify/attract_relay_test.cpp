// needs: attract/relay.cpp cars/assembly.cpp models/model_file.cpp
// Compares what is laid over the live picture of the other cabinet's race with attract/relay.cpp: which cabinet, which letters, where, and the two boards that take turns.
//   attract_relay_test <idas3_main_0C020000.bin> [cases] [seed]
#include "sheets.h"
#include "../attract/relay.h"
#include "../cars/assembly.h"
using namespace verify;
namespace {
constexpr u32 kRelay=0x0d010000,kLabels=kRelay+1340,kCar=0x0d012000,kSheet=0x0d013000,kSheetTags=0x0d013100,kStore=0x0d014000,kManager=0x0d014010,kPairs=0x0d014100,kCabinets=0x0d015000,kTextTable=0x0d018000,kTexts=0x0d019000,
    kCamera=0x0d01a000,kCameraTable=0x0d01a200,kCourse=0x0d01b000,kMemory=0x0d01c000,kEmpty=0x0d0f0040,kCameraStart=0x0d0f0050,kDrawText=0x0d0f0060,
    kEnqueue=0x0c0c68e0,kPlaceText=0x0c0c6c20,kFont=0x0c0c5420,kFade=0x0c16e860,kCabinetAt=0x0c161b20,kOwn=0x0c05a300;
struct Glyphs final:idas3::RelayGlyphs{
    Memory& m;explicit Glyphs(Memory& mm):m(mm){}
    std::string text(u32 at){std::string s;for(u32 a=m.r32(at);m.r8(a);++a)s+=char(m.r8(a));return s;}
    std::string of_name(int c)override{return text(0x0c33b2e0+4*u32(c));}std::string of_digit(int d)override{return text(0x0c33b65c+4*u32(d));}
    std::string no_name()override{return text(0x0c33b880);}int no_name_letters()override{return 6;}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_relay_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kLabels+40,4,"clock"},{kLabels+60,4,"letters"},{kCar+1716,5,"number plate"}};
    t.scratch={{kRelay,kLabels+40-kRelay,"objects of the screen"},{kLabels+44,16,"texts"},{kCourse,0x100,"course"},{kCamera,0x200,"camera"},{0x0c2f4e24,1,"music (?)"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    Drawing d{t};RecordedSheet sheet{d,kSheet};auto& calls=d.calls;d.sheet(kSheet);Glyphs glyphs{m};auto& r=t.cpu.r;
    // the list of cabinets
    calls.replace(kOwn,-1,kStore);calls.replace(kCabinetAt,-1);m.w32(kStore,kManager);
    d.on(kCabinetAt,[&](Cpu& c){calls.returns(kCabinetAt,kPairs+8*c.r[5]);});
    for(u32 i=0;i<4;++i){m.w32(kPairs+8*i,kCabinets+i*0x400-16);m.w32(kPairs+8*i+4,16);}
    // objects that are only made
    u32 texts=0;std::string letters_wanted;std::map<u32,std::pair<u32,u32>> places;
    const auto string_at=[&](u32 a){std::string s;for(;m.r8(a);++a)s+=char(m.r8(a));return s;};
    const auto note_text=[&](std::vector<CallLog::Call>& log,u32 x,u32 y,const std::string& s){CallLog::Call c{kEnqueue,x,y};for(char l:s)c.push_back(u8(l));log.push_back(c);};
    calls.replace(0x0c021960,-1,kMemory);calls.replace(0x0c0ac080,-1,kCamera);for(u32 a:{0x0c0e2560u,0x0c1d0940u,0x0c1458c0u,0x0c0c6da0u,0x0c0c6ca0u,0x0c055d60u,kEmpty,kCameraStart})calls.replace(a,-1);
    calls.replace(0x0c145420,-1,kSheet);calls.replace(kFont,-1,kMemory);calls.replace(0x0c0c5ee0,-1);calls.replace(kPlaceText,-1);calls.replace(kEnqueue,-1);calls.replace(kDrawText,1);calls.replace(kFade,-1);
    d.on(0x0c0c5ee0,[&](Cpu&){calls.returns(0x0c0c5ee0,kTexts+0x40*texts++);});
    d.on(kPlaceText,[&](Cpu& c){places[c.r[4]]={c.fr[4],c.fr[5]};});d.on(kEnqueue,[&](Cpu& c){note_text(calls.original,places[c.r[4]].first,places[c.r[4]].second,string_at(c.r[5]));});
    d.on(kFont,[&](Cpu& c){note_text(calls.original,c.fr[6],kFont,string_at(c.r[7]));});d.on(kFade,[&](Cpu& c){d.note({kFade,c.r[4],c.fr[4]});});
    for(u32 k=0;k<3;++k)m.w32(kTexts+0x40*k,kTextTable);m.w32(kTextTable+44,kEmpty);m.w16(kTextTable+16,0);m.w32(kTextTable+20,kDrawText);m.w32(kCamera,kCameraTable);m.w16(kCameraTable+24,0);m.w32(kCameraTable+28,kCameraStart);m.w32(kSheet+60,kSheetTags);for(u32 k=0;k<8;++k)m.w32(kSheetTags+4*k,k);
    auto& labels=overlay<idas3::RelayLabels>(m,kLabels);
    struct Panel final:idas3::RelayPanel{
        Drawing& d;RecordedSheet& s;Panel(Drawing& dd,RecordedSheet& ss):d(dd),s(ss){}
        void fade(int p,float o)override{d.calls.made(kFade,p,as_bits(o));}void full_size()override{s.set_size(1,1);}void show(int p)override{s.show(p);}void show_moved(int p,idas3::Spot b)override{s.show_moved(p,b);}
    } panel{d,sheet};
    struct Texts final:idas3::RelayTextOutput{const std::function<void(float,float,const std::string&)> f;explicit Texts(std::function<void(float,float,const std::string&)> g):f(g){}void write(float x,float y,const std::string& s)override{f(x,y,s);}}
        text_output([&](float x,float y,const std::string& s){note_text(calls.readable,as_bits(x),as_bits(y),s);});
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const int count=t.integer(2,4),own=t.integer(0,count-1);const idas3::CabinetState* list[4];int other=-1;
        for(u32 k=0;k<4;++k){auto& c=overlay<idas3::CabinetState>(m,kCabinets+k*0x400);list[k]=&c;c.absent=t.chance(40);c.level=t.chance(80)?t.integer(0,99):t.integer(0,999);c.streak=t.chance(70)?t.integer(0,12):t.integer(0,120);
            const int n=t.integer(0,5);c.letters=u8(n);for(int j=0;j<6;++j)c.name[j]=u8(j<n?t.integer(0,240):0xdd);if(t.chance(5))c.letters=u8(t.integer(-3,0));}
        m.w32(kManager+12,u32(count));m.w32(kManager+16,u32(own));
        other=idas3::other_cabinet(list,count,own);
        bool any=false;for(int k=0;k<count;++k)any|=k!=own&&!list[k]->absent;
        if(!any&&other==-1)continue;                        // the original goes on with a cabinet at address 0
        if(!any||other<0){std::printf("no other cabinet in %llu\n",(unsigned long long)i);return 1;}
        if(!t.compare("which cabinet",i,[&]{r[4]=4;return t.cpu.call(0x0c16d940,kStack);},[&]{return u32(list[other]->streak);}))return 1;
        labels.updates=t.chance(70)?t.integer(0,1300):t.integer(0,100000);labels.letters=t.integer(0,6);
        if(i%3){
            const u32 s=kRelay+1084;m.w32(s+52,t.chance(3)?0:kSheet);const bool there=m.r32(s+52)!=0;
            if(!t.compare("panel",i,[&]{r[4]=kRelay;t.cpu.call(0x0c06f5c0,kStack);return 0u;},[&]{if(there)idas3::draw_relay_panel(labels,list[other]->streak,panel);return 0u;})||!calls.same("panel",i))return 1;
            for(u32 k=0;k<3;++k)m.w32(kRelay+1388+4*k,kTexts+0x40*k);
            r[4]=kRelay;t.cpu.call(0x0c06f920,kStack);for(u32 k=0;k<3;++k)calls.made(kDrawText,kTexts+0x40*k);if(!calls.same("texts",i))return 1;
        }else{
            texts=0;places.clear();m.w8(kRelay+636,1);m.w32(kRelay+228,kCourse);m.w32(kCourse+24,kCourse+0x40);m.w32(kRelay+672,kCar);
            if(!t.compare("opening",i,[&]{r[4]=kRelay;t.cpu.call(0x0c06e1a0,kStack);return 0u;},[&]{
                const auto& o=*list[other];const auto codes=idas3::name_codes(o);const auto plate=idas3::plate_from_name(codes.code);for(u32 k=0;k<5;++k)m.w8(kCar+1716+k,plate.digit[k]);
                const auto text=idas3::relay_text(labels,s8(o.letters),codes,o.level,glyphs);note_text(calls.readable,as_bits(text.letter_width),kFont,text.letters_needed);idas3::write_relay_text(labels,text,text_output);return 0u;})||!calls.same("opening",i))return 1;
        }
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures of the other cabinet's race",(unsigned long long)cases);t.report(0x0c06e1a0,0x0c06f960,summary,start);
}
