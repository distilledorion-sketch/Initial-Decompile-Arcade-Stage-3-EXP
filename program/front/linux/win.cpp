// Linux: see win.h
#include "win.h"
#include <SDL.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <fstream>
#include <iterator>
#include <mutex>
#include <utility>
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "imstb_truetype.h"
std::string idasFont;
// ---- program
void ExitProcess(UINT r){fflush(nullptr);_exit((int)r);}
void SetThreadPriority(int,int p){setpriority(PRIO_PROCESS,(id_t)syscall(SYS_gettid),p>0?-5:0);} // without the right to do so nothing changes
void SetThreadDescription(int,const wchar_t*n){char t[16]{};for(int i=0;i<15&&n[i];i++)t[i]=(char)n[i];pthread_setname_np(pthread_self(),t);}
std::string idasMe(){char t[4096];auto n=readlink("/proc/self/exe",t,sizeof t-1);return n>0?std::string(t,n):"";}
bool idasRun(const std::vector<std::string>&words,bool wait,int seconds,bool(*stop)()){
  std::vector<char*>a;for(auto&w:words)a.push_back((char*)w.c_str());a.push_back(nullptr);const pid_t p=fork();if(p<0)return false;
  if(!p){if(!wait)setsid();for(int i=3;i<1024;i++)close(i);sigset_t none;sigemptyset(&none);sigprocmask(SIG_SETMASK,&none,nullptr);signal(SIGPIPE,SIG_DFL);execv(a[0],a.data());_exit(127);}
  if(!wait)return true;int how=0;for(int i=0;i<seconds*10;i++){if(waitpid(p,&how,WNOHANG)==p)return WIFEXITED(how)&&!WEXITSTATUS(how);if(stop&&stop())break;Sleep(100);}
  kill(p,SIGKILL);waitpid(p,&how,0);return false;}
// ---- window
static SDL_Window*window;static WNDPROC proc;static std::string dropped;static std::atomic<bool>front{false},small{false};static std::atomic<int>wide{0},high{0};static const Uint8*keys;static int keyCount;
static SDL_Scancode place(int k){
  switch(k){case VK_BACK:return SDL_SCANCODE_BACKSPACE;case VK_TAB:return SDL_SCANCODE_TAB;case VK_RETURN:return SDL_SCANCODE_RETURN;case VK_SHIFT:return SDL_SCANCODE_LSHIFT;case VK_CONTROL:return SDL_SCANCODE_LCTRL;case VK_MENU:return SDL_SCANCODE_LALT;case VK_ESCAPE:return SDL_SCANCODE_ESCAPE;case VK_SPACE:return SDL_SCANCODE_SPACE;
    case VK_PRIOR:return SDL_SCANCODE_PAGEUP;case VK_NEXT:return SDL_SCANCODE_PAGEDOWN;case VK_END:return SDL_SCANCODE_END;case VK_HOME:return SDL_SCANCODE_HOME;case VK_LEFT:return SDL_SCANCODE_LEFT;case VK_UP:return SDL_SCANCODE_UP;case VK_RIGHT:return SDL_SCANCODE_RIGHT;case VK_DOWN:return SDL_SCANCODE_DOWN;case VK_INSERT:return SDL_SCANCODE_INSERT;case VK_DELETE:return SDL_SCANCODE_DELETE;case VK_LWIN:return SDL_SCANCODE_LGUI;case VK_RWIN:return SDL_SCANCODE_RGUI;}
  if(k>=VK_NUMPAD0&&k<=VK_NUMPAD9)return k==VK_NUMPAD0?SDL_SCANCODE_KP_0:SDL_Scancode(SDL_SCANCODE_KP_1+k-VK_NUMPAD1);if(k>=VK_F1&&k<VK_F1+12)return SDL_Scancode(SDL_SCANCODE_F1+k-VK_F1);if(k>=VK_F1+12&&k<=VK_F24)return SDL_Scancode(SDL_SCANCODE_F13+k-VK_F1-12);
  if(k>='A'&&k<='Z')return SDL_GetScancodeFromKey(SDL_Keycode(k+32));if(k>='0'&&k<='9')return k=='0'?SDL_SCANCODE_0:SDL_Scancode(SDL_SCANCODE_1+k-'1');
  if(k>=256&&k<256+SDL_NUM_SCANCODES)return SDL_Scancode(k-256);return SDL_SCANCODE_UNKNOWN;} // from 256 on: keys that have no number on Windows
