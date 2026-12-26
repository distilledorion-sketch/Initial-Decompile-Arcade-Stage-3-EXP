// The drawing half of look_at_models.py, which builds and calls it. A quick test drawing, not how the game draws: one plain light, no fog, no reflections.
// Arguments: SHAPES=TEXTURES[,more] OUT.ppm WIDTH HEIGHT COLUMNS cell...   (files without .bin and .tbl; formats: ../models/model_file.h and ../models/textures.h)
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;typedef uint32_t u32;typedef uint8_t u8;
vector<u8> rd(string n){vector<u8> b;FILE*f=fopen(n.c_str(),"rb");if(!f)return b;fseek(f,0,2);b.resize(ftell(f));fseek(f,0,0);if(fread(b.data(),1,b.size(),f)){}fclose(f);return b;}
u32 W(const u8*p){u32 v;memcpy(&v,p,4);return v;}float F(const u8*p){float v;memcpy(&v,p,4);return v;}
struct Tx{int w=0,h=0;vector<u32> p;};       // ARGB
u32 pix(int k,u32 v){u32 a=255,r,g,b;
 if(k==2){a=(v>>12)*17;r=(v>>8&15)*17;g=(v>>4&15)*17;b=(v&15)*17;}else if(k==1){r=(v>>11)*255/31;g=(v>>5&63)*255/63;b=(v&31)*255/31;}
 else if(k==0){a=v>>15?255:0;r=(v>>10&31)*255/31;g=(v>>5&31)*255/31;b=(v&31)*255/31;}else r=g=b=v&255;return a<<24|r<<16|g<<8|b;}
u32 sp(u32 v){u32 r=0;for(int i=0;i<11;i++)r|=(v>>i&1)<<2*i;return r;}
size_t zz(int x,int y,int w,int h){int m=min(w,h);return (sp(x&(m-1))*2|sp(y&(m-1)))+(size_t)(x/m+y/m)*m*m;}
Tx dec(int w,int h,u32 kind,const u8*b,const u8*e){Tx t;t.w=w;t.h=h;t.p.assign(w*h,0xffff00ff);int c=kind&255,a=kind>>8&255;
 auto H=[&](size_t i)->u32{return b+2*i+2<=e?b[2*i]|b[2*i+1]<<8:0;};
 if(a==2){size_t o=0;for(int s=1;s<w;s*=2)o+=s*s*2;b+=o;}
 if(a==1||a==2||a==13)for(int y=0;y<h;y++)for(int x=0;x<w;x++)t.p[y*w+x]=pix(c,H(zz(x,y,w,h)));
 else if(a==9)for(int i=0;i<w*h;i++)t.p[i]=pix(c,H(i));
 else if(a==3||a==4){const u8*q=b+2048;if(a==4){size_t o=1;for(int s=1;s<w/2;s*=2)o+=s*s;q+=o;}
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){size_t i=zz(x/2,y/2,w/2,h/2);u32 en=q+i<e?q[i]:0;t.p[y*w+x]=pix(c,H(en*4+(x&1)*2+(y&1)));}}
 else if(a==7||a==8||a==5||a==6)for(int y=0;y<h;y++)for(int x=0;x<w;x++){size_t i=zz(x,y,w,h);u8 v=b+i<e?b[i]:0;t.p[y*w+x]=0xff000000|v*0x10101;}
 return t;}
