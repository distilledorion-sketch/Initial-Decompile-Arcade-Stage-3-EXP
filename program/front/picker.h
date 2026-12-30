#pragma once
// The start screen: choose Stage 1, 2 or 3, and whether to play or to open one of the two menus behind the game. The logos are the games' own title pictures (data/<game>/logo.bmp).
#include <windowsx.h>
#include <string>
#include <functional>
#include "menu.h"
#include "setup.h"
class Picker{
  HWND win;HBITMAP logo[3]{};POINT rest{};std::string data;setup::News news;
  void load(){const char*n[]={"initdexp","initdv2e","initdv3e"};for(int i=0;i<3;i++){there[i]=setup::ready(data,i+1);if(!logo[i])logo[i]=(HBITMAP)LoadImageA(nullptr,(data+"/"+n[i]+"/logo.bmp").c_str(),IMAGE_BITMAP,0,0,LR_LOADFROMFILE);}}
  static RECT box(const RECT&r,int i){int w=std::min<int>(r.right*29/100,r.bottom*62/100),g=(r.right-3*w)/4,h=w*460/980+w/5,x=g+i*(w+g),y=(r.bottom-h)*44/100;return{x,y,x+w,y+h};}
public:
  static constexpr const char*modes[]={"Play","Sega's test menu","Developers' menu"};
  int at,mode=0,chosen=0;bool dirty=true,there[3]{};std::string how; // what made the choice, for the log
  Picker(HWND w,const std::string&d,int first):win(w),data(d),at(std::clamp(first,1,3)-1){GetCursorPos(&rest);load();}
  // Every round of the start screen: a stage that is not there yet is made ready instead of started
  void step(){if(chosen&&(news.running||!there[chosen-1])){const int s=chosen;chosen=0;if(!news.running)setup::begin(win,data,s);}
    auto n=setup::news();if(n.fresh){n.fresh=false;news=n;load();dirty=true;}}
  ~Picker(){for(auto b:logo)if(b)DeleteObject(b);}
  void draw(HDC h,RECT r){
    dirty=false;HDC m=CreateCompatibleDC(h);SetStretchBltMode(h,HALFTONE);SetBrushOrgEx(h,0,0,nullptr);
    for(int i=0;i<3;i++){RECT c=box(r,i);int w=c.right-c.left,lh=w*460/980;
      if(logo[i]){auto o=SelectObject(m,logo[i]);if(i==at)StretchBlt(h,c.left,c.top,w,lh,m,0,0,980,460,SRCCOPY);else{HDC t=CreateCompatibleDC(h);HBITMAP q=CreateCompatibleBitmap(h,w,lh);auto z=SelectObject(t,q);SetStretchBltMode(t,HALFTONE);SetBrushOrgEx(t,0,0,nullptr);StretchBlt(t,0,0,w,lh,m,0,0,980,460,SRCCOPY);AlphaBlend(h,c.left,c.top,w,lh,t,0,0,w,lh,BLENDFUNCTION{AC_SRC_OVER,0,90,0});SelectObject(t,z);DeleteObject(q);DeleteDC(t);}SelectObject(m,o);}
      if(!logo[i]){HBRUSH e=CreateSolidBrush(RGB(26,26,28));RECT u{c.left,c.top,c.right,c.top+lh};FillRect(h,&u,e);DeleteObject(e);line(h,u,there[i]?"Initial D Arcade Stage":"Add your disc",w/14,i==at?RGB(230,230,230):RGB(110,110,110),DT_CENTER,600);}
      line(h,{c.left,c.top+lh,c.right,c.bottom},"Stage "+std::to_string(i+1),w/11,i==at?RGB(255,255,255):RGB(110,110,110),DT_CENTER,600);
      if(i==at){HBRUSH e=CreateSolidBrush(RGB(255,170,40));RECT u{c.left+w/4,c.bottom,c.right-w/4,c.bottom+std::max(3,w/120)};FillRect(h,&u,e);DeleteObject(e);}}
    DeleteDC(m);const int s=std::max(12,int(r.bottom/32));int y=r.bottom*74/100;const bool gone=!there[at];
    if(news.lines.empty())line(h,{0,y,r.right,y+s*2},gone?"This stage needs your own game disc. Press Enter and choose the folder it is in.":std::string("<  ")+modes[mode]+"  >",s,mode&&!gone?RGB(255,200,110):RGB(200,200,200),DT_CENTER);
    else{y-=s/2;for(auto&l:news.lines){line(h,{r.right/20,y,r.right*19/20,y+s*3/2},l,(int)news.lines.size()>1?s*4/5:s,RGB(255,200,110),DT_CENTER);y+=s*3/2;}
      if(news.percent>=0){HBRUSH a=CreateSolidBrush(RGB(60,60,60)),b=CreateSolidBrush(RGB(255,170,40));RECT u{r.right/4,y+s/2,r.right*3/4,y+s*3/4};FillRect(h,&u,a);u.right=u.left+(u.right-u.left)*std::min(news.percent,100)/100;FillRect(h,&u,b);DeleteObject(a);DeleteObject(b);}}
    line(h,{0,r.bottom*88/100,r.right,r.bottom*94/100},news.running?"This is done once for each stage.     Esc: quit":gone?"Left / Right: game     Enter: choose the folder with your game     F1: settings     Esc: quit":"Left / Right: game     Up / Down: what to open     Enter: start     F1: settings     Esc: quit",s*3/4,RGB(140,140,140),DT_CENTER);}
  void key(WPARAM k){if(!news.running)setup::clear(),news={};how="key "+std::to_string(k);dirty=true;if(k==VK_LEFT)at=(at+2)%3;else if(k==VK_RIGHT)at=(at+1)%3;else if(k==VK_UP)mode=(mode+2)%3;else if(k==VK_DOWN)mode=(mode+1)%3;else if(k==VK_RETURN)chosen=at+1;else if(k>='1'&&k<='3'){at=int(k-'1');chosen=at+1;}else if(k>=VK_NUMPAD1&&k<=VK_NUMPAD3){at=int(k-VK_NUMPAD1);chosen=at+1;}}
  void mouse(int x,int y,bool click){POINT q;GetCursorPos(&q);if(!click&&abs(q.x-rest.x)<25&&abs(q.y-rest.y)<25)return;rest={-99999,0};RECT r;GetClientRect(win,&r); // a mouse that just lies there chooses nothing
    for(int i=0;i<3;i++){RECT c=box(r,i);if(PtInRect(&c,POINT{x,y})){if(i!=at){at=i;dirty=true;}if(click){how="mouse";chosen=i+1;}}}
    RECT o{0,r.bottom*74/100,r.right,r.bottom*82/100};if(click&&there[at]&&news.lines.empty()&&PtInRect(&o,POINT{x,y})){mode=(mode+1)%3;dirty=true;}}
};
