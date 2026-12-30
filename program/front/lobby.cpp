#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#ifndef _WIN32
#include <ifaddrs.h>
#include <net/if.h>
#endif
#include <map>
#include <random>
#include <algorithm>
#include "lobby.h"
#include "steam.h"
namespace{
std::atomic<bool>stopping{false};bool stopped(){return stopping;}
#pragma pack(push,1)
struct Card{uint32_t magic=0x4c344843;uint8_t version=1,kind=0,stage=0,spare=0;uint64_t session=0;}; // kinds: 1 who is there, 2 I am, 3 I join, 4 go
#pragma pack(pop)
struct Socket{SOCKET s;Socket(int port){WSADATA d;WSAStartup(MAKEWORD(2,2),&d);s=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);u_long yes=1;ioctlsocket(s,FIONBIO,&yes);BOOL b=TRUE;setsockopt(s,SOL_SOCKET,SO_BROADCAST,(char*)&b,sizeof b);DWORD no=0,got;WSAIoctl(s,_WSAIOW(IOC_VENDOR,12),&no,sizeof no,nullptr,0,&got,nullptr,nullptr);
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);ok=!bind(s,(sockaddr*)&a,sizeof a);}bool ok;~Socket(){closesocket(s);}
  void send(const Card&c,const sockaddr_in&to){sendto(s,(const char*)&c,sizeof c,0,(const sockaddr*)&to,sizeof to);}
  bool receive(Card&c,sockaddr_in&from){int l=sizeof from;Card x;for(int i=0;i<50;i++){l=sizeof from;int n=recvfrom(s,(char*)&x,sizeof x,0,(sockaddr*)&from,&l);if(n<0&&WSAGetLastError()!=WSAEMSGSIZE)return false;if(n==sizeof x&&x.magic==Card().magic&&x.version==Card().version){c=x;return true;}}return false;}};
sockaddr_in at(uint32_t ip){sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(kLinkPort);a.sin_addr.s_addr=ip;return a;}
// Windows sends a call to everybody through one network card only, so every card gets its own
void everybody(Socket&s,const Card&c){s.send(c,at(INADDR_BROADCAST));
#ifndef _WIN32
  ifaddrs*a=nullptr;if(!getifaddrs(&a)){for(auto*i=a;i;i=i->ifa_next)if(i->ifa_addr&&i->ifa_netmask&&i->ifa_addr->sa_family==AF_INET)s.send(c,at(((sockaddr_in*)i->ifa_addr)->sin_addr.s_addr|~((sockaddr_in*)i->ifa_netmask)->sin_addr.s_addr));freeifaddrs(a);}}
#else
  ULONG n=0;GetIpAddrTable(nullptr,&n,FALSE);std::vector<char>b(n+64);auto*t=(MIB_IPADDRTABLE*)b.data();n+=64;if(!GetIpAddrTable(t,&n,FALSE))for(DWORD i=0;i<t->dwNumEntries;i++)if(t->table[i].dwAddr)s.send(c,at(t->table[i].dwAddr|~t->table[i].dwMask));}
#endif
std::string text(const sockaddr_in&a){char t[32]{};inet_ntop(AF_INET,&a.sin_addr,t,32);return t;}
std::string hex(uint64_t x){char t[20];snprintf(t,20,"%llx",(unsigned long long)x);return t;}
bool nap(int ms){for(;ms>0&&!stopping;ms-=20)Sleep(20);return!stopping;}
}
template<class F>void Lobby::run(const std::string&line,F f){cancel();stopping=false;{std::lock_guard l(lock);v={true,line,"",{}};how.clear();}work=std::thread([this,f]{f();std::lock_guard l(lock);v.busy=false;});}
void Lobby::cancel(){stopping=true;if(work.joinable())work.join();std::lock_guard l(lock);v={};how.clear();}
void Lobby::say(const std::string&t,const std::string&c){std::lock_guard l(lock);v.line=t;v.code=c;}
void Lobby::done(const std::string&h,int s,const std::string&t){std::lock_guard l(lock);how=h;with=s;v.line=t;v.code="";}
bool Lobby::matched(std::string&h,int&s){{std::lock_guard l(lock);if(how.empty()||v.busy)return false;h=how;s=with;how.clear();}if(work.joinable())work.join();return true;}
// ---- the local network
void Lobby::waitLan(int stage){run("Waiting for a player on this network...",[=,this]{
  Socket s(kLinkPort);if(!s.ok){say("Another copy of the game already waits on this PC.");return;}
  Card c;sockaddr_in from;const uint64_t session=(uint64_t(std::random_device()())<<32|std::random_device()())|1;ULONGLONG found=0;
  while(!stopping){while(s.receive(c,from)){Card a;a.stage=(uint8_t)stage;a.session=~session;if(c.kind==1&&!found){a.kind=2;s.send(a,from);}if(c.kind==3){a.kind=4;a.session=session;s.send(a,from);if(!found)found=GetTickCount64();}}
    if(found&&GetTickCount64()-found>600){done("udp:0:0:"+std::to_string(kLinkPort)+":"+hex(session),stage,"A player has joined.");return;}Sleep(10);}});}
