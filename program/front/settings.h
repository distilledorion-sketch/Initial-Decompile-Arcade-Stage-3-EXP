#pragma once
// Everything the F1 menu can change, kept as plain lines "name value" in save/settings.txt. One file for all three games.
#include <windows.h>
#ifndef _WIN32
#include "win.h"
#endif
#include <string>
#include <map>
#include <fstream>
#include <vector>
#include "idas_save.h"
// What can be pressed on the cabinet, with its usual key and pad place
struct Action{const char*name,*text;int key,pad;};
inline const std::vector<Action>&actions(){static const std::vector<Action>a={{"left","Steer left",VK_LEFT,18},{"right","Steer right",VK_RIGHT,19},{"gas","Accelerator",VK_UP,17},{"brake","Brake",VK_DOWN,16},{"up","Shift up",'X',9},{"down","Shift down",'Z',8},
  {"view","Change view",'C',15},{"start","Start",VK_RETURN,4},{"coin","Insert coin",'5',5},{"card","Put card in",'K',0},{"test","Test button",VK_F2,-1},{"service","Service button",VK_F3,-1}};return a;}
// Places on a pad: 0-15 the buttons, then both triggers, then each direction of the sticks
inline std::string padName(int c){static const char*n[]={"D-pad up","D-pad down","D-pad left","D-pad right","Start","Back","Left stick click","Right stick click","LB","RB","?","?","A","B","X","Y","Left trigger","Right trigger","Left stick left","Left stick right","Left stick down","Left stick up","Right stick left","Right stick right","Right stick down","Right stick up"};return c<0||c>25?"-":n[c];}
inline std::string keyName(int k){
  if(k<=0)return"-";switch(k){case VK_LEFT:return"Left arrow";case VK_RIGHT:return"Right arrow";case VK_UP:return"Up arrow";case VK_DOWN:return"Down arrow";case VK_RETURN:return"Enter";case VK_SPACE:return"Space";case VK_BACK:return"Backspace";case VK_SHIFT:return"Shift";case VK_CONTROL:return"Ctrl";case VK_MENU:return"Alt";case VK_TAB:return"Tab";case VK_INSERT:return"Insert";case VK_HOME:return"Home";case VK_END:return"End";case VK_PRIOR:return"Page up";case VK_NEXT:return"Page down";}
  if((k>='0'&&k<='9')||(k>='A'&&k<='Z'))return std::string(1,(char)k);if(k>=VK_NUMPAD0&&k<=VK_NUMPAD9)return"Num "+std::to_string(k-VK_NUMPAD0);if(k>=VK_F1&&k<=VK_F24)return"F"+std::to_string(k-VK_F1+1);
#ifndef _WIN32
  return idasKeyName(k);}
#else
  char t[64]{};UINT s=MapVirtualKeyA(k,MAPVK_VK_TO_VSC);if(s&&GetKeyNameTextA(s<<16,t,sizeof t))return t;return"Key "+std::to_string(k);}
#endif
class Settings{
  std::string file;std::map<std::string,int>v;
  static std::map<std::string,int>usual(){std::map<std::string,int>u={{"fullscreen",1},{"resolution",0},{"transparency",2},{"filtering",1},{"sharp",0},{"shape",0},{"fps",0},{"rate",0},{"volume",100},{"quiet",0},{"pause",0},{"freeplay",0},{"skip",0},{"intro",1},{"upscale",1},{"packs",0},{"savetex",0},{"view",0},{"fov",100},{"smooth",1},{"vsync",0},{"menupause",1},{"deadzone",12},{"turn",5},{"force",100},{"reverse",0}};
    for(auto&a:actions()){u[std::string("key_")+a.name]=a.key;u[std::string("pad_")+a.name]=a.pad;}return u;}
public:
  Settings():v(usual()){}
  void load(const std::string&f){file=f;std::ifstream i(f);std::string k;int n;while(i>>k>>n)if(v.count(k))v[k]=n;v["savetex"]=v["savetex"]==2;}
  int operator[](const std::string&k)const{auto i=v.find(k);return i==v.end()?0:i->second;}
  void put(const std::string&k,int n){v[k]=n;}void set(const std::string&k,int n){v[k]=n;save();}
  void save(){if(file.empty())return;std::string t;for(auto&x:v)t+=x.first+" "+std::to_string(x.second)+"\n";idasSave(file,t.data(),t.size());}
  void reset(const std::string&with=""){for(auto&x:usual())if(x.first.compare(0,with.size(),with)==0)v[x.first]=x.second;save();}
};
extern Settings conf;
