// IDAS PC: window, picture, sound and controls around the board and the games.
#include <winsock2.h>
#include <windows.h>
#ifndef _WIN32
#include "win.h"
#include <signal.h>
#include <execinfo.h>
#include <ucontext.h>
#include <sys/syscall.h>
#endif
#include <psapi.h>
#include <d3d11.h>
#include <dxgi1_5.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <timeapi.h>
#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cstdarg>
#include <cmath>
#include <dbghelp.h>
#include "libretro.h"
#include "libretro_d3d.h"
#include "cfg/option.h"
extern std::string idasTextures,idasTextureName;void machineParts(FILE*);extern int idasView,idasFov;extern bool idasWideView;
#define ComPtr BoardPtr
#include "rend/dx11/idas_scene.h"
#undef ComPtr
#include "sound.h"
#include "picker.h"
#include "controls.h"
#include "link.h"
#include "steam.h"
using Microsoft::WRL::ComPtr; namespace fs=std::filesystem;

#include "idas_log.h"
static std::string root, saveDir, dataDir; static FILE* logFile;
static bool mute=false;static HWND win; static ComPtr<ID3D11Device> dev; static ComPtr<ID3D11DeviceContext> ctx; static ComPtr<IDXGISwapChain1> chain;
static ComPtr<ID3D11VertexShader> vs; static ComPtr<ID3D11PixelShader> ps; static ComPtr<ID3D11SamplerState> smp; static ComPtr<ID3D11ShaderResourceView> picture;
static ComPtr<ID3D11BlendState> opaque; static ComPtr<ID3D11DepthStencilState> noDepth; static ComPtr<ID3D11RasterizerState> raster;
static retro_hw_render_callback hw; static retro_hw_render_interface_d3d11 iface; static D3D_FEATURE_LEVEL level;
Settings conf; static Menu menu; static Picker* picker; static Controls* controls; static Wheel* rim; static bool learning,learnStop,again,newOptions,useConf; static std::string message; // again: start the same game anew
static bool back,offScreen; // offScreen: tests in a window nobody sees
 // back: Esc in a game returns to the start screen
static std::string linked,linkError; // how this cabinet is linked to another one, see link.h
static bool quit, fullscreen; static float aspect=4.f/3; static bool tearing;
#ifdef _WIN32
static WINDOWPLACEMENT placed{sizeof placed};
#endif
extern std::string idasShaderFile;
#ifdef _WIN32
extern "C" HRESULT WINAPI idasCompile(LPCVOID,SIZE_T,LPCSTR,const D3D_SHADER_MACRO*,ID3DInclude*,LPCSTR,LPCSTR,UINT,UINT,ID3DBlob**,ID3DBlob**); // shaders.cpp
#else
#define idasCompile D3DCompile
#endif
static std::map<std::string,std::string> options={
  {"reicast_region","USA"},{"reicast_broadcast","NTSC"},{"reicast_cable_type","VGA"},{"reicast_language","English"},{"reicast_hle_bios","disabled"},
  {"reicast_enable_dsp","enabled"},{"reicast_allow_service_buttons","enabled"},{"reicast_force_freeplay","disabled"},{"reicast_coin_limit","0"},
  {"reicast_internal_resolution","1920x1440"},{"reicast_alpha_sorting","per-pixel (accurate)"},{"reicast_oit_layers","64"},{"reicast_oit_abuffer_size","1GB"},{"reicast_threaded_rendering","disabled"},
  {"reicast_mipmapping","enabled"},{"reicast_fog","enabled"},{"reicast_volume_modifier_enable","enabled"},{"reicast_anisotropic_filtering","1"},
  {"reicast_gdrom_fast_loading","disabled"},{"reicast_analog_stick_deadzone","0%"},{"reicast_trigger_deadzone","0%"},{"reicast_auto_skip_frame","disabled"},
  {"reicast_widescreen_hack","disabled"},{"reicast_widescreen_cheats","disabled"},{"reicast_sh4clock","200"},{"reicast_emulate_framebuffer","disabled"},{"reicast_enable_rttb","enabled"}};

static void log(retro_log_level l,const char* f,...){ if(!logFile||l<RETRO_LOG_INFO)return; va_list a;va_start(a,f);vfprintf(logFile,f,a);va_end(a);if(l>=RETRO_LOG_WARN)fflush(logFile); }
static void fail(const std::string& s){ if(logFile){fprintf(logFile,"FAILED: %s\n",s.c_str());fclose(logFile);logFile=nullptr;idasLogDrain(5000);} if(win&&IsWindowVisible(win))MessageBoxA(win,s.c_str(),"SH-4AGE",MB_ICONERROR); ExitProcess(1); }

static bool environment(unsigned c,void* d){
  switch(c){
  case RETRO_ENVIRONMENT_GET_VARIABLE:{auto*v=(retro_variable*)d;auto i=options.find(v->key?v->key:"");v->value=i==options.end()?nullptr:i->second.c_str();return v->value;}
  case RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION:*(unsigned*)d=2;return true;
  case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2:case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2_INTL:{ // every setting without a value of mine gets its own default
    auto*o=c==RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2?(retro_core_options_v2*)d:((retro_core_options_v2_intl*)d)->us;for(auto*i=o->definitions;i&&i->key;++i)if(i->default_value)options.emplace(i->key,i->default_value);return true;}
  case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:*(bool*)d=newOptions;newOptions=false;return true;
  case RETRO_ENVIRONMENT_GET_LOG_INTERFACE:((retro_log_callback*)d)->log=log;return true;
  case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:*(const char**)d=dataDir.c_str();return true;
  case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:*(const char**)d=saveDir.c_str();return true;
  case RETRO_ENVIRONMENT_GET_PREFERRED_HW_RENDER:*(unsigned*)d=RETRO_HW_CONTEXT_DIRECT3D;return true;
  case RETRO_ENVIRONMENT_SET_HW_RENDER:hw=*(retro_hw_render_callback*)d;return hw.context_type==RETRO_HW_CONTEXT_DIRECT3D;
  case RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE:iface={RETRO_HW_RENDER_INTERFACE_D3D11,RETRO_HW_RENDER_INTERFACE_D3D11_VERSION,nullptr,dev.Get(),ctx.Get(),level,idasCompile};*(void**)d=&iface;return true;
  case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS:return true;
  case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:return true;
  case RETRO_ENVIRONMENT_SET_GEOMETRY:aspect=((retro_game_geometry*)d)->aspect_ratio;return true;
  case RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO:{auto*a=(retro_system_av_info*)d;aspect=a->geometry.aspect_ratio;log(RETRO_LOG_INFO,"picture rate now %.4f\n",a->timing.fps);return true;}
  case RETRO_ENVIRONMENT_SET_MESSAGE:log(RETRO_LOG_WARN,"message: %s\n",((retro_message*)d)->msg);return true;
  case RETRO_ENVIRONMENT_SHUTDOWN:quit=true;return true;
  }
  return false;
}
static int videoCalls,newPictures;
static void video(const void* d,unsigned,unsigned,size_t){ ++videoCalls; if(d!=RETRO_HW_FRAME_BUFFER_VALID)return; ++newPictures; if(!idasThreaded)picture=idasReady?idasReady->picture.get():nullptr; } // the painter takes it by itself