static int number(const SDL_Keysym&s){
  static const int known[]={VK_BACK,VK_TAB,VK_RETURN,VK_ESCAPE,VK_SPACE,VK_PRIOR,VK_NEXT,VK_END,VK_HOME,VK_LEFT,VK_UP,VK_RIGHT,VK_DOWN,VK_INSERT,VK_DELETE,VK_LWIN,VK_RWIN};for(int k:known)if(place(k)==s.scancode)return k;
  switch(s.scancode){case SDL_SCANCODE_KP_ENTER:return VK_RETURN;case SDL_SCANCODE_LSHIFT:case SDL_SCANCODE_RSHIFT:return VK_SHIFT;case SDL_SCANCODE_LCTRL:case SDL_SCANCODE_RCTRL:return VK_CONTROL;case SDL_SCANCODE_LALT:case SDL_SCANCODE_RALT:return VK_MENU;default:;}
  if(s.sym>='a'&&s.sym<='z')return s.sym-32;for(int k='0';k<='9';k++)if(place(k)==s.scancode)return k;for(int k=VK_NUMPAD0;k<=VK_NUMPAD9;k++)if(place(k)==s.scancode)return k;for(int k=VK_F1;k<=VK_F24;k++)if(place(k)==s.scancode)return k;return 256+s.scancode;}
std::string idasKeyName(int k){const char*n=SDL_GetScancodeName(place(k));return n&&*n?n:"Key "+std::to_string(k);}
short GetAsyncKeyState(int k){if(!keys)return 0;auto on=[](SDL_Scancode s){return s>0&&s<keyCount&&keys[s];};bool b=on(place(k));if(k==VK_SHIFT)b|=on(SDL_SCANCODE_RSHIFT);if(k==VK_CONTROL)b|=on(SDL_SCANCODE_RCTRL);if(k==VK_MENU)b|=on(SDL_SCANCODE_RALT);if(k==VK_RETURN)b|=on(SDL_SCANCODE_KP_ENTER);return b?(short)0x8000:0;}
static void measure(){int w=0,h=0;SDL_GetWindowSizeInPixels(window,&w,&h);wide=w;high=h;}
HWND idasWindow(const char*title,int w,int h,bool show,WNDPROC f){
  setenv("DXVK_WSI_DRIVER","SDL2",0);setenv("DXVK_LOG_LEVEL","none",0);SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS,"0");SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS,"1");SDL_SetHint(SDL_HINT_APP_NAME,"SH-4AGE");SDL_SetHint("SDL_VIDEO_X11_WMCLASS","SH-4AGE");SDL_SetHint("SDL_VIDEO_WAYLAND_WMCLASS","SH-4AGE");SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH,"1");
  if(SDL_Init(SDL_INIT_VIDEO)){fprintf(stderr,"SDL: %s\n",SDL_GetError());return nullptr;}SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER|SDL_INIT_HAPTIC);
  proc=f;SDL_Rect r{0,0,1280,720};SDL_GetDisplayUsableBounds(0,&r);const double s=std::min({1.,r.w*.95/w,r.h*.9/h});
  window=SDL_CreateWindow(title,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,(int)(w*s),(int)(h*s),SDL_WINDOW_VULKAN|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI|(show?0:SDL_WINDOW_HIDDEN));if(!window){fprintf(stderr,"SDL: %s\n",SDL_GetError());return nullptr;}
  keys=SDL_GetKeyboardState(&keyCount);measure();return(HWND)window;}
