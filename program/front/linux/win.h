// Linux: the part of Windows that the front uses, made from SDL 2 and the C library (win.cpp). Only what is really used, and only as exactly as it is used.
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <sched.h>
#include <unistd.h>
#include <immintrin.h>
#include <strings.h>
typedef uintptr_t WPARAM;typedef intptr_t LPARAM,LRESULT;
typedef HANDLE HBITMAP,HBRUSH,HFONT,HGDIOBJ,HCURSOR;
#define ERROR_SUCCESS 0
// ---- time and program
inline ULONGLONG GetTickCount64(){timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000ull+t.tv_nsec/1000000;}
inline void Sleep(DWORD ms){if(!ms){sched_yield();return;}timespec t{(time_t)(ms/1000),(long)(ms%1000)*1000000};nanosleep(&t,nullptr);}
inline void SwitchToThread(){sched_yield();}
inline void YieldProcessor(){_mm_pause();}
inline DWORD GetCurrentProcessId(){return(DWORD)getpid();}
[[noreturn]] void ExitProcess(UINT);
inline void SetEnvironmentVariableA(const char*k,const char*v){if(v)setenv(k,v,1);else unsetenv(k);}
#define THREAD_PRIORITY_ABOVE_NORMAL 1
inline int GetCurrentThread(){return 0;}void SetThreadPriority(int,int);void SetThreadDescription(int,const wchar_t*);
bool idasRun(const std::vector<std::string>&words,bool wait,int seconds,bool(*stop)()); // starts a program; wait: until it has ended
std::string idasMe();                                                                   // this program's own file
extern std::string idasFont;                                                            // the font for everything that is written
// ---- window
enum{VK_BACK=8,VK_TAB=9,VK_RETURN=13,VK_SHIFT=16,VK_CONTROL=17,VK_MENU=18,VK_ESCAPE=27,VK_SPACE=32,VK_PRIOR=33,VK_NEXT,VK_END,VK_HOME,VK_LEFT,VK_UP,VK_RIGHT,VK_DOWN,VK_INSERT=45,VK_DELETE=46,VK_LWIN=0x5b,VK_RWIN=0x5c,
  VK_NUMPAD0=0x60,VK_NUMPAD1,VK_NUMPAD2,VK_NUMPAD3,VK_NUMPAD9=0x69,VK_F1=0x70,VK_F2,VK_F3,VK_F11=0x7a,VK_F24=0x87};