struct V{float x,y,z,u,v;float n[3];u32 c;};struct Tri{V v[3];int t;u32 col;int pass;};
struct Fl{vector<u8> pol,ptb,tex,ttb;};vector<Fl> fl;map<int,Tx> txs;
Tx&tx(int i){auto it=txs.find(i);if(it!=txs.end())return it->second;auto&ttb=fl[i>>16].ttb;auto&tex=fl[i>>16].tex;int I=i;i&=0xffff;if((size_t)i*16+16>ttb.size())return txs[I]=Tx();const u8*e=&ttb[i*16];return txs[I]=dec(e[0]|e[1]<<8,e[2]|e[3]<<8,W(e+4),tex.data()+(W(e+8)-W(&ttb[8])),tex.data()+tex.size());}
void load(int n,vector<Tri>&o){int fi=0;while(fi<(int)fl.size()&&n>=(int)fl[fi].ptb.size()/4)n-=fl[fi++].ptb.size()/4;if(fi>=(int)fl.size())return;auto&pol=fl[fi].pol;auto&ptb=fl[fi].ptb;if((size_t)n*4+4>ptb.size())return;size_t a=W(&ptb[n*4])-W(&ptb[0]);if(a+96>pol.size()||W(&pol[a])!=256)return;
 for(int q=0;q<3;q++){int off=(int)W(&pol[a+64+8*q]);u32 z=W(&pol[a+68+8*q]);if(!off)continue;const u8*p=&pol[a+64+8*q]+off,*e=p+z;int t=-1;u32 col=~0u;
  while(p<e){int k=W(p)>>8&15;if(k==5){t=(int)W(p+36);if(t>=0)t|=fi<<16;col=W(p+12);p+=64;}
   else if(k==7){u32 f=W(p+24);int c=(int)W(p+28),s=0;static const int K[10]={0,16,16,8,8,8,8,8,16,16};for(int i=0;i<10;i++)if(f>>i&1)s+=K[i];p+=32;V a0{},a1{},a2{};V first{};
    for(int j=0;j<c;j++,p+=s){V v{};v.x=F(p+4);v.y=F(p+8);v.z=F(p+12);u32 m=W(p);v.c=~0u;if(s>=24){v.u=F(p+16);v.v=F(p+20);}if(f==74)v.c=W(p+24);
     for(int i=0;i<3;i++)v.n[i]=(int8_t)(m>>8*i)/127.f;int g=m>>29&3;if(f==2){t=-1;}
     if(g==2){a1=a2;a2=v;}else{a0=a1;a1=a2;a2=v;}if(g)o.push_back({{a0,a1,a2},t,col,q});}}
   else p+=8;}}}