void idasFull(HWND,bool on){SDL_SetWindowFullscreen(window,on?SDL_WINDOW_FULLSCREEN_DESKTOP:0);}
double idasScreenRate(HWND){SDL_DisplayMode m{};int d=SDL_GetWindowDisplayIndex(window);if(SDL_GetCurrentDisplayMode(std::max(d,0),&m)||m.refresh_rate<2)return 60;int r=m.refresh_rate;return r==59||r==119||r==143?r+1:r;}
static std::mutex dropLock;
std::string idasDropped(){std::lock_guard<std::mutex>l(dropLock);return std::exchange(dropped,"");}
bool idasHasDrop(){std::lock_guard<std::mutex>l(dropLock);return!dropped.empty();}
LRESULT SendMessageA(HWND h,UINT m,WPARAM w,LPARAM l){return proc?proc(h,m,w,l):0;}
void idasPump(){
  SDL_Event e;auto scale=[](int x,int y){int w=1,h=1;SDL_GetWindowSize(window,&w,&h);return MAKELPARAM(x*wide/std::max(w,1),y*high/std::max(h,1));};HWND h=(HWND)window;
  while(SDL_PollEvent(&e))switch(e.type){
    case SDL_QUIT:proc(h,WM_CLOSE,0,0);break;
    case SDL_WINDOWEVENT:switch(e.window.event){
      case SDL_WINDOWEVENT_SIZE_CHANGED:measure();proc(h,WM_SIZE,0,0);break;case SDL_WINDOWEVENT_MINIMIZED:small=true;break;case SDL_WINDOWEVENT_RESTORED:case SDL_WINDOWEVENT_MAXIMIZED:small=false;break;
      case SDL_WINDOWEVENT_FOCUS_GAINED:front=true;small=false;break;case SDL_WINDOWEVENT_FOCUS_LOST:front=false;proc(h,WM_KILLFOCUS,0,0);break;}break;
    case SDL_KEYDOWN:{const bool alt=e.key.keysym.mod&KMOD_ALT;proc(h,alt?WM_SYSKEYDOWN:WM_KEYDOWN,number(e.key.keysym),LPARAM(1)|(e.key.repeat?1<<30:0)|(alt?1<<29:0));break;}
    case SDL_KEYUP:proc(h,WM_KEYUP,number(e.key.keysym),1);break;
    case SDL_TEXTINPUT:for(const unsigned char*p=(const unsigned char*)e.text.text;*p;){unsigned c=*p++;int n=c>=0xf0?3:c>=0xe0?2:c>=0xc0?1:0;if(n)c&=63>>n;while(n--&&*p)c=c<<6|(*p++&63);if(c<0x10000)proc(h,WM_CHAR,c,1);}break;
    case SDL_MOUSEMOTION:proc(h,WM_MOUSEMOVE,0,scale(e.motion.x,e.motion.y));break;
    case SDL_MOUSEBUTTONDOWN:if(e.button.button==1)proc(h,WM_LBUTTONDOWN,0,scale(e.button.x,e.button.y));break;case SDL_MOUSEBUTTONUP:if(e.button.button==1)proc(h,WM_LBUTTONUP,0,scale(e.button.x,e.button.y));break;
    case SDL_MOUSEWHEEL:proc(h,WM_MOUSEWHEEL,WPARAM(uint32_t(uint16_t(short(e.wheel.y*WHEEL_DELTA)))<<16),0);break;
    case SDL_DROPFILE:{std::lock_guard<std::mutex>l(dropLock);dropped=e.drop.file;}SDL_free(e.drop.file);break;}}
