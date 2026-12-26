// needs: race/collision.cpp
// Compares the original two-car contact (run through 0C157880) with cars_touch(). Includes the awkward cases: cars exactly
// lined up, exactly on top of each other, or just touching.
//   collision_test <idas3_main_0C020000.bin> [cases] [seed]
#include "compare.h"
#include "../driving/car_snapshot.h"
#include "../race/collision.h"
using namespace verify;
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: collision_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness h;Memory& m=h.m;
    if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):200000;h.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    constexpr u32 kShared=0x0c8ff388,kRecord=0x0c401b04,kShapes=0x0c2700f4;h.prepare();
    const auto start=std::chrono::steady_clock::now();u64 touching=0;
    try{
        for(u64 i=0;i<cases;++i){
            auto* car=&overlay<idas3::CarSnapshot>(m,kShared);const float pi=3.14159f;
            for(int k=0;k<2;++k){
                car[k].flags=u32(h.integer(0,34));car[k].pitch=h.real(-0.3f,0.3f);car[k].roll=h.real(-0.1f,0.1f);car[k].facing=h.real(-pi,pi);
                car[k].position={h.real(-100,100),h.real(-20,20),h.real(-100,100)};
            }
            const float a=h.real(-pi,pi),d=h.real(0,6);
            car[1].position={car[0].position.x+d*std::sin(a),car[0].position.y+h.real(-1.5f,1.5f)*float(h.chance(50)),car[0].position.z+d*std::cos(a)};
            if(h.chance(35)){                                   // exactly parallel and level
                for(int k=0;k<2;++k){car[k].pitch=car[k].roll=0;car[k].facing=h.chance(70)?0:h.pick({pi/2,1.0f});}
                if(h.chance(70))car[1].facing=car[0].facing;
                if(h.chance(70))car[1].flags=car[0].flags;
                if(h.chance(70)){car[0].position={float(h.integer(-50,50)),float(h.integer(-5,5)),float(h.integer(-50,50))};car[1].position=car[0].position;if(h.chance(80))(&car[1].position.x)[h.integer(0,2)]+=float(h.integer(-20,20))*0.25f;}
                else if(h.chance(50))car[1].position.y=car[0].position.y;
                if(h.chance(20)){const auto& s=overlay<idas3::CarShape>(m,kShapes+44*car[0].flags);car[1].position=car[0].position;if(h.chance(50))car[1].position.x+=2*s.front_half_width;else car[1].position.z+=2*s.front_end;}
            }
            h.cpu.call(0x0c157880,kStack);
            const auto box=[&](const idas3::CarSnapshot& s){const auto& shape=overlay<idas3::CarShape>(m,kShapes+44*(s.flags&63));return idas3::CarBox{{shape.front_half_width,1.2f,shape.front_end},s.position,s.pitch,s.facing,s.roll};};
            idas3::Vec3 push{0,0,0};const bool touch=idas3::cars_touch(box(car[0]),box(car[1]),push);const bool original=m.r32(kRecord+40)!=0;++h.compared;touching+=touch;
            if(touch!=original||(touch&&(as_bits(push.x)!=m.r32(kRecord+76)||as_bits(push.y)!=m.r32(kRecord+80)||as_bits(push.z)!=m.r32(kRecord+84)))){
                std::printf("MISMATCH in case %llu: original %d (%g %g %g), readable %d (%g %g %g)\n",(unsigned long long)i,original,m.rf(kRecord+76),m.rf(kRecord+80),m.rf(kRecord+84),touch,push.x,push.y,push.z);return 1;}
        }
    }catch(const Fault& f){std::printf("original code stopped: %s\n",f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu car pairs (%llu touching)",(unsigned long long)cases,(unsigned long long)touching);h.report(0x0c0bf9e0,0x0c0c0760,summary,start);
}
