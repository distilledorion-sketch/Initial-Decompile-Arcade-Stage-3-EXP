// Test runs only (--drive LINE [--car ADDRESS]): steers along the game's own driving line, so that whole races can be tested. Only reads the game's memory.
#include "types.h"
#include "hw/sh4/sh4_mem.h"
#include <vector>
#include <fstream>
#include <iterator>
#include <cmath>
#include <map>
#include <cstdlib>
#include <algorithm>
struct P{float x,y,z;};static std::vector<P>line;static u32 car;static FILE*say;static std::map<u32,P>before;static std::map<u32,int>good;static int side=0;static float grip=getenv("GRIP")?(float)atof(getenv("GRIP")):20.f;
void testDriver(const std::string&file,u32 address,FILE*log){std::ifstream f(file,std::ios::binary);std::string d((std::istreambuf_iterator<char>(f)),{});line.resize(d.size()/12);memcpy(line.data(),d.data(),line.size()*12);while(line.size()>2&&line.back().x==0&&line.back().z==0)line.pop_back();car=address;say=log;fprintf(log,"line %zu points\n",line.size());}
static float real(u32 a){float v;memcpy(&v,&mem_b[a&(RAM_SIZE-1)],4);return v;}
static int nearest(float x,float z,float*best){int k=0;float b=1e30f;for(size_t i=0;i<line.size();i++){float d=(line[i].x-x)*(line[i].x-x)+(line[i].z-z)*(line[i].z-z);if(d<b)b=d,k=(int)i;}*best=std::sqrt(b);return k;}
void testDrive(long f,double&wheel,double&gas,double&brake){
  if(!car){ // look for things in memory that move like a car
    if(f%10||f<4400)return;float lo[2]={1e9,1e9},hi[2]={-1e9,-1e9};for(auto&p:line){lo[0]=std::min(lo[0],p.x);hi[0]=std::max(hi[0],p.x);lo[1]=std::min(lo[1],p.z);hi[1]=std::max(hi[1],p.z);}
    std::map<u32,P>now;for(u32 a=0;a<RAM_SIZE-24;a+=4){float x=real(a),z=real(a+8);if(!(x>lo[0]-9&&x<hi[0]+9&&z>lo[1]-9&&z<hi[1]+9)||(x==0&&z==0))continue;float t=real(a+16),p=real(a+12),r=real(a+20);if(!(std::fabs(t)<3.1417f&&std::fabs(p)<.4f&&std::fabs(r)<.4f)||t==0||p==0)continue;float d;int k=nearest(x,z,&d);if(d>9||std::fabs(real(a+4)-line[k].y)>4)continue;now[a]={x,real(a+4),z};
      auto o=before.find(a);if(o==before.end())continue;float dx=x-o->second.x,dz=z-o->second.z,m=std::sqrt(dx*dx+dz*dz);if(m<1||m>12)continue;float s=(dx*std::sin(t)+dz*std::cos(t))/m;if(std::fabs(s)>.95f&&++good[a]==4)fprintf(say,"CAR %08x frame %ld at %.1f %.1f %.1f facing %.2f, way %.2f, moved %.1f\n",a|0x0c000000,f,x,real(a+4),z,t,s,m);}
    before.swap(now);return;}
  float x=real(car),z=real(car+8),t=real(car+16),d;static float ox,oz,speed;static int still;float v=std::sqrt((x-ox)*(x-ox)+(z-oz)*(z-oz))*60;float mx=x-ox,mz=z-oz;ox=x;oz=z;if(v<150)speed+=(v-speed)*.2f;
  int n=(int)line.size(),k=nearest(x,z,&d);static const long from=getenv("DRIVE_FROM")?atol(getenv("DRIVE_FROM")):4300;if(d>60||f<from)return;if(speed>5&&!side)side=mx*std::sin(t)+mz*std::cos(t)>0?1:-1;int s=side?side:-1;
  float step=std::hypot(line[(k+1)%n].x-line[k].x,line[(k+1)%n].z-line[k].z);step=std::max(step,.3f);
  auto angle=[&](int i){auto&a=line[(i+n)%n],&b=line[(i+1)%n];return std::atan2(b.x-a.x,b.z-a.z);};auto wrap=[](float a){return std::remainder(a,6.2831853f);};
  float ahead=6+speed*.45f;auto&g=line[(k+(int)(ahead/step))%n];float want=std::atan2(g.x-x,g.z-z),have=s>0?t:wrap(t+3.14159265f);float e=wrap(want-have);
  float bend=0;for(float w=speed*.3f;w<20+speed*1.6f;w+=4){float r=std::fabs(wrap(angle(k+(int)((w+14)/step))-angle(k+(int)(w/step))))/14;float limit=std::sqrt(grip/std::max(r,.001f)),can=std::sqrt(limit*limit+2*11*std::max(0.f,w));bend=std::max(bend,speed-can);}
  still=speed<3&&f>4700?still+1:0;static bool moved;moved|=speed>8;if(!moved){wheel=0;brake=0;gas=(f%40)<25;return;}wheel=std::clamp(-e*2.6,-1.,1.);gas=bend>0?0:1;brake=bend>3?std::min(1.f,bend/8):0;if(still>90){gas=1;wheel=-wheel;if(still>180)still=0;}
  if(f%60==0)fprintf(say,"DRIVE %ld point %d of %d off %.3f speed %.1f error %.2f wheel %.2f gas %.0f brake %.1f\n",f,k,n,d,speed*3.6,e,wheel,gas,brake);}