enum{WM_SIZE=5,WM_KILLFOCUS=8,WM_CLOSE=0x10,WM_SETCURSOR=0x20,WM_KEYDOWN=0x100,WM_KEYUP,WM_CHAR,WM_SYSKEYDOWN=0x104,WM_SYSCOMMAND=0x112,WM_MOUSEMOVE=0x200,WM_LBUTTONDOWN,WM_LBUTTONUP,WM_LBUTTONDBLCLK,WM_MOUSEWHEEL=0x20a};
#define SIZE_MINIMIZED 1
#define HTCLIENT 1
#define SC_KEYMENU 0xf100
#define SC_MONITORPOWER 0xf170
#define SC_SCREENSAVE 0xf140
#define WHEEL_DELTA 120
#define LOWORD(x) ((WORD)((uintptr_t)(x)&0xffff))
#define HIWORD(x) ((WORD)((uintptr_t)(x)>>16&0xffff))
#define GET_X_LPARAM(l) ((int)(short)LOWORD(l))
#define GET_Y_LPARAM(l) ((int)(short)HIWORD(l))
#define GET_WHEEL_DELTA_WPARAM(w) ((short)HIWORD(w))
#define MAKELPARAM(a,b) ((LPARAM)(uint32_t)(((uint32_t)(b)&0xffff)<<16|((uint32_t)(a)&0xffff)))
typedef LRESULT(*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
HWND idasWindow(const char*title,int w,int h,bool show,WNDPROC);  // makes the window; its messages go to the function
void idasPump();void idasFull(HWND,bool);double idasScreenRate(HWND);std::string idasDropped();bool idasHasDrop();   // idasDropped: a folder that was dragged onto the window
inline LRESULT DefWindowProcA(HWND,UINT,WPARAM,LPARAM){return 0;}
LRESULT SendMessageA(HWND,UINT,WPARAM,LPARAM);
BOOL GetClientRect(HWND,RECT*);BOOL IsIconic(HWND);BOOL IsWindowVisible(HWND);HWND GetForegroundWindow();void SetForegroundWindow(HWND);void SetWindowTextA(HWND,const char*);BOOL GetCursorPos(POINT*);short GetAsyncKeyState(int);std::string idasKeyName(int);
#define IDC_ARROW 1
inline HCURSOR LoadCursor(void*,int){return(HCURSOR)1;}void SetCursor(HCURSOR);void SetCapture(HWND);void ReleaseCapture();
#define MB_ICONERROR 0x10
void MessageBoxA(HWND,const char*,const char*,UINT);
inline BOOL PtInRect(const RECT*r,POINT p){return p.x>=r->left&&p.x<r->right&&p.y>=r->top&&p.y<r->bottom;}
enum{SW_SHOWNOACTIVATE=4,SW_SHOWMINNOACTIVE=7,SWP_NOSIZE=1,SWP_NOMOVE=2,SWP_NOZORDER=4,SWP_NOACTIVATE=16};void ShowWindow(HWND,int);void SetWindowPos(HWND,HWND,int x,int y,int w,int h,UINT);
// ---- pads, in the places of an Xbox pad
struct XINPUT_GAMEPAD{WORD wButtons;BYTE bLeftTrigger,bRightTrigger;SHORT sThumbLX,sThumbLY,sThumbRX,sThumbRY;};struct XINPUT_STATE{DWORD dwPacketNumber;XINPUT_GAMEPAD Gamepad;};
enum{XINPUT_GAMEPAD_DPAD_UP=1,XINPUT_GAMEPAD_DPAD_DOWN=2,XINPUT_GAMEPAD_DPAD_LEFT=4,XINPUT_GAMEPAD_DPAD_RIGHT=8,XINPUT_GAMEPAD_START=16,XINPUT_GAMEPAD_BACK=32,XINPUT_GAMEPAD_LEFT_THUMB=64,XINPUT_GAMEPAD_RIGHT_THUMB=128,XINPUT_GAMEPAD_LEFT_SHOULDER=256,XINPUT_GAMEPAD_RIGHT_SHOULDER=512,XINPUT_GAMEPAD_A=0x1000,XINPUT_GAMEPAD_B=0x2000,XINPUT_GAMEPAD_X=0x4000,XINPUT_GAMEPAD_Y=0x8000};
DWORD XInputGetState(DWORD,XINPUT_STATE*);
// ---- drawing of text and pictures into memory
enum{DT_LEFT=0,DT_CENTER=1,DT_VCENTER=4,DT_SINGLELINE=32,DT_NOPREFIX=0x800,DT_END_ELLIPSIS=0x8000};
enum{DEFAULT_CHARSET=1,ANTIALIASED_QUALITY=4,TRANSPARENT=1,HALFTONE=4,SRCCOPY=0xcc0020,BLACK_BRUSH=4,IMAGE_BITMAP=0,LR_LOADFROMFILE=16,DIB_RGB_COLORS=0,AC_SRC_OVER=0,BI_RGB=0};
#pragma pack(push,2)
struct BITMAPFILEHEADER{WORD bfType;DWORD bfSize;WORD bfReserved1,bfReserved2;DWORD bfOffBits;};
#pragma pack(pop)
struct BITMAPINFOHEADER{DWORD biSize;LONG biWidth,biHeight;WORD biPlanes,biBitCount;DWORD biCompression,biSizeImage;LONG biXPelsPerMeter,biYPelsPerMeter;DWORD biClrUsed,biClrImportant;};struct BITMAPINFO{BITMAPINFOHEADER bmiHeader;};
struct BLENDFUNCTION{BYTE BlendOp,BlendFlags,SourceConstantAlpha,AlphaFormat;};
HDC CreateCompatibleDC(HDC);void DeleteDC(HDC);HBITMAP CreateDIBSection(HDC,const BITMAPINFO*,UINT,void**bits,void*,DWORD);HBITMAP CreateCompatibleBitmap(HDC,int,int);HGDIOBJ SelectObject(HDC,HGDIOBJ);void DeleteObject(HGDIOBJ);HGDIOBJ GetStockObject(int);
HBRUSH CreateSolidBrush(COLORREF);void FillRect(HDC,const RECT*,HBRUSH);inline void GdiFlush(){}
HFONT CreateFontA(int h,int,int,int,int weight,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,const char*);inline void SetBkMode(HDC,int){}void SetTextColor(HDC,COLORREF);void DrawTextA(HDC,const char*,int,RECT*,UINT);
inline void SetStretchBltMode(HDC,int){}inline void SetBrushOrgEx(HDC,int,int,void*){}void StretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,DWORD);void AlphaBlend(HDC,int,int,int,int,HDC,int,int,int,int,BLENDFUNCTION);
HBITMAP LoadImageA(void*,const char*,UINT,int,int,UINT);
