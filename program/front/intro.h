#pragma once
// The start-up animation: stands where the board showed its own logo, before the game begins. The board waits meanwhile, so nothing in the game moves.
// The chip falls, builds itself, one part to each of sixteen notes, and jumps on the last one. Counted in pictures (60 a second) from 108 to 488; drawn for the moment it is shown, in the size of the window.
// Sound: data/intro.wav (44100 Hz, 16 bit, stereo).
#include "intro_data.h"
#include "stb/stb_image.h"
class Intro{
  struct Sprite{ComPtr<ID3D11ShaderResourceView>v;double w=0,h=0;};   // size in units of the drawing, 256 for the whole icon
  struct Colour{double r,g,b;};
  Sprite leg,body,cover,ring,hole,glow,bar,white;ComPtr<ID3D11SamplerState>soft;ComPtr<ID3D11BlendState>fade,darker;std::vector<int16_t>pcm;size_t fed=0;double t0=0;
  static constexpr Colour WHITE{248,248,248},DARK{37,40,44},GOLD{217,164,65},RED{207,50,38},DEEP{143,27,20},CREAM{243,240,232},FIRE{255,184,44};
  static Sprite put(const unsigned char*p,int w,int h){Sprite s;s.w=w;s.h=h;D3D11_TEXTURE2D_DESC d{(UINT)w,(UINT)h,0,1,DXGI_FORMAT_R8G8B8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET,0,D3D11_RESOURCE_MISC_GENERATE_MIPS};
    ComPtr<ID3D11Texture2D>t;if(FAILED(dev->CreateTexture2D(&d,nullptr,&t))||FAILED(dev->CreateShaderResourceView(t.Get(),nullptr,&s.v)))return s;ctx->UpdateSubresource(t.Get(),0,nullptr,p,w*4,0);ctx->GenerateMips(s.v.Get());return s;}
  // A box with round corners in the middle of its picture, with some ground around it so that its edge stays soft. lines: the three grooves of a cover
  static Sprite box(double w,double h,double r,double room,int fine,Colour c,Colour ground,bool lines=false){
    const int W=int(std::lround((w+2*room)*fine)),H=int(std::lround((h+2*room)*fine));std::vector<unsigned char>p(size_t(W)*H*4);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){const double X=(x+.5)/fine-room-w/2,Y=(y+.5)/fine-room-h/2,a=std::max(std::abs(X)-w/2+r,0.),b=std::max(std::abs(Y)-h/2+r,0.),in=std::clamp(.5-(std::sqrt(a*a+b*b)-r+std::min(std::max(std::abs(X)-w/2+r,std::abs(Y)-h/2+r),0.))*fine,0.,1.);
      double g=0;if(lines)for(int q:{-12,0,12})g=std::max(g,std::clamp((2.5-std::abs(X-q))*fine+.5,0.,1.)*std::clamp((82-std::abs(Y))*fine+.5,0.,1.));
      const double f[3]={c.r+(DEEP.r-c.r)*g,c.g+(DEEP.g-c.g)*g,c.b+(DEEP.b-c.b)*g},o[3]={ground.r,ground.g,ground.b};auto*q=&p[(size_t(y)*W+x)*4];for(int i=0;i<3;i++)q[i]=(unsigned char)std::lround(o[i]+(f[i]-o[i])*in);q[3]=255;}
    Sprite s=put(p.data(),W,H);s.w=w+2*room;s.h=h+2*room;return s;}
  template<size_t N>static double curve(const double(&k)[N][2],double f){if(f<=k[0][0])return k[0][1];for(size_t i=1;i<N;i++)if(f<k[i][0])return k[i-1][1]+(k[i][1]-k[i-1][1])*(f-k[i-1][0])/(k[i][0]-k[i-1][0]);return k[N-1][1];}
  static double back(double x,double s=2.4){x=std::clamp(x,0.,1.)-1;return 1+(s+1)*x*x*x+s*x*x;} // goes a little too far and comes back
