#ifdef _WIN32
#include <windows.h>
#include <wintrust.h>
#include <softpub.h>
#pragma comment(lib,"wintrust.lib")
#pragma comment(lib,"advapi32.lib")
#else
#include "win.h"
#include <dlfcn.h>
#define GetProcAddress(d,n) dlsym(d,n)
#endif
#include <filesystem>
#include <fstream>
#include <mutex>
#include <map>
#include <vector>
#include <chrono>
#include "link.h"
#include "steam.h"
namespace steam{
namespace{
using Call=uint64_t;
struct Message{int user,id;uint8_t*data;int size;};                                  // CallbackMsg_t
struct Completed{Call call;int id;uint32_t size;};                                   // SteamAPICallCompleted_t, 703
#pragma pack(push,1)
struct Identity{int type,size;uint8_t rest[128];};                                    // SteamNetworkingIdentity
#pragma pack(pop)
struct Packet{void*data;int size;uint32_t connection;Identity from;};                 // the start of SteamNetworkingMessage_t
constexpr const char*kKey="sh4age",*kVersion="1";
#define FUNCTIONS(X) \
  X(void,SteamAPI_Shutdown,())X(int,SteamAPI_GetHSteamPipe,())X(void,SteamAPI_ManualDispatch_Init,())X(void,SteamAPI_ManualDispatch_RunFrame,(int))X(bool,SteamAPI_ManualDispatch_GetNextCallback,(int,Message*)) \
  X(void,SteamAPI_ManualDispatch_FreeLastCallback,(int))X(bool,SteamAPI_ManualDispatch_GetAPICallResult,(int,Call,void*,int,int,bool*))X(void*,SteamAPI_SteamMatchmaking_v009,())X(void*,SteamAPI_SteamNetworkingMessages_SteamAPI_v002,()) \
  X(void*,SteamAPI_SteamNetworkingUtils_SteamAPI_v004,())X(void,SteamAPI_ISteamNetworkingUtils_InitRelayNetworkAccess,(void*))X(const char*,SteamAPI_ISteamFriends_GetFriendPersonaName,(void*,uint64_t)) \
  X(Call,SteamAPI_ISteamMatchmaking_CreateLobby,(void*,int,int))X(Call,SteamAPI_ISteamMatchmaking_RequestLobbyList,(void*))X(void,SteamAPI_ISteamMatchmaking_AddRequestLobbyListStringFilter,(void*,const char*,const char*,int)) \
  X(void,SteamAPI_ISteamMatchmaking_AddRequestLobbyListDistanceFilter,(void*,int))X(void,SteamAPI_ISteamMatchmaking_AddRequestLobbyListResultCountFilter,(void*,int))X(uint64_t,SteamAPI_ISteamMatchmaking_GetLobbyByIndex,(void*,int)) \
  X(Call,SteamAPI_ISteamMatchmaking_JoinLobby,(void*,uint64_t))X(void,SteamAPI_ISteamMatchmaking_LeaveLobby,(void*,uint64_t))X(bool,SteamAPI_ISteamMatchmaking_SetLobbyData,(void*,uint64_t,const char*,const char*)) \
  X(const char*,SteamAPI_ISteamMatchmaking_GetLobbyData,(void*,uint64_t,const char*))X(uint64_t,SteamAPI_ISteamMatchmaking_GetLobbyOwner,(void*,uint64_t))X(bool,SteamAPI_ISteamMatchmaking_SetLobbyJoinable,(void*,uint64_t,bool)) \
  X(int,SteamAPI_ISteamNetworkingMessages_SendMessageToUser,(void*,const Identity&,const void*,uint32_t,int,int))X(int,SteamAPI_ISteamNetworkingMessages_ReceiveMessagesOnChannel,(void*,int,Packet**,int)) \
  X(bool,SteamAPI_ISteamNetworkingMessages_AcceptSessionWithUser,(void*,const Identity&))X(void,SteamAPI_SteamNetworkingMessage_t_Release,(Packet*))X(void,SteamAPI_SteamNetworkingIdentity_SetSteamID64,(Identity*,uint64_t))X(uint64_t,SteamAPI_SteamNetworkingIdentity_GetSteamID64,(Identity*))
#define X(r,n,a) r(*n)a;
FUNCTIONS(X)
#undef X
bool(*init)();int(*initNew)(const char*,char*);void*(*friendsOf)();  // these three changed their names over the years
bool use(HMODULE d,std::string&why){
#define X(r,n,a) n=(r(*)a)GetProcAddress(d,#n);if(!n){why="This steam_api64.dll is another version: " #n " is missing.";return false;}
  FUNCTIONS(X)
#undef X
  init=(bool(*)())GetProcAddress(d,"SteamAPI_Init");initNew=(int(*)(const char*,char*))GetProcAddress(d,"SteamInternal_SteamAPI_Init");friendsOf=(void*(*)())GetProcAddress(d,"SteamAPI_SteamFriends_v017");if(!friendsOf)friendsOf=(void*(*)())GetProcAddress(d,"SteamAPI_SteamFriends_v018");
  if((init||initNew)&&friendsOf)return true;why="This steam_api64.dll is another version.";return false;}
#ifdef _WIN32
bool isSigned(const std::wstring&f){WINTRUST_FILE_INFO i{sizeof i,f.c_str()};GUID g=WINTRUST_ACTION_GENERIC_VERIFY_V2;WINTRUST_DATA d{sizeof d};d.dwUIChoice=WTD_UI_NONE;d.dwUnionChoice=WTD_CHOICE_FILE;d.pFile=&i;d.dwStateAction=WTD_STATEACTION_VERIFY;d.dwProvFlags=WTD_CACHE_ONLY_URL_RETRIEVAL;
  bool ok=WinVerifyTrust((HWND)INVALID_HANDLE_VALUE,&g,&d)==0;if(ok){ok=false;if(auto*p=WTHelperProvDataFromStateData(d.hWVTStateData))if(auto*s=WTHelperGetProvSignerFromChain(p,0,FALSE,0))if(auto*c=WTHelperGetProvCertFromChain(s,0)){wchar_t n[200]{};CertGetNameStringW(c->pCert,CERT_NAME_SIMPLE_DISPLAY_TYPE,0,nullptr,n,200);ok=wcsstr(n,L"Valve")!=nullptr;}}
  d.dwStateAction=WTD_STATEACTION_CLOSE;WinVerifyTrust((HWND)INVALID_HANDLE_VALUE,&g,&d);return ok;}
// Valve's file lies beside most Steam games. Only one that Valve signed is taken
HMODULE load(std::string&why){
  namespace fs=std::filesystem;wchar_t me[MAX_PATH*2];GetModuleFileNameW(nullptr,me,MAX_PATH*2);auto own=fs::path(me).parent_path()/"steam_api64.dll";if(HMODULE d=LoadLibraryExW(own.c_str(),nullptr,LOAD_WITH_ALTERED_SEARCH_PATH)){if(use(d,why))return d;FreeLibrary(d);return nullptr;}
  wchar_t at[MAX_PATH]{};DWORD n=sizeof at;std::vector<fs::path>places;if(!RegGetValueW(HKEY_CURRENT_USER,L"Software\\Valve\\Steam",L"SteamPath",RRF_RT_REG_SZ,nullptr,at,&n)){places.push_back(at);std::ifstream f(fs::path(at)/"steamapps/libraryfolders.vdf");std::string l;while(std::getline(f,l)){auto k=l.find("\"path\"");if(k==l.npos)continue;auto a=l.find('"',k+6),z=l.rfind('"');if(a==l.npos||z<=a)continue;std::string p;for(auto i=a+1;i<z;i++){if(l[i]=='\\'&&i+1<z)i++;p+=l[i];}places.push_back(fs::path(std::u8string(p.begin(),p.end())));}}
  if(places.empty()){why="Steam is not installed on this PC.";return nullptr;}
  int seen=0;for(auto&p:places){std::error_code e;for(fs::recursive_directory_iterator i(p/"steamapps/common",fs::directory_options::skip_permission_denied,e),z;!e&&i!=z&&seen<400000;i.increment(e),seen++){if(i.depth()>4)i.disable_recursion_pending();if(_wcsicmp(i->path().filename().c_str(),L"steam_api64.dll"))continue;
      if(!isSigned(i->path().wstring()))continue;if(HMODULE d=LoadLibraryExW(i->path().c_str(),nullptr,LOAD_WITH_ALTERED_SEARCH_PATH)){if(use(d,why))return d;FreeLibrary(d);}}}
  why="None of your Steam games has the file steam_api64.dll that is needed. Copy one beside this program.";return nullptr;}
#else
// Valve's file lies beside the Steam games that are made for Linux
HMODULE load(std::string&why){
  namespace fs=std::filesystem;const auto own=fs::path(idasMe()).parent_path()/"libsteam_api.so";std::error_code e;if(fs::exists(own,e)){if(auto d=dlopen(own.c_str(),RTLD_NOW)){if(use(d,why))return d;dlclose(d);return nullptr;}}
  const char*h=getenv("HOME");std::vector<fs::path>places;if(h)for(auto p:{"/.steam/steam","/.local/share/Steam","/.var/app/com.valvesoftware.Steam/.local/share/Steam","/snap/steam/common/.local/share/Steam"}){fs::path s=std::string(h)+p;if(!fs::exists(s/"steamapps",e))continue;places.push_back(s);std::ifstream f(s/"steamapps/libraryfolders.vdf");std::string l;while(std::getline(f,l)){auto k=l.find("\"path\"");if(k==l.npos)continue;auto a=l.find('"',k+6),z=l.rfind('"');if(a!=l.npos&&z>a)places.push_back(l.substr(a+1,z-a-1));}}
  if(places.empty()){why="Steam is not installed on this PC.";return nullptr;}
  int seen=0;for(auto&p:places){std::error_code e;for(fs::recursive_directory_iterator i(p/"steamapps/common",fs::directory_options::skip_permission_denied,e),z;!e&&i!=z&&seen<400000;i.increment(e),seen++){if(i.depth()>6)i.disable_recursion_pending();if(i->path().filename()!="libsteam_api.so")continue;if(auto d=dlopen(i->path().c_str(),RTLD_NOW)){if(use(d,why))return d;dlclose(d);}}}
  why="None of your Steam games has the file libsteam_api.so that is needed. Copy one beside this program.";return nullptr;}
#endif
std::recursive_mutex lock;bool ready;int pipe;void*rooms,*friends,*post,*net;uint64_t peer;std::map<uint64_t,uint64_t>came;
struct Answer{Call call=0;int id=0;std::vector<uint8_t>data;bool done=false,failed=false;}answer;
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
template<class T>bool wait(Call c,int id,T&out,Stop stopped,double most=20){ // Steam's answer to one question
  {std::lock_guard l(lock);answer={c,id,std::vector<uint8_t>(sizeof(T)),false,false};}
  for(double t=now();now()-t<most&&!stopped();Sleep(10)){pump();std::lock_guard l(lock);if(answer.done){if(answer.failed)return false;memcpy(&out,answer.data.data(),sizeof(T));return true;}}
  return false;}
}
std::string start(){
  std::lock_guard l(lock);if(ready)return"";
  static HMODULE d;if(!d){std::string why;d=load(why);if(!d)return why;}
  SetEnvironmentVariableA("SteamAppId","480");SetEnvironmentVariableA("SteamGameId","480");
  char said[1024]{};if(init?!init():initNew("",said)!=0)return"Steam does not answer. Start Steam, sign in, and try again.";
  SteamAPI_ManualDispatch_Init();pipe=SteamAPI_GetHSteamPipe();rooms=SteamAPI_SteamMatchmaking_v009();friends=friendsOf();post=SteamAPI_SteamNetworkingMessages_SteamAPI_v002();net=SteamAPI_SteamNetworkingUtils_SteamAPI_v004();
  if(!rooms||!friends||!post||!net){SteamAPI_Shutdown();return"Steam answers, but not as expected.";}
  SteamAPI_ISteamNetworkingUtils_InitRelayNetworkAccess(net);ready=true;return"";}
void stop(){std::lock_guard l(lock);if(ready){SteamAPI_Shutdown();ready=false;}}
void pump(){
  std::lock_guard l(lock);if(!ready)return;SteamAPI_ManualDispatch_RunFrame(pipe);Message m;
  while(SteamAPI_ManualDispatch_GetNextCallback(pipe,&m)){
    if(m.id==703&&m.size>=(int)sizeof(Completed)){auto&c=*(Completed*)m.data;if(c.call==answer.call&&!answer.done){bool bad=false;answer.failed=!SteamAPI_ManualDispatch_GetAPICallResult(pipe,c.call,answer.data.data(),(int)answer.data.size(),answer.id,&bad)||bad;answer.done=true;}}
    else if(m.id==506&&m.size>=28){auto*w=(uint64_t*)m.data;if(*(uint32_t*)(w+3)&1)came[w[0]]=w[1];else if(came[w[0]]==w[1])came[w[0]]=0;}      // LobbyChatUpdate_t: somebody came or went
    else if(m.id==1251&&m.size>=(int)sizeof(Identity)){auto&i=*(Identity*)m.data;if(peer&&SteamAPI_SteamNetworkingIdentity_GetSteamID64(&i)==peer)SteamAPI_ISteamNetworkingMessages_AcceptSessionWithUser(post,i);} // only the player we agreed on
    SteamAPI_ManualDispatch_FreeLastCallback(pipe);}}
uint64_t createLobby(const char*code,int stage,bool open,Stop s){
  
#ifndef _WIN32
#pragma pack(push,4) // Valve packs its answers tighter on Linux
  struct{int result;uint64_t id;}r{};
#pragma pack(pop)
#else
  struct{int result;int pad;uint64_t id;}r{};
#endif
  if(!wait(SteamAPI_ISteamMatchmaking_CreateLobby(rooms,2,2),513,r,s)||r.result!=1)return 0;
  std::lock_guard l(lock);auto put=[&](const char*k,const std::string&v){SteamAPI_ISteamMatchmaking_SetLobbyData(rooms,r.id,k,v.c_str());};put("code",code);put("stage",std::to_string(stage));put("open",open?"1":"0");put(kKey,kVersion);return r.id;}
int findLobbies(const char*code,Lobby*out,int most,Stop s){
  Call c;{std::lock_guard l(lock);auto want=[&](const char*k,const char*v){SteamAPI_ISteamMatchmaking_AddRequestLobbyListStringFilter(rooms,k,v,0);};want(kKey,kVersion);if(code)want("code",code);else want("open","1");
    SteamAPI_ISteamMatchmaking_AddRequestLobbyListDistanceFilter(rooms,3);SteamAPI_ISteamMatchmaking_AddRequestLobbyListResultCountFilter(rooms,most);c=SteamAPI_ISteamMatchmaking_RequestLobbyList(rooms);}
  uint32_t n=0;if(!wait(c,510,n,s))return-1;std::lock_guard l(lock);int k=0;
  for(uint32_t i=0;i<n&&k<most;i++){uint64_t id=SteamAPI_ISteamMatchmaking_GetLobbyByIndex(rooms,i);int g=atoi(SteamAPI_ISteamMatchmaking_GetLobbyData(rooms,id,"stage"));if(id&&g>=1&&g<=3)out[k++]={id,g};}return k;}
uint64_t join(uint64_t id,Stop s){struct{uint64_t id;uint32_t rights;bool locked;uint32_t answer;}r{};if(!wait(SteamAPI_ISteamMatchmaking_JoinLobby(rooms,id),504,r,s)||r.answer!=1)return 0;std::lock_guard l(lock);return SteamAPI_ISteamMatchmaking_GetLobbyOwner(rooms,id);}
uint64_t whoCame(uint64_t id){pump();std::lock_guard l(lock);auto i=came.find(id);return i==came.end()?0:i->second;}
void joinable(uint64_t id,bool b){std::lock_guard l(lock);if(ready)SteamAPI_ISteamMatchmaking_SetLobbyJoinable(rooms,id,b);}
void leave(uint64_t id){std::lock_guard l(lock);if(ready&&id)SteamAPI_ISteamMatchmaking_LeaveLobby(rooms,id);}
std::string name(uint64_t p){std::lock_guard l(lock);const char*n=ready?SteamAPI_ISteamFriends_GetFriendPersonaName(friends,p):nullptr;return n&&*n?n:"another player";}
struct SteamWire:Wire{
  Identity to{};ULONGLONG pumped=0;SteamWire(uint64_t p){std::lock_guard l(lock);peer=p;SteamAPI_SteamNetworkingIdentity_SetSteamID64(&to,p);}
  void send(const void*d,int n)override{SteamAPI_ISteamNetworkingMessages_SendMessageToUser(post,to,d,n,1|32,7);} // unreliable at once, and a broken connection starts anew
  int receive(void*d,int n)override{
    if(GetTickCount64()-pumped>=20){pumped=GetTickCount64();pump();}
    for(Packet*p=nullptr;SteamAPI_ISteamNetworkingMessages_ReceiveMessagesOnChannel(post,7,&p,1)==1;){const bool mine=SteamAPI_SteamNetworkingIdentity_GetSteamID64(&p->from)==peer;int k=std::min(p->size,n);if(mine)memcpy(d,p->data,k);SteamAPI_SteamNetworkingMessage_t_Release(p);if(mine&&k>0)return k;}
    return 0;}
};
std::unique_ptr<Wire>wire(uint64_t p){return std::make_unique<SteamWire>(p);}
}