static void fullScreen(bool on){
  if(on==fullscreen)return;fullscreen=on;HWND h=win;
#ifndef _WIN32
  idasFull(h,on);
#else
  if(on){GetWindowPlacement(h,&placed);MONITORINFO mi{sizeof mi};GetMonitorInfo(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&mi);SetWindowLong(h,GWL_STYLE,WS_POPUP|(IsWindowVisible(h)?WS_VISIBLE:0));auto&r=mi.rcMonitor;SetWindowPos(h,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);}
  else{SetWindowLong(h,GWL_STYLE,WS_OVERLAPPEDWINDOW|(IsWindowVisible(h)?WS_VISIBLE:0));SetWindowPlacement(h,&placed);SetWindowPos(h,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);}
#endif
}
static int rateNow(){return conf["rate"];}  // 0: as the screen, 60: only the cabinet's own pictures, above 5000: as many as possible
static void openMenu(){if(menu.shown)return;{IdasHold h;menu.prepare(dev.Get(),ctx.Get());menu.show(!picker);menu.settle();}SetCursor(LoadCursor(nullptr,IDC_ARROW));}
// What the settings mean for the board
static int lines=9999,linesFor;  // how finely the card can draw in time, found out while playing. The setting is the most
static int wanted(){int h=conf["resolution"];if(h>0)return h;RECT r{0,0,0,720};if(win)GetClientRect(win,&r);for(int l:{480,720,960,1080,1440,1920})if(l>=r.bottom)return l;return 2160;}  // 0: as many as the window has
static bool softCard; // Linux without a graphics card: Mesa's software driver draws roads and cars black in the two faster transparency modes
static void toBoard(){
  int h=wanted();if(linesFor!=h||!conf["smooth"]){linesFor=h;lines=9999;}h=std::min(h,lines);options["reicast_internal_resolution"]=std::to_string(h*4/3)+"x"+std::to_string(h);int t=softCard?2:conf["transparency"];options["reicast_alpha_sorting"]=t==2?"per-pixel (accurate)":t==1?"per-triangle (normal)":"per-strip (fast, least accurate)";
  options["reicast_anisotropic_filtering"]=std::to_string(conf["filtering"]);options["reicast_widescreen_hack"]=conf["shape"]==1||conf["shape"]==3?"enabled":"disabled";config::SuperWidescreen.override(conf["shape"]==3);idasView=conf["view"];idasFov=conf["fov"];idasWideView=conf["shape"]==1||conf["shape"]==3;
  options["reicast_texupscale"]=std::to_string(conf["upscale"]);options["reicast_texupscale_max_filtered_texture_size"]="1024";if(conf["packs"]||conf["savetex"]){std::error_code e;for(auto&n:{idasTextureName,"saved/"+idasTextureName})if(!idasTextureName.empty())std::filesystem::create_directories(std::filesystem::u8path(idasTextures+"/"+n),e);}
  options["reicast_custom_textures"]=conf["packs"]?"enabled":"disabled";options["reicast_dump_textures"]=conf["savetex"]?"enabled":"disabled";
  options["reicast_force_freeplay"]=conf["freeplay"]?"enabled":"disabled";newOptions=true;}
static UINT chainFlags;static std::string rate;static void drawTo(ID3D11Texture2D*b);
#include "painter.h"
static Painter painter;static void say(const std::string&t){IdasHold h;message=t;painter.redraw=true;}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
  switch(m){
  case WM_CLOSE:quit=true;back=false;return 0;
  case WM_LBUTTONDOWN:if(intro.on){intro.skip=true;return 0;}[[fallthrough]];case WM_LBUTTONDBLCLK:case WM_MOUSEWHEEL:if(menu.shown){IdasHold k;menu.input(m,w,l,h);}return 0;
  case WM_KEYUP:{IdasHold k;menu.input(m,w,l,h);}return 0;
  case WM_CHAR:if(menu.shown){IdasHold k;menu.input(m,w,l,h);}return 0;
  case WM_KILLFOCUS:{IdasHold k;menu.input(m,w,l,h);}break;
  case WM_MOUSEMOVE:case WM_LBUTTONUP:if(menu.shown||picker){IdasHold k;if(menu.shown)menu.input(m,w,l,h);else if(picker)picker->mouse(GET_X_LPARAM(l),GET_Y_LPARAM(l),m==WM_LBUTTONUP);}return 0;
  case WM_SIZE:if(chain&&w!=SIZE_MINIMIZED){IdasHold k;ctx->OMSetRenderTargets(0,nullptr,nullptr);chain->ResizeBuffers(0,0,0,DXGI_FORMAT_UNKNOWN,chainFlags);painter.redraw=true;}return 0;
  case WM_SETCURSOR:if(fullscreen&&!picker&&!menu.shown&&LOWORD(l)==HTCLIENT){SetCursor(nullptr);return TRUE;}break;
  case WM_SYSCOMMAND:if((w&0xfff0)==SC_SCREENSAVE||(w&0xfff0)==SC_MONITORPOWER||(w&0xfff0)==SC_KEYMENU)return 0;break;
  case WM_KEYDOWN:case WM_SYSKEYDOWN:{
    const bool held=l&(1<<30),alt=l&(1<<29);
    if(!held&&!menu.waiting()&&(w==VK_F11||(w==VK_RETURN&&alt))){fullScreen(!fullscreen);if(useConf)conf.set("fullscreen",fullscreen);return 0;}
    if(intro.on&&w!=VK_ESCAPE){if(!held)intro.skip=true;return 0;}
    if(learning){if(w==VK_ESCAPE)learnStop=true;return 0;}
    if(menu.shown){IdasHold k;if(menu.waiting()){if(!held)menu.capture((int)w);}else if(!held&&(w==VK_F1||(w==VK_ESCAPE&&!menu.closeWindow()&&menu.nothingOpen())))menu.order("close");else menu.input(WM_KEYDOWN,w,l,h);return 0;}
    if(w==VK_F1){if(!held){openMenu();}return 0;}
    if(w==VK_ESCAPE&&!held)quit=true; // not while it is still held from the game before
    else if(picker&&!alt&&(!held||(w>=VK_LEFT&&w<=VK_DOWN))){IdasHold k;picker->key(w);}
    return 0;}
  }
  return DefWindowProcA(h,m,w,l);
}
// Text and menus are drawn by Windows into a picture of their own, which is then laid over the game's
static ComPtr<ID3D11PixelShader> psDim;static ComPtr<ID3D11SamplerState> hard;static ComPtr<ID3D11BlendState> adding;static ComPtr<ID3D11Texture2D> uiTex;static ComPtr<ID3D11ShaderResourceView> ui;static HDC uiDc;static HBITMAP uiMap;static void*uiBits;static int uiW,uiH;static std::string uiWas;
static void makeWindow(const char* title,bool show){
#ifndef _WIN32
  win=idasWindow(title,960,720,show,proc);if(!win)fail("The window could not be opened.");
#else
  WNDCLASSA c{};c.lpfnWndProc=proc;c.hInstance=GetModuleHandle(nullptr);c.hIcon=LoadIcon(c.hInstance,MAKEINTRESOURCE(1));c.lpszClassName="IDAS_PC";c.hCursor=LoadCursor(nullptr,IDC_ARROW);c.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);RegisterClassA(&c);
  int sh=GetSystemMetrics(SM_CYSCREEN),h=sh>=1300?960:720;RECT r{0,0,h*4/3,h};AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
  win=CreateWindowA("IDAS_PC",title,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,nullptr,nullptr,c.hInstance,nullptr);
#endif
  D3D_FEATURE_LEVEL want[]={D3D_FEATURE_LEVEL_11_1,D3D_FEATURE_LEVEL_11_0};
  ComPtr<IDXGIAdapter>chosen;if(auto n=getenv("IDAS_ADAPTER")){ComPtr<IDXGIFactory1>l;CreateDXGIFactory1(IID_PPV_ARGS(&l));for(UINT i=0;l->EnumAdapters(i,&chosen)==S_OK;i++){DXGI_ADAPTER_DESC d;chosen->GetDesc(&d);if(d.DedicatedVideoMemory>>20<(UINT)atoi(n)&&d.VendorId!=0x1414)break;chosen.Reset();}} // tests: the card with less memory than so many MB
  if(FAILED(D3D11CreateDevice(chosen.Get(),chosen?D3D_DRIVER_TYPE_UNKNOWN:D3D_DRIVER_TYPE_HARDWARE,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,want,2,D3D11_SDK_VERSION,&dev,&level,&ctx)))fail(
#ifdef _WIN32
    "No Direct3D 11 graphics card was found."
#else
    "No graphics card with Vulkan 1.3 was found. A newer graphics driver may help."
#endif
    );
  ComPtr<IDXGIDevice1> g;dev.As(&g);g->SetMaximumFrameLatency(1);ComPtr<IDXGIAdapter> a;g->GetAdapter(&a);
#ifndef _WIN32
  {DXGI_ADAPTER_DESC d{};if(SUCCEEDED(a->GetDesc(&d))&&(d.VendorId==0x10005||std::wstring(d.Description).find(L"llvmpipe")!=std::wstring::npos)){softCard=true;if(useConf)toBoard();}}
#endif
ComPtr<IDXGIFactory2> f;a->GetParent(IID_PPV_ARGS(&f));
  ComPtr<IDXGIFactory5> f5;BOOL t=FALSE;if(SUCCEEDED(f.As(&f5)))f5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING,&t,sizeof t);tearing=t;
  DXGI_SWAP_CHAIN_DESC1 d{};d.Format=DXGI_FORMAT_B8G8R8A8_UNORM;d.SampleDesc.Count=1;d.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;d.BufferCount=3;d.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;d.Flags=chainFlags=(tearing?DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING:0)
#ifdef _WIN32
    |DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT
