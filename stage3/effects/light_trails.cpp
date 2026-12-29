#include "light_trails.h"

namespace idas3 {

void update_light_trails(TrailEffect& e,const TrailScene& s,TrailLamps& lamps){
    if(s.cut){e.cutting=1;e.updates_since_cut=0;}
    if(e.cutting==1&&++e.updates_since_cut>=10)e.cutting=e.updates_since_cut=0;       // long enough for a trail to consist of new points only

    const auto car=[&](const TrailCar& c,int first){
        const LampTable& t=*c.table;const float half_width=t.width*0.5f*0.8f;
        const bool lit=s.night&&!c.lights_off&&s.film;
        const auto place=[&](int i){Vec3 p=c.places[i];p.y+=0.3f;return p;};          // the table counts from the axles
        for(int i=0;i<t.tail;++i)lamps.lamp(first+i,place(i),half_width,false,lit);
        for(int i=0;i<t.front;++i)lamps.lamp(8+first+i,place(t.tail+i),half_width,true,false);     // headlights are followed too, but never lit here
    };
    if(s.film)car(*s.own,0);
    if(s.other)car(*s.other,4);
}

LampLight update_lamp(Trail& trail,const SeenLamp& seen,bool lit,LampView& view){
    LampLight light{};
    for(int i=kTrailPoints-1;i>0;--i)trail.point[i]=trail.point[i-1];

    // Everything is moved onto a plane just in front of the camera. So a trail is a line on the picture, not on the road: it also grows when the camera turns.
    const float plane=-(view.near_plane+0.5f);
    const auto flat=[&](Vec3 p){const float ratio=plane/p.z;return Vec3{p.x*ratio,p.y*ratio,plane};};
    const Vec3 centre=flat(seen.centre),below=flat(seen.below),right=flat(seen.right),left=flat(seen.left);
    const float height=std::fabs(centre.y-below.y)*1000.0f;                           // of 10 cm at the lamp's distance
    trail.point[0]=centre;

    lit=lit&&seen.on_picture&&!view.cutting;
    if(lit){
        for(int i=0;i<kTrailPoints;++i){                    // a band as wide as the lamp's glow, at right angles to the way it moved
            const Vec3& newer=trail.point[i<kTrailPoints-1?i:i-1];const Vec3& older=trail.point[i<kTrailPoints-1?i+1:i];
            Vec3 side{newer.y-older.y,older.x-newer.x,0};normalize(side);              // oddity: two equal points give no direction, and the test for it can never be true
            const float half=0.001f*height;
            const Vec3 p=trail.point[i],d{side.x*half,side.y*half,side.z*half};
            light.edge[2*i]={p.x+d.x,p.y+d.y,p.z};light.edge[2*i+1]={p.x-d.x,p.y-d.y,p.z};
        }
        const float dx=view.at.x-view.camera.x,dz=view.at.z-view.camera.z;
        lit=view.in_front(view.at)&&!(std::fma(dx,dx,dz*dz)>100.0f*100.0f)&&view.in_view(view.at,view.camera);
    }
    if(!lit){                                               // out of sight for one update, and the whole trail is gone
        for(int i=1;i<kTrailPoints;++i)trail.point[i]=trail.point[0];
        return light;
    }

    Vec3 to_camera{view.camera.x-view.at.x,view.camera.y-view.at.y,view.camera.z-view.at.z};normalize(to_camera);
    const float facing=dot(view.points_to,to_camera);
    if(!(facing<0))light.brightness=static_cast<int>((view.film?220.0f:150.0f)*(facing*facing));
    light.shown=true;light.size=0.01f*height;
    // The streak needs eight updates of movement to the side by at least the lamp's own width. A car driving straight away from the camera has none.
    light.streak=!(std::fabs(left.x-right.x)>std::fabs(trail.point[kTrailPoints-1].x-trail.point[0].x));
    return light;
}

int streak_opacity(int corner,int brightness){              // a third weaker at its end
    return static_cast<int>(static_cast<float>(brightness)*(1.0f-0.042735044f*static_cast<float>(corner/2)));
}
}   // namespace idas3
