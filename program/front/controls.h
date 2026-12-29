#pragma once
// Cabinet controls: wheel, accelerator, brake, shifter, view change, start, coin, card slot, test and service.
#include <functional>
#include <xinput.h>
#include <map>
#include <set>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include "libretro.h"
#include "wheel.h"
#include "settings.h"
extern unsigned idasPanel[2];
class Controls{
  HWND win;bool scripted=false;double wheel=0;int steer=0,gas=0,brake=0;uint16_t down=0;XINPUT_STATE x{};DWORD pad=99;int retry=0;
  struct Ev{long at;std::string key;double v;int code;std::string name;};std::vector<Ev> ev;size_t next=0;std::map<std::string,double> held;std::set<long> shots;
  static uint16_t bit(int i){return uint16_t(1u<<i);}
  bool fake=false;std::set<int> fakeKeys;XINPUT_GAMEPAD fakePad{}; // test runs press keys and pad buttons without a window in front
  bool key(int k)const{return k>0&&(fake?fakeKeys.count(k)>0:(GetAsyncKeyState(k)&0x8000)!=0);}
  std::set<long> looks;
public:
  // The makers' panel: two joysticks with START and four SHOT buttons each. Script names: p1up p1down p1left p1right p1start p1a..p1d, the same with p2
  bool desk=false;
  static const std::vector<std::pair<std::string,unsigned>>&deskKeys(){static const std::vector<std::pair<std::string,unsigned>>k={{"up",1<<13},{"down",1<<12},{"left",1<<11},{"right",1<<10},{"start",1<<15},{"a",1<<9},{"b",1<<8},{"c",1<<7},{"d",1<<6}};return k;}
  void panel(){
    static const int keys[2][9]={{VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT,VK_RETURN,'A','S','D','F'},{'I','K','J','L',VK_BACK,'Q','W','E','R'}};
    static const WORD but[2][9]={{XINPUT_GAMEPAD_DPAD_UP,XINPUT_GAMEPAD_DPAD_DOWN,XINPUT_GAMEPAD_DPAD_LEFT,XINPUT_GAMEPAD_DPAD_RIGHT,XINPUT_GAMEPAD_START,XINPUT_GAMEPAD_A,XINPUT_GAMEPAD_B,XINPUT_GAMEPAD_X,XINPUT_GAMEPAD_Y},{0,0,0,0,XINPUT_GAMEPAD_BACK,XINPUT_GAMEPAD_LEFT_SHOULDER,XINPUT_GAMEPAD_RIGHT_SHOULDER,XINPUT_GAMEPAD_LEFT_THUMB,XINPUT_GAMEPAD_RIGHT_THUMB}};
    const bool here=(!scripted||fake)&&this->here()&&!hold,have=here&&pad<4;auto&g=x.Gamepad;const bool stick[4]={g.sThumbRY>16000,g.sThumbRY<-16000,g.sThumbRX<-16000,g.sThumbRX>16000};
    for(int p=0;p<2;p++){unsigned v=0;for(int i=0;i<9;i++){auto&k=deskKeys()[i];auto h=held.find((p?"p2":"p1")+k.first);if((h!=held.end()&&h->second)||(here&&key(keys[p][i])&&!(i==4&&key(VK_MENU)))||(have&&(g.wButtons&but[p][i]))||(have&&p&&i<4&&stick[i]))v|=k.second;}idasPanel[p]=v;}
    down&=bit(RETRO_DEVICE_ID_JOYPAD_SELECT)|bit(RETRO_DEVICE_ID_JOYPAD_L3)|bit(RETRO_DEVICE_ID_JOYPAD_R3);} // coin, test and service stay as they are
  double tryS=0,tryG=0,tryB=0; // as they are now, for the menu
  Wheel*rim=nullptr;void(*pilot)(long,double&,double&,double&)=nullptr;
  // Script lines: "<frame> <control> <value>"; controls: wheel gas brake (-1..1) up down view start coin card test service, and "shot"
  std::function<void(const std::string&,int)>change; // tests: "set NAME VALUE" in a script
  Controls(HWND w,const std::string& s):win(w){if(s.empty())return;scripted=true;std::ifstream f(s);std::string l;while(std::getline(f,l)){std::istringstream i(l);Ev e{};if(!(i>>e.at>>e.key))continue;if(e.key=="look"){looks.insert(e.at);continue;}if(e.key=="key"||e.key=="pad"||e.key=="mouse"){i>>e.code;fake=true;}if(e.key=="set")i>>e.name;if(e.key=="size")i>>e.code;if(!(i>>e.v))e.v=1;if(e.key=="shot")shots.insert(e.at);else ev.push_back(e);}std::stable_sort(ev.begin(),ev.end(),[](auto&a,auto&b){return a.at<b.at;});}
  bool look(long f){return looks.count(f);}bool scriptedKeys()const{return fake;}
  int mx=0,my=0,testFrames=0;bool blocked=false;bool hold=false;std::function<void()>menuButton; // hold: keys still down from the menu do not reach the game
  bool here()const{return fake||GetForegroundWindow()==win;}
  // The lines of the script up to this frame
  void events(long f){
    for(;next<ev.size()&&ev[next].at<=f;++next){auto&e=ev[next];
      if(e.key=="set"){if(change)change(e.name,(int)e.v);}else if(e.key=="size")SetWindowPos(win,nullptr,0,0,e.code,(int)e.v,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);else if(e.key=="small")ShowWindow(win,e.v?SW_SHOWMINNOACTIVE:SW_SHOWNOACTIVATE);else
      if(e.key=="key"){if(e.v){fakeKeys.insert(e.code);SendMessageA(win,WM_KEYDOWN,e.code,1);}else{fakeKeys.erase(e.code);SendMessageA(win,WM_KEYUP,e.code,1);}}
      else if(e.key=="mouse"){mx=e.code;my=(int)e.v;SendMessageA(win,WM_MOUSEMOVE,0,MAKELPARAM(mx,my));}else if(e.key=="button")SendMessageA(win,e.v?WM_LBUTTONDOWN:WM_LBUTTONUP,0,MAKELPARAM(mx,(int)my));
      else if(e.key=="pad"){auto&p=fakePad;int c=e.code;SHORT v=(SHORT)(e.v*32767);if(c<16)p.wButtons=WORD(e.v?p.wButtons|1<<c:p.wButtons&~(1<<c));else if(c<18)(c==16?p.bLeftTrigger:p.bRightTrigger)=(BYTE)(e.v*255);else{SHORT*a[]={&p.sThumbLX,&p.sThumbLY,&p.sThumbRX,&p.sThumbRY};*a[(c-18)/2]=(c&1)?v:SHORT(-v);}}
      else held[e.key]=e.v;}}
  bool readPad(){
    if(fake){x.Gamepad=fakePad;pad=0;return true;}bool have=pad<4&&XInputGetState(pad,&x)==ERROR_SUCCESS;
    if(!have){pad=99;if(--retry<0){retry=120;for(DWORD i=0;i<4;++i)if(XInputGetState(i,&x)==ERROR_SUCCESS){pad=i;have=true;break;}}}return have;}
  // How far one place of the pad is pressed, 0 to 1
  double place(int c)const{auto&p=x.Gamepad;if(c<0)return 0;if(c<16)return p.wButtons>>c&1;if(c<18)return(c==16?p.bLeftTrigger:p.bRightTrigger)/255.0;const SHORT a[]={p.sThumbLX,p.sThumbLY,p.sThumbRX,p.sThumbRY};double v=a[(c-18)/2]/32767.0,dead=conf["deadzone"]/100.0;if(!(c&1))v=-v;return v<=dead?0:std::min(1.0,(v-dead)/(1-dead));}
  std::vector<int> pressed(){std::vector<int>r;if(here()&&readPad())for(int c=0;c<26;c++)if(c!=10&&c!=11&&place(c)>.5)r.push_back(c);return r;}
  bool shot(long f){return shots.count(f);}
  void poll(long f){
    double s=0,g=0,b=0;bool up=0,dn=0,view=0,start=0,coin=0,card=0,test=0,serv=0;
    events(f);
    if(scripted&&!fake){
      auto h=[&](const char*k){auto i=held.find(k);return i==held.end()?0:i->second;};
      s=h("wheel");g=h("gas");b=h("brake");up=h("up");dn=h("down");view=h("view");start=h("start");coin=h("coin");card=h("card");test=h("test");serv=h("service");if(pilot)pilot(f,s,g,b);
    }else if(here()){
      auto k=[&](const char*n){int c=conf[std::string("key_")+n];return key(c)&&!(c==VK_RETURN&&key(VK_MENU));};
      double t=conf["turn"]/5.0,want=(k("right")?1:0)-(k("left")?1:0),step=(want?(want*wheel<0?.12:.045):.09)*t;wheel+=std::clamp(want-wheel,-step,step);s=wheel;
      g=k("gas");b=k("brake");up=k("up");dn=k("down");view=k("view");start=k("start");coin=k("coin");card=k("card");test=k("test");serv=k("service");
      bool have=readPad();
      if(have){
        auto p=[&](const char*n){return place(conf[std::string("pad_")+n]);};auto q=[&](const char*n){return p(n)>.5;};double a=p("right")-p("left");if(a)s=std::clamp(a,-1.0,1.0);
        g=std::max(g,p("gas"));b=std::max(b,p("brake"));up|=q("up");dn|=q("down");view|=q("view");start|=q("start");coin|=q("coin");card|=q("card");test|=q("test");serv|=q("service");
        bool free=!desk;for(auto&a:actions())free&=conf[std::string("pad_")+a.name]!=7;static bool was=true;bool r=free&&place(7);if(r&&!was&&menuButton)menuButton();was=r;
      }
      if(rim&&rim->ready()){rim->poll();if(!want&&!have){s=rim->steer;wheel=0;}g=std::max(g,rim->gas);b=std::max(b,rim->brake);up|=rim->up;dn|=rim->dn;view|=rim->view;start|=rim->start;coin|=rim->coin;card|=rim->card;}
      if(hold&&!blocked){hold=g>.1||b>.1||up||dn||view||start||coin||card||test||serv||key(VK_RETURN)||key(VK_ESCAPE)||key(VK_BACK);s=g=b=0;up=dn=view=start=coin=card=test=serv=0;}
    }else wheel=0;
    tryS=s;tryG=g;tryB=b;if(blocked){s=g=b=0;up=dn=view=start=coin=card=test=serv=0;hold=true;}if(testFrames>0){testFrames--;test=1;}
    steer=(int)std::lround(std::clamp(s,-1.0,1.0)*32767);gas=(int)(std::clamp(g,0.0,1.0)*32767);brake=(int)(std::clamp(b,0.0,1.0)*32767);
    down=(up?bit(RETRO_DEVICE_ID_JOYPAD_B):0)|(dn?bit(RETRO_DEVICE_ID_JOYPAD_A):0)|(view?bit(RETRO_DEVICE_ID_JOYPAD_DOWN):0)|(start?bit(RETRO_DEVICE_ID_JOYPAD_START):0)|(coin?bit(RETRO_DEVICE_ID_JOYPAD_SELECT):0)|(card?bit(RETRO_DEVICE_ID_JOYPAD_L):0)|(test?bit(RETRO_DEVICE_ID_JOYPAD_L3):0)|(serv?bit(RETRO_DEVICE_ID_JOYPAD_R3):0);if(desk)panel();
  }
  int16_t state(unsigned port,unsigned dev,unsigned index,unsigned id){
    if(port)return 0;
    if(dev==RETRO_DEVICE_JOYPAD)return id==RETRO_DEVICE_ID_JOYPAD_MASK?(int16_t)down:(down>>id)&1;
    if(dev==RETRO_DEVICE_ANALOG){if(index==RETRO_DEVICE_INDEX_ANALOG_LEFT&&id==RETRO_DEVICE_ID_ANALOG_X)return(int16_t)steer;if(index==RETRO_DEVICE_INDEX_ANALOG_BUTTON)return id==RETRO_DEVICE_ID_JOYPAD_R2?(int16_t)gas:id==RETRO_DEVICE_ID_JOYPAD_L2?(int16_t)brake:0;}
    return 0;
  }
};