BOOL GetClientRect(HWND,RECT*r){*r={0,0,wide,high};return 1;}BOOL IsIconic(HWND){return small;}BOOL IsWindowVisible(HWND){return window&&(SDL_GetWindowFlags(window)&SDL_WINDOW_SHOWN);}HWND GetForegroundWindow(){return front?(HWND)window:nullptr;}
void SetForegroundWindow(HWND){SDL_RaiseWindow(window);}void SetWindowTextA(HWND,const char*t){SDL_SetWindowTitle(window,t);}BOOL GetCursorPos(POINT*p){int x,y;SDL_GetGlobalMouseState(&x,&y);p->x=x;p->y=y;return 1;}
void SetCursor(HCURSOR c){SDL_ShowCursor(c?SDL_ENABLE:SDL_DISABLE);}void SetCapture(HWND){SDL_CaptureMouse(SDL_TRUE);}void ReleaseCapture(){SDL_CaptureMouse(SDL_FALSE);}
void MessageBoxA(HWND,const char*t,const char*title,UINT){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,title,t,window);}
void ShowWindow(HWND,int k){if(k==SW_SHOWMINNOACTIVE)SDL_MinimizeWindow(window);else if(SDL_GetWindowFlags(window)&SDL_WINDOW_MINIMIZED)SDL_RestoreWindow(window);else SDL_ShowWindow(window);}
void SetWindowPos(HWND,HWND,int x,int y,int w,int h,UINT f){if(!(f&SWP_NOSIZE)&&w>0&&h>0){SDL_SetWindowSize(window,w,h);measure();proc((HWND)window,WM_SIZE,0,0);}if(!(f&SWP_NOMOVE))SDL_SetWindowPosition(window,x,y);}
// ---- pads
DWORD XInputGetState(DWORD n,XINPUT_STATE*s){
  static SDL_GameController*open[4];static int ids[4]={-1,-1,-1,-1};if(n>3)return 1;
  if(open[n]&&!SDL_GameControllerGetAttached(open[n])){SDL_GameControllerClose(open[n]);open[n]=nullptr;ids[n]=-1;}
  if(!open[n])for(int i=0;i<SDL_NumJoysticks();i++){const int id=SDL_JoystickGetDeviceInstanceID(i);if(!SDL_IsGameController(i)||SDL_JoystickGetDeviceType(i)==SDL_JOYSTICK_TYPE_WHEEL||std::count(ids,ids+4,id))continue;if((open[n]=SDL_GameControllerOpen(i))){ids[n]=id;break;}}
  auto*c=open[n];if(!c)return 1;auto&g=s->Gamepad;g={};static const std::pair<int,int>b[]={{SDL_CONTROLLER_BUTTON_DPAD_UP,XINPUT_GAMEPAD_DPAD_UP},{SDL_CONTROLLER_BUTTON_DPAD_DOWN,XINPUT_GAMEPAD_DPAD_DOWN},{SDL_CONTROLLER_BUTTON_DPAD_LEFT,XINPUT_GAMEPAD_DPAD_LEFT},{SDL_CONTROLLER_BUTTON_DPAD_RIGHT,XINPUT_GAMEPAD_DPAD_RIGHT},{SDL_CONTROLLER_BUTTON_START,XINPUT_GAMEPAD_START},{SDL_CONTROLLER_BUTTON_BACK,XINPUT_GAMEPAD_BACK},{SDL_CONTROLLER_BUTTON_LEFTSTICK,XINPUT_GAMEPAD_LEFT_THUMB},{SDL_CONTROLLER_BUTTON_RIGHTSTICK,XINPUT_GAMEPAD_RIGHT_THUMB},{SDL_CONTROLLER_BUTTON_LEFTSHOULDER,XINPUT_GAMEPAD_LEFT_SHOULDER},{SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,XINPUT_GAMEPAD_RIGHT_SHOULDER},{SDL_CONTROLLER_BUTTON_A,XINPUT_GAMEPAD_A},{SDL_CONTROLLER_BUTTON_B,XINPUT_GAMEPAD_B},{SDL_CONTROLLER_BUTTON_X,XINPUT_GAMEPAD_X},{SDL_CONTROLLER_BUTTON_Y,XINPUT_GAMEPAD_Y}};
  for(auto&x:b)if(SDL_GameControllerGetButton(c,(SDL_GameControllerButton)x.first))g.wButtons|=(WORD)x.second;auto a=[&](SDL_GameControllerAxis k){return SDL_GameControllerGetAxis(c,k);};auto turn=[](int v){return(SHORT)std::min(32767,-v);};
  g.bLeftTrigger=BYTE(a(SDL_CONTROLLER_AXIS_TRIGGERLEFT)>>7);g.bRightTrigger=BYTE(a(SDL_CONTROLLER_AXIS_TRIGGERRIGHT)>>7);g.sThumbLX=a(SDL_CONTROLLER_AXIS_LEFTX);g.sThumbLY=turn(a(SDL_CONTROLLER_AXIS_LEFTY));g.sThumbRX=a(SDL_CONTROLLER_AXIS_RIGHTX);g.sThumbRY=turn(a(SDL_CONTROLLER_AXIS_RIGHTY));return 0;}
