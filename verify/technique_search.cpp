// Looks for the fastest way through a made-up corner by trying input sequences on the verified driving code and keeping
// what works. Flat road, no walls to lean on, no luck. The road is a straight, an arc and another straight; leaving it ends the run.
//   technique_search <image> <rule> [car] [course_direction] [entry_kmh] [radius] [degrees] [seconds] [seed] [half_width]
// rule: all | straight (brakes only work with the wheel straight) | grip (never more than 25 degrees of slide) | noshift (no shift lever) | nobrake | noeraser (at most one downshift press) | nolift | both (up+down together allowed)
#include "driving_view.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <random>
#include <string>
using namespace verify;
namespace {
// A candidate is a line to follow plus what the feet and the shift hand do at each place on the road. The steering follows the
// line by itself, so the search can spend its time on technique instead of on staying on the road.
constexpr int kLine=14,kZones=40,kShifts=8,kUpdates=700;
struct Shift{float at;int what;};                                      // 1 down, 2 up, 3 both; `at` in metres
struct Genome{float line[kLine];float ahead,gain,damping,nose,spin;float gas[kZones],brake[kZones],cap[kZones];Shift shift[kShifts];};
struct Run{float score,time,exit_kmh,slowest,slip;int downs,ups,brake_updates,lift_updates;};
struct Search{
    Memory m;DrivingView* view=nullptr;std::string rule;int car=0,row=6;float entry=120,radius=25,degrees=90,half_width=4,before=80,after=100;std::mt19937 rng;
    idas3::PlayerCar start_car;idas3::Drivetrain start_engine;idas3::DrivingWork start_work;
    float real(float a,float b){return std::uniform_real_distribution<float>(a,b)(rng);}int integer(int a,int b){return std::uniform_int_distribution<int>(a,b)(rng);}bool chance(int p){return integer(1,100)<=p;}
    void input(float wheel,float gas,float brake,int shift){
        auto& s=view->settings;s.raw_steering=u16(int(128-wheel*80)<<8);s.raw_accelerator=u16(int(std::ceil(gas*107)+32)<<8);s.raw_brake=u16(int(std::ceil(brake*107)+32)<<8);
        s.pressed=std::uint8_t(shift==3?0x30:shift==1?0x10:shift==2?0x20:0);
    }
    void step(){
        auto& c=view->d.car;const idas3::Vec3 was=c.position;idas3::update_driving(view->d);
        for(auto& p:c.contact_movement){p={was.x-c.position.x,0,was.z-c.position.z};if(p.x==0&&p.z==0)p=c.contact_facing[0];}
    }
    void prepare(){
        m.w32(0x0c901654,u32(car));m.w32(0x0c9015cc,u32(row));m.w32(0x0c9015e8,128);m.w32(0x0c2f4bc8,0);m.w32(0x0c900954,0x0c9008a4);m.w32(0x0c9008a4+80,0x8000);m.w32(0x0c900ebc,1);
        for(u32 a:{0x0c900e40u,0x0c8ff380u,0x0c900ec0u,0x0c900e54u,0x0c90094cu,0x0c900e4cu,0x0c900e30u,0x0c900ef8u,0x0c900eb0u})m.wf(a,1.0f);
        m.w32(0x0c901728,0x0d800000);for(int i=0;i<1000;++i){m.wf(0x0d800000+12*u32(i),float(1000*i));}
        auto& c=overlay<idas3::PlayerCar>(m,0x0c900f00);auto& e=overlay<idas3::Drivetrain>(m,0x0c900e84);auto& w=overlay<idas3::DrivingWork>(m,0x0caa9870);
        c.layout=idas3::DriveLayout(m.r32(0x0c284ef4+4*u32(car)));c.accelerator_history=s32(m.r32(0x0c285098+4*u32(car)));c.speed=entry/3.6f;for(auto& s:c.surface)s=16;
        w.turn_in_interval_mask=0xffff;for(float& v:w.accelerator_history)v=1;c.accelerator_average=1;view=new DrivingView(m);
        // Pick the gear that pulls hardest at this speed.
        int best_gear=1;float best=-1e9f;const int gears=view->tables.engines[car].gears;
        for(int g=1;g<=gears;++g){const auto keep=c;const auto ke=e;const auto kw=w;e.gear=w.last_gear=g;input(0,1,0,0);for(int i=0;i<10;++i)step();if(c.speed>best){best=c.speed;best_gear=g;}c=keep;e=ke;w=kw;}
        e.gear=w.last_gear=best_gear;input(0,1,0,0);for(int i=0;i<30;++i){step();c.speed=entry/3.6f;}c.position={0,0,0};start_car=c;start_engine=e;start_work=w;
    }
    // Distance along the road and offset from its middle. Travel 0 is -z; a positive wheel turns towards `side`.
    float side=1;
    void project(const idas3::Vec3& p,float& along,float& off)const{
        const float y=-p.z,x=p.x*side,arc=degrees*0.0174533f;
        if(y<before&&x<radius){along=y;off=x;return;}            // the exit of a hairpin also comes back below here
        const float dx=x-radius,dy=y-before,a=std::atan2(dy,-dx);
        if(a>=0&&a<=arc){along=before+a*radius;off=radius-std::sqrt(dx*dx+dy*dy);return;}
        const float ex=radius-radius*std::cos(arc),ey=before+radius*std::sin(arc),tx=std::sin(arc),ty=std::cos(arc),rx=x-ex,ry=y-ey,s=rx*tx+ry*ty;
        along=before+arc*radius+s;off=rx*ty-ry*tx;
    }
    float total()const{return before+degrees*0.0174533f*radius+after;}
    // The other way round: a place on the road to a point in the world.
    idas3::Vec3 place(float along,float off)const{
        const float arc=degrees*0.0174533f;float x,y;
        if(along<before){x=off;y=along;}
        else if(along<before+arc*radius){const float a=(along-before)/radius;x=radius-(radius-off)*std::cos(a);y=before+(radius-off)*std::sin(a);}
        else{const float s=along-before-arc*radius,tx=std::sin(arc),ty=std::cos(arc);x=radius-radius*std::cos(arc)+tx*s+ty*off;y=before+radius*std::sin(arc)+ty*s-tx*off;}
        return {x*side,0,-y};
    }
    float line_at(const Genome& g,float along)const{const float p=std::max(0.0f,std::min(float(kLine-1)-0.001f,along/total()*float(kLine-1)));const int k=int(p);return g.line[k]+(g.line[k+1]-g.line[k])*(p-float(k));}
    Run run(const Genome& g,bool print=false){
        auto& c=view->d.car;c=start_car;view->d.engine=start_engine;view->d.work=start_work;Run r{};r.slowest=999;float wheel=0,along=0,last_along=0,off=0;bool used[kShifts]{};int wait=0;
        for(int i=0;i<kUpdates;++i){
            const float ahead=along+g.ahead;const idas3::Vec3 aim=place(ahead,line_at(g,ahead));
            const float wanted=std::atan2(-(aim.x-c.position.x),-(aim.z-c.position.z)),error=std::remainder(wanted-c.travel,6.2831853f),nose=std::remainder(c.facing-c.travel,6.2831853f);
            const float target=std::max(-1.0f,std::min(1.0f,(error*g.gain-c.travel_turn_rate*g.damping-nose*g.nose-c.turn_rate*g.spin)*turn_sign));wheel+=std::max(-0.07f,std::min(0.07f,target-wheel));     // quick but human
            const int zone=std::max(0,std::min(kZones-1,int(along/total()*kZones)));int shift=0;if(wait>0)--wait;
            for(int k=0;k<kShifts&&!shift&&!wait;++k)if(g.shift[k].what&&!used[k]&&along>=g.shift[k].at){used[k]=true;shift=g.shift[k].what;wait=4;}        // a hand needs a moment between shifts
            // Above the zone's speed cap the driver just brakes. Raising the caps is how the search learns to go faster.
            const bool over=c.speed*3.6f>g.cap[zone];const float gas=over?0:g.gas[zone],wanted_brake=over&&rule!="nobrake"?1:g.brake[zone],brake=rule=="straight"&&std::fabs(wheel)>0.15f?0:wanted_brake;
            input(wheel,gas,brake,shift);step();if(shift&1)++r.downs;if(shift&2)++r.ups;r.brake_updates+=brake>0.05f;r.lift_updates+=gas<0.5f;
            project(c.position,along,off);r.slowest=std::min(r.slowest,c.speed*3.6f);r.slip=std::max(r.slip,c.slip*90);
            if(print&&(i%12==0||shift))std::printf("  %4.2fs %6.1f m  off %+5.1f  %6.1f km/h  wheel %+5.2f gas %.1f brake %.1f gear %d slip %4.1f stored %+5.1f active %+5.1f%s\n",i/60.0,along,off,c.speed*3.6f,wheel*turn_sign*side,gas,brake,view->d.engine.gear,c.slip*90,c.pending_turn_in,c.extra_turn_in,shift==1?"  DOWN":shift==2?"  UP":shift==3?"  DOWN+UP":"");
            if(std::fabs(off)>half_width||along<last_along-3||(rule=="grip"&&c.slip*90>25)){r.score=along-1000;return r;}
            if(along>=total()){r.time=(float(i+1)-(along-total())/std::max(along-last_along,0.01f))/60;r.exit_kmh=c.speed*3.6f;r.score=1000-r.time*10;return r;}
            last_along=along;
        }
        r.score=along-1000;return r;
    }
    float turn_sign=1;
    Genome random_genome(){
        Genome g{};const float edge=half_width*0.9f;for(float& v:g.line)v=real(-edge,edge)*0.3f;g.ahead=real(5,14);g.gain=real(1.5f,8);g.damping=real(0,12);g.nose=real(0,1);g.spin=real(0,4);
        const float from=before-real(10,50),to=before+degrees*0.0174533f*radius+10,cap=real(30,75);
        for(int k=0;k<kZones;++k){const float at=float(k)*total()/kZones;g.gas[k]=1;g.brake[k]=0;g.cap[k]=at>from&&at<to?cap:999;}
        for(Shift& s:g.shift)s={real(0,total()),chance(50)?0:integer(1,2)};return g;
    }
    void obey(Genome& g){
        int downs=0;if(rule=="nobrake")for(float& b:g.brake)b=0;if(rule=="nolift")for(float& v:g.gas)v=1;
        for(Shift& s:g.shift){if(rule=="noshift")s.what=0;if(rule!="both"&&s.what==3)s.what=1;if(rule=="noeraser"&&s.what==1&&++downs>1)s.what=0;}
    }
    Genome mutate(const Genome& from){
        Genome g=from;const int edits=integer(1,3);const float edge=half_width*0.95f;
        for(int e=0;e<edits;++e){
            const int z=integer(0,kZones-1),n=std::min(kZones,z+integer(1,chance(60)?2:10));
            switch(integer(0,10)){
            case 9:case 10:{const float d=chance(75)?real(0,20):real(-15,0);const bool off=chance(12);for(int k=z;k<n;++k)g.cap[k]=off?999:std::min(999.0f,g.cap[k]+d);break;}
            case 0:case 1:{float& v=g.line[integer(0,kLine-1)];v=std::max(-edge,std::min(edge,v+real(-1.2f,1.2f)));break;}
            case 2:g.ahead=std::max(2.0f,g.ahead+real(-2,2));break;
            case 3:if(chance(50))g.gain=std::max(0.2f,g.gain*real(0.8f,1.25f));else if(chance(50))g.damping=std::max(0.0f,g.damping+real(-8,8));else if(chance(50))g.nose+=real(-0.3f,0.3f);else g.spin+=real(-4,4);break;
            case 4:{const float v=chance(65)?1:chance(60)?0:real(0,1);for(int k=z;k<n;++k)g.gas[k]=v;break;}
            case 5:{const float v=chance(55)?0:chance(60)?1:real(0,1);for(int k=z;k<n;++k)g.brake[k]=v;break;}
            case 6:g.shift[integer(0,kShifts-1)]={real(0,total()),integer(0,rule=="both"?3:2)};break;
            default:{Shift& s=g.shift[integer(0,kShifts-1)];s.at+=real(-6,6);if(chance(15))s.what=0;break;}
            }
        }
        obey(g);return g;
    }
};
}
int main(int argc,char** argv){
    if(argc<3){std::puts("usage: technique_search <image> <rule> [car] [course_direction] [entry_kmh] [radius] [degrees] [seconds] [seed] [half_width]");return 2;}
    use_sh4_float_mode();static Search s;if(!s.m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const auto arg=[&](int i,float v){return argc>i?float(std::atof(argv[i])):v;};
    s.rule=argv[2];s.car=int(arg(3,0));s.row=int(arg(4,6));s.entry=arg(5,130);s.radius=arg(6,20);s.degrees=arg(7,120);const float seconds=arg(8,20);s.rng.seed(u32(arg(9,1)));s.half_width=arg(10,4);s.prepare();
    {auto& c=s.view->d.car;c=s.start_car;for(int i=0;i<30;++i){s.input(0.4f,1,0,0);s.step();}s.side=c.position.x>0?1.0f:-1.0f;s.turn_sign=c.travel>s.start_car.travel?1.0f:-1.0f;}
    using Clock=std::chrono::steady_clock;const auto start=Clock::now();const auto elapsed=[&]{return std::chrono::duration<double>(Clock::now()-start).count();};
    Genome best{};Run best_run{};best_run.score=-1e9f;u64 tries=0;const int restarts=4;
    for(int k=0;k<restarts;++k){
        std::vector<std::pair<float,Genome>> pool;std::vector<std::pair<float,Genome>> first;for(int i=0;i<1500;++i){Genome g=s.random_genome();s.obey(g);first.push_back({s.run(g).score,g});++tries;}
        std::sort(first.begin(),first.end(),[](const auto& a,const auto& b){return a.first>b.first;});pool.assign(first.begin(),first.begin()+60);
        if(std::getenv("SEEDS")){int done=0;for(const auto& p:first)done+=p.first>0;std::printf("%d of 1500 random drivers got round, best score %.1f\n",done,first[0].first);}
        while(elapsed()<seconds*(k+1)/(restarts+1)){for(auto& p:pool){const Genome g=s.mutate(s.chance(85)?p.second:pool[std::size_t(s.integer(0,int(pool.size())-1))].second);const float f=s.run(g).score;++tries;if(f>=p.first)p={f,g};}}
        for(auto& p:pool)if(p.first>best_run.score){best=p.second;best_run=s.run(best);}
    }
    while(elapsed()<seconds){const Genome g=s.mutate(best);const Run r=s.run(g);++tries;if(r.score>=best_run.score){best=g;best_run=r;}}
    std::printf("%-9s car %2d r%.0f %3.0f° from %.0f: %s %.3f s, exit %.1f km/h, slowest %.1f, slip %.0f°, %d downshifts, %d upshifts, brake %.2f s, lift %.2f s (%llu tries)\n",s.rule.c_str(),s.car,s.radius,s.degrees,s.entry,best_run.time>0?"":"NOT FINISHED",
        best_run.time,best_run.exit_kmh,best_run.slowest,best_run.slip,best_run.downs,best_run.ups,best_run.brake_updates/60.0,best_run.lift_updates/60.0,(unsigned long long)tries);
    if(std::getenv("SHOW"))s.run(best,true);
}