void Lobby::searchLan(){run("Looking for games on this network...",[this]{
  Socket s(0);Card c,q;q.kind=1;sockaddr_in from;std::vector<std::pair<Game,ULONGLONG>>seen;std::map<std::string,uint64_t>who;ULONGLONG asked=0,began=GetTickCount64();
  while(!stopping){ULONGLONG t=GetTickCount64();if(t-asked>1000){asked=t;everybody(s,q);}
    while(s.receive(c,from))if(c.kind==2&&c.stage>=1&&c.stage<=3){auto a=text(from);for(auto&x:who)if(x.second==c.session){a=x.first;break;}who[a]=c.session; // one program with several network cards is one game
      auto i=std::find_if(seen.begin(),seen.end(),[&](auto&x){return x.first.address==a;});if(i==seen.end())seen.push_back({{a,c.stage},t});else *i={{a,c.stage},t};}
    seen.erase(std::remove_if(seen.begin(),seen.end(),[&](auto&x){return t-x.second>3500;}),seen.end());
    {std::lock_guard l(lock);v.games.clear();for(auto&x:seen)v.games.push_back(x.first);v.line=seen.empty()?t-began>6000?"Nobody found yet. The other player has to choose \"Wait for a Player\".":"Looking for games on this network...":"Choose a game:";}Sleep(20);}});}
void Lobby::joinLan(const std::string&a){run("Joining "+a+"...",[=,this]{
  std::string h=a;h.erase(std::remove(h.begin(),h.end(),' '),h.end());Socket s(0);addrinfo want{},*r=nullptr;want.ai_family=AF_INET;if(h.empty()||getaddrinfo(h.c_str(),nullptr,&want,&r)||!r){say("There is no address \""+a+"\".");return;}
  auto to=at(((sockaddr_in*)r->ai_addr)->sin_addr.s_addr);freeaddrinfo(r);Card q,c;q.kind=3;sockaddr_in from;ULONGLONG began=GetTickCount64(),asked=0;
  while(!stopping&&GetTickCount64()-began<10000){if(GetTickCount64()-asked>150){asked=GetTickCount64();s.send(q,to);}
    while(s.receive(c,from))if(c.kind==4&&c.stage>=1&&c.stage<=3&&from.sin_addr.s_addr==to.sin_addr.s_addr){done("udp:1:"+text(from)+":"+std::to_string(kLinkPort)+":"+hex(c.session),c.stage,"Joined.");return;}Sleep(10);}
  if(!stopping)say("No answer from "+a+". The other player has to choose \"Wait for a Player\", and Windows' firewall there has to allow the game.");});}
// ---- Steam
static std::string steamHow(int node,uint64_t peer,uint64_t lobby){return"steam:"+std::to_string(node)+":"+std::to_string(peer)+":"+hex(lobby);}
void Lobby::waitCode(int stage){run("Asking Steam...",[=,this]{
  auto e=steam::start();if(!e.empty()){say(e);return;}
  static const char abc[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";std::string code;for(int i=0;i<6;i++)code+=abc[std::random_device()()%32];
  uint64_t id=steam::createLobby(code.c_str(),stage,false,stopped);if(!id){if(!stopping)say("Steam did not open a room. Try again.");return;}
  say("Give this code to the other player and wait:",code);
  while(nap(50))if(uint64_t p=steam::whoCame(id)){steam::joinable(id,false);done(steamHow(0,p,id),stage,steam::name(p)+" has joined.");nap(500);return;}
  steam::leave(id);});}
void Lobby::joinCode(std::string c){for(auto&x:c)x=(char)toupper((unsigned char)x);c.erase(std::remove_if(c.begin(),c.end(),[](char x){return!isalnum((unsigned char)x);}),c.end());run("Asking Steam...",[=,this]{
  if(c.empty()){say("Type the other player's code first.");return;}auto e=steam::start();if(!e.empty()){say(e);return;}steam::Lobby g[4];int n=0;
  for(int i=0;i<4&&!stopping;i++){n=steam::findLobbies(c.c_str(),g,4,stopped);if(n>0)break;if(!nap(1500))return;}
  if(stopping)return;if(n<=0){say(n<0?"Steam did not answer. Try again.":"Nobody waits with the code "+c+".");return;}
  uint64_t p=steam::join(g[0].id,stopped);if(!p){if(!stopping)say("That game is already full.");return;}done(steamHow(1,p,g[0].id),g[0].stage,"Joined "+steam::name(p)+".");nap(500);});}
void Lobby::random(int stage,bool any){run("Asking Steam...",[=,this]{
  auto e=steam::start();if(!e.empty()){say(e);return;}uint64_t own=0;
  const auto came=[&]{uint64_t p=own?steam::whoCame(own):0;if(!p)return false;steam::joinable(own,false);done(steamHow(0,p,own),stage,steam::name(p)+" has joined.");nap(500);return true;};
  while(!stopping){
    steam::Lobby g[50];int n=steam::findLobbies(nullptr,g,50,stopped);if(came())return;
    for(int i=0;i<n&&!stopping;i++){ // two who look at the same moment must not both go to the other one: the younger room is given up
      if(g[i].id==own||(!any&&g[i].stage!=stage)||(own&&g[i].id>own&&g[i].stage==stage))continue;
      if(own){steam::joinable(own,false);if(!nap(300))break;if(came())return;}
      if(uint64_t p=steam::join(g[i].id,stopped)){steam::leave(own);done(steamHow(1,p,g[i].id),g[i].stage,"Joined "+steam::name(p)+".");nap(500);return;}
      if(own)steam::joinable(own,true);}
    if(!own&&!stopping){own=steam::createLobby("",stage,true,stopped);if(!own&&!stopping){say("Steam did not open a room. Try again.");return;}}
    if(!stopping)say("Looking for an opponent...");for(int i=0;i<100&&nap(50);i++)if(came())return;}
  steam::leave(own);});}