#endif
    ;
  if(FAILED(f->CreateSwapChainForHwnd(dev.Get(),win,&d,nullptr,nullptr,&chain))&&show)fail("The window could not be prepared for drawing.");
#ifdef _WIN32
  {ComPtr<IDXGISwapChain2>c2;if(SUCCEEDED(chain.As(&c2))){c2->SetMaximumFrameLatency(1);painter.latch=c2->GetFrameLatencyWaitableObject();}}
  f->MakeWindowAssociation(win,DXGI_MWA_NO_ALT_ENTER);
#endif
  const char* s="Texture2D t:register(t0);SamplerState s:register(s0);struct V{float4 p:SV_Position;float2 u:T;};V v(uint i:SV_VertexID){V o;o.u=float2((i<<1)&2,i&2);o.p=float4(o.u*float2(2,-2)+float2(-1,1),0,1);return o;}float4 p(V i):SV_Target{return float4(t.Sample(s,i.u).rgb,1);}";
  ComPtr<ID3DBlob> b;idasCompile(s,strlen(s),0,0,0,"v","vs_5_0",0,0,&b,nullptr);dev->CreateVertexShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&vs);b.Reset();
  idasCompile(s,strlen(s),0,0,0,"p","ps_5_0",0,0,&b,nullptr);dev->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&ps);
  D3D11_SAMPLER_DESC q{};q.Filter=D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;q.AddressU=q.AddressV=q.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;q.MaxLOD=1e9f;dev->CreateSamplerState(&q,&smp);
  D3D11_BLEND_DESC bd{};bd.RenderTarget[0].RenderTargetWriteMask=15;dev->CreateBlendState(&bd,&opaque);D3D11_DEPTH_STENCIL_DESC dd{};dev->CreateDepthStencilState(&dd,&noDepth);
  D3D11_RASTERIZER_DESC rd{};rd.FillMode=D3D11_FILL_SOLID;rd.CullMode=D3D11_CULL_NONE;dev->CreateRasterizerState(&rd,&raster);
  s="Texture2D t:register(t0);SamplerState s:register(s0);float4 p(float4 q:SV_Position,float2 u:T):SV_Target{return float4(t.Sample(s,u).rgb*.1,1);}";b.Reset();idasCompile(s,strlen(s),0,0,0,"p","ps_5_0",0,0,&b,nullptr);dev->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&psDim);
  q.Filter=D3D11_FILTER_MIN_MAG_MIP_POINT;dev->CreateSamplerState(&q,&hard);auto&z=bd.RenderTarget[0];z.BlendEnable=TRUE;z.SrcBlend=z.DestBlend=z.SrcBlendAlpha=z.DestBlendAlpha=D3D11_BLEND_ONE;z.BlendOp=z.BlendOpAlpha=D3D11_BLEND_OP_ADD;dev->CreateBlendState(&bd,&adding);
#ifdef _WIN32
  if(show){if(offScreen)SetWindowPos(win,HWND_BOTTOM,-20000,0,0,0,SWP_NOSIZE|SWP_NOACTIVATE);ShowWindow(win,mute||offScreen?SW_SHOWNOACTIVATE:SW_SHOW);if(!mute)SetForegroundWindow(win);}
#endif
}
static bool drawUi(int W,int H){
  std::string what=!message.empty()?"m"+message:picker?"picker":!rate.empty()?"r"+rate:"";if(what.empty())return false;
  bool fresh=what!=uiWas||(picker&&picker->dirty);
  if(W!=uiW||H!=uiH||!uiTex){fresh=true;uiW=W;uiH=H;if(!uiDc)uiDc=CreateCompatibleDC(nullptr);BITMAPINFO i{};i.bmiHeader={sizeof i.bmiHeader,W,-H,1,32};auto n=CreateDIBSection(uiDc,&i,DIB_RGB_COLORS,&uiBits,nullptr,0);SelectObject(uiDc,n);if(uiMap)DeleteObject(uiMap);uiMap=n;
    D3D11_TEXTURE2D_DESC d{(UINT)W,(UINT)H,1,1,DXGI_FORMAT_B8G8R8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE};uiTex.Reset();ui.Reset();if(FAILED(dev->CreateTexture2D(&d,nullptr,&uiTex)))return false;dev->CreateShaderResourceView(uiTex.Get(),nullptr,&ui);}
  if(fresh){uiWas=what;RECT r{0,0,W,H};FillRect(uiDc,&r,(HBRUSH)GetStockObject(BLACK_BRUSH));if(!message.empty())line(uiDc,r,message,std::max(12,H/18),RGB(255,255,255),DT_CENTER,600);else if(picker)picker->draw(uiDc,r);else line(uiDc,{H/60,H/80,W,H/80+H/24},rate,H/36,RGB(120,255,120));GdiFlush();ctx->UpdateSubresource(uiTex.Get(),0,nullptr,uiBits,W*4,0);}
  return true;}
static void drawTo(ID3D11Texture2D*b){
  ComPtr<ID3D11RenderTargetView> v;if(!b||FAILED(dev->CreateRenderTargetView(b,nullptr,&v)))return;
  D3D11_TEXTURE2D_DESC d;b->GetDesc(&d);if(intro.on){intro.draw(v.Get(),(float)d.Width,(float)d.Height);return;}float black[4]{0,0,0,1};ctx->ClearRenderTargetView(v.Get(),black);const bool over=drawUi(d.Width,d.Height),dim=!message.empty();
  float W=(float)d.Width,H=(float)d.Height,a=conf["shape"]==2?W/H:aspect,w=std::min(W,H*a),h=w/a;D3D11_VIEWPORT p{std::floor((W-w)/2),std::floor((H-h)/2),w,h,0,1};
  ctx->OMSetRenderTargets(1,v.GetAddressOf(),nullptr);ctx->OMSetBlendState(opaque.Get(),nullptr,~0u);ctx->OMSetDepthStencilState(noDepth.Get(),0);ctx->RSSetState(raster.Get());ctx->RSSetViewports(1,&p);
  ctx->IASetInputLayout(nullptr);ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);ctx->VSSetShader(vs.Get(),nullptr,0);ctx->GSSetShader(nullptr,nullptr,0);ctx->PSSetShader(dim?psDim.Get():ps.Get(),nullptr,0);
  if(picture){ctx->PSSetShaderResources(0,1,picture.GetAddressOf());ctx->PSSetSamplers(0,1,conf["sharp"]?hard.GetAddressOf():smp.GetAddressOf());ctx->Draw(3,0);}
  if(over){p={0,0,W,H,0,1};ctx->RSSetViewports(1,&p);ctx->OMSetBlendState(adding.Get(),nullptr,~0u);ctx->PSSetShader(ps.Get(),nullptr,0);ctx->PSSetShaderResources(0,1,ui.GetAddressOf());ctx->PSSetSamplers(0,1,hard.GetAddressOf());ctx->Draw(3,0);ctx->OMSetBlendState(opaque.Get(),nullptr,~0u);}
  if(menu.shown&&message.empty()){ctx->OMSetRenderTargets(1,v.GetAddressOf(),nullptr);menu.draw(win,dev.Get(),ctx.Get(),(int)W,(int)H);}
  ID3D11RenderTargetView* n=nullptr;ctx->OMSetRenderTargets(1,&n,nullptr);ID3D11ShaderResourceView* z=nullptr;ctx->PSSetShaderResources(0,1,&z);}
