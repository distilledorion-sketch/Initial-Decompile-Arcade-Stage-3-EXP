#pragma once
// The painter: a thread of its own that shows the game as often as the settings ask for. The board goes on in its own time (59.79 steps a second, by its sound);
// between two of its steps everything stands where it would be at that moment (idas_scene.cpp). Whoever wants the graphics card or what is on the screen holds IdasHold.
#include <atomic>
#include <thread>
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
static double seconds(){static const double f=[]{LARGE_INTEGER F;QueryPerformanceFrequency(&F);return 1./F.QuadPart;}();LARGE_INTEGER n;QueryPerformanceCounter(&n);return n.QuadPart*f;}
#include "intro.h"
// Waits until a moment, exactly, but without keeping a processor busy for longer than needed
struct Waiter{
#ifndef _WIN32
  void until(double t){for(;;){double left=t-seconds();if(left<=0)return;if(left>.00015){timespec d{(time_t)(left-.0001),0};d.tv_nsec=long(std::fmod(left-.0001,1.)*1e9);nanosleep(&d,nullptr);}else YieldProcessor();}}
};
#else
  HANDLE timer=CreateWaitableTimerExW(nullptr,nullptr,2/*high resolution*/,TIMER_ALL_ACCESS);bool fine=timer;
  Waiter(){if(!timer)timer=CreateWaitableTimerW(nullptr,FALSE,nullptr);}
  void until(double t){const double margin=fine?.0006:.0016;for(;;){double left=t-seconds();if(left<=0)return;if(left>margin){LARGE_INTEGER d;d.QuadPart=-(LONGLONG)((left-margin)*1e7)-1;SetWaitableTimer(timer,&d,0,nullptr,nullptr,FALSE);WaitForSingleObject(timer,1000);}else YieldProcessor();}}
};
#endif
class Painter{
  std::thread thread;std::atomic<bool>on{false};
  std::shared_ptr<IdasScene>front,next;
  double place=0,at=0,length=1/59.79,lag=.006;long lastStep=-1;double lastTime=0;
  // Where the game is at the moment `now`, counted in steps. The board's steps do not come evenly; what is shown must
  void follow(double now){
    std::shared_ptr<IdasScene>s;{std::lock_guard<std::mutex>l(idasReadyLock);s=idasReady;}
    place+=(now-at)/length;at=now;
    if(s&&s!=(next?next:front)){
      if(lastStep>=0&&s->step>lastStep&&s->step-lastStep<4){double l=(s->time-lastTime)/(s->step-lastStep);if(l>.014&&l<.020)length+=(l-length)*.01;}
      lastStep=s->step;lastTime=s->time;
      const double late=std::clamp(s->shown-s->time+.0007,.002,.014);lag=late>lag?lag+(late-lag)*.3:lag+(late-lag)*.004;
      if(next)front=next;if(front)next=s;else front=s;}
    if(!front)return;
    const double due=lastStep-1+(now-lastTime-lag)/length,off=due-place;   // step n is walked through while place goes from n-1 to n
    if(std::abs(off)>2.5)place=due;else place+=off*std::min(1.,(now-moved)*4);moved=now;
    place=std::min(place,(double)lastStep+.5);
    if(next&&(place>=next->step-1||next->step<front->step)){front=next;next=nullptr;}
  }
  double moved=0;
  // How long the card takes for a picture, and how many are still waiting for it
  struct One{ComPtr<ID3D11Query>all,from,to;bool open=false;};std::array<One,6>ring;int write=0;
  int waitingFor(){IdasHold h;int n=0;for(auto&o:ring)if(o.open){D3D11_QUERY_DATA_TIMESTAMP_DISJOINT j;UINT64 a,b;if(ctx->GetData(o.all.Get(),&j,sizeof j,D3D11_ASYNC_GETDATA_DONOTFLUSH)!=S_OK||ctx->GetData(o.from.Get(),&a,8,1)!=S_OK||ctx->GetData(o.to.Get(),&b,8,1)!=S_OK){n++;continue;}
      o.open=false;if(!j.Disjoint&&b>a){float ms=float(double(b-a)*1000/j.Frequency);card=card*.9f+ms*.1f;if(record)cards.push_back(ms);judge(ms);}}return n;}
  int seen=0,slow=0,turns=0,longer=0;double lastDid=0;bool owed=false;
  void judge(float ms){if(rest>0){rest--;seen=slow=0;return;}seen++;if(ms>budget)slow++;if(seen>=60){if(slow>=40)tooSlow=true;seen=slow=0;}}
  void run(){
    SetThreadDescription(GetCurrentThread(),L"painter");Waiter wait;double tick=seconds(),second=tick;long shownThen=0;at=moved=tick;
    std::shared_ptr<IdasScene>drawn;double drawnAt=-1;int W=0,H=0;double lastShow=0;double refresh=1/60.,vtick=0;bool wasScreen=false;
    while(on){
      const bool quiet=calm&&!menu.shown;const int rate=intro.on?0:quiet?10:(::rateNow());const bool screen=rate==0;double now=seconds();
      if(now-asked>1){asked=now;hertz=screenRate();refresh=1/hertz;}
      budget=float(950/std::min(screen?1e9:rate,std::max(60.,(double)hertz)));  // what the screen cannot show is not worth a coarser picture
      // 1. When is the next picture due?
      if(screen){
#ifndef _WIN32
        if(!wasScreen)vtick=0;if(vtick>0)wait.until(vtick+refresh);owed=true;now=seconds(); // here the clock leads, and the picture library waits for the screen
#else
        if(!wasScreen){while(WaitForSingleObject(latch,0)==WAIT_OBJECT_0);vtick=0;}
        // Windows says when it can take a picture. If the last time was not used, it will not say so again: then the clock does it
        if(owed&&vtick>0)wait.until(vtick+refresh);else WaitForSingleObject(latch,100);owed=true;now=seconds();
#endif
        // Windows calls a little early or late; the screen itself does not. Follow it evenly
        if(vtick==0||now-vtick>refresh*8)vtick=now;else{double n=std::max(1.,std::round((now-vtick)/refresh));vtick+=n*refresh;double e=now-vtick;if(std::abs(e)>refresh*.6)vtick=now;else vtick+=e*.05;}
        tick=vtick;
      }else if(rate>5000)tick=now;
      else if(rate==60&&!quiet){   // no interpolation: every picture of the game once, evenly by the time it stands for
        double due=0;{std::unique_lock<std::mutex>l(idasReadyLock);auto fresh=[&]{return idasReady&&idasReady!=drawn;};if(fresh()||idasReadyNew.wait_for(l,std::chrono::milliseconds(25),fresh))due=idasReady->time;}
        now=seconds();if(due>0&&due+lag>now&&due+lag<now+.02)wait.until(due+lag);tick=now=seconds();}
      else{tick+=1./rate;if(tick<now-2./rate||tick>now+2./rate)tick=now;wait.until(tick);}
      wasScreen=screen;if(!screen)owed=false;
      while(on&&waitingFor()>=2){if(rate>5000)YieldProcessor();else SwitchToThread();if(seconds()-now>.25)break;}   // a card that is behind is not given more
      if(!screen&&rate>5000)tick=seconds();
      while(idasWanted>0)SwitchToThread();
      // 2. Draw it
      follow(tick);bool did=false;
      {IdasHold h;h.done();
        const bool live=menu.shown||picker||!message.empty()||intro.on;const bool smooth=interpolates();
        double t=1;if(front&&smooth&&!front->cut)t=std::clamp(place-(front->step-1),0.,1.);
        std::shared_ptr<IdasScene>s=front;if(!smooth){std::lock_guard<std::mutex>l(idasReadyLock);s=idasReady;}
        RECT r;GetClientRect(win,&r);
        const bool fresh=intro.on||s!=drawn||t!=drawnAt||r.right!=W||r.bottom!=H||redraw.exchange(false)||rateText!=::rate;
        if((fresh||(live&&now-lastShow>1/125.)||now-lastShow>.25)&&!IsIconic(win)&&(s||live)){
          One&o=ring[write];const bool measure=!o.open;
          if(measure){if(!o.all){D3D11_QUERY_DESC d{D3D11_QUERY_TIMESTAMP_DISJOINT};dev->CreateQuery(&d,&o.all);d.Query=D3D11_QUERY_TIMESTAMP;dev->CreateQuery(&d,&o.from);dev->CreateQuery(&d,&o.to);}ctx->Begin(o.all.Get());ctx->End(o.from.Get());}
          if(s){if(s!=drawn||t!=drawnAt)idasDraw(*s,t,dev.Get(),ctx.Get());picture=s->picture.get();}
          {ComPtr<ID3D11Texture2D>b;if(SUCCEEDED(chain->GetBuffer(0,IID_PPV_ARGS(&b))))drawTo(b.Get());}
          if(measure){ctx->End(o.to.Get());ctx->End(o.all.Get());o.open=true;write=(write+1)%ring.size();}
          drawn=s;drawnAt=t;W=r.right;H=r.bottom;lastShow=now;rateText=::rate;did=true;
        }
      }
      // 3. Show it
      if(did){
        const int sync=conf["vsync"];const bool wantsScreen=screen||(sync==1&&rate<=hertz+1);HRESULT q;
        do{{IdasHold h;h.done();q=chain->Present(wantsScreen&&sync!=2,DXGI_PRESENT_DO_NOT_WAIT|(sync==2&&tearing?DXGI_PRESENT_ALLOW_TEARING:0));}if(q==DXGI_ERROR_WAS_STILL_DRAWING){if(seconds()-now>.1){missed++;break;}while(idasWanted>0)SwitchToThread();if(rate>5000)YieldProcessor();else Sleep(0);}}while(q==DXGI_ERROR_WAS_STILL_DRAWING&&on);
        // One picture at a time has the least delay. If the card and Windows together then miss every other turn of the screen, one more may wait
        if(screen){owed=false;const double n=seconds();if(lastDid>0){turns++;longer+=n-lastDid>refresh*1.5;}lastDid=n;if(turns>=60){if(longer>=12&&depth<2){IdasHold h;ComPtr<IDXGISwapChain2>c;if(SUCCEEDED(chain.As(&c))&&SUCCEEDED(c->SetMaximumFrameLatency(2)))depth=2;}turns=longer=0;}}
        shown++;if(record){double n=seconds();times.push_back({tick,n,place});}
      }else{lastDid=0;if(!screen&&rate>240)Sleep(1);}
      if(now-second>=1){pictures=int(std::lround((shown-shownThen)/(now-second)));shownThen=shown;second=now;}
    }
  }
  double asked=-9;std::string rateText;
public:
  HANDLE latch=nullptr;std::atomic<int>depth{1};std::atomic<bool>redraw{false},tooSlow{false},calm{false};std::atomic<int>rest{120};std::atomic<double>hertz{60};std::atomic<float>card{0},budget{16};std::atomic<int>pictures{0};std::atomic<long>shown{0},missed{0};
  bool record=false;struct Time{double due,shown,place;};std::vector<Time>times;std::vector<float>cards;
#ifndef _WIN32
  static double screenRate(){return idasScreenRate(win);}
#else
  static double screenRate(){MONITORINFOEXA i{};i.cbSize=sizeof i;DEVMODEA m{};m.dmSize=sizeof m;if(GetMonitorInfoA(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&i)&&EnumDisplaySettingsA(i.szDevice,ENUM_CURRENT_SETTINGS,&m)&&m.dmDisplayFrequency>1)return m.dmDisplayFrequency==59||m.dmDisplayFrequency==119||m.dmDisplayFrequency==143?m.dmDisplayFrequency+1:m.dmDisplayFrequency;return 60;}
#endif
  // Is there anything to put between the steps? Not at the cabinet's own rate
  bool interpolates()const{const int r=::rateNow();return r==0||r>60;}
  void start(){on=true;thread=std::thread([this]{run();});}
  void stop(){if(!on)return;on=false;thread.join();front=next=nullptr;for(auto&o:ring)o={};}
  bool running()const{return on;}
};