// ---- text and pictures in memory: 32 bits a point, first line at the top
namespace{
struct Obj{int kind=0;virtual~Obj(){}};struct Map:Obj{int w,h;std::vector<uint32_t>p;Map(int a,int b):w(a),h(b),p((size_t)a*b){kind=1;}};struct Brush:Obj{uint32_t c;Brush(uint32_t x):c(x){kind=2;}};struct Font:Obj{int size;Font(int s):size(s){kind=3;}};
struct Dc{Map*m=nullptr;Font*f=nullptr;uint32_t c=0;};uint32_t color(COLORREF c){return(c&255)<<16|(c&0xff00)|(c>>16&255);}
struct Face{std::vector<unsigned char>data;stbtt_fontinfo i{};bool ok=false;Face(){std::ifstream f(idasFont,std::ios::binary);data.assign(std::istreambuf_iterator<char>(f),{});ok=data.size()>100&&stbtt_InitFont(&i,data.data(),stbtt_GetFontOffsetForIndex(data.data(),0));}};
std::vector<int>letters(const char*t){std::vector<int>r;for(auto*p=(const unsigned char*)t;*p;){unsigned c=*p++;int n=c>=0xf0?3:c>=0xe0?2:c>=0xc0?1:0;if(n)c&=63>>n;while(n--&&*p)c=c<<6|(*p++&63);r.push_back((int)c);}return r;}
}
HDC CreateCompatibleDC(HDC){return(HDC)new Dc;}void DeleteDC(HDC h){delete(Dc*)h;}
HBITMAP CreateCompatibleBitmap(HDC,int w,int h){return(HBITMAP)static_cast<Obj*>(new Map(std::max(w,1),std::max(h,1)));}
HBITMAP CreateDIBSection(HDC,const BITMAPINFO*i,UINT,void**bits,void*,DWORD){auto*m=new Map(i->bmiHeader.biWidth,std::abs(i->bmiHeader.biHeight));*bits=m->p.data();return(HBITMAP)static_cast<Obj*>(m);}
HGDIOBJ SelectObject(HDC h,HGDIOBJ o){auto*d=(Dc*)h;auto*x=(Obj*)o;if(!x)return nullptr;if(x->kind==1){auto*was=d->m;d->m=static_cast<Map*>(x);return(HGDIOBJ)static_cast<Obj*>(was);}if(x->kind==3){auto*was=d->f;d->f=static_cast<Font*>(x);return(HGDIOBJ)static_cast<Obj*>(was);}return nullptr;}
void DeleteObject(HGDIOBJ o){delete(Obj*)o;}HGDIOBJ GetStockObject(int){static Brush black(0);return(HGDIOBJ)static_cast<Obj*>(&black);}HBRUSH CreateSolidBrush(COLORREF c){return(HBRUSH)static_cast<Obj*>(new Brush(color(c)));}
void FillRect(HDC h,const RECT*r,HBRUSH b){auto*m=((Dc*)h)->m;if(!m)return;const uint32_t c=static_cast<Brush*>((Obj*)b)->c;for(int y=std::max(0,r->top);y<std::min(m->h,r->bottom);y++)for(int x=std::max(0,r->left);x<std::min(m->w,r->right);x++)m->p[(size_t)y*m->w+x]=c;}
HFONT CreateFontA(int h,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,const char*){return(HFONT)static_cast<Obj*>(new Font(std::abs(h)));}void SetTextColor(HDC h,COLORREF c){((Dc*)h)->c=color(c);}
void DrawTextA(HDC h,const char*t,int,RECT*r,UINT how){
  static Face face;auto*d=(Dc*)h;auto*m=d->m;if(!m||!d->f||!face.ok)return;const float s=stbtt_ScaleForMappingEmToPixels(&face.i,(float)d->f->size);auto l=letters(t);
  auto length=[&](const std::vector<int>&v){float w=0;for(size_t i=0;i<v.size();i++){int a,b;stbtt_GetCodepointHMetrics(&face.i,v[i],&a,&b);w+=s*(a+(i+1<v.size()?stbtt_GetCodepointKernAdvance(&face.i,v[i],v[i+1]):0));}return w;};
  const float room=float(r->right-r->left);if(length(l)>room){while(l.size()>1){l.pop_back();auto k=l;k.insert(k.end(),3,'.');if(length(k)<=room){l=k;break;}}}
  int up,down,gap;stbtt_GetFontVMetrics(&face.i,&up,&down,&gap);float x=r->left+((how&DT_CENTER)?(room-length(l))/2:0),base=r->top+(r->bottom-r->top-(up-down)*s)/2+up*s;base=std::round(base);
  for(size_t i=0;i<l.size();i++){int a,b,x0,y0,x1,y1;stbtt_GetCodepointHMetrics(&face.i,l[i],&a,&b);const float fx=x-std::floor(x);stbtt_GetCodepointBitmapBoxSubpixel(&face.i,l[i],s,s,fx,0,&x0,&y0,&x1,&y1);const int w=x1-x0,q=y1-y0;
    if(w>0&&q>0){std::vector<unsigned char>g((size_t)w*q);stbtt_MakeCodepointBitmapSubpixel(&face.i,g.data(),w,q,w,s,s,fx,0,l[i]);for(int v=0;v<q;v++)for(int u=0;u<w;u++){int X=(int)std::floor(x)+x0+u,Y=(int)base+y0+v;const unsigned k=g[(size_t)v*w+u];if(!k||X<0||Y<0||X>=m->w||Y>=m->h)continue;auto&p=m->p[(size_t)Y*m->w+X];uint32_t o=0;for(int c=0;c<24;c+=8)o|=(((p>>c&255)*(255-k)+(d->c>>c&255)*k+127)/255)<<c;p=o;}}
    x+=s*(a+(i+1<l.size()?stbtt_GetCodepointKernAdvance(&face.i,l[i],l[i+1]):0));}}