// How long the graphics card works on a picture. The answer comes a few pictures later, so nobody waits for it.
static struct Card{struct One{ComPtr<ID3D11Query>all,from,to;bool open=false;}ring[8];int at=0;bool on=false;double last=0,sum=0,most=0;long n=0;std::vector<float>each;
  void begin(){if(!ring[0].all)for(auto&o:ring){D3D11_QUERY_DESC d{D3D11_QUERY_TIMESTAMP_DISJOINT};dev->CreateQuery(&d,&o.all);d.Query=D3D11_QUERY_TIMESTAMP;dev->CreateQuery(&d,&o.from);dev->CreateQuery(&d,&o.to);}
    for(auto&o:ring)if(o.open){D3D11_QUERY_DATA_TIMESTAMP_DISJOINT j;UINT64 a,b;if(ctx->GetData(o.all.Get(),&j,sizeof j,D3D11_ASYNC_GETDATA_DONOTFLUSH)!=S_OK||ctx->GetData(o.from.Get(),&a,8,1)!=S_OK||ctx->GetData(o.to.Get(),&b,8,1)!=S_OK)continue;o.open=false;if(j.Disjoint)continue;last=double(b-a)*1000/j.Frequency;sum+=last;most=std::max(most,last);n++;each.push_back((float)last);}
    on=!ring[at].open;if(on){ctx->Begin(ring[at].all.Get());ctx->End(ring[at].from.Get());}}
  void end(){if(!on)return;ctx->End(ring[at].to.Get());ctx->End(ring[at].all.Get());ring[at].open=true;at=(at+1)%8;}
}card;
// The card often needs longer for a picture than the chosen rate allows: from now on the game is drawn less finely. Above 60 pictures never less finely than the window shows
static void keepUp(){
  if(!conf["resolution"]&&linesFor!=wanted()){IdasHold h;toBoard();painter.rest=120;return;}if(!painter.tooSlow.exchange(false)||!conf["smooth"]||menu.shown)return;RECT r;GetClientRect(win,&r);const int now=std::min(wanted(),lines);
  for(int l:{1920,1440,1080,960,720,480})if(l<now&&(l>=r.bottom||painter.card>950/60.)){lines=l;IdasHold h;toBoard();painter.rest=120;if(logFile)fprintf(logFile,"SMOOTH picture %d: the card is too slow for %d lines (%.1f ms, %.1f allowed), now %d\n",newPictures,now,(float)painter.card,(float)painter.budget,l);break;}}
static void savePicture(const std::string& path,ComPtr<ID3D11Texture2D> t=nullptr){
  IdasHold h;if(!t){if(!picture)return;ComPtr<ID3D11Resource> r;picture->GetResource(&r);r.As(&t);}ComPtr<ID3D11Texture2D> c;D3D11_TEXTURE2D_DESC d;t->GetDesc(&d);d.Usage=D3D11_USAGE_STAGING;d.BindFlags=0;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;d.MiscFlags=0;dev->CreateTexture2D(&d,nullptr,&c);ctx->CopyResource(c.Get(),t.Get());
  D3D11_MAPPED_SUBRESOURCE m;if(FAILED(ctx->Map(c.Get(),0,D3D11_MAP_READ,0,&m)))return;BITMAPFILEHEADER f{};BITMAPINFOHEADER i{};i.biSize=sizeof i;i.biWidth=d.Width;i.biHeight=-(int)d.Height;i.biPlanes=1;i.biBitCount=32;f.bfType=0x4d42;f.bfOffBits=sizeof f+sizeof i;f.bfSize=f.bfOffBits+d.Width*d.Height*4;
  std::ofstream o(path,std::ios::binary);o.write((char*)&f,sizeof f);o.write((char*)&i,sizeof i);for(UINT y=0;y<d.Height;++y)o.write((char*)m.pData+y*m.RowPitch,d.Width*4);ctx->Unmap(c.Get(),0);
}

// If the program ever stops by itself, the log says where.
#ifndef _WIN32
static void crashed(int sig,siginfo_t*i,void*u){
  static std::atomic<int>times{0};if(times++)_exit(128+sig);if(logFile){fprintf(logFile,"CRASH signal %d at %p, address %p\n",sig,(void*)((ucontext_t*)u)->uc_mcontext.gregs[REG_RIP],i->si_addr);void*at[40];int n=backtrace(at,40);if(char**t=backtrace_symbols(at,n))for(int k=0;k<n;k++)fprintf(logFile,"  %s\n",t[k]);fflush(logFile);idasLogDrain(5000);}_exit(128+sig);}
static void watchCrashes(){void*warm[2];backtrace(warm,2);static char room[256<<10];stack_t s{room,0,sizeof room};sigaltstack(&s,nullptr);struct sigaction a{};a.sa_sigaction=crashed;a.sa_flags=SA_SIGINFO|SA_ONSTACK;for(int k:{SIGSEGV,SIGBUS,SIGILL,SIGFPE,SIGABRT})sigaction(k,&a,nullptr);}
#include "idas_save.h"
#include "translate.h"
#include "cpu.h"
void(*idasForce)(int,float,float,unsigned)=nullptr;
double idasTime[8];
static std::atomic<long long>frameStart{0};
static void watchStalls(int least,bool end){long long told=0;for(;;){Sleep(end?200:5);long long t=frameStart;LARGE_INTEGER n;QueryPerformanceCounter(&n);if(!t||t==told||(n.QuadPart-t)/1000000<least)continue;told=t;fprintf(logFile,"STALL\n");if(end){fprintf(logFile,"HANG: stopped\n");fflush(logFile);idasLogDrain(5000);_exit(3);}}}
static void stayInMemory(){}
#else
static LONG WINAPI crashed(EXCEPTION_POINTERS* e){
  if(!logFile)return EXCEPTION_EXECUTE_HANDLER;HANDLE p=GetCurrentProcess();SymSetOptions(SYMOPT_UNDNAME|SYMOPT_LOAD_LINES);SymInitialize(p,nullptr,TRUE);
  fprintf(logFile,"CRASH %08lx at %p\n",e->ExceptionRecord->ExceptionCode,e->ExceptionRecord->ExceptionAddress);fflush(logFile);
  {HMODULE m=nullptr;char n[MAX_PATH]{};GetModuleHandleExA(6,(char*)e->ExceptionRecord->ExceptionAddress,&m);GetModuleFileNameA(m,n,MAX_PATH);fprintf(logFile,"  in %s +%llx, thread %lu, address %llx, sp %llx\n",n,(unsigned long long)((char*)e->ExceptionRecord->ExceptionAddress-(char*)m),GetCurrentThreadId(),(unsigned long long)e->ExceptionRecord->ExceptionInformation[1],(unsigned long long)e->ContextRecord->Rsp);fflush(logFile);}
  CONTEXT c=*e->ContextRecord;STACKFRAME64 f{};f.AddrPC.Offset=c.Rip;f.AddrStack.Offset=c.Rsp;f.AddrFrame.Offset=c.Rbp;f.AddrPC.Mode=f.AddrStack.Mode=f.AddrFrame.Mode=AddrModeFlat;
  for(int i=0;i<24&&StackWalk64(IMAGE_FILE_MACHINE_AMD64,p,GetCurrentThread(),&f,&c,nullptr,SymFunctionTableAccess64,SymGetModuleBase64,nullptr)&&f.AddrPC.Offset;++i){
    char b[sizeof(SYMBOL_INFO)+256]{};auto*y=(SYMBOL_INFO*)b;y->SizeOfStruct=sizeof(SYMBOL_INFO);y->MaxNameLen=255;DWORD64 d=0;IMAGEHLP_LINE64 l{sizeof l};DWORD o=0;bool n=SymFromAddr(p,f.AddrPC.Offset,&d,y);bool g=SymGetLineFromAddr64(p,f.AddrPC.Offset,&o,&l);
    fprintf(logFile,"  %s +%llx %s:%lu\n",n?y->Name:"?",(unsigned long long)d,g?l.FileName:"",g?l.LineNumber:0);fflush(logFile);}
  fflush(logFile);idasLogDrain(5000);return EXCEPTION_EXECUTE_HANDLER;
}
#include "idas_save.h"
#include "translate.h"
#include "cpu.h"
void(*idasForce)(int,float,float,unsigned)=nullptr;
double idasTime[8];
// Test runs with --stalls: when a frame takes longer than 30 ms, writes where the program is at that moment
static std::atomic<long long> frameStart{0};static HANDLE mainThread;
static void watchStalls(int least,bool end){LARGE_INTEGER F,n;QueryPerformanceFrequency(&F);HANDLE p=GetCurrentProcess();SymSetOptions(SYMOPT_UNDNAME|SYMOPT_LOAD_LINES);SymInitialize(p,nullptr,TRUE);long long told=0;
  for(;;){Sleep(5);long long t=frameStart;QueryPerformanceCounter(&n);if(!t||t==told||(n.QuadPart-t)*1000/F.QuadPart<least)continue;told=t;DWORD64 at[48];int k=0;SuspendThread(mainThread);CONTEXT c{};c.ContextFlags=CONTEXT_FULL;GetThreadContext(mainThread,&c);STACKFRAME64 f{};f.AddrPC.Offset=c.Rip;f.AddrStack.Offset=c.Rsp;f.AddrFrame.Offset=c.Rbp;f.AddrPC.Mode=f.AddrStack.Mode=f.AddrFrame.Mode=AddrModeFlat;
    while(k<48&&StackWalk64(IMAGE_FILE_MACHINE_AMD64,p,mainThread,&f,&c,nullptr,SymFunctionTableAccess64,SymGetModuleBase64,nullptr)&&f.AddrPC.Offset)at[k++]=f.AddrPC.Offset;ResumeThread(mainThread);
    fprintf(logFile,"STALL");for(int i=0;i<k;i++){char b[sizeof(SYMBOL_INFO)+256]{};auto*y=(SYMBOL_INFO*)b;y->SizeOfStruct=sizeof(SYMBOL_INFO);y->MaxNameLen=255;DWORD64 d=0;IMAGEHLP_LINE64 l{sizeof l};DWORD o=0;if(SymFromAddr(p,at[i],&d,y)&&(i<1||SymGetLineFromAddr64(p,at[i],&o,&l)))fprintf(logFile," < %s:%lu",y->Name,l.LineNumber);}fprintf(logFile,"\n");if(end){fprintf(logFile,"HANG: stopped\n");fflush(logFile);idasLogDrain(5000);TerminateProcess(p,3);}}}
