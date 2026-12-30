#pragma once
// Sound output: the board's 44.1 kHz samples go unchanged into a queue that a separate high priority thread feeds to Windows.
#ifdef _WIN32
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <avrt.h>
#else
#include <SDL.h>
#endif
#include <thread>
#include <mutex>
#include <vector>
#include <atomic>
#include <string>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <algorithm>
class Sound{
  static constexpr double TARGET=44100*.040; // how much must be waiting at the moment a frame begins; loading steps deliver up to 50 ms at once and must not count as "too full"
  std::vector<int16_t> q=std::vector<int16_t>(44100*2);size_t r=0,w=0,n=0;std::mutex m;std::thread t;std::atomic<bool> on{false};uint64_t total=0;FILE* wav=nullptr;uint32_t wavBytes=0;std::vector<int16_t>kept;std::atomic<int> dry{0};uint64_t dryAt[64]{};int16_t last[2]{};std::atomic<bool> filled{false};double level=TARGET;
public:
  std::atomic<float> gain{1};std::atomic<bool> hold{false};bool drop=false; // volume; the game stands still; start-up in a hurry
  bool mute=false;                                                       // tests on a PC somebody is using: all as usual, only silent
  void record(const std::string& p){wav=fopen(p.c_str(),"wb");kept.reserve(44100*2*400);}
  void put(const int16_t* s,size_t c){total+=c;if(wav){kept.insert(kept.end(),s,s+c*2);wavBytes+=(uint32_t)c*4;}if(!on||drop)return;std::lock_guard<std::mutex> l(m);size_t cap=q.size()/2;for(size_t i=0;i<c&&n<cap;++i){q[w*2]=s[i*2];q[w*2+1]=s[i*2+1];w=(w+1)%cap;++n;}}
  // Sound that is not the game's (start-up animation): no part of its clock
  void feed(const int16_t*s,size_t c){if(!on)return;std::lock_guard<std::mutex>l(m);const size_t cap=q.size()/2;for(size_t i=0;i<c&&n<cap;++i){q[w*2]=s[i*2];q[w*2+1]=s[i*2+1];w=(w+1)%cap;++n;}}
  void clear(){std::lock_guard<std::mutex>l(m);r=w=n=0;filled=false;level=TARGET;}
  uint64_t made()const{return total;}int gaps()const{return dry;}uint64_t gapAt(int k)const{return dryAt[k];}size_t waiting(){std::lock_guard<std::mutex>l(m);return n;}
  double before=TARGET;
  void begin(){std::lock_guard<std::mutex> l(m);before=(double)n;}
  double trim(){if(!on||!filled){level=TARGET;return 0;}level+=(before-level)*.05;double e=(TARGET-level)/44100;return std::clamp(e*.03,-.0002,.0002)+(before<TARGET*.5?.001:0);}
#ifndef _WIN32
  SDL_AudioDeviceID device=0;
  bool start(){
    if(SDL_InitSubSystem(SDL_INIT_AUDIO))return false;SDL_AudioSpec a{},b{};a.freq=44100;a.format=AUDIO_S16SYS;a.channels=2;a.samples=512;a.userdata=this;
    a.callback=[](void*u,Uint8*b,int bytes){auto&s=*(Sound*)u;auto*p=(int16_t*)b;const size_t n=bytes/4;s.fill(p,n);const float g=s.gain;if(g!=1)for(size_t i=0;i<n*2;i++)p[i]=(int16_t)std::lround(p[i]*g);if(s.mute)memset(b,0,bytes);};
    on=true;device=SDL_OpenAudioDevice(nullptr,0,&a,&b,0);if(!device){on=false;return false;}SDL_PauseAudioDevice(device,0);return true;}
#else
  bool start(){
    on=true;std::atomic<int> ok{0};
    t=std::thread([this,&ok]{
      CoInitializeEx(nullptr,COINIT_MULTITHREADED);DWORD k=0;HANDLE pr=AvSetMmThreadCharacteristicsA("Pro Audio",&k);bool told=false;
      while(on){
        IMMDeviceEnumerator* e=nullptr;IMMDevice* d=nullptr;IAudioClient* c=nullptr;IAudioRenderClient* o=nullptr;HANDLE ev=CreateEvent(nullptr,FALSE,FALSE,nullptr);UINT32 size=0;
        WAVEFORMATEX f{WAVE_FORMAT_PCM,2,44100,176400,4,16,0};
        bool good=SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,IID_PPV_ARGS(&e)))&&SUCCEEDED(e->GetDefaultAudioEndpoint(eRender,eConsole,&d))&&SUCCEEDED(d->Activate(__uuidof(IAudioClient),CLSCTX_ALL,nullptr,(void**)&c))
          &&SUCCEEDED(c->Initialize(AUDCLNT_SHAREMODE_SHARED,AUDCLNT_STREAMFLAGS_EVENTCALLBACK|AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM|AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,300000,0,&f,nullptr))
          &&SUCCEEDED(c->SetEventHandle(ev))&&SUCCEEDED(c->GetBufferSize(&size))&&SUCCEEDED(c->GetService(IID_PPV_ARGS(&o)))&&SUCCEEDED(c->Start());
        if(!told){ok=good?1:-1;told=true;}
        while(on&&good){
          if(WaitForSingleObject(ev,500)!=WAIT_OBJECT_0)break;
          UINT32 used;if(FAILED(c->GetCurrentPadding(&used)))break;UINT32 want=size-used;if(!want)continue;BYTE* b;if(FAILED(o->GetBuffer(want,&b)))break;fill((int16_t*)b,want);{float g=gain;if(g!=1)for(UINT32 i=0;i<want*2;i++)((int16_t*)b)[i]=(int16_t)std::lround(((int16_t*)b)[i]*g);}if(mute)memset(b,0,want*4);o->ReleaseBuffer(want,0);
        }
        if(c)c->Stop();if(o)o->Release();if(c)c->Release();if(d)d->Release();if(e)e->Release();CloseHandle(ev);if(on)Sleep(300); // the sound device changed or vanished: open the new default one
      }
      if(pr)AvRevertMmThreadCharacteristics(pr);
    });
    while(!ok)Sleep(1);return ok>0;
  }
#endif
  void fill(int16_t* b,size_t c){
    std::lock_guard<std::mutex> l(m);size_t cap=q.size()/2;
    if(hold){for(size_t i=0;i<c*2;++i){last[i&1]=(int16_t)(last[i&1]*.98);b[i]=last[i&1];}return;}
    if(!filled){if(n<(size_t)TARGET){for(size_t i=0;i<c*2;++i)b[i]=0;return;}filled=true;}
    for(size_t i=0;i<c;++i){
      if(n){last[0]=q[r*2];last[1]=q[r*2+1];r=(r+1)%cap;--n;}
      else{if(filled){int k=dry++;if(k<64)dryAt[k]=total;filled=false;}last[0]=(int16_t)(last[0]*.98);last[1]=(int16_t)(last[1]*.98);}
      b[i*2]=last[0];b[i*2+1]=last[1];
    }
  }
  void stop(){
    on=false;if(t.joinable())t.join();
#ifndef _WIN32
    if(device){SDL_CloseAudioDevice(device);device=0;}
#endif
    if(wav){uint32_t v[11]={0x46464952,wavBytes+36,0x45564157,0x20746d66,16,0x00020001,44100,176400,0x00100004,0x61746164,wavBytes};fwrite(v,4,11,wav);fwrite(kept.data(),2,kept.size(),wav);fclose(wav);wav=nullptr;}
  }
};