public:
  std::atomic<bool>on{false},skip{false};double fixed=0;long drawn=0; // fixed: tests, always this picture
  static constexpr double FIRST=108,LAST=488;
  double at()const{return fixed?fixed:FIRST+(seconds()-t0)*60;}
  bool begin(const std::string&wav){ // under IdasHold
    leg=box(40,20,4,2,8,GOLD,WHITE);body=box(188,228,20,2,6,DARK,WHITE);cover=box(56,200,14,1.5,8,RED,DARK,true);ring=box(30,30,15,1,16,CREAM,DARK);hole=box(14,14,7,.5,24,DARK,CREAM);glow=box(14,14,7,.5,24,FIRE,CREAM);
    {const unsigned char w[4]={248,248,248,255};white=put(w,1,1);}
    {int w,h,c;auto*p=stbi_load_from_memory(intro_bar,sizeof intro_bar,&w,&h,&c,4);if(!p)return false;bar=put(p,w,h);stbi_image_free(p);}
    for(auto*s:{&leg,&body,&cover,&ring,&hole,&glow,&bar,&white})if(!s->v)return false;
    D3D11_SAMPLER_DESC q{};q.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;q.AddressU=q.AddressV=q.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;q.MaxLOD=1e9f;if(FAILED(dev->CreateSamplerState(&q,&soft)))return false;
    D3D11_BLEND_DESC b{};auto&z=b.RenderTarget[0];z.RenderTargetWriteMask=15;z.BlendEnable=TRUE;z.SrcBlend=z.SrcBlendAlpha=D3D11_BLEND_BLEND_FACTOR;z.DestBlend=z.DestBlendAlpha=D3D11_BLEND_INV_BLEND_FACTOR;z.BlendOp=z.BlendOpAlpha=D3D11_BLEND_OP_ADD;if(FAILED(dev->CreateBlendState(&b,&fade)))return false;
    z.SrcBlend=z.SrcBlendAlpha=z.DestBlend=z.DestBlendAlpha=D3D11_BLEND_ONE;z.BlendOp=z.BlendOpAlpha=D3D11_BLEND_OP_MIN;if(FAILED(dev->CreateBlendState(&b,&darker)))return false;
    std::ifstream f(std::filesystem::u8path(wav),std::ios::binary);std::string d{std::istreambuf_iterator<char>(f),{}};pcm.clear();
    for(size_t a=12;a+8<=d.size();){uint32_t n;memcpy(&n,d.data()+a+4,4);const size_t have=std::min<size_t>(n,d.size()-a-8);if(!d.compare(a,4,"data")){pcm.resize(have/4*2);memcpy(pcm.data(),d.data()+a+8,pcm.size()*2);}a+=8+(size_t)n+(n&1);}
    fed=0;drawn=0;skip=false;t0=seconds();on=true;return true;}
  bool over()const{return skip||at()>=LAST;}
  // A tenth of a second of sound lies ready; after its end silence, so nothing runs dry
  void feed(Sound&s){if(s.waiting()<4410&&fed<pcm.size()/2){size_t n=std::min<size_t>(4410,pcm.size()/2-fed);s.feed(pcm.data()+fed*2,n);fed+=n;}else if(s.waiting()<4410){static const int16_t still[4410*2]{};s.feed(still,4410);}}
  void end(){on=false;for(auto*s:{&leg,&body,&cover,&ring,&hole,&glow,&bar,&white})*s=Sprite{};soft.Reset();fade.Reset();darker.Reset();pcm.clear();pcm.shrink_to_fit();}
  void draw(ID3D11RenderTargetView*v,float W,float H){
    static const double DOWN[][2]={{157,0},{161,.201},{166,.485},{170,.746},{173,.962},{174,1},{184,1},{187,.95},{189,.905},{191,.867},{193,.833},{196,.822},{198,.83},{200,.848},{202,.871},{204,.894},{206,.92},{208,.951},{210,.985},{211,1}},
      TALL[][2]={{173,1},{174,1},{175,.8},{176,.65},{177,.57},{178,.55},{180,.67},{182,.87},{184,1.13},{186,1.28},{187,1.3},{189,1.17},{191,1.02},{193,.89},{196,.87},{199,1.04},{202,1.13},{205,1.11},{208,1},{211,.93},{214,.85},{216,.91},{218,1.02},{221,1.13},{224,1.09},{227,.98},{231,.92},{235,.98},{238,1.02},{242,1}},
      HOP[][2]={{380,1},{383,.82},{386,.78},{390,1.06},{394,1.1},{399,.97},{404,1.02},{409,1}};
    const double PI=3.14159265358979,FLOOR=700,SIZE=450*256/228.,TOP=362,LAND=380,GO=438;const auto note=[](int i){return 242+7.5*i;};
    const double f=at(),g=f<150?std::clamp((f-118)/31,0.,1.):std::clamp(1-(f-GO-24)/22,0.,1.),gone=1-std::clamp((f-GO)/22,0.,1.);drawn++;
    const float c=float(248*g/255),ground[4]={c,c,c,1};ctx->ClearRenderTargetView(v,ground);if(f<157||gone<=0)return;
    double low=curve(DOWN,f)*FLOOR,t=1+(curve(TALL,f)-1)*.75,w=1-(t-1)*.35,cx=0;
    for(int i=0;i<16;i++)if(const double q=(f-note(i))/7;q>=0&&q<1){const double p=std::sin(PI*q)*(1-q);if(i<10)cx+=(i%2?-7:7)*p;else if(i<12)t-=.05*p,w+=.05*p;else t+=.03*p,w+=.03*p;} // every part gives the chip a push
    if(f>=TOP-6&&f<TOP+3){const double p=std::sin(PI*(f-TOP+6)/9);t-=.13*p;w+=.05*p;} // gathers itself, then a jump on the last note
    if(f>=TOP&&f<LAND){const double u=(f-TOP)/(LAND-TOP);low-=92*4*u*(1-u);t+=.10*std::sin(PI*u);}
    const double hop=f>=LAND?curve(HOP,f):1;t*=hop;w*=1-(hop-1)*.35;
    const double S=std::min(H/1080.,W/800.),Y=(H-1080*S)/2,sx=SIZE/256*w,sy=SIZE/256*t;
    ctx->OMSetRenderTargets(1,&v,nullptr);ctx->OMSetDepthStencilState(noDepth.Get(),0);ctx->RSSetState(raster.Get());ctx->IASetInputLayout(nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vs.Get(),nullptr,0);ctx->GSSetShader(nullptr,nullptr,0);ctx->PSSetShader(ps.Get(),nullptr,0);ctx->PSSetSamplers(0,1,soft.GetAddressOf());
    auto quad=[&](const Sprite&s,double x,double y,double w,double h,double a,ID3D11BlendState*how){if(w<=0||h<=0)return;D3D11_VIEWPORT p{float(x),float(y),float(w),float(h),0,1};const float k=float(a),q[4]={k,k,k,k};ctx->OMSetBlendState(how,q,~0u);ctx->RSSetViewports(1,&p);ctx->PSSetShaderResources(0,1,s.v.GetAddressOf());ctx->Draw(3,0);};
    // a part with its middle at x, y of the icon
    auto part=[&](const Sprite&s,double x,double y,double grow=1,double a=1,ID3D11BlendState*how=nullptr){const double w=s.w*grow*sx*S,h=s.h*grow*sy*S;quad(s,W/2+(cx+(x-128)*sx)*S-w/2,Y+(low+(y-242)*sy)*S-h/2,w,h,a,how?how:fade.Get());};
    for(int i=0;i<10;i++)if(f>=note(i)){const double o=30*back((f-note(i)+1)/9);part(leg,i%2?222+o-20:54-o,128+(2-i/2)*42,1,1,darker.Get());} // from the bottom up. The darker of two wins: the body hides the inner ends
    part(body,128,128,1,1,darker.Get());
    for(int i=0;i<2;i++)if(f>=note(10+i))part(cover,76+104*i,128,back((f-note(10+i)+1)/9,1.1));
    static const int order[4]={0,2,3,1};for(int i=0;i<4;i++)if(const double from=note(12+i);f>=from){const double y=54+49.3*order[i],s=back((f-from+1)/9,3.2),a=f>=TOP?std::pow(std::max(0.,1-(f-TOP)/55),1.3):std::max(0.,1-(f-from)/12);
      part(ring,128,y,(15*s+3*a)/15);const double r=(7*s+6*a)/7;part(hole,128,y,r);if(a>0)part(glow,128,y,r,a);}
    if(f>=TOP){ // the name opens under the jumping chip and gives a little when it lands
      const double s=back((f-TOP+1)/11,1.8),w=SIZE*240/256,h=w*bar.h/bar.w,k=f>=LAND?1-(1-hop)*.45:1,y=FLOOR+34+h/2+(1-k)*45;const double x0=std::round(W/2-w*s/2*S),x1=std::round(W/2+w*s/2*S),y0=std::round(Y+(y-h*k/2)*S),y1=std::round(Y+(y+h*k/2)*S);quad(bar,x0,y0,x1-x0,y1-y0,1,fade.Get());}
    if(gone<1)quad(white,0,0,W,H,1-gone,fade.Get());
    ctx->OMSetBlendState(opaque.Get(),nullptr,~0u);ID3D11ShaderResourceView*z=nullptr;ctx->PSSetShaderResources(0,1,&z);ID3D11RenderTargetView*n=nullptr;ctx->OMSetRenderTargets(1,&n,nullptr);}
};
static Intro intro;
