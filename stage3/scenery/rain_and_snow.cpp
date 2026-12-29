#include "rain_and_snow.h"

namespace idas3 {
namespace {
constexpr float kMoving=0.08f;                              // metres per update: 17 km/h

// The first free place, or, if all are taken, the one after the last that was used.
template<class T,int N,class Free>T* take(T (&list)[N],std::int32_t& next,Free is_free){
    for(int i=0;i<N;++i)if(is_free(list[i])){next=i;break;}
    T* const taken=is_free(list[next])?&list[next]:nullptr;
    if(++next>N-1)next=0;
    return taken;
}

bool in_tunnel(const CarSnapshot& c){
    for(int s:c.surface)if((s&15)==6||(s&15)==7)return true;
    return false;
}

void start_streak(RainStreak& s,const Pose& camera,const Vec3& movement,RandomNumbers& random){
    s.updates_left=25;s.falling=true;
    const float x=random.next()*10.0f-5.0f,z=-random.next()*15.0f-2.0f;
    s.position=camera.to_world({x,5,z});                    // up to 5 metres to each side of the camera, 2 to 17 metres in front of it

    // A streak is 4 centimetres wide and 1.4 metres long. The faster you drive, the more it leans: its lower end is pulled towards you.
    constexpr float kWidth=0.02f,kLength=0.7f;
    const Vec3 corners[4]={{-kWidth,kLength,0},{kWidth,kLength,0},{-kWidth,-kLength,0},{kWidth,-kLength,0}};
    const Vec3 towards{-movement.x,0,-movement.z};
    for(int i=0;i<4;++i){
        Vec3& c=s.corner[i];c=camera.turn_to_world(corners[i]);
        if(i>1){c.x=std::fma(towards.x,2.8f,c.x);c.z=std::fma(towards.z,2.8f,c.z);}
        else{c.x-=towards.x*0.5f;c.z-=towards.z*0.5f;}
    }
}

// Six puffs in each update: three behind one rear wheel, then three behind the other.
void start_spray(Rain& r,const RainyCar& car,const Vec3& movement,RandomNumbers& random){
    for(int i=0;i<6;++i){
        Spray* const s=take(r.spray,r.next_spray,[](const Spray& x){return !x.shown;});
        if(!s)continue;
        const Vec3& wheel=i<3?car.left_rear:car.right_rear;
        s->sideways=movement.x;s->ahead=movement.z;s->updates_left=5;s->shown=true;
        const float to_side=random.next()*0.15f-0.075f,to_back=random.next()*0.15f-0.075f;
        float x=wheel.x,z=wheel.z-0.7f;
        // A slip: the car's movement in the world is used as if it were in the car's own coordinates, so where the spray starts depends on the compass.
        if(i==2||i==3){x+=0.01f;z+=std::fma(movement.z,0.55f,-0.05f);}
        if(i==4||i==5){x-=0.01f;z+=-0.05f-movement.z*0.55f;}
        s->position=car.place.to_world({x+to_side,0,z-to_back});
        s->slowing=std::fma(random.next(),0.2f,0.15f);
    }
}

void draw_and_move_spray(Rain& r,RainOutput& out){
    for(Spray& s:r.spray){
        if(!s.shown)continue;
        const float shrinking=static_cast<float>(s.updates_left)*0.03f;
        out.spray(s.position,0.4f>shrinking?0.25f+shrinking:0.65f);
        s.sideways-=s.slowing*s.sideways;s.ahead-=s.slowing*s.ahead;
        s.position.x+=s.sideways;s.position.z+=s.ahead;s.position.y+=0.02f;
        if(--s.updates_left<0)s.shown=false;
    }
}

// The tail lamps shine on the wet road: brighter when braking, and by day only when braking.
void draw_lamps(const RainyCar& c,int which,float height,bool night,RainOutput& out){
    constexpr std::uint32_t kLampsOff=0x10000;
    const int brightness=(night&&!(c.state->flags&kLampsOff)?1:0)+(c.braking?1:0);
    for(int i=0;i<c.tail_lamp_count;++i)out.lamp_on_wet_road(which,{c.tail_lamps[i].x,c.tail_lamps[i].y*height,c.tail_lamps[i].z},brightness);
}
}   // namespace

void update_rain(Rain& r,const Pose& camera,const RainyCar& own,const RainyCar* opponent,bool night,RandomNumbers& random,RainOutput& out){
    const Vec3 drawn=own.place.origin,moved{drawn.x-r.place_drawn_before.x,drawn.y-r.place_drawn_before.y,drawn.z-r.place_drawn_before.z};
    r.place_drawn_before=drawn;
    const bool own_dry=in_tunnel(*own.state),opponent_dry=opponent&&in_tunnel(*opponent->state);

    if(RainStreak* const s=take(r.streak,r.next_streak,[](const RainStreak& x){return !x.falling;}))start_streak(*s,camera,moved,random);
    for(RainStreak& s:r.streak)if(s.falling){               // 0.8 metres per update is 170 km/h, five times as fast as real rain
        s.position.y-=0.8f;
        if(--s.updates_left<0)s.falling=false;
    }
    for(int i=0;i<3;++i){
        Splash* const s=take(r.splash,r.next_splash,[](const Splash& x){return !x.shown;});
        if(!s)continue;
        const float x=random.next()*10.0f-5.0f,z=random.next()*15.0f-2.0f;
        s->position=own.place.to_world({x,0.1f,z});s->updates_left=3;s->shown=true;
    }

    const RainyCar* const cars[2]={&own,opponent};const bool dry[2]={own_dry,opponent_dry};
    for(int i=0;i<2;++i)if(cars[i]){
        const Vec3 now=cars[i]->position,before=r.place_before[i],movement{now.x-before.x,now.y-before.y,now.z-before.z};
        r.place_before[i]=now;
        if(std::sqrt(dot(movement,movement))>kMoving&&!dry[i])start_spray(r,*cars[i],movement,random);
    }

    // In a tunnel the rain is not drawn. Spray that is already in the air still is.
    if(!own_dry){
        out.streaks();
        for(Splash& s:r.splash)if(s.shown){
            if(--s.updates_left<0)s.shown=false;
            out.splash(s.position);
        }
    }
    draw_and_move_spray(r,out);
    if(!own_dry)draw_lamps(own,0,0.4f,night,out);
    if(opponent&&!opponent_dry)draw_lamps(*opponent,1,0.5f,night,out);
}

void update_snow(Snow& s,const Pose& camera,bool also_behind,const SnowDrift& drift,RandomNumbers& random){
    for(int i=0;i<4;++i){
        SnowFlake* const f=take(s.flake,s.next,[](const SnowFlake& x){return !x.falling;});
        if(!f)continue;
        const int number=static_cast<int>(f-s.flake);
        // Two to 17 metres in front of the camera and just above what it sees: the nearer, the lower.
        float z=-random.next()*15.0f-2.0f;const float x=random.next()*10.0f-5.0f;
        float y=std::fma(z+2.0f,0.26666668f,4.0f);
        if(y>z*-0.8f)y=z*-0.8f;
        if(also_behind&&number%2)z=-z;
        f->falling=true;
        f->updates_left=static_cast<int>((y+2.0f)*20.0f)+5;if(f->updates_left>80)f->updates_left=80;
        f->movement={drift.sideways[number%5],drift.upwards[number%4],drift.ahead[number%3]};
        f->position=camera.to_world({x,y,z});
        constexpr float kSize=0.04f;                        // 8 centimetres across
        const Vec3 corners[4]={{-kSize,kSize,0},{kSize,kSize,0},{-kSize,-kSize,0},{kSize,-kSize,0}};
        if(number%2==0)for(int k=0;k<4;++k)s.corner[k]=camera.turn_to_world(corners[k]);
    }
    for(SnowFlake& f:s.flake)if(f.falling){
        f.position.x+=f.movement.x;f.position.y+=f.movement.y;f.position.z+=f.movement.z;
        f.position.y-=0.05f;                                // three metres per second
        if(--f.updates_left<0)f.falling=false;
    }
}
}   // namespace idas3