// Tests: PROFILE=file: looks every millisecond where the game's thread is, and counts
static void profile(const char*file){HANDLE p=GetCurrentProcess();SymSetOptions(SYMOPT_UNDNAME|SYMOPT_LOAD_LINES);SymInitialize(p,nullptr,TRUE);std::map<DWORD64,int>n;std::vector<std::pair<DWORD64,DWORD64>>at;
  const double end=seconds()+atof(getenv("PROFILE_S")?getenv("PROFILE_S"):"20");Sleep(atoi(getenv("PROFILE_AT")?getenv("PROFILE_AT"):"0")*1000);while(seconds()<end+atof(getenv("PROFILE_AT")?getenv("PROFILE_AT"):"0")){Sleep(1);if(!frameStart)continue;if(getenv("PROFILE_LONG")){LARGE_INTEGER q,w;QueryPerformanceCounter(&q);QueryPerformanceFrequency(&w);if(double(q.QuadPart-frameStart)/w.QuadPart*1000<atof(getenv("PROFILE_LONG")))continue;}SuspendThread(mainThread);CONTEXT c{};c.ContextFlags=CONTEXT_CONTROL;GetThreadContext(mainThread,&c);ResumeThread(mainThread);n[c.Rip]++;}
  std::map<std::string,int>f;int all=0;for(auto&x:n){char b[sizeof(SYMBOL_INFO)+256]{};auto*y=(SYMBOL_INFO*)b;y->SizeOfStruct=sizeof(SYMBOL_INFO);y->MaxNameLen=255;DWORD64 d=0;IMAGEHLP_MODULE64 m{sizeof m};SymGetModuleInfo64(p,x.first,&m);std::string s=std::string(m.ModuleName)+" ";if(!strncmp(m.ModuleName,"IDAS",4)||!strncmp(m.ModuleName,"nt",2))s+=SymFromAddr(p,x.first,&d,y)?y->Name:"?";f[s]+=x.second;all+=x.second;}
  std::vector<std::pair<int,std::string>>v;for(auto&x:f)v.push_back({x.second,x.first});std::sort(v.rbegin(),v.rend());std::ofstream o(file);for(auto&x:v)if(x.first*500>all)o<<x.first*100./all<<" % "<<x.second<<"\n";o<<all<<" looks\n";}
// Everything the game can need is brought into memory before it starts and stays there. Otherwise Windows reads parts of the programs from the disk at first use, in the middle of a race.
static void stayInMemory(){
  SetProcessWorkingSetSizeEx(GetCurrentProcess(),(SIZE_T)900<<20,(SIZE_T)3000<<20,QUOTA_LIMITS_HARDWS_MIN_DISABLE|QUOTA_LIMITS_HARDWS_MAX_DISABLE);
  HMODULE m[512];DWORD n=0;size_t all=0,held=0;volatile char sum=0;if(!EnumProcessModules(GetCurrentProcess(),m,sizeof m,&n))return;
  for(DWORD i=0;i<n/sizeof(HMODULE)&&i<512;i++){MODULEINFO f{};if(!GetModuleInformation(GetCurrentProcess(),m[i],&f,sizeof f))continue;char*b=(char*)f.lpBaseOfDll,*e=b+f.SizeOfImage;WIN32_MEMORY_RANGE_ENTRY r{b,f.SizeOfImage};PrefetchVirtualMemory(GetCurrentProcess(),1,&r,0);
    MEMORY_BASIC_INFORMATION q;for(char*p=b;p<e&&VirtualQuery(p,&q,sizeof q);p=(char*)q.BaseAddress+q.RegionSize)if(q.State==MEM_COMMIT&&!(q.Protect&(PAGE_NOACCESS|PAGE_GUARD))){for(char*x=(char*)q.BaseAddress;x<(char*)q.BaseAddress+q.RegionSize;x+=4096)sum=sum+*x;all+=q.RegionSize;if(VirtualLock(q.BaseAddress,q.RegionSize))held+=q.RegionSize;}}
  log(RETRO_LOG_INFO,"programs in memory: %zu MB, kept there: %zu MB\n",all>>20,held>>20);}