static void scaled(HDC to,int X,int Y,int W,int H,HDC of,int sx,int sy,int sw,int sh,int alpha){ // every new point is the average of the area it covers
  auto*d=((Dc*)to)->m,*s=((Dc*)of)->m;if(!d||!s||W<1||H<1||sw<1||sh<1)return;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){if(X+x<0||Y+y<0||X+x>=d->w||Y+y>=d->h)continue;double a=sx+(double)x*sw/W,b=sx+(x+1.)*sw/W,e=sy+(double)y*sh/H,f=sy+(y+1.)*sh/H;if(b-a<1){a=(a+b)/2-.5;b=a+1;}if(f-e<1){e=(e+f)/2-.5;f=e+1;}
    double sum[3]{},all=0;for(int v=(int)std::floor(e);v<f;v++)for(int u=(int)std::floor(a);u<b;u++){const double w=(std::min(b,u+1.)-std::max(a,(double)u))*(std::min(f,v+1.)-std::max(e,(double)v));if(w<=0)continue;const uint32_t p=s->p[(size_t)std::clamp(v,0,s->h-1)*s->w+std::clamp(u,0,s->w-1)];for(int c=0;c<3;c++)sum[c]+=w*(p>>8*c&255);all+=w;}
    auto&p=d->p[(size_t)(Y+y)*d->w+X+x];uint32_t o=0;for(int c=0;c<3;c++)o|=(uint32_t)std::lround((sum[c]/all*alpha+(p>>8*c&255)*(255-alpha))/255)<<8*c;p=o;}}
void StretchBlt(HDC d,int x,int y,int w,int h,HDC s,int a,int b,int c,int e,DWORD){scaled(d,x,y,w,h,s,a,b,c,e,255);}void AlphaBlend(HDC d,int x,int y,int w,int h,HDC s,int a,int b,int c,int e,BLENDFUNCTION f){scaled(d,x,y,w,h,s,a,b,c,e,f.SourceConstantAlpha);}
HBITMAP LoadImageA(void*,const char*path,UINT,int,int,UINT){
  std::ifstream f(path,std::ios::binary);std::vector<unsigned char>b{std::istreambuf_iterator<char>(f),{}};if(b.size()<54||b[0]!='B'||b[1]!='M')return nullptr;BITMAPINFOHEADER i;memcpy(&i,&b[14],40);uint32_t at;memcpy(&at,&b[10],4);const int w=i.biWidth,h=std::abs(i.biHeight),n=i.biBitCount/8;
  if(w<1||h<1||w>16384||h>16384||(n!=3&&n!=4))return nullptr;const size_t row=((size_t)w*n+3)&~size_t(3);if(at>b.size()||b.size()-at<row*h)return nullptr;auto*m=new Map(w,h);for(int y=0;y<h;y++){auto*p=&b[at+row*(i.biHeight>0?h-1-y:y)];for(int x=0;x<w;x++)m->p[(size_t)y*w+x]=p[x*n]|p[x*n+1]<<8|p[x*n+2]<<16;}return(HBITMAP)static_cast<Obj*>(m);}
