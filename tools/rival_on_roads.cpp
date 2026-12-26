// Whole races on the real roads of the disc: Sega's own routine 0C159920 (both cars, their collision, road, walls) against update_race(), bit for bit.
// Every rival drives on his home course in his own car, dry and wet, and Bunta on every course at his lowest and highest level. Started by rival_drive.py.
//   <image> <folder with the road files> <course direction> r | t          r: races, both codes.   t: how long each rival takes when he is left alone (readable code only)
#include "driving_view.h"
#include "game_state.h"
#include "rival_view.h"
#include "../race/race.h"
#include <fstream>
using namespace verify;
struct In{float wheel,gas,brake;};
constexpr u32 kRival=0x0c901c6c+716,kRivalShown=0x0c90172c+168,kShared=0x0c8ff388,kFile=0x0d900000,kLine=0x0d800000;
constexpr int kNoCar=-1;
struct Rig:Harness{
    idas3::RoadMesh road{};std::vector<idas3::Vec3> line;std::vector<float> bend;int points=0,cd=0,id=0,first=0;const s32* pace=nullptr;std::vector<u8> file;float gap=0;
    template<class T>T& at(u32 a){return overlay<T>(m,a);}
    idas3::PlayerCar& car(){return at<idas3::PlayerCar>(kPlayer);}
    idas3::RivalCar& rival(){return at<idas3::RivalCar>(kRival);}
    static std::vector<u8> read(const std::string& n){std::ifstream f(n,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
    void course_files(const std::string& dir,int course_direction,int line_number){
        static const char* mesh[]={"k_ez_colli","k_ez_colli","s_nm_colli","s_nm_colli","h_hd_colli_0","h_hd_colli_1","k_df_colli_0","k_df_colli_1","s_vh_colli_0","s_vh_colli_1","s_uh_colli_0","s_uh_colli_1","n_sy_colli_0","n_sy_colli_1","k_tu_colli_1","k_tu_colli_0","k_df_colli_0","k_df_colli_1"};
        static const char* lines[]={"ez","nm","ag","df","vh","ir","sh","tu","as"};
        cd=course_direction;file=read(dir+"/"+mesh[cd]+".bin");
        const auto w=[&](int o){u32 v;std::memcpy(&v,&file[o],4);return v;};
        road={reinterpret_cast<const idas3::RoadVertex*>(&file[w(20)]),reinterpret_cast<const idas3::RoadTriangle*>(&file[w(28)]),reinterpret_cast<const idas3::RoadSection*>(&file[w(44)]),s32(w(24)),s32(w(40))};
        const auto l=read(dir+"/path_"+lines[cd/2]+(cd&1?"o":"i")+(line_number?"_1.bin":"_0.bin"));line.resize(l.size()/12);std::memcpy(line.data(),l.data(),line.size()*12);
        points=s32(m.r32(0x0c271618+8*u32(cd)+0));if(points<=0||points>int(line.size()))points=int(line.size());
        while(points>2&&line[points-1].x==0&&line[points-1].z==0)--points;
        int best=0,run=0;first=0;for(int i=0;i<points;++i){idas3::RoadProbe q{};q.position=line[i];q.position.y+=1;q.section=q.triangle=-1;const bool open=idas3::probe_road(road,q)&&s32(q.surface)<0x8000;run=open?run+1:0;if(run>best)best=run,first=i-run+1;}
        points=first+best;first+=2;
        for(size_t i=0;i<line.size();++i)at<idas3::Vec3>(kLine+12*u32(i))=line[i];
        bend.assign(line.size(),400.0f);for(int i=1;i+1<points;++i){const auto&a=line[i-1],&b=line[i],&c=line[i+1];float t=std::remainder(std::atan2(c.x-b.x,c.z-b.z)-std::atan2(b.x-a.x,b.z-a.z),6.2831853f);
            bend[i]=std::min(400.0f,3.6f*std::sqrt(11.0f*std::hypot(c.x-b.x,c.z-b.z)/(std::fabs(t)+1e-4f)));}
        pace=&at<s32>(0x0c2724a4+4000*u32(cd));
        std::memcpy(m.at(kFile,4),file.data(),file.size());for(u32 o:{20u,28u,44u})m.w32(kFile+o,kFile+m.r32(kFile+o));m.w32(kMeshPointer,kFile);
    }
    float heading(int p)const{return std::atan2(line[p].x-line[p+1].x,line[p].z-line[p+1].z);}
    void put_player(int point,float kmh){
        using namespace idas3;auto& c=car();auto& shown=at<CarSnapshot>(kPlayerShown);const float f=heading(point);
        c.position=shown.position=line[point];c.facing=c.facing_total=c.travel=c.travel_total=shown.facing=f;c.speed=c.previous_speed=kmh/3.6f;c.turn_rate=c.travel_turn_rate=0;c.course_point=point;for(auto& s:c.surface)s=16;
        at<Drivetrain>(0x0c900e84).gear=2;auto& w=at<ContactWork>(kContactWork);for(int k=0;k<4;++k)for(auto* p:{&w.road_probe[k],&w.wall_probe[k]}){p->section=p->triangle=-1;p->position=c.position;}
    }
    void start(int car_id,int opponent,int rival_car,int level,bool wet){
        using namespace idas3;id=car_id;
        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        m.w32(0x0c37c778,777);m.w32(0x0c900954,kPlayerShown);m.w32(0x0c901654,id);m.w32(0x0c9015cc,cd);m.w32(0x0c9015f0,20);m.w32(0x0c9015c4,1);m.w32(0x0c9015e8,128);
        m.w32(0x0c9015e0,opponent);m.w32(0x0caa9868,opponent);m.w32(0x0c9015f8,rival_car);m.w32(0x0c9015e4,0);m.w32(0x0c4004d8,0);m.w32(0x0c901728,kLine);for(int i=0;i<8;++i)m.w32(0x0c901604+4*i,level);
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c2f4bc8,0);m.w8(kSoundSwitch,0);
        auto& c=car();auto& shown=at<CarSnapshot>(kPlayerShown);
        c.layout=static_cast<DriveLayout>(m.r32(0x0c284ef4+4*u32(id)));c.accelerator_history=s32(m.r32(0x0c285098+4*u32(id)));c.raining=wet&&cd<16;c.snow_course=cd>15;
        shown.flags=0x8000u|u32(id);at<DrivingWork>(0x0caa9870).turn_in_interval_mask=0x3fff;put_player(first,20);
        auto& r=rival();auto& other=at<CarSnapshot>(kRivalShown);r.active=1;r.line_point=first+1;r.position=other.position=line[first+1];r.facing=other.facing=heading(first+1);r.travel=std::remainder(r.facing+3.14159265f,6.2831853f);other.flags=u32(rival_car);
        for(int k=0;k<4;++k){auto& p=at<RoadProbe>(0x0caa9764+64*k);p.section=p.triangle=-1;p.position=r.position;}
        at<CarSnapshot>(kShared)=shown;at<CarSnapshot>(kShared+168)=other;at<PlayerCar>(0x0c9009f0)=c;at<CarSnapshot>(0x0c8ff580)=shown;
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
        const float v=c.speed*3.6f;return {std::clamp(-e*3.0f,-1.f,1.f),v<want?1.0f:0.0f,v>want+6?std::min(1.0f,(v-want)/30):0.0f};
    }
    void press(const In& n){m.w16(0x0c92f0e0,u32(128+std::lround(n.wheel*80))<<8);m.w16(0x0c92f0e2,u32(n.gas*200)<<8);m.w16(0x0c92f0e4,u32(n.brake*200)<<8);m.w8(0x0c92ed40,0);}
    void original(){cpu.fr[4]=as_bits(gap);cpu.call(0x0c159920,kStack);}
    void readable(){
        using namespace idas3;m.wf(0x0c901650,gap);m.w32(0x0c9015d4,m.r32(0x0c4004d8));
        DrivingView driving(m);RivalView view(m);view.road=road;const HitLog log=logs(m);Sounds sounds(m);
        Contact contact{car(),at<CarSnapshot>(kPlayerShown),at<ContactWork>(kContactWork),at<ContactEvents>(kContactEvents),at<DriveReport>(kReport),log,at<CarShape>(0x0c2700f4+44*u32(id)),s32(m.r32(0x0c92de30)),road,sounds};
        Race race{driving.d,contact,view.d,&at<CarSnapshot>(kShared),at<CarSnapshot>(0x0c8ff580),at<PlayerCar>(0x0c9009f0),&at<CarShape>(0x0c2700f4),at<s32>(0x0c31fd44),at<u32>(0x0c37c778),at<s32>(0x0c900ebc),false,&at<float>(0x0caa9718)};
        update_race(race);driving.finish();
    }
    // From the rival to the nearest piece of his line, seen from above.
    // Is a wheel on the inner side of the bend in the gutter?
    bool inner_gutter(){
        const auto& r=rival();const int p=std::clamp(r.line_point,3,points-4);const auto &a=line[p-3],&b=line[p],&c=line[p+3];const float ux=b.x-a.x,uz=b.z-a.z,side=ux*(c.z-b.z)-uz*(c.x-b.x)>0?1.0f:-1.0f;
        for(int k=0;k<4;++k){const auto& q=at<idas3::RoadProbe>(0x0caa9764+64*k);if((ux*(q.position.z-r.position.z)-uz*(q.position.x-r.position.x))*side>0&&(q.surface&0x80f0)==0x20)return true;}
        return false;
    }
    double off_line(){const auto& r=rival();double best=1e9;for(int i=std::max(0,r.line_point-2);i<std::min(points-1,r.line_point+2);++i){const auto&a=line[i],&b=line[i+1];const double dx=b.x-a.x,dz=b.z-a.z,l=dx*dx+dz*dz+1e-9;
        const double t=std::clamp(((r.position.x-a.x)*dx+(r.position.z-a.z)*dz)/l,0.0,1.0);best=std::min(best,std::hypot(r.position.x-a.x-t*dx,r.position.z-a.z-t*dz));}return best;}
};
static const char* kNames[]={"Itsuki","Kenji","Shingo","Toru","Atsuo","Mako","Tokyo","Kenta","Keisuke","Iketani","Nakazato","Sudo","Ryosuke","Takumi","Seiji","Sudo 2","Kai","Miki","Daiki","Sakai","Tomo","Nobuhiko","Sakamoto","Wataru","Kyoko","Ryosuke 2","Evo V","Evo VI","Keisuke 2","Takumi 2","Bunta","Bunta Challenge"};
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static Rig t;if(!t.m.load_image(v[1]))return 2;
    t.regions={{0x0c900000,0x2800,"race state"},{0x0c8ff000,0x800,"shared snapshots"},{0x0caa9400,0xa00,"contact and driving work"},{kReport,0x44,"report"},{kLogs,kLogSize,"hit lists"},{0x0c31de40,0x40,"sound"},{0x0c31fd44,4,"crash sound"},{0x0c37c778,4,"random seed"}};
    t.scratch={kRoadScratch,{0x0c401b04,1248,"collision records"},{0x0ca9b360,392,"collision points"}};t.prepare();watch_sounds(t.cpu);build_course(t,0);
    const int cd=std::atoi(v[3]);const bool races=v[4][0]=='r';
    struct Entry{int opponent,car,level,wet,line;};std::vector<Entry> list;
    for(int r=0;r<31;++r){const u32 e=0x0c31d8a8+32*u32(r);if(int(t.m.r32(e+12)*2+t.m.r32(e+4))==cd)for(int wet=0;wet<(cd<16?2:1);++wet)list.push_back({r,int(t.m.r32(e+8)),0,wet,r==26});}
    // Bunta Challenge: the car changes at level 6 and 11. In the game it is always downhill, only Happogahara goes up; Akina is snowy from level 11. The rest is tried all the same.
    for(int level:{0,15})list.push_back({31,int(t.m.r32(0x0c31d8a8+32*(level>10?30:level>5?29:13)+8)),level,0,0});
    for(const Entry& e:list){
        t.course_files(v[2],cd,e.line);t.rng.seed(u32(e.opponent*100+e.wet*10+e.level));
        if(!races){                                             // the player is kept level, so nobody waits and nobody catches up
            t.start(0,e.opponent,e.car,e.level,e.wet);int i=0,closed=0,lost=0,gutter=0,in_corner[6]={},corners=0;double off=0,top=0;using namespace idas3;
            for(;i<40000&&!t.rival().reached_end&&t.rival().line_point<t.points-3;++i){t.car().course_point=t.rival().line_point;t.car().raining=e.wet;RivalView view(t.m);view.road=t.road;update_rival(view.d);lost+=t.m.r32(0x0caa9864)!=1;if(t.inner_gutter()){++gutter;constexpr int from[]={30,110,260,330,495,720},to[]={40,120,285,340,535,735};for(int k=0;k<6;++k)in_corner[k]+=t.rival().line_point>=from[k]&&t.rival().line_point<=to[k];}for(int k=0;k<4;++k)closed+=t.at<RoadProbe>(0x0caa9764+64*k).surface>=0x8000;off=std::max(off,t.off_line());top=std::max<double>(top,t.rival().speed);}
            if(cd==6)for(int n:in_corner)corners+=n>0;
            std::printf("course %2d  %-15s %s level %2d: %.2f s for points %d to %d, top %.0f km/h, up to %.1f m beside his line, inner wheels in the gutter %d updates, in %d of the six corners set for Takumi, wheels on closed road %d, no road %d\n",cd,kNames[e.opponent],e.wet?"wet":"dry",e.level,i/60.0,t.first+1,t.points-3,top,off,gutter,corners,closed,lost);continue;
        }
        t.start(t.integer(0,34),e.opponent,e.car,e.level,e.wet);t.m.w32(0x0c9015d0,t.integer(0,7));t.m.w32(0x0c901644,t.integer(0,15));
        int point=t.first,was=point,i=0,after=0,back=0;float push=1,aside=1.5f;long touch=0,wait=0,chase=0,lost=0,closed=0,lifted=0;double off=0;bool same=true,crossed=false;
        try{
            for(;i<40000&&after<240;++i){
                point=t.near(point);if(i%600==0){push=t.pick({0.6f,0.9f,1.05f,1.2f,1.4f});aside=t.real(-1.5f,1.5f);}
                // Every 20 seconds the player is put near the rival again, or he would soon be far behind and the rival would only wait.
                if(!crossed&&i%1200==1199){point=std::clamp(t.rival().line_point+t.integer(-12,9),t.first,t.points-13);t.put_player(point,t.rival().speed);was=-9;}
                if(i%300==299){if(std::abs(point-was)<2&&point<t.points-12){point=std::min(t.points-13,point+2);t.put_player(point,40);++back;}was=point;}
                t.press(t.driver(std::min(point,t.points-12),push,aside));t.m.w32(0x0c92de30,u32(i)%1000);place_logs(t.m,0,0);t.gap=float(point-t.rival().line_point)*10;
                if(t.rival().reached_end||t.rival().line_point>=t.points-3)crossed=true;
                if(crossed&&++after>120)t.at<idas3::CarSnapshot>(kPlayerShown).flags|=0x2000;            // the race is over: the pedals are taken away
                const float height=t.rival().position.y;
                if(!t.compare("race update",u64(i),[&]{t.original();return 0;},[&]{t.readable();return 0;})||!same_sounds("race update",u64(i))){same=false;break;}
                const auto& r=t.rival();touch+=t.car().touching_car;wait+=r.pace==idas3::Pace::Wait;chase+=r.pace==idas3::Pace::CatchUp;lost+=t.m.r32(0x0caa9864)!=1;lifted+=std::fabs(r.position.y-height)>1;
                for(int k=0;k<4;++k)closed+=t.at<idas3::RoadProbe>(0x0caa9764+64*k).surface>=0x8000;if(!crossed)off=std::max(off,t.off_line());
            }
        }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());same=false;}
        std::printf("course %2d  %-15s %s level %2d: %s in %d updates | touching %ld, waits %ld, catches up %ld, no road under him %ld, wheels on closed road %ld, height put right %ld, up to %.1f m beside his line, end %d, player put back %d\n",
            cd,kNames[e.opponent],e.wet?"wet":"dry",e.level,same?"THE SAME":"DIFFERENT",i,touch,wait,chase,lost,closed,lifted,off,t.rival().reached_end,back);
    }
}