#endif
// Test runs: the whole window as somebody would see it, with menus
static void saveLook(const std::string&path){IdasHold h;D3D11_TEXTURE2D_DESC d{1280,720,1,1,DXGI_FORMAT_B8G8R8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_RENDER_TARGET};ComPtr<ID3D11Texture2D>t;dev->CreateTexture2D(&d,nullptr,&t);drawTo(t.Get());savePicture(path,t);}
static void drawOff(){static ComPtr<ID3D11Texture2D>t;if(!t){D3D11_TEXTURE2D_DESC d{1280,720,1,1,DXGI_FORMAT_B8G8R8A8_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_RENDER_TARGET};dev->CreateTexture2D(&d,nullptr,&t);}drawTo(t.Get());}
#ifndef _WIN32
static void pump(){idasPump();}
#else
static void pump(){MSG m;while(PeekMessageA(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageA(&m);}}
#endif
static void learnWheel(){
  if(!rim)return;rim->search();if(!rim->present()){say("No steering wheel was found.");for(int i=0;i<150&&!quit;i++){pump();Sleep(10);}say("");return;}
  learning=true;learnStop=false;rim->learn([](const std::string&t){if(t!=message)say(t);},[]{pump();return!quit&&!learnStop;});learning=false;say("");}
// What was clicked in the menu is done here, not where it is drawn
static void actMenu(){decltype(menu.take())t;{IdasHold h;t=menu.take();}for(auto&x:t)(x.first?menu.changed:menu.order)(x.second);}
void testDriver(const std::string&,unsigned,FILE*);void testDrive(long,double&,double&,double&);extern bool idasCardLog,idasDevMenu;extern FILE* idasRecord;extern long long idasClock;extern FILE*idasSound;
#ifndef _WIN32
static bool canWrite(const std::string&d){return!access(d.c_str(),W_OK);}
#else
static bool canWrite(const std::string&d){const std::string t=d+"/.try"+std::to_string(GetCurrentProcessId());HANDLE h=CreateFileA(t.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_FLAG_DELETE_ON_CLOSE,nullptr);if(h==INVALID_HANDLE_VALUE)return false;CloseHandle(h);return true;} // a folder like "Program Files" is not
#endif
#ifndef _WIN32
int main(int __argc,char**__argv){
  const std::string me=idasMe();
  if(!getenv("DXVK_LOG_LEVEL")){setenv("DXVK_LOG_LEVEL","none",1);setenv("DXVK_WSI_DRIVER","SDL2",0);execv(me.c_str(),__argv);} // DXVK reads these before this program begins
#else
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR,int){
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  char me[MAX_PATH];GetModuleFileNameA(nullptr,me,MAX_PATH);
#endif
  root=fs::path(me).parent_path().string();{std::error_code e;const auto up=fs::path(root).parent_path().string();if(!fs::exists(root+"/data",e)&&fs::exists(up+"/data",e)&&fs::exists(up+"/front",e))root=up;}const std::string program=root; // the build folder lies inside the project
#ifndef _WIN32
  if(!canWrite(root)){const char*x=getenv("XDG_DATA_HOME"),*h=getenv("HOME");root=(x&&*x?std::string(x):std::string(h?h:"/tmp")+"/.local/share")+"/SH-4AGE";std::error_code e;fs::create_directories(root,e);}
  idasFont=program+"/data/Roboto-Medium.ttf";idasShaderFile=program+"/data/dc/shaders_made.bin";
#else
  if(!canWrite(root)){char t[MAX_PATH*2];if(GetEnvironmentVariableA("LOCALAPPDATA",t,sizeof t))root=std::string(t)+"/SH-4AGE";std::error_code e;fs::create_directories(root,e);}
#endif
  std::string game,script,out,list,made,cpu="native",setupFrom;int watch=0;bool learn=false,stalls=false,startScreen=false,fsArg=__argc==1;int mode=0;std::string line;unsigned car=0;int first=1;long frames=0;int every=0;bool visible=true,fast=false;saveDir=root+"/save";
  for(int i=1;i<__argc;++i){std::string a=__argv[i];auto next=[&]{return std::string(i+1<__argc?__argv[++i]:"");};
    if(a=="--test"){visible=false;fast=true;out=next();}else if(a=="--script")script=next();else if(a=="--frames")frames=std::stol(next());else if(a=="--every")every=std::stoi(next());else if(a=="--save")saveDir=next();
    else if(a=="--set"){auto s=next();auto e=s.find('=');options["reicast_"+s.substr(0,e)]=s.substr(e+1);}else if(a=="--fullscreen")fsArg=true;else if(a=="--home")back=true;else if(a=="--off-screen")offScreen=true;else if(a=="--settings")useConf=true;else if(a=="--start-screen")startScreen=true;else if(a=="--record")out=next();else if(a=="--blocks")idasRecord=fopen(next().c_str(),"w");else if(a=="--translate"){list=next();made=next();visible=false;fast=true;}else if(a=="--cpu")cpu=next();else if(a=="--mute")mute=true;else if(a=="--drive")line=next();else if(a=="--car")car=std::stoul(next(),0,16);else if(a=="--cardlog")idasCardLog=true;else if(a=="--stalls")stalls=true;else if(a=="--wheel")learn=true;else if(a=="--dev")idasDevMenu=true;else if(a=="--setup")setupFrom=next();else if(a=="--link")linked=next();else if(a=="--pick")first=std::stoi(next());else if(a=="--voices")idasSound=fopen(next().c_str(),"w");else if(a=="--watch"){watch=std::stoi(next());idasClock=1767268800;}else game=a;}
  if(game=="1")game="initdexp";if(game=="2")game="initdv2e";if(game=="3")game="initdv3e";
  if(visible&&script.empty())useConf=true;std::string pickedBy;long f=0;dataDir=root+"/data";fs::create_directories(saveDir);
  if(!setupFrom.empty()){FILE*o=fopen((saveDir+"/setup.txt").c_str(),"w");for(auto&t:setup::prepare(setupFrom,dataDir,true)){if(o)fprintf(o,"%s\n",t.c_str());printf("%s\n",t.c_str());}if(o)fclose(o);ExitProcess(0);}
  if(!out.empty())fs::create_directories(out);if(useConf){conf.load(saveDir+"/settings.txt");toBoard();}
  if(game.empty()&&((visible&&script.empty()&&!frames)||startScreen))startScreen=true;
#ifdef _WIN32
  CoInitializeEx(nullptr,COINIT_MULTITHREADED);timeBeginPeriod(1);
#endif
  makeWindow("SH-4AGE",visible);painter.record=getenv("PAINT");if(visible){idasThreaded=true;SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL);}if(visible&&fsArg&&(!useConf||conf["fullscreen"]))fullScreen(true);
  Sound sound;Controls ctl(win,script);controls=&ctl;ctl.menuButton=openMenu;if(visible&&!mute){rim=new Wheel(win,saveDir+"/wheel.txt");ctl.rim=rim;}
  auto live=[&]{sound.gain=conf["volume"]/100.f;if(rim){rim->scale=conf["force"]/100.0;rim->turned=conf["reverse"];}};live();
  menu.wheelName=[]{return!rim||!rim->present()?std::string("none found"):rim->name+(rim->ready()?"":" (not set up)");};
  menu.changed=[&](const std::string&k){live();if(k=="fullscreen"||k=="*")fullScreen(conf["fullscreen"]);if(k=="*"||k=="resolution"||k=="transparency"||k=="filtering"||k=="shape"||k=="view"||k=="fov"||k=="upscale"||k=="packs"||k=="savetex")toBoard();if(k=="freeplay")options["reicast_force_freeplay"]=conf[k]?"enabled":"disabled";};
  ctl.change=[&](const std::string&k,int v){if(logFile)fprintf(logFile,"SET %s %d\n",k.c_str(),v);conf.put(k,v);menu.changed(k);};
  menu.tryOut=[&](double&s,double&g,double&b){s=ctl.tryS;g=ctl.tryG;b=ctl.tryB;};
  menu.order=[&](const std::string&w){
    if(w.compare(0,4,"game")==0||w=="unplug"||w=="dev")linked.clear();if(w.compare(0,4,"game")==0||w=="quit")menu.lobby.cancel();
    if(w=="wheel"){learnWheel();return;}{IdasHold h;menu.hide();}ctl.hold=true;if(fullscreen&&!picker)SetCursor(nullptr);
    if(w=="test")ctl.testFrames=10;else if(w.size()==5&&!w.compare(0,4,"game")){int n=w[4]-'0';if(picker){IdasHold h;picker->at=n-1;picker->mode=0;picker->chosen=n;picker->how="menu";}else{first=n;again=quit=true;}}else if(w=="restart"||w=="dev"||w=="unplug"){again=quit=true;if(w=="dev")idasDevMenu=!idasDevMenu;}else if(w=="start"){back=quit=true;}else if(w=="quit"){back=false;quit=true;}};
  auto look=[&](long n){if(!out.empty()&&ctl.look(n)){char t[64];snprintf(t,64,"/look_%06ld.bmp",n);saveLook(out+t);}};
  // Somebody to play with was found: this game starts again, linked to the other one
  auto partner=[&]{std::string how;int g;if(!menu.lobby.matched(how,g))return false;linked=how;first=g;IdasHold h;menu.hide();return true;};
  if(const char*t=getenv("IDAS_LOBBY")){std::string w=t;SetEnvironmentVariableA("IDAS_LOBBY",nullptr);auto c=w.find(':');std::string x=c==std::string::npos?"":w.substr(c+1);w=w.substr(0,c);auto&l=menu.lobby; // tests press the tab's buttons this way
    if(w=="wait")l.waitLan(atoi(x.c_str()));else if(w=="search")l.searchLan();else if(w=="join")l.joinLan(x);else if(w=="code")l.waitCode(atoi(x.c_str()));else if(w=="enter")l.joinCode(x);else if(w=="random")l.random(atoi(x.c_str()),true);}
  if(startScreen){ // no stage named
    Picker p(win,dataDir,first);picker=&p;if(visible)painter.start();if(visible&&!offScreen)SetForegroundWindow(win);menu.settle();
    while(!quit&&!p.chosen){if(partner()){IdasHold h;p.at=first-1;p.mode=0;p.chosen=first;p.how="multiplayer";break;}pump();
#ifndef _WIN32
        if(idasHasDrop())setup::begin(win,dataDir,1);
#endif
        ctl.events(f);{IdasHold h;p.step();}auto c=ctl.pressed();if(menu.shown){{IdasHold h;menu.pad(c);}ctl.poll(-1);if(!visible)drawOff();actMenu();}else{IdasHold h;static std::vector<int>was={99};if(was!=std::vector<int>{99})for(int x:c)if(!std::count(was.begin(),was.end(),x)){int k=x==0||x==21?VK_UP:x==1||x==20?VK_DOWN:x==2||x==18?VK_LEFT:x==3||x==19?VK_RIGHT:x==12||x==4?VK_RETURN:0;if(x==7)openMenu();else if(k){p.key(k);if(p.chosen)p.how="pad";}}was=c;
        if(rim&&rim->ready()){static int side=0;static bool go=true;rim->poll();int d=rim->steer>.15?1:rim->steer<-.15?-1:0;if(d&&d!=side)p.key(d>0?VK_RIGHT:VK_LEFT);side=d;if(rim->start&&!go){p.key(VK_RETURN);p.how="wheel";}go=rim->start;}}
      look(f);++f;if(visible)Sleep(8);if(!visible&&f>20000)quit=true;}
    {IdasHold h;picker=nullptr;}first=p.at+1;pickedBy=p.how;if(quit){setup::stop();menu.lobby.cancel();steam::stop();painter.stop();idasSaveWait();ExitProcess(0);}
    back=true;game=first==1?"initdexp":first==2?"initdv2e":"initdv3e";mode=p.mode;if(mode==2)idasDevMenu=true;ctl.hold=true;if(visible)say("Loading Stage "+std::to_string(first)+"...");}
  if(game.empty())game="initdexp";
  first=game=="initdv2e"?2:game=="initdv3e"?3:1;
  logFile=idasLogOpen((out.empty()?saveDir:out)+"/log_"+game+".txt");
#ifdef _WIN32
  {ULONG keep=65536;SetThreadStackGuarantee(&keep);}SetUnhandledExceptionFilter(crashed);
#else
  watchCrashes();
#endif
  if(!pickedBy.empty())log(RETRO_LOG_INFO,"chosen on the start screen by %s\n",pickedBy.c_str());
  if(!fs::exists(dataDir+"/"+game+"/disc.bin"))fail("This stage is not there yet. Start SH-4AGE without a stage and choose the folder with your game disc.");
  const char* title=game=="initdexp"?"SH-4AGE - Stage 1":game=="initdv2e"?"SH-4AGE - Stage 2":"SH-4AGE - Stage 3";
  SetWindowTextA(win,title);if(fullscreen)SetCursor(nullptr);
  if(!line.empty()&&logFile){testDriver(line,car,logFile);ctl.pilot=testDrive;}ctl.desk=menu.makers=idasDevMenu;menu.stage=first;
  sound.mute=mute;static Sound* S=&sound;static Controls* C=&ctl;
  retro_set_environment(environment);retro_set_video_refresh(video);retro_set_audio_sample([](int16_t,int16_t){});
  retro_set_audio_sample_batch([](const int16_t* p,size_t n){S->put(p,n);return n;});retro_set_input_poll([]{});
  retro_set_input_state([](unsigned p,unsigned d,unsigned i,unsigned id){return C->state(p,d,i,id);});
  if(rim){log(RETRO_LOG_INFO,"wheel: %s, forces %d\n",rim->present()?rim->name.c_str():"none",rim->hasForces());if(rim->present()&&(learn||(rim->real&&!rim->ready())))learnWheel();
    idasForce=[](int k,float a,float b,unsigned t){rim->force(k,a,b,t);};}
  if(logFile&&watch)idasForce=[](int k,float a,float b,unsigned t){fprintf(logFile,"FORCE %d %.3f %.3f %u\n",k,a,b,t);};
  if(!out.empty())sound.record(out+"/sound.wav");if(!fast&&!sound.start())log(RETRO_LOG_WARN,"no sound device\n");
  idasTextures=root+"/textures";idasTextureName="Stage "+std::to_string(first);if(useConf)toBoard();
  const bool setUp=!linked.empty()&&visible&&!fs::exists(saveDir+"/reicast/"+game+".zip.eeprom"); // a cabinet that was never switched on sets itself up first, and is linked after that
  if(!linked.empty()&&!setUp){auto e=linkStart(linked);if(!e.empty()){log(RETRO_LOG_WARN,"link: %s\n",e.c_str());linkError=e;linked.clear();}}menu.linked=!linked.empty();
  menu.linkText=[]{auto l=linkState();char t[200];if(!l.partner)return std::string("The other one is not there at the moment.");snprintf(t,200,"Answer after %d ms, %d pictures of delay.",l.ping,std::max(0,l.delay));return std::string(t);};
  idasOwnStart=!getenv("IDAS_OWN")||atoi(getenv("IDAS_OWN")); // front/start.h: no rom of the board needed
  if(cpu=="native"&&!fs::exists(program+"/code/"+game+".dll"))cpu="jit"; // without the programs translated in advance they are translated while they run
  useProcessor(cpu,game,program+"/code");
  retro_init();for(auto&o:options)log(RETRO_LOG_INFO,"set %s = %s\n",o.first.c_str(),o.second.c_str());std::string path=dataDir+"/"+game+".zip";retro_game_info gi{path.c_str(),nullptr,0,nullptr};
  if(!retro_load_game(&gi))fail("The game could not be started. The file save/log_"+game+".txt says why.");
  if(!list.empty()){translate(list,made,[](const std::string&s){log(RETRO_LOG_INFO,"%s\n",s.c_str());});fclose(logFile);idasLogDrain(60000);ExitProcess(0);}
  retro_system_av_info av{};retro_get_system_av_info(&av);aspect=av.geometry.aspect_ratio;hw.context_reset();
  LARGE_INTEGER F,T0,T;QueryPerformanceFrequency(&F);QueryPerformanceCounter(&T0);double due=0;uint64_t before=0;const long f0=f;long hurryTo=0,pressTest=-1;const long less=idasOwnStart?655:0; // so many pictures the original start-up program took
  if(useConf&&(conf["skip"]||mode||idasDevMenu))hurryTo=(game=="initdv3e"?1930:1720)-less;if(mode==1){pressTest=1400-less;hurryTo=1520-less;}
  if(setUp){hurryTo=1900-less;}
  double worst=0,sum=0;int late=0;say("");if(visible&&!painter.running())painter.start();
  if(const char*test=getenv("IDAS_INTRO");test&&strcmp(test,"play")){IdasHold h;if(intro.begin(dataDir+"/intro.wav"))for(int k:{130,177,196,245,262,300,319,326,334,345,357,363,370,382,392,430,447,470}){intro.fixed=k;saveLook(std::string(test)+"/intro_"+std::to_string(k)+".bmp");}intro.end();intro.fixed=0;}
  else if(visible&&!fast&&linked.empty()&&(test||(conf["intro"]&&!mode&&!idasDevMenu&&useConf&&script.empty()&&!frames))){ // the logo of the start-up program
    bool shown;{IdasHold h;shown=intro.begin(dataDir+"/intro.wav");}
    if(shown){std::vector<int>was=ctl.pressed();bool start=true;const char*how="";const double from=seconds();const int dry=sound.gaps();
      while(!quit&&!intro.over()){pump();if(partner())break;const bool away=GetForegroundWindow()!=win;sound.gain=away&&conf["quiet"]?0.f:conf["volume"]/100.f;intro.feed(sound);
        auto c=ctl.pressed();for(int x:c)if(!std::count(was.begin(),was.end(),x)){intro.skip=true;how=" with the pad";}was=c;
        if(rim&&rim->ready()){rim->poll();if(rim->start&&!start){intro.skip=true;how=" with the wheel";}start=rim->start;}
        Sleep(4);}
      log(RETRO_LOG_INFO,"INTRO %.2f s, %ld pictures%s%s, sound dry %d\n",seconds()-from,intro.drawn,intro.skip?", skipped":"",how,sound.gaps()-dry);
      {IdasHold h;intro.end();}sound.clear();ctl.hold=true;QueryPerformanceCounter(&T0);}}
  stayInMemory();
#ifndef _WIN32
  if(stalls||fast)std::thread(watchStalls,stalls?30:60000,!stalls).detach();
#else
  if(stalls||fast||getenv("PROFILE")){DuplicateHandle(GetCurrentProcess(),GetCurrentThread(),GetCurrentProcess(),&mainThread,0,FALSE,DUPLICATE_SAME_ACCESS);if(getenv("PROFILE"))std::thread(profile,getenv("PROFILE")).detach();else std::thread(watchStalls,stalls?30:15000,!stalls).detach();}
#endif
  while(!quit&&(!frames||f<frames)){
    if(setUp&&f-f0>=1800-less){again=quit=true;break;}
    if(visible&&partner()){say("A player has joined. Starting...");for(int i=0;i<100&&!quit;i++){pump();Sleep(10);}again=quit=true;break;}
    if(idasCable&&visible){ // the other cabinet
      static ULONGLONG since=0,alone=GetTickCount64();static bool met=false;static std::string said;auto l=linkState();const ULONGLONG t=GetTickCount64();std::string want;
      if(l.partner){met=true;alone=t;}else if(l.started){if(t-alone>2500)want=l.left?"The other player has left.":met?"The connection is interrupted...":"Waiting for the other player...";}else if(!l.left)alone=std::max(alone,met?alone:t);
      if(want!=said&&(l.started||l.left)){say(want);said=want;}
      if((l.left&&t-alone>5000)||(l.started&&t-alone>60000)){say("Going on as a single cabinet...");for(int i=0;i<150&&!quit;i++){pump();Sleep(10);}linked.clear();again=quit=true;break;}}
    pump();if(quit)break;const bool away=useConf&&visible&&GetForegroundWindow()!=win;sound.gain=away&&conf["quiet"]?0.f:conf["volume"]/100.f;
    ctl.blocked=menu.shown;if(menu.shown){if(fast)drawOff();actMenu();if(quit)break;}static int step=0;if(newOptions)step=3; // a changed picture setting is seen at once
    if(menu.shown&&(idasCable||!(conf["menupause"]&&step<=0))){IdasHold h;menu.pad(ctl.pressed());}
    if(!idasCable&&((menu.shown&&conf["menupause"]&&step<=0)||(away&&conf["pause"]))){ // the cabinet stands still
      if(!sound.hold){sound.hold=true;if(rim)rim->hold(true);}ctl.events(f);if(menu.shown){{IdasHold h;menu.pad(ctl.pressed());}ctl.poll(f);}look(f);
      if(fast||ctl.scriptedKeys())++f;else Sleep(8);LARGE_INTEGER n;QueryPerformanceCounter(&n);due=double(n.QuadPart-T0.QuadPart)/F.QuadPart;continue;}
    if(sound.hold&&!(step>0&&menu.shown)){sound.hold=false;if(rim)rim->hold(false);}
    const bool hurry=!fast&&f-f0<hurryTo&&!(idasCable&&linkState().started);const bool peek=step>0&&menu.shown&&conf["menupause"];if(step>0)step--;sound.drop=hurry||peek;if(f-f0==pressTest)ctl.testFrames=20;
    ctl.poll(f);if(!fast)sound.begin();LARGE_INTEGER a,b;QueryPerformanceCounter(&a);memset(idasTime,0,sizeof idasTime);frameStart=a.QuadPart;static const bool timing=fast&&getenv("CARD");idasStep=f;idasStepTime=fast?0:T0.QuadPart/double(F.QuadPart)+due;if(timing)card.begin();retro_run();if(timing)card.end();frameStart=0;QueryPerformanceCounter(&b);double cost=double(b.QuadPart-a.QuadPart)/F.QuadPart;sum+=cost;worst=std::max(worst,cost);if(cost>1/60.){++late;if(logFile)fprintf(logFile,"LATE frame %ld %.1f ms: shaders %.1f disc %.1f code %.1f drawing %.1f other %.1f\n",f,cost*1000,idasTime[0]*1000,idasTime[1]*1000,idasTime[2]*1000,idasTime[3]*1000,idasTime[4]*1000);}
    ++f;{static const char*const dump=getenv("IDAS_DUMP");if(dump&&atol(dump)==f){extern void machineDump(const char*);machineDump(strchr(dump,':')+1);}}
    if(watch&&f%watch==0&&logFile)(getenv("IDAS_PARTS")?machineParts(logFile):void()),fprintf(logFile,"STATE %ld %016llx sound %llu\n",f,machineState(),(unsigned long long)sound.made());
    if(!out.empty()&&((every&&f%every==0)||ctl.shot(f))){char n[64];snprintf(n,64,"/%06ld.bmp",f);savePicture(out+n);}
    look(f);if(fast)continue;
    if(hurry){const bool more=f-f0+1<hurryTo&&!(idasCable&&linkState().started);if(painter.calm!=more){painter.calm=more;say(more?"Starting...":"");}before=sound.made();LARGE_INTEGER n;QueryPerformanceCounter(&n);due=double(n.QuadPart-T0.QuadPart)/F.QuadPart;continue;}
    {char t[64]="";if(conf["fps"]&&painter.pictures>0)snprintf(t,64,"%d pictures a second, %d lines",(int)painter.pictures,std::min(wanted(),lines));if(rate!=t){IdasHold h;rate=t;}}
    keepUp();const double nowT=seconds()-T0.QuadPart/double(F.QuadPart);
    static int gapsSeen=0;static double loopEnd=0;
    if(logFile&&sound.gaps()!=gapsSeen){gapsSeen=sound.gaps();fprintf(logFile,"GAP %d frame %ld sample %llu: machine %.1f ms, since the last frame %.1f ms, behind %.1f ms, waiting %zu\n",gapsSeen,f,(unsigned long long)sound.gapAt(std::min(gapsSeen,64)-1),cost*1000,(nowT-loopEnd)*1000,(nowT-due)*1000,sound.waiting());}
    loopEnd=nowT;
    // The board's own sound output is the clock: every sample stands for 1/44100 s. The wait is trimmed very slightly so the sound card never runs dry; the samples themselves are never changed.
    uint64_t now=sound.made();due+=(now-before)/44100.0;before=now;due-=sound.trim();
    QueryPerformanceCounter(&T);double t=double(T.QuadPart-T0.QuadPart)/F.QuadPart;if(t-due>.25)due=t;
    static Waiter wait;wait.until(T0.QuadPart/double(F.QuadPart)+due);
  }
  QueryPerformanceCounter(&T);const int gapsInAll=sound.gaps();painter.stop();   // what runs dry while everything closes is no gap
  if(logFile){ComPtr<IDXGIDevice>g;ComPtr<IDXGIAdapter>x;DXGI_ADAPTER_DESC d{};dev.As(&g);if(g&&SUCCEEDED(g->GetAdapter(&x)))x->GetDesc(&d);fprintf(logFile,"CARDNAME %s\n",[&]{std::string t;for(auto*p=d.Description;*p;p++)t+=(char)*p;return t;}().c_str());extern int idasLongestChainNow();fprintf(logFile,"CHAIN longest %d\n",idasLongestChainNow());}
  if(logFile&&visible)fprintf(logFile,"PAINTER pictures %ld, left out %ld, screen %.0f, card %.2f ms, waiting %d\n",(long)painter.shown,(long)painter.missed,(double)painter.hertz,(float)painter.card,(int)painter.depth);
  if(painter.record&&!out.empty()){std::ofstream o(out+"/paint.bin",std::ios::binary);o.write((char*)painter.times.data(),painter.times.size()*24);std::ofstream c(out+"/card.bin",std::ios::binary);c.write((char*)painter.cards.data(),painter.cards.size()*4);}
  if(logFile)fprintf(logFile,"END frames %ld pictures %d sound samples %llu seconds %.1f average %.2f ms worst %.1f ms late %d sound gaps %d left out %d\n",f,newPictures,(unsigned long long)sound.made(),double(T.QuadPart-T0.QuadPart)/F.QuadPart,sum/std::max(f,1L)*1000,worst*1000,late,gapsInAll,(int)painter.missed);
  if(card.n&&logFile){auto v=card.each;if(v.size()>400)v.erase(v.begin(),v.end()-400);std::sort(v.begin(),v.end());fprintf(logFile,"CARD last 400: middle %.1f ms, slowest hundredth %.1f ms; all: most %.1f ms\n",v[v.size()/2],v[v.size()*99/100],card.most);}
  if(idasCable&&logFile){auto l=linkState();fprintf(logFile,"LINK ping %d ms, delay %d, lost %ld, late %ld, packets %ld, bytes %ld\n",l.ping,l.delay,l.lost,l.late,l.sent,l.bytes);}linkStop(!again||linked.empty());menu.lobby.cancel();steam::stop();
  processorReport(logFile);sound.stop();picture.Reset();retro_unload_game();if(hw.context_destroy)hw.context_destroy();retro_deinit();idasSaveWait();
  if(logFile){fclose(logFile);idasLogDrain(60000);}
#ifdef _WIN32
  extern void idasShadersWrite();idasShadersWrite();timeEndPeriod(1);
#endif
  if((back||again)&&visible){ // a fresh start for every game: a new run of this program, with the start screen or with the same game
#ifndef _WIN32
    std::vector<std::string>c{me};if(again){c.push_back(std::to_string(first));if(back)c.push_back("--home");if(idasDevMenu)c.push_back("--dev");if(!linked.empty()){c.push_back("--link");c.push_back(linked);}}else{c.push_back("--pick");c.push_back(std::to_string(first));}
    if(fsArg||fullscreen)c.push_back("--fullscreen");if(mute)c.push_back("--mute");if(offScreen)c.push_back("--off-screen");for(auto x:{std::string("--cpu"),cpu,std::string("--save"),saveDir})c.push_back(x);execv(c[0].c_str(),[&]{static std::vector<char*>a;for(auto&x:c)a.push_back(x.data());a.push_back(nullptr);return a.data();}());}
#else
    std::string c="\""+std::string(me)+"\" "+(again?std::to_string(first)+(back?" --home":"")+(idasDevMenu?" --dev":"")+(linked.empty()?"":" --link "+linked):"--pick "+std::to_string(first))+(fsArg||fullscreen?" --fullscreen":"")+(mute?" --mute":"")+(offScreen?" --off-screen":"")+" --cpu "+cpu+" --save \""+saveDir+"\"";STARTUPINFOA si{sizeof si};PROCESS_INFORMATION pi{};
    if(CreateProcessA(me,c.data(),nullptr,nullptr,FALSE,0,nullptr,root.c_str(),&si,&pi)){AllowSetForegroundWindow(pi.dwProcessId);WaitForInputIdle(pi.hProcess,3000);}}
#endif
  ExitProcess(0);
}
