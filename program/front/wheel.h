#pragma once
// A steering wheel through DirectInput, with the forces the game sends to the cabinet's wheel motor. Which axis and button is what is asked once and kept in save/wheel.txt.
#ifdef _WIN32
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#else
#include "win.h"
#include <SDL.h>
#endif
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <functional>
#include <cmath>
#include <algorithm>
extern void(*idasForce)(int kind,float a,float b,unsigned ms);
class Wheel{
#ifndef _WIN32
#include "linux/wheel_device.h"
#else
  HWND win;std::string file;IDirectInput8A*di=nullptr;IDirectInputDevice8A*d=nullptr;IDirectInputEffect*fx[4]{};DIJOYSTATE2 s{};bool forces=false;int again=0;
  struct Axis{int n=-1;double rest=32767,full=65535;};std::map<std::string,Axis>axes;std::map<std::string,int>buttons;
  static bool isXbox(const DIDEVICEINSTANCEA*i){UINT n=0;GetRawInputDeviceList(nullptr,&n,sizeof(RAWINPUTDEVICELIST));std::vector<RAWINPUTDEVICELIST>l(n);if(!n||GetRawInputDeviceList(l.data(),&n,sizeof(RAWINPUTDEVICELIST))==(UINT)-1)return false;
    for(auto&r:l){RID_DEVICE_INFO f{sizeof f};UINT z=sizeof f;if(r.dwType!=RIM_TYPEHID||GetRawInputDeviceInfoA(r.hDevice,RIDI_DEVICEINFO,&f,&z)==(UINT)-1)continue;if(MAKELONG(f.hid.dwVendorId,f.hid.dwProductId)!=(LONG)i->guidProduct.Data1)continue;char p[512]{};z=511;GetRawInputDeviceInfoA(r.hDevice,RIDI_DEVICENAME,p,&z);if(strstr(p,"IG_"))return true;}return false;}
  LONG raw(int n)const{const LONG*a[]={&s.lX,&s.lY,&s.lZ,&s.lRx,&s.lRy,&s.lRz,&s.rglSlider[0],&s.rglSlider[1]};return n<0||n>7?32767:*a[n];}
  bool button(int n)const{return s.rgbButtons[n]&0x80;}int pov()const{return(s.rgdwPOV[0]&0xffff)==0xffff?-1:(int)s.rgdwPOV[0];}
#endif
  double part(const char*k)const{auto i=axes.find(k);if(i==axes.end()||i->second.n<0)return 0;auto&a=i->second;double w=a.full-a.rest;return fabs(w)<1000?0:std::clamp((raw(a.n)-a.rest)/w,-1.0,1.0);}
  bool on(const char*k)const{auto i=buttons.find(k);return i!=buttons.end()&&(i->second>=0&&i->second<128?button(i->second):i->second>=1000&&pov()==i->second-1000);}
#ifdef _WIN32
  bool read(){if(!d)return false;d->Poll();HRESULT h=d->GetDeviceState(sizeof s,&s);if(FAILED(h)){if(--again<0){again=60;d->Acquire();}return false;}return true;}
  void open(){
    if(!di&&FAILED(DirectInput8Create(GetModuleHandle(nullptr),DIRECTINPUT_VERSION,IID_IDirectInput8A,(void**)&di,nullptr)))return;
    di->EnumDevices(DI8DEVCLASS_GAMECTRL,[](const DIDEVICEINSTANCEA*i,void*p)->BOOL{auto*w=(Wheel*)p;if(isXbox(i))return DIENUM_CONTINUE;bool wheel=GET_DIDEVICE_TYPE(i->dwDevType)==DI8DEVTYPE_DRIVING;if(w->d&&!wheel)return DIENUM_CONTINUE;
      IDirectInputDevice8A*n=nullptr;if(FAILED(w->di->CreateDevice(i->guidInstance,&n,nullptr)))return DIENUM_CONTINUE;if(w->d)w->d->Release();w->d=n;w->name=i->tszProductName;w->real=wheel;return wheel?DIENUM_STOP:DIENUM_CONTINUE;},this,DIEDFL_ATTACHEDONLY);
    if(!d)return;d->SetDataFormat(&c_dfDIJoystick2);if(FAILED(d->SetCooperativeLevel(win,DISCL_EXCLUSIVE|DISCL_BACKGROUND)))d->SetCooperativeLevel(win,DISCL_NONEXCLUSIVE|DISCL_BACKGROUND);
    DIPROPRANGE r{{sizeof r,sizeof(DIPROPHEADER),0,DIPH_DEVICE},0,65535};d->SetProperty(DIPROP_RANGE,&r.diph);DIDEVCAPS c{sizeof c};d->GetCapabilities(&c);forces=c.dwFlags&DIDC_FORCEFEEDBACK;
    if(forces){DIPROPDWORD a{{sizeof a,sizeof(DIPROPHEADER),0,DIPH_DEVICE},DIPROPAUTOCENTER_OFF};d->SetProperty(DIPROP_AUTOCENTER,&a.diph);}
    d->Acquire();if(forces)d->SendForceFeedbackCommand(DISFFC_SETACTUATORSON);}
#endif
  void load(){std::ifstream f(file);std::string k,what;while(f>>what>>k){if(what=="axis"){Axis a;f>>a.n>>a.rest>>a.full;axes[k]=a;}else{int b;f>>b;buttons[k]=b;}}}
#ifdef _WIN32
  void effect(int k,const GUID&g,void*p,DWORD n,DWORD time){
    if(!d||!forces)return;DWORD ax=DIJOFS_X;LONG dir=0;auto i=axes.find("steer");if(i!=axes.end()&&i->second.n==1)ax=DIJOFS_Y;DIEFFECT e{sizeof e};e.dwFlags=DIEFF_CARTESIAN|DIEFF_OBJECTOFFSETS;e.dwDuration=time;e.dwGain=DI_FFNOMINALMAX;e.dwTriggerButton=DIEB_NOTRIGGER;e.cAxes=1;e.rgdwAxes=&ax;e.rglDirection=&dir;e.cbTypeSpecificParams=n;e.lpvTypeSpecificParams=p;
    if(!fx[k]){if(FAILED(d->CreateEffect(g,&e,&fx[k],nullptr))){fx[k]=nullptr;return;}fx[k]->Start(1,0);}else fx[k]->SetParameters(&e,DIEP_TYPESPECIFICPARAMS|DIEP_DURATION|DIEP_START);}
#endif
public:
  double scale=1;bool turned=false; // from the settings
  void search(){if(!d)open();}
#ifdef _WIN32
  void hold(bool on){if(d&&forces)d->SendForceFeedbackCommand(on?DISFFC_PAUSE:DISFFC_CONTINUE);}
#endif
  std::string name;bool real=false;double steer=0,gas=0,brake=0;bool up=0,dn=0,view=0,start=0,coin=0,card=0;
  Wheel(HWND w,const std::string&f):win(w),file(f){open();load();}
  bool present()const{return d;}bool ready()const{return d&&axes.count("steer");}bool hasForces()const{return forces;}
  void poll(){if(!read())return;steer=part("steer");gas=std::max(0.0,part("gas"));brake=std::max(0.0,part("brake"));up=on("up");dn=on("down");view=on("view");start=on("start");coin=on("coin");card=on("card");}
#ifdef _WIN32
  // kind 0 push (a: -1..1), 1 damper (a strength, b slope), 2 spring to the middle (a strength), 3 shaking (a strength, b times a second, for ms), 4 all off
  void force(int k,float a,float b,unsigned ms){
    if(!forces)return;auto lim=[this](double x){return(LONG)std::clamp(x*10000*scale,-10000.0,10000.0);};
    if(k==0){DICONSTANTFORCE f{turned?-lim(a):lim(a)};effect(0,GUID_ConstantForce,&f,sizeof f,INFINITE);}
    else if(k==1){DICONDITION c{0,lim(b),lim(b),(DWORD)abs(lim(a)),(DWORD)abs(lim(a)),0};effect(1,GUID_Damper,&c,sizeof c,INFINITE);}
    else if(k==2){DICONDITION c{0,lim(b),lim(b),(DWORD)abs(lim(a)),(DWORD)abs(lim(a)),0};effect(2,GUID_Spring,&c,sizeof c,INFINITE);}
    else if(k==3){DIPERIODIC p{(DWORD)abs(lim(a)),0,0,(DWORD)(b>0?DI_SECONDS/b:DI_SECONDS)};effect(3,GUID_Sine,&p,sizeof p,ms*1000);}
    else for(auto*e:fx)if(e)e->Stop();}
#endif
  // Asks for each control in turn. tell() shows a line in the window, alive() keeps the window going and says whether to go on.
  void learn(const std::function<void(const std::string&)>&tell,const std::function<bool()>&alive){
    if(!d)return;auto wait=[&](int ms){for(int i=0;i<ms/10&&alive();i++){Sleep(10);read();}};axes.clear();buttons.clear();
    tell("Let go of the wheel and the pedals.");wait(2500);LONG rest[8];for(int i=0;i<8;i++)rest[i]=raw(i);
    auto axis=[&](const char*k,const std::string&t,std::vector<int>taken)->bool{tell(t);int best=-1;LONG most=0;while(alive()){Sleep(10);if(!read())continue;if(GetAsyncKeyState(VK_SPACE)&0x8000){wait(400);return true;}for(int i=0;i<8;i++){if(std::count(taken.begin(),taken.end(),i))continue;LONG m=labs(raw(i)-rest[i]);if(m>18000&&m>most){most=m;best=i;}}if(best>=0)break;}if(best<0)return false;
      LONG end=raw(best);for(int i=0;i<150&&alive();i++){Sleep(10);read();if(labs(raw(best)-rest[best])>labs(end-rest[best]))end=raw(best);}axes[k]={best,(double)rest[best],(double)end};tell("Good. Let go again.");wait(1500);return true;};
    auto undo=[&]{axes.clear();buttons.clear();load();};if(!axis("steer","Turn the wheel all the way to the RIGHT.",{})){undo();return;}int a=axes["steer"].n;axis("gas","Press the ACCELERATOR all the way down.",{a});int g=axes.count("gas")?axes["gas"].n:-1;
    // some wheels put both pedals on one axis, each in its own direction
    axis("brake","Press the BRAKE all the way down.",{a});if(g>=0&&axes.count("brake")&&axes["brake"].n==g&&(axes["brake"].full>axes["brake"].rest)==(axes["gas"].full>axes["gas"].rest))axes.erase("brake");
    for(auto&q:std::vector<std::pair<const char*,const char*>>{{"up","SHIFT UP"},{"down","SHIFT DOWN"},{"view","CHANGE VIEW"},{"start","START"},{"coin","INSERT COIN"},{"card","INSERT CARD"}}){
      tell(std::string("Press the button for ")+q.second+".  (Space bar: none)");int b=-1;while(alive()&&b<0){Sleep(10);if(GetAsyncKeyState(VK_SPACE)&0x8000){wait(400);break;}if(!read())continue;for(int i=0;i<128;i++)if(button(i))b=i;if(pov()>=0)b=1000+pov();}
      if(b>=0)buttons[q.first]=b;while(alive()&&read()&&b>=0&&(b<128?button(b):pov()>=0))Sleep(10);}
    if(!alive()){undo();return;}
    std::ofstream f(file);for(auto&x:axes)f<<"axis "<<x.first<<" "<<x.second.n<<" "<<x.second.rest<<" "<<x.second.full<<"\n";for(auto&x:buttons)f<<"button "<<x.first<<" "<<x.second<<"\n";tell("Done.");wait(800);}
#ifdef _WIN32
  ~Wheel(){for(auto*e:fx)if(e){e->Stop();e->Release();}if(d){d->Unacquire();d->Release();}if(di)di->Release();}
#endif
};