int main(int c,char**v){string n=v[1];int w=atoi(v[3]),h=atoi(v[4]),cols=atoi(v[5]);{size_t p=0;while(p<n.size()){size_t q=n.find(",",p);if(q==string::npos)q=n.size();string a=n.substr(p,q-p);size_t b=a.find("=");string x=a.substr(0,b),y=a.substr(b+1);fl.push_back({rd(x+".bin"),rd(x+".tbl"),rd(y+".bin"),rd(y+".tbl")});printf("%zu shapes %zu textures; ",fl.back().ptb.size()/4,fl.back().ttb.size()/16);p=q+1;}puts("");}
 int cells=c-6,rows=(cells+cols-1)/cols;vector<u8> img((size_t)w*cols*h*rows*3,24);
 for(int k=0;k<cells;k++){string s=v[6+k];float yaw=35,pit=20,zoom=1;size_t at=s.find('@');if(at!=string::npos){sscanf(s.c_str()+at+1,"%f,%f,%f",&yaw,&pit,&zoom);s=s.substr(0,at);}
  vector<Tri> T;for(size_t i=0;i<s.size();){T.reserve(1000);load(atoi(s.c_str()+i),T);i=s.find('+',i);if(i==string::npos)break;i++;}
  {size_t q=string(v[6+k]).find("#");if(q!=string::npos){float near[4];sscanf(v[6+k]+q+1,"%f,%f,%f,%f",near,near+1,near+2,near+3);vector<Tri> K;for(auto&t:T){float cx=0,cy=0,cz=0;for(auto&p:t.v)cx+=p.x/3,cy+=p.y/3,cz+=p.z/3;if(fabs(cx-near[0])<near[3]&&fabs(cy-near[1])<near[3]&&fabs(cz-near[2])<near[3])K.push_back(t);}T=K;}}
  float lo[3]={1e9f,1e9f,1e9f},hi[3]={-1e9f,-1e9f,-1e9f};map<int,int> used;for(auto&t:T){used[t.t]++;for(auto&q:t.v){float z[3]={q.x,q.y,q.z};for(int i=0;i<3;i++)lo[i]=min(lo[i],z[i]),hi[i]=max(hi[i],z[i]);}}
  printf("%s: tris %zu",s.c_str(),T.size());if(T.empty()){puts("");continue;}printf(" x %.2f..%.2f y %.2f..%.2f z %.2f..%.2f tex",lo[0],hi[0],lo[1],hi[1],lo[2],hi[2]);int cc=0;for(auto&u:used){if(cc++<8)printf(" %d",u.first);}
  map<u32,int> cs;for(auto&t:T)cs[t.col]++;cc=0;printf(" col");for(auto&u:cs)if(cc++<4)printf(" %08x",u.first);puts("");
  float cy=cos(yaw*M_PI/180),sy=sin(yaw*M_PI/180),cp=cos(pit*M_PI/180),sp_=sin(pit*M_PI/180);auto rot=[&](float x,float y,float z,float*o){float a=x*cy-z*sy,b=x*sy+z*cy;o[0]=a;o[1]=y*cp-b*sp_;o[2]=y*sp_+b*cp;};
  float l2[2]={1e9f,1e9f},h2[2]={-1e9f,-1e9f};for(auto&t:T)for(auto&q:t.v){float o[3];rot(q.x,q.y,q.z,o);for(int i=0;i<2;i++)l2[i]=min(l2[i],o[i]),h2[i]=max(h2[i],o[i]);}
  float sc=min((w-4)/max(h2[0]-l2[0],1e-4f),(h-16)/max(h2[1]-l2[1],1e-4f))*zoom;float mx=(l2[0]+h2[0])/2,my=(l2[1]+h2[1])/2;
  vector<float> zb(w*h,-1e9f);vector<u32> fb(w*h);for(int y=0;y<h;y++)for(int x=0;x<w;x++)fb[y*w+x]=((x/8+y/8)&1)?0x506a5c:0x466052;
  int ord[3]={0,2,1};for(int pp=0;pp<3;pp++)for(auto&t:T){if(t.pass!=ord[pp])continue;Tx*tt=t.t>=0?&tx(t.t):nullptr;if(tt&&!tt->w)tt=nullptr;float P[3][3];
   for(int i=0;i<3;i++){rot(t.v[i].x,t.v[i].y,t.v[i].z,P[i]);P[i][0]=(P[i][0]-mx)*sc+w/2;P[i][1]=(my-P[i][1])*sc+h/2+6;}
   float d=(P[1][0]-P[0][0])*(P[2][1]-P[0][1])-(P[2][0]-P[0][0])*(P[1][1]-P[0][1]);if(fabs(d)<1e-9)continue;
   int x0=max(0,(int)floor(min({P[0][0],P[1][0],P[2][0]}))),x1=min(w-1,(int)ceil(max({P[0][0],P[1][0],P[2][0]}))),y0=max(12,(int)floor(min({P[0][1],P[1][1],P[2][1]}))),y1=min(h-1,(int)ceil(max({P[0][1],P[1][1],P[2][1]})));
   float nn[3];rot(t.v[1].n[0],t.v[1].n[1],t.v[1].n[2],nn);float li=0.45f+0.55f*fabs(nn[2]*0.7f+nn[1]*0.6f+nn[0]*0.3f);if(li>1.05f)li=1.05f;if(t.v[1].c!=~0u)li=1;
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float b=((x+.5f-P[0][0])*(P[2][1]-P[0][1])-(P[2][0]-P[0][0])*(y+.5f-P[0][1]))/d,g=((P[1][0]-P[0][0])*(y+.5f-P[0][1])-(x+.5f-P[0][0])*(P[1][1]-P[0][1]))/d,a=1-b-g;
    if(a<-1e-4||b<-1e-4||g<-1e-4)continue;float z=a*P[0][2]+b*P[1][2]+g*P[2][2];if(z<zb[y*w+x])continue;
    u32 q=~0u;if(tt){float u=a*t.v[0].u+b*t.v[1].u+g*t.v[2].u,vv=a*t.v[0].v+b*t.v[1].v+g*t.v[2].v;int X=(int)floor(u*tt->w)&(tt->w-1),Y=(int)floor(vv*tt->h)&(tt->h-1);q=tt->p[Y*tt->w+X];}
    float al=(q>>24)/255.f*(t.pass==1&&t.v[0].c==~0u?(t.col>>24)/255.f:1);if(t.pass==2&&al<.5f)continue;if(t.pass==0)al=1;
    u32 r=0;u32 M=t.v[0].c!=~0u?t.v[0].c:t.col;for(int i=0;i<3;i++){float cv=(q>>8*i&255)*(M>>8*i&255)/255.f*li;float o=(fb[y*w+x]>>8*i&255);int f=(int)min(255.f,cv*al+o*(1-al));r|=f<<8*i;}
    fb[y*w+x]=r;if(t.pass!=1)zb[y*w+x]=z;}}
  int ox=k%cols*w,oy=k/cols*h;for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(x<w-2&&y<h-2){u32 q=fb[y*w+x];u8*o=&img[((size_t)(oy+y)*w*cols+ox+x)*3];o[0]=q>>16;o[1]=q>>8;o[2]=q;}}
 FILE*f=fopen(v[2],"wb");fprintf(f,"P6 %d %d 255\n",w*cols,h*rows);fwrite(img.data(),1,img.size(),f);fclose(f);}
