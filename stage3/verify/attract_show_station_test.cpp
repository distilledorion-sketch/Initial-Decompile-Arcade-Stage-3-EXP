// needs: attract/petrol_station.cpp
// Compares the petrol station with attract/petrol_station.cpp: whole visits, first with the original's own talks, then with others.
//   attract_show_station_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../attract/petrol_station.h"
using namespace verify;
namespace {
constexpr u32 kStation=0x0d010000,kTable=0x0d011000,kText=0x0d012000,kMade=0x0d020000,kTalks=0x0c2fbf58,kDone=0x0c0ff000,kDraw=0x0c0d0f60;
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: attract_show_station_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):300000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);const u32 s=kStation;
    t.regions={{s+88,8,"time and phase"},{s+100,20,"darkness, topic, line, speaker"},{s+380,4,"makers"},{s+388,4,"speech bubble"},{s+404,8,"web address, what is missing"}};
    t.scratch={{s+96,4,"object"},{s+360,20,"objects"},{s+384,4,"place of the makers"},{s+392,12,"place of the bubble"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();CallLog calls{t.cpu};
    calls.replace(kDone,1);calls.replace(kDraw,1);for(u32 r:{0x0c021960u,0x0c021ee0u,0x0c0c4f60u,0x0c112e00u,0x0c145420u,0x0c1458c0u,0x0c1cadc0u,0x0c1cb4c0u,0x0c1d0940u,0x0c1d0880u})calls.replace(r,-1,kMade);
    m.w32(s+16,kTable);m.w16(kTable+40,0);m.w32(kTable+44,kDone);
    auto& self=overlay<idas3::StationInMemory>(m,s);
    const auto read=[&]{return idas3::PetrolStation{idas3::PetrolStation::Phase(self.phase),self.shown_for,self.fading!=0,self.darkness,self.topic,self.line,self.speaker,self.speech_bubble!=0,self.makers_scroll_past!=0,self.web_address!=0,self.no_link!=0,self.no_card!=0};};
    const auto write=[&](const idas3::PetrolStation& p){self.phase=p.phase;self.shown_for=p.shown_for;self.fading=p.fading;self.darkness=p.darkness;self.topic=p.topic;self.line=p.line;self.speaker=p.speaker;self.speech_bubble=p.speech_bubble;self.makers_scroll_past=p.makers_scroll_past;self.web_address=p.web_address;};
    std::vector<idas3::StationLine> lines[3];idas3::StationTalk talks[3]{};
    const auto fetch=[&]{for(u32 k=0;k<3;++k){lines[k].clear();const u32 at=m.r32(kTalks+8*k),n=m.r32(kTalks+8*k+4);for(u32 i=0;i<n;++i){idas3::StationLine l{s32(m.r32(at+16*i)),{}};for(u32 j=0;j<3;++j)l.text[j]=reinterpret_cast<const char*>(m.at(m.r32(at+16*i+4+4*j),1));lines[k].push_back(l);}talks[k]={lines[k].data(),s32(n)};}};
    fetch();self.topic=2;bool open=true;u64 visits=0,updates=0;
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        if(open){
            if(visits==6)for(u32 k=0;k<3;++k){           // the original's talks have been heard twice: now others
                const u32 at=kText+0x1000*k,n=u32(t.integer(1,12));for(u32 j=0;j<12;++j){m.w32(at+16*j,u32(t.integer(0,2)));for(u32 l=0;l<3;++l){const u32 text=at+0x200+0x40*(3*j+l),size=u32(t.chance(30)?0:t.integer(0,12));for(u32 c=0;c<size;++c)m.w8(text+c,u32(t.integer(1,255)));m.w8(text+size,0);m.w32(at+16*j+4+4*l,text);}}
                m.w32(kTalks+8*k,at);m.w32(kTalks+8*k+4,n);
            }
            if(visits>=6){self.no_link=t.chance(30);self.no_card=t.chance(30);if(t.chance(20))self.topic=t.integer(0,2);}
            fetch();
            if(!t.compare("opening",i,[&]{t.cpu.r[4]=s;t.cpu.call(0x0c0d0440,kStack);return self.talk_lines;},[&]{auto p=read();idas3::open_station(p);write(p);return m.r32(kTalks+8*u32(p.topic));})||!calls.same("opening",i))return 1;
            open=false;++visits;
        }
        if(visits>6&&t.chance(1)&&self.line<talks[self.topic].count){self.phase=t.integer(0,3);self.darkness=t.integer(0,15);}
        if(self.phase==2&&t.chance(visits>6?70:0))self.shown_for+=t.integer(0,30);                  // not every second of every line
        if(!t.compare("station",i,[&]{t.cpu.r[4]=s;t.cpu.call(0x0c0d0d20,kStack);return 0u;},[&]{auto p=read();open=idas3::update_station(p,talks);write(p);if(open)calls.made(kDone,s+4);calls.made(kDraw,s);return 0u;})||!calls.same("station",i))return 1;
        ++updates;if(open&&visits<4){static const char* const name[3]={"the card","a linked race","the Internet ranking"};std::printf("%s: %.1f seconds\n",name[m.r32(s+108)],double(updates)/60);}if(open)updates=0;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates in %llu visits to the petrol station",(unsigned long long)cases,(unsigned long long)visits);t.report(0x0c0d0440,0x0c0d0f60,summary,start);
}
