// The start of a race on the real roads of the disc: Sega's code against the readable code, bit for bit, from the grid to twenty seconds after GO. Both cars are put
// down by 0C159720 / start_driving(); then 0C159920 / update_race() runs through the 60 updates of settling, the standby, the countdown and the race. Started by start_drive.py.
//   <image> <folder with the road files> <course direction> s | e | r      s: both codes.   e: what the early pace of a rival is worth.   r: how to use the accelerator before GO
#include "driving_view.h"
#include "game_state.h"
#include "rival_view.h"
#include "../driving/start.h"
#include "../loading/race.h"
#include "../race/race.h"
#include <fstream>
using namespace verify;
struct In{float wheel,gas,brake;};
constexpr u32 kRival=0x0c901c6c+716,kRivalShown=0x0c90172c+168,kShared=0x0c8ff388,kFile=0x0d900000,kLine=0x0d800000,kSetup=0x0c31c99c,kPlaces=0x0d010000,kOperator=0x0c4004d8;
// 0C061B00, 0C05B760, 0C05AE20: 60 updates to settle, 241 of standby (the accelerator is dead until its 20th), then one in which the countdown puts up the signal, then 3, 2, 1 at 60 updates each. In the 180th of these comes GO: the 482nd update (phases_on_roads.cpp).
constexpr int kSettling=60,kPedalLives=kSettling+20,kGo=kSettling+241+1+180-1;
struct Rig:Harness{
    bool all_courses=false;                                     // a leg of the all-course attack
    int linked=-1,cabinet=0;                                    // a race of two cabinets: 1 = this one is the host, 0 = the guest; its number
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
    // Both codes put the cars on the grid. False if they differ.
    bool grid(int car_id,int opponent,int rival_car,int level,bool wet,bool alone,bool both){
        using namespace idas3;id=car_id;
        const auto word=[&](u32 a){return &overlay<s32>(m,a);};const auto real=[&](u32 a){return &overlay<float>(m,a);};
        const idas3::RaceFacts facts{word(0x0c9015cc),word(0x0c9015fc),word(0x0c9015c0),word(0x0c9015e0),word(0x0caa9868),word(0x0c901654),word(0x0c9015f8),word(0x0c901644),word(0x0c9015d0),word(0x0c9015f0),word(0x0c901600),word(0x0c9015c4),
            word(0x0c9015e4),word(0x0c9015d4),word(0x0c9015f4),word(0x0c9015ec),word(0x0c9015dc),word(0x0c901648),word(0x0c901604),word(0x0c901640),word(0x0c9015d8)};
        idas3::DrivingKnobs knobs{};const u32 used[]={0x0c900e40,0x0c8ff380,0x0c900ec0,0x0c900e54,0x0c90094c,0x0c900e4c,0x0c900e30,0x0c900ef8,0x0c900eb0},unused[]={0x0c90088c,0x0c900e7c,0x0c900950,0x0c90089c,0x0c90096c,0x0c900e3c,0x0c900ecc,0x0c900898,0x0c900e70,0x0c9008a0,0x0c900e38,0x0c900e78};
        for(int i=0;i<9;++i)knobs.used[i]=real(used[i]);for(int i=0;i<12;++i)knobs.unused[i]=real(unused[i]);knobs.unknown_c900efc=word(0x0c900efc);
        const idas3::StartTables tables{word(0x0c284ef4),word(0x0c285098),word(0x0c283e08),word(0x0c31fe9c),&overlay<idas3::RaceReport>(m,0x0c270b08)};
        idas3::WholeRace w{facts,knobs,tables,overlay<idas3::PlayerCar>(m,0x0c900f00),overlay<idas3::CarSnapshot>(m,0x0c9008a4),overlay<idas3::Drivetrain>(m,0x0c900e84),overlay<idas3::DrivingWork>(m,0x0caa9870),overlay<idas3::ContactWork>(m,0x0caa94b4),
            overlay<idas3::RaceReport>(m,0x0c91fb0c),&overlay<idas3::RivalCar>(m,0x0c901c6c),&overlay<idas3::CarSnapshot>(m,0x0c90172c),&overlay<idas3::RoadProbe>(m,0x0caa9764),&overlay<idas3::CarSnapshot>(m,0x0c8ff388),overlay<idas3::PlayerCar>(m,0x0c9009f0),
            at<s32>(0x0c900ebc),at<s32>(0x0caa986c),at<s32>(0x0c901728),at<s32>(0x0c31fd44),at<s32>(0x0c8ff37c)};

        for(const Region& r:regions)std::memset(m.at(r.address,4),0,r.size);
        for(u32 a=0;a<0x1cc4;a+=4)m.w32(0x0c900000+a,u32(rng())&0x3fffffff);        // what the race before left behind
        m.w32(0x0c37c778,777);m.w32(0x0c900954,kPlayerShown);m.w32(0x0c9015e8,128);m.w32(0x0c9015c8,0);m.w32(0x0c90164c,0);at<CarSnapshot>(kPlayerShown).flags=0;at<CarSnapshot>(kRivalShown).flags=0;
        std::memset(m.at(kSetup,4),0,sizeof(PlayerData));auto& setup=at<RaceSetup>(kSetup);auto& player=at<PlayerData>(kSetup);
        setup={opponent==kBuntaChallenge?2:0,cd/2,1,cd&1,car_id,rival_car,std::min(opponent,30),cd/2*2+1,wet&&cd<16};player.manual=0;player.round=integer(0,7);player.parts.fitted[8]=20;for(auto& v:player.rivals)v=u8(integer(0,255));for(auto& v:player.bunta_level)v=level;
        if(alone){player.parts.fitted[8]=0;setup.game_mode=1;}if(all_courses)setup.course=9;if(linked>=0)setup.game_mode=3;
        RaceProgress race{};race.mode=linked>=0?1:all_courses?3:alone?2:0;race.course_number=cd/2;race.direction=cd&1;
        const GridTables tables_of_grid{reinterpret_cast<const Vec3(*)[2][2]>(m.at(0x0c29ea34,4)),reinterpret_cast<const Vec3(*)[2][2]>(m.at(0x0c29ebe4,4))};
        const Grid g=linked<0?place_on_grid(tables_of_grid,race,true,0,1):place_on_grid(tables_of_grid,race,linked,linked?cabinet:1-cabinet,linked?1-cabinet:cabinet);
        RaceStart s{};s.course_direction=cd;s.rival=linked>=0?kOtherCabinet:alone?-1:rival_car;s.line=s.line_of_evo5=s32(kLine);s.own={g.own,{0,g.facing,0}};s.rival_place={g.other,{0,g.facing,0}};
        const auto put=[&](u32 p,const Vec3& v){m.wf(p,v.x);m.wf(p+4,v.y);m.wf(p+8,v.z);};put(kPlaces,s.own.position);put(kPlaces+16,s.own.rotation);put(kPlaces+32,s.rival_place.position);put(kPlaces+48,s.rival_place.rotation);
        m.w32(kOperator,0);m.w32(kOperator+4,5);
        cpu.stubs.push_back({0x0c15a380,0});cpu.stubs.push_back({0x0c1f9e60,1234});       // asks the steering wheel; a random number nobody reads
        const auto mine=[&]{start_driving(w,s,player,5,0,1234);return 0u;};bool same=true;
        if(both)same=compare("grid",0,[&]{auto& r=cpu.r;r[4]=u32(cd);r[5]=0;r[6]=r[7]=kLine;const u32 stack[]={0,kPlaces,kPlaces+16,u32(s.rival),kPlaces+32,kPlaces+48};for(u32 k=0;k<6;++k)m.w32(kStack-64+4*k,stack[k]);cpu.call(0x0c159720,kStack-64);return 0u;},mine);
        else mine();
        cpu.stubs.pop_back();cpu.stubs.pop_back();
        if(alone||linked>=0)m.w32(0x0c901728,kLine);                      // the original leaves the line of the last race here. Only a rival asks where on it the player is
        m.w8(kSoundSwitch,0);m.w32(0x0c2f4bc8,1);
        return same;
    }
    // What the phases do before the cars are moved.
    void phase(int update,bool alone){
        if(update==kPedalLives)m.w8(0x0c2f4bc8,0);
        if(update==kGo){at<idas3::CarSnapshot>(kPlayerShown).flags|=idas3::kRaceStarted;if(!alone)at<idas3::CarSnapshot>(kRivalShown).flags|=idas3::kRaceStarted;}
    }
    static double along(const idas3::Vec3& p,const idas3::Vec3& from){return std::hypot(p.x-from.x,p.z-from.z);}
};
static const char* kNames[]={"Itsuki","Kenji","Shingo","Toru","Atsuo","Mako","Tokyo","Kenta","Keisuke","Iketani","Nakazato","Sudo","Ryosuke","Takumi","Seiji","Sudo 2","Kai","Miki","Daiki","Sakai","Tomo","Nobuhiko","Sakamoto","Wataru","Kyoko","Ryosuke 2","Evo V","Evo VI","Keisuke 2","Takumi 2","Bunta","Bunta Challenge"};
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();static Rig t;if(!t.m.load_image(v[1]))return 2;
    t.regions={{0x0c900000,0x3324,"race state and rivals"},{0x0c8ff000,0x800,"shared snapshots"},{0x0caa9400,0xa00,"contact and driving work"},{kReport,512,"report"},{kLogs,kLogSize,"hit lists"},{0x0c31de40,0x40,"sound"},{0x0c31fd44,4,"crash sound"},{0x0c37c778,4,"random seed"}};
    t.scratch={kRoadScratch,{0x0c401b04,1248,"collision records"},{0x0ca9b360,392,"collision points"}};t.prepare();watch_sounds(t.cpu);build_course(t,0);
    const int cd=std::atoi(v[3]);const char mode=v[4][0];
    struct Entry{int opponent,car,level,wet,line;};std::vector<Entry> list;
    for(int r=0;r<31;++r){const u32 e=0x0c31d8a8+32*u32(r);if(int(t.m.r32(e+12)*2+t.m.r32(e+4))==cd)for(int wet=0;wet<(cd<16?2:1);++wet)list.push_back({r,int(t.m.r32(e+8)),0,wet,r==26});}
    // Bunta Challenge: the car changes at level 6 and 11. In the game it is always downhill, only Happogahara goes up; Akina is snowy from level 11. The rest is tried all the same.
    for(int level:{0,15})list.push_back({31,int(t.m.r32(0x0c31d8a8+32*(level>10?30:level>5?29:13)+8)),level,0,0});
    const auto surfaces=[&](u32 probes){int bad=0;for(int k=0;k<4;++k)bad+=(t.at<idas3::RoadProbe>(probes+64*k).surface&0x80f0)!=0x10;return bad;};
    if(mode=='r'){                                              // alone on the first course: a straight road
        // Full accelerator from so many updates before GO; -1: half, -2: a third, held since the countdown began, full at GO.
        for(int kind=0;kind<4;++kind)for(int id=0;id<35;++id){
            float way0=0,least=1e9f,most=0,low=1e9f,high=0;
            for(int before:{0,5,10,15,20,25,30,40,50,60,90,120,-1,-2}){
                t.course_files(v[2],cd,0);t.rng.seed(5);t.grid(id,0,0,0,false,true,false);t.m.w32(0x0c9015c4,kind<2);t.m.w32(0x0c9015f0,kind&1?20:0);idas3::Vec3 grid{};
                for(int i=0;i<=kGo+300;++i){
                    t.phase(i,true);const float gas=before<0?(i>=kGo?1.27f:i>kSettling+241?(before==-1?0.55f:0.38f):0):i>=kGo-before?1.27f:0;t.press({0,gas,0});t.m.w32(0x0c92de30,0);place_logs(t.m,0,0);t.gap=0;if(i==kGo)grid=t.car().position;
                    const auto& engine=t.at<idas3::Drivetrain>(0x0c900e84);
                    t.readable();if(i==kGo-1){low=std::min(low,engine.tachometer_rpm);high=std::max(high,engine.tachometer_rpm);}
                }
                const float way=float(t.along(t.car().position,grid));if(!before)way0=way;least=std::min(least,way);most=std::max(most,way);
            }
            std::printf("car %2d, %s, engine level %2d: revs at GO %.0f to %.0f, way in 5 seconds %.3f m, with other revs %+.3f to %+.3f m\n",id,kind<2?"automatic":"manual, left in first gear",kind&1?20:0,low,high,way0,least-way0,most-way0);
        }
        return 0;
    }
    for(const Entry& e:list){
        t.course_files(v[2],cd,e.line);t.rng.seed(u32(e.opponent*100+e.wet*10+e.level));
        if(mode=='e'){
            const u32 cell=0x0c271cac+12*u32(e.opponent)+4;const float early=t.m.rf(cell);if(early==1)continue;
            double way[3]{};int over=0;
            for(int kind=0;kind<3;++kind){                      // as it is; without; for 13 seconds of racing
                t.rng.seed(3);t.grid(0,e.opponent,e.car,e.level,e.wet,false,false);t.m.wf(cell,kind==1?1.0f:early);double metres=0;auto was=t.rival().position;
                for(int i=0;i<kGo+1200;++i){
                    t.phase(i,false);t.press({0,0,0});t.car().course_point=t.rival().line_point;if(kind==2&&i==kGo-1)t.m.w32(0x0caa986c,0);
                    RivalView view(t.m);view.road=t.road;idas3::update_rival(view.d);metres+=t.along(t.rival().position,was);was=t.rival().position;if(kind==0&&t.m.r32(0x0caa986c)==779)over=i;
                }
                way[kind]=metres;t.m.wf(cell,early);
            }
            std::printf("course %2d  %-10s %s early pace %.2f: over %.2f s after GO; after 20 s %+.1f m against none; 13 s of racing would give %+.1f m\n",cd,kNames[e.opponent],e.wet?"wet":"dry",early,(over-kGo+1)/60.0,way[0]-way[1],way[2]-way[1]);continue;
        }
        const int id=t.integer(0,34);bool same=t.grid(id,e.opponent,e.car,e.level,e.wet,false,true);
        const auto own_grid=t.car().position,rival_grid=t.rival().position;double drift=0,rival_drift=0,off=0;int point=0,i=0,moved=-1,rival_moved=-1,bad=0,lost=0;long touch=0;int began=0;float sink=0,rival_sink=0,gas=0,brake=0,push=1.1f;
        try{for(;same&&i<kGo+1200;++i){
            t.phase(i,false);if(i%30==0){gas=t.pick({0.0f,0.4f,0.7f,1.27f});brake=t.chance(20)?1.0f:0.0f;}
            point=t.near(point);In n=i<kGo?In{t.real(-1,1),gas,brake}:t.driver(std::max(point,1),push,1.5f);t.press(n);t.m.w8(0x0c92ed40,0);
            t.m.w32(0x0c92de30,0);place_logs(t.m,0,0);t.gap=0;
            if(!t.compare("start",u64(i),[&]{t.original();return 0;},[&]{t.readable();return 0;})||!same_sounds("start",u64(i))){same=false;break;}
            const auto &c=t.car();const auto& r=t.rival();
            if(i==kSettling-1){sink=c.position.y-own_grid.y;rival_sink=r.position.y-rival_grid.y;}
            if(i<kGo){drift=std::max(drift,t.along(c.position,own_grid));rival_drift=std::max(rival_drift,t.along(r.position,rival_grid));}
            if(i==kGo-1){for(auto s:c.surface)bad+=(s&0x80f0)!=0x10;bad+=10*surfaces(0x0caa9764);began=r.line_point;off=t.along(r.position,t.line[began]);}
            if(moved<0&&t.along(c.position,own_grid)>drift+0.01&&i>=kGo)moved=i-kGo;if(rival_moved<0&&t.along(r.position,rival_grid)>rival_drift+0.01&&i>=kGo)rival_moved=i-kGo;
            touch+=c.touching_car;lost+=t.m.r32(0x0caa9864)!=1;
        }}catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());same=false;}
        std::printf("course %2d  %-15s %s level %2d car %2d: %s in %d updates | sinks %.3f / %.3f m, creeps before GO %.3f / %.3f m, moves %d / %d updates after GO, wheels not on plain road %d, rival begins at point %d, %.1f m from his line, no road %d, touching %ld\n",
            cd,kNames[e.opponent],e.wet?"wet":"dry",e.level,id,same?"THE SAME":"DIFFERENT",i,sink,rival_sink,drift,rival_drift,moved,rival_moved,bad,began,off,lost,touch);
    }
    return 0;
}
