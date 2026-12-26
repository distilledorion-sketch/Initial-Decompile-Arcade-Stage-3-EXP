// The test drive of swap_drive.py on the real roads of the disc. A simple driver follows the opponent's line at the opponent's pace. Every 3 seconds the car
// with the contact points put right starts again from the same state and gets the same inputs; where the two first differ, it says why.
//   <image> <folder with the road files> <first> <last course direction> <pace> <metres beside the line> <every n-th car> [o | t]
//   o: Sega's own routine 0C157AE0 against the readable code, bit for bit, along the same drive.   t: whole runs, how long they take with and without
#include "driving_view.h"
#include "game_state.h"
#include "rival_view.h"
#include "../race/race.h"
#include <functional>
#include <fstream>
#include <map>
using namespace verify;
int g_variant=0;
struct In{float wheel,gas,brake;int press=0;};          // wheel -1 left .. 1 right

struct State{double x,y,z,travel,kmh;int gutter,oil,air,jump,wall,point;float slip;};
static const float kDeg=57.29578f;
struct Rig:Harness{
    idas3::RoadMesh road{};std::vector<idas3::Vec3> line;std::vector<float> bend;int points=0,cd=0,id=0,first=0;const s32* pace=nullptr;std::vector<u8> file;
    template<class T>T& at(u32 a){return overlay<T>(m,a);}
    idas3::PlayerCar& car(){return at<idas3::PlayerCar>(kPlayer);}
    static std::vector<u8> read(const std::string& n){std::ifstream f(n,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
    void course_files(const std::string& dir,int course_direction){
        static const char* mesh[]={"k_ez_colli","k_ez_colli","s_nm_colli","s_nm_colli","h_hd_colli_0","h_hd_colli_1","k_df_colli_0","k_df_colli_1","s_vh_colli_0","s_vh_colli_1","s_uh_colli_0","s_uh_colli_1","n_sy_colli_0","n_sy_colli_1","k_tu_colli_1","k_tu_colli_0","k_df_colli_0","k_df_colli_1"};
        static const char* lines[]={"ez","nm","ag","df","vh","ir","sh","tu","as"};
        cd=course_direction;file=read(dir+"/"+mesh[cd]+".bin");
        const auto w=[&](int o){u32 v;std::memcpy(&v,&file[o],4);return v;};
        road={reinterpret_cast<const idas3::RoadVertex*>(&file[w(20)]),reinterpret_cast<const idas3::RoadTriangle*>(&file[w(28)]),reinterpret_cast<const idas3::RoadSection*>(&file[w(44)]),s32(w(24)),s32(w(40))};
        const auto l=read(dir+"/path_"+lines[cd/2]+(cd&1?"o":"i")+"_0.bin");line.resize(l.size()/12);std::memcpy(line.data(),l.data(),line.size()*12);
        points=s32(m.r32(0x0c271618+8*u32(cd)+0));if(points<=0||points>int(line.size()))points=int(line.size());
        while(points>2&&line[points-1].x==0&&line[points-1].z==0)--points;
        int best=0,run=0;first=0;for(int i=0;i<points;++i){idas3::RoadProbe q{};q.position=line[i];q.position.y+=1;q.section=q.triangle=-1;const bool open=idas3::probe_road(road,q)&&s32(q.surface)<0x8000;run=open?run+1:0;if(run>best)best=run,first=i-run+1;}
        points=first+best;first+=2;
        for(size_t i=0;i<line.size();++i)at<idas3::Vec3>(0x0d800000+12*u32(i))=line[i];
        bend.assign(line.size(),400.0f);for(int i=1;i+1<points;++i){const auto&a=line[i-1],&b=line[i],&c=line[i+1];float t=std::remainder(std::atan2(c.x-b.x,c.z-b.z)-std::atan2(b.x-a.x,b.z-a.z),6.2831853f);
            bend[i]=std::min(400.0f,3.6f*std::sqrt(11.0f*std::hypot(c.x-b.x,c.z-b.z)/(std::fabs(t)+1e-4f)));}
        pace=&at<s32>(0x0c2724a4+4000*u32(cd));
    }
    void start(int car_id,int point,float kmh){
        using namespace idas3;id=car_id;rng.seed(1);
        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        m.w32(0x0c37c778,777);m.w32(0x0c900954,kPlayerShown);m.w32(0x0c901654,id);m.w32(0x0c9015cc,cd);m.w32(0x0c9015f0,20);m.w32(0x0c9015c4,1);m.w32(0x0c9015e8,128);
        m.w32(0x0c9015e0,3);m.w32(0x0caa9868,3);m.w32(0x0c9015e4,0);m.w32(0x0c901728,0x0d800000);
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c2f4bc8,0);m.w8(kSoundSwitch,1);
        auto& c=car();auto& shown=at<CarSnapshot>(kPlayerShown);
        c.layout=static_cast<DriveLayout>(m.r32(0x0c284ef4+4*u32(id)));c.accelerator_history=s32(m.r32(0x0c285098+4*u32(id)));c.snow_course=cd>15;c.course_point=point;
        c.position=shown.position=line[point];const float f=std::atan2(line[point].x-line[point+1].x,line[point].z-line[point+1].z);
        c.facing=c.facing_total=c.travel=c.travel_total=shown.facing=f;c.speed=c.previous_speed=kmh/3.6f;for(auto& s:c.surface)s=16;shown.flags=0x8000u|u32(id);
        at<Drivetrain>(0x0c900e84).gear=2;at<DrivingWork>(0x0caa9870).turn_in_interval_mask=0x3fff;
        auto& w=at<ContactWork>(kContactWork);for(int k=0;k<4;++k)for(auto* p:{&w.road_probe[k],&w.wall_probe[k]}){p->section=p->triangle=-1;p->position=c.position;}
    }
    int near(int from)const{const auto& p=at_car();int best=from;double b=1e18;for(int i=std::max(0,from-3);i<std::min(points,from+8);++i){const double d=std::hypot(line[i].x-p.x,line[i].z-p.z);if(d<b)b=d,best=i;}return best;}
    const idas3::Vec3& at_car()const{return const_cast<Rig*>(this)->car().position;}
    In driver(int point,float push,float aside){
        const auto& c=car();const float ahead=1.0f+c.speed*0.045f;const int k=std::min(points-2,point+int(ahead));const float t=ahead-int(ahead);
        idas3::Vec3 g{line[k].x+(line[k+1].x-line[k].x)*t,0,line[k].z+(line[k+1].z-line[k].z)*t};
        const float dx=line[k+1].x-line[k].x,dz=line[k+1].z-line[k].z,l=std::hypot(dx,dz)+1e-6f;g.x-=dz/l*aside;g.z+=dx/l*aside;      // aside: metres to the right of the line
        float e=std::atan2(c.position.x-g.x,c.position.z-g.z)-c.travel;e=std::remainder(e,6.2831853f);
        float want=1e9;for(int i=point;i<std::min(points,point+16);++i){                     // slow enough for every bend ahead, with 6 m/s2 of braking
            const float allowed=std::min(pace[i]>20?float(pace[i]):60.0f,bend[i])*push/3.6f;want=std::min(want,std::sqrt(allowed*allowed+2*6.0f*std::max(0,i-point-1)*10.0f)*3.6f);}
        const float v=c.speed*3.6f;return {std::clamp(-e*3.0f,-1.f,1.f),v<want?1.0f:0.0f,v>want+6?std::min(1.0f,(v-want)/30):0.0f,v>105&&at<idas3::Drivetrain>(0x0c900e84).gear<4&&0?0x10:0};
    }
    State step(int variant,int i,const In& n){
        using namespace idas3;g_variant=variant;place_logs(m,0,0);
        m.w16(0x0c92f0e0,u32(128+std::lround(n.wheel*80))<<8);m.w16(0x0c92f0e2,u32(n.gas*200)<<8);m.w16(0x0c92f0e4,u32(n.brake*200)<<8);m.w8(0x0c92ed40,n.press);m.w32(0x0c92de30,u32(i)%1000);
        DrivingView driving(m);RivalView rival(m);const HitLog log=logs(m);Sounds sounds(m);
        Contact contact{car(),at<CarSnapshot>(kPlayerShown),at<ContactWork>(kContactWork),at<ContactEvents>(kContactEvents),at<DriveReport>(kReport),log,at<CarShape>(0x0c2700f4+44*u32(id)),i%1000,road,sounds};
        Race race{driving.d,contact,rival.d,&at<CarSnapshot>(0x0c8ff388),at<CarSnapshot>(0x0c8ff580),at<PlayerCar>(0x0c9009f0),&at<CarShape>(0x0c2700f4),at<s32>(0x0c31fd44),at<u32>(0x0c37c778),at<s32>(0x0c900ebc),false,&at<float>(0x0caa9718)};
        update_player(race);driving.finish();const auto& c=car();
        return {c.position.x,c.position.y,c.position.z,c.travel_total,c.speed*3.6,c.in_gutter,c.on_oil,c.wheel_in_air[0]&&c.wheel_in_air[1],c.jump_phase,c.touched_wall,0,c.slip};
    }
    std::vector<u8> save(){std::vector<u8> s;for(const Region& r:regions){const u8* p=m.at(r.address,4);s.insert(s.end(),p,p+r.size);}for(u32 a:{0x0c31fd44u,0x0c37c778u}){const u8*p=m.at(a,4);s.insert(s.end(),p,p+4);}return s;}
    void load(const std::vector<u8>& s){const u8* p=s.data();for(const Region& r:regions){std::memcpy(m.at(r.address,4),p,r.size);p+=r.size;}for(u32 a:{0x0c31fd44u,0x0c37c778u}){std::memcpy(m.at(a,4),p,4);p+=4;}}
};
int main(int argc,char** v){
    use_sh4_float_mode();static Rig t;if(!t.m.load_image(v[1]))return 2;
    t.regions={{0x0c900000,0x2800,""},{0x0c8ff000,0x800,""},{0x0caa9400,0xa00,""},{kReport,0x44,""},{kLogs,kLogSize,""}};t.scratch={kRoadScratch};t.prepare();watch_sounds(t.cpu);build_course(t,0);
    const int first=std::atoi(v[3]),last=std::atoi(v[4]);const float push=float(std::atof(v[5])),aside=float(std::atof(v[6]));const int every=std::atoi(v[7]);
    for(int cd=first;cd<=last;++cd){
        t.course_files(v[2],cd);
        if(argc>8&&v[8][0]=='o'){                                // Sega's own routine 0C157AE0 against the readable code, bit for bit, along the real road
            constexpr u32 kFile=0x0d900000;std::memcpy(t.m.at(kFile,4),t.file.data(),t.file.size());for(u32 o:{20u,28u,44u})t.m.w32(kFile+o,kFile+t.m.r32(kFile+o));t.m.w32(kMeshPointer,kFile);
            long good=0,bad=0,wall=0,gutter=0,oil=0,jump=0;std::string where;
            for(int id=cd%5;id<35;id+=7){t.start(id,t.first,60);int point=t.first,stuck=0,was=point;
                for(int k=0;k<20000&&point<t.points-12;++k){point=t.near(point);const In n=t.driver(point,push,aside);const auto before=t.save();
                    t.m.w16(0x0c92f0e0,u32(128+std::lround(n.wheel*80))<<8);t.m.w16(0x0c92f0e2,u32(n.gas*200)<<8);t.m.w16(0x0c92f0e4,u32(n.brake*200)<<8);t.m.w8(0x0c92ed40,n.press);t.m.w32(0x0c92de30,u32(k)%1000);
                    place_logs(t.m,0,0);t.cpu.call(0x0c157ae0,kStack);const auto original=t.save();t.load(before);
                    const State q=t.step(0,k,n);const auto ours=t.save();wall+=q.wall;gutter+=q.gutter;oil+=q.oil;jump+=q.jump>0;
                    if(ours==original)++good;else{++bad;if(where.size()<300){size_t b=0;while(ours[b]==original[b])++b;u32 a=0;size_t o=b;for(const Region& g:t.regions){if(o<g.size){a=g.address+u32(o);break;}o-=g.size;}char x[80];std::snprintf(x,80," car %d point %d at %08X",id,point,a);where+=x;}}
                    if(k%540==539){if(point==was&&++stuck){point+=2;t.start(id,point,40);}was=point;}
                }}
            std::printf("course %2d: Sega's code and ours the same in %ld updates, different in %ld (wall %ld gutter %ld oil %ld jump %ld)%s\n",cd,good,bad,wall,gutter,oil,jump,where.c_str());continue;}
        if(argc>8&&v[8][0]=='t'){                                // whole runs with the same driver: how long?
            double sum=0,lo=1e9,hi=-1e9;long g[2]={0,0};int n=0;
            for(int id=0;id<35;++id){double time[2];bool ok=true;for(int k=0;k<2;++k){t.start(id,t.first,60);int point=t.first,i=0;for(;i<40000&&point<t.points-12;++i){point=t.near(point);g[k]+=t.step(k,i,t.driver(point,push,aside)).gutter;}time[k]=i/60.0;ok&=i<40000;}
                if(!ok)continue;const double d=time[1]-time[0];sum+=d;lo=std::min(lo,d);hi=std::max(hi,d);++n;}
            std::printf("course %2d pace %.2f aside %.1f: %d cars, repaired minus game %.2f s on average (%.2f to %.2f); updates in the gutter: game %ld, repaired %ld\n",cd,push,aside,n,n?sum/n:0,lo,hi,g[0],g[1]);continue;}
        long small=0,metre=0,updates=0,windows=0,same=0;std::map<std::string,std::array<double,3>> why;double top=0,slipmax=0;long gut=0,wall=0,oil=0,air=0,jump=0;double km=0,secs=0;int finished=0,cars=0,far=0;double maxoff=0;std::string note,stucks;
        for(int id=0;id<35;id+=every){++cars;
            t.start(id,t.first,60);int point=t.first,i=0,stuck=0;double gone=0;
            while(point<t.points-12&&i<40000){
                const auto before=t.save();const int from=point;std::vector<In> in;std::vector<State> a,b;
                for(int k=0;k<180;++k){point=t.near(point);in.push_back(t.driver(point,push,aside));a.push_back(t.step(0,i+k,in.back()));}
                const auto after=t.save();t.load(before);
                for(int k=0;k<180;++k)b.push_back(t.step(1,i+k,in[k]));
                t.load(after);i+=180;++windows;
                int e=-1;double end=0;for(int k=0;k<180;++k){const double d=std::hypot(a[k].x-b[k].x,a[k].z-b[k].z);if(e<0&&(d>0||a[k].travel!=b[k].travel||a[k].kmh!=b[k].kmh))e=k;end=std::max(end,d);
                    gut+=a[k].gutter;oil+=a[k].oil;air+=a[k].air;jump+=a[k].jump>0;wall+=a[k].wall;top=std::max(top,a[k].kmh);slipmax=std::max<double>(slipmax,a[k].slip);if(k)gone+=std::hypot(a[k].x-a[k-1].x,a[k].z-a[k-1].z);}
                if(e<0)++same;
                else{std::string c;const int lo=std::max(0,e-3);bool g=0,o=0,r=0,j=0,w=0;for(int k=lo;k<=std::min(e+1,179);++k){g|=a[k].gutter!=b[k].gutter;o|=a[k].oil!=b[k].oil;r|=a[k].air!=b[k].air;j|=(a[k].jump>0)!=(b[k].jump>0);w|=a[k].wall||b[k].wall;}
                    c=g?"gutter":o?"oil":w?"wall":j?"jump":r?"in the air":"other";auto& q=why[c];small+=end<0.1;metre+=end>=1;q[0]++;q[1]=std::max(q[1],end);q[2]+=end;
                    if(c=="other"&&note.size()<900){char s[200];std::snprintf(s,200,"other: car %d point %d update %d end %.4f gut %d%d air %d%d y %.3f %.3f moved %.3f %.3f v %.2f %.2f slip %.4f %.4f\n   ",id,from,e,end,a[e].gutter,b[e].gutter,a[e].air,b[e].air,a[e].y,b[e].y,e?std::hypot(a[e].x-a[e-1].x,a[e].z-a[e-1].z):0,e?std::hypot(b[e].x-b[e-1].x,b[e].z-b[e-1].z):0,a[e].kmh,b[e].kmh,a[e].slip,b[e].slip);note+=s;}}
                if(point==from)++stuck;else stuck=0;
                {const auto& p=t.at_car();maxoff=std::max(maxoff,(double)std::hypot(p.x-t.line[point].x,p.z-t.line[point].z));}
                if(stuck>1){++far;if(id==0)stucks+=" "+std::to_string(point);stuck=0;point+=2;t.start(id,point,40);}
            }
            updates+=i;km+=gone/1000;secs+=i/60.0;finished+=point>=t.points-12;
        }
        std::printf("course %2d: points %d to %d, %d cars, %d finished, %.1f km each, %.0f s, top %.0f km/h, slip %.2f, furthest from the line %.1f m, put back %d times | gutter %ld wall %ld oil %ld air %ld jump %ld updates of %ld\n   windows %ld, the same %ld",cd,t.first,t.points,cars,finished,km/cars,secs/cars,top,slipmax,maxoff,far,gut,wall,oil,air,jump,updates,windows,same);
        for(auto& [c,q]:why)std::printf(" | %s %.0f (mean %.2f, most %.2f m)",c.c_str(),q[0],q[2]/q[0],q[1]);
        std::printf(" || less than 0.1 m: %ld, 1 m and more: %ld",small,metre);std::printf("\n");if(!stucks.empty())std::printf("   first car stuck at%s\n",stucks.c_str());if(!note.empty())std::printf("   %s\n",note.c_str());
    }
}
