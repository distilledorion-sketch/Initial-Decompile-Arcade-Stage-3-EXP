#pragma once
// The start-up animation: stands where the board showed its own logo, before the game begins. The board waits meanwhile, so nothing in the game moves.
// Movement counted in pictures of the board (60 a second), from 108 to 488; drawn for the moment it is shown, in the size of the window. Sound: data/intro.wav (44100 Hz, 16 bit, stereo).
// When the plugs light up belongs to the sound: a piece "plug" in that file, 32 bit numbers: how many, then moment and plug of each, then the moment all light up, how long one and all of them glow.
#include "intro_data.h"
#include "stb/stb_image.h"
class Intro{
  struct Sprite{ComPtr<ID3D11ShaderResourceView>v;int w=0,h=0;};Sprite icon,bar,white,plug[16];std::vector<std::pair<double,int>>fire;double all=286,dark=16,glow=70;ComPtr<ID3D11SamplerState>soft;ComPtr<ID3D11BlendState>fade;std::vector<int16_t>pcm;size_t fed=0;double t0=0;
  static Sprite put(const unsigned char*p,int w,int h,int stride){Sprite s;s.w=w;s.h=h;D3D11_TEXTURE2D_DESC d{(UINT)w,(UINT)h,0,1,DXGI_FORMAT_R8G8B8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET,0,D3D11_RESOURCE_MISC_GENERATE_MIPS};
    ComPtr<ID3D11Texture2D>t;if(FAILED(dev->CreateTexture2D(&d,nullptr,&t))||FAILED(dev->CreateShaderResourceView(t.Get(),nullptr,&s.v)))return s;ctx->UpdateSubresource(t.Get(),0,nullptr,p,stride,0);ctx->GenerateMips(s.v.Get());return s;}
  template<class F>static bool open(const unsigned char*d,int n,F f){int w,h,c;auto*p=stbi_load_from_memory(d,n,&w,&h,&c,4);if(!p)return false;f(p,w,h);stbi_image_free(p);return true;}
  template<size_t N>static double curve(const double(&k)[N][2],double f){if(f<=k[0][0])return k[0][1];for(size_t i=1;i<N;i++)if(f<k[i][0])return k[i-1][1]+(k[i][1]-k[i-1][1])*(f-k[i-1][0])/(k[i][0]-k[i-1][0]);return k[N-1][1];}
public:
  std::atomic<bool>on{false},skip{false};double fixed=0;long drawn=0; // fixed: tests, always this picture
  static constexpr double FIRST=108,LAST=488;
  double at()const{return fixed?fixed:FIRST+(seconds()-t0)*60;}
  bool begin(const std::string&wav){ // under IdasHold
    if(!open(intro_icon,sizeof intro_icon,[&](auto*p,int w,int h){icon=put(p,w,h,w*4);})||!open(intro_bar,sizeof intro_bar,[&](auto*p,int w,int h){bar=put(p,w,h,w*4);})||!open(intro_plug,sizeof intro_plug,[&](auto*p,int w,int h){for(int i=0;i<16;i++)plug[i]=put(p+w/16*i*4,w/16,h,w*4);}))return false;
    if(!icon.v||!bar.v)return false;for(auto&p:plug)if(!p.v)return false;
    {const unsigned char w[4]={248,248,248,255};white=put(w,1,1,4);if(!white.v)return false;}
    D3D11_SAMPLER_DESC q{};q.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;q.AddressU=q.AddressV=q.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;q.MaxLOD=1e9f;if(FAILED(dev->CreateSamplerState(&q,&soft)))return false;
    D3D11_BLEND_DESC b{};auto&z=b.RenderTarget[0];z.RenderTargetWriteMask=15;z.BlendEnable=TRUE;z.SrcBlend=z.SrcBlendAlpha=D3D11_BLEND_BLEND_FACTOR;z.DestBlend=z.DestBlendAlpha=D3D11_BLEND_INV_BLEND_FACTOR;z.BlendOp=z.BlendOpAlpha=D3D11_BLEND_OP_ADD;if(FAILED(dev->CreateBlendState(&b,&fade)))return false;
    std::ifstream f(std::filesystem::u8path(wav),std::ios::binary);std::string d{std::istreambuf_iterator<char>(f),{}};fire={{236,0},{247,2},{258,3},{269,1}};all=286;dark=16;glow=70;pcm.clear();
    for(size_t a=12;a+8<=d.size();){uint32_t n;memcpy(&n,d.data()+a+4,4);const size_t have=std::min<size_t>(n,d.size()-a-8);const char*p=d.data()+a+8;
      if(!d.compare(a,4,"data")){pcm.resize(have/4*2);memcpy(pcm.data(),p,pcm.size()*2);}
      if(!d.compare(a,4,"plug")&&have>=16){std::vector<float>v(have/4);memcpy(v.data(),p,v.size()*4);const size_t k=(size_t)std::clamp(v[0],0.f,64.f);if(v.size()>=k*2+4){fire.clear();for(size_t i=0;i<k;i++)fire.push_back({v[1+i*2],(int)v[2+i*2]&3});all=v[k*2+1];dark=std::max(1.f,v[k*2+2]);glow=std::max(1.f,v[k*2+3]);}}
      a+=8+(size_t)n+(n&1);}
    fed=0;drawn=0;skip=false;t0=seconds();on=true;return true;}
  bool over()const{return skip||at()>=LAST;}
  // A tenth of a second of sound lies ready; after its end silence, so nothing runs dry
  void feed(Sound&s){if(s.waiting()<4410&&fed<pcm.size()/2){size_t n=std::min<size_t>(4410,pcm.size()/2-fed);s.feed(pcm.data()+fed*2,n);fed+=n;}else if(s.waiting()<4410){static const int16_t still[4410*2]{};s.feed(still,4410);}}
  void end(){on=false;icon=bar=white=Sprite{};for(auto&p:plug)p=Sprite{};soft.Reset();fade.Reset();pcm.clear();pcm.shrink_to_fit();}
  void draw(ID3D11RenderTargetView*v,float W,float H){
    static const double DOWN[][2]={{157,0},{161,.201},{166,.485},{170,.746},{173,.962},{174,1},{184,1},{187,.95},{189,.905},{191,.867},{193,.833},{196,.822},{198,.83},{200,.848},{202,.871},{204,.894},{206,.92},{208,.951},{210,.985},{211,1}},
      TALL[][2]={{173,1},{174,1},{175,.8},{176,.65},{177,.57},{178,.55},{180,.67},{182,.87},{184,1.13},{186,1.28},{187,1.3},{189,1.17},{191,1.02},{193,.89},{196,.87},{199,1.04},{202,1.13},{205,1.11},{208,1},{211,.93},{214,.85},{216,.91},{218,1.02},{221,1.13},{224,1.09},{227,.98},{231,.92},{235,.98},{238,1.02},{242,1}};
    const double f=at(),g=f<150?std::clamp((f-118)/31,0.,1.):f<439?1:std::max(0.,1-(f-438)/32),gone=1-std::clamp((f-395)/40,0.,1.),FLOOR=700,SIZE=450*256/228.;drawn++;
    const float c=float(248*g/255),ground[4]={c,c,c,1};ctx->ClearRenderTargetView(v,ground);if(f<157||gone<=0)return;
    const double S=std::min(H/1080.,W/800.),X=W/2,Y=(H-1080*S)/2,low=curve(DOWN,f)*FLOOR,t=1+(curve(TALL,f)-1)*.75,w=1-(t-1)*.35,sx=SIZE/1024*w,sy=SIZE/1024*t; // 968: lower edge of the drawing in its square
    ctx->OMSetRenderTargets(1,&v,nullptr);ctx->OMSetDepthStencilState(noDepth.Get(),0);ctx->RSSetState(raster.Get());ctx->IASetInputLayout(nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vs.Get(),nullptr,0);ctx->GSSetShader(nullptr,nullptr,0);ctx->PSSetShader(ps.Get(),nullptr,0);ctx->PSSetSamplers(0,1,soft.GetAddressOf());
    auto quad=[&](const Sprite&s,double x,double y,double w,double h,double a){D3D11_VIEWPORT p{float(X+x*S),float(Y+y*S),float(w*S),float(h*S),0,1};const float k=float(a),q[4]={k,k,k,k};ctx->OMSetBlendState(fade.Get(),q,~0u);ctx->RSSetViewports(1,&p);ctx->PSSetShaderResources(0,1,s.v.GetAddressOf());ctx->Draw(3,0);};
    quad(icon,-512*sx,low-968*sy,1024*sx,1024*sy,1);
    for(int n=0;n<4;n++){double a=0;for(auto&[from,which]:fire)if(which==n&&f>=from)a=std::max(0.,1-(f-from)/dark);if(f>=all)a=std::pow(std::max(0.,1-(f-all)/glow),1.5);
      const int k=(int)std::lround(a*16);if(k>0)quad(plug[k-1],-94*sx,low+(std::round((54+n*49.3)*4)-98-968)*sy,188*sx,196*sy,1);}
    if(const double a=std::clamp((f-206)/10,0.,1.);a>0){const double w=std::round(SIZE*240/256);quad(bar,-w/2,FLOOR+34,w,w*bar.h/bar.w,a);}
    if(gone<1){D3D11_VIEWPORT p{0,0,W,H,0,1};const float k=float(1-gone),q[4]={k,k,k,k};ctx->OMSetBlendState(fade.Get(),q,~0u);ctx->RSSetViewports(1,&p);ctx->PSSetShaderResources(0,1,white.v.GetAddressOf());ctx->Draw(3,0);}
    ctx->OMSetBlendState(opaque.Get(),nullptr,~0u);ID3D11ShaderResourceView*z=nullptr;ctx->PSSetShaderResources(0,1,&z);ID3D11RenderTargetView*n=nullptr;ctx->OMSetRenderTargets(1,&n,nullptr);}
};
static Intro intro;
