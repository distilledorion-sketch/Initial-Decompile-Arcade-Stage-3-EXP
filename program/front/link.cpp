// The cable between two cabinets, carried over a network.
// On a cabinet every message goes round the ring once per picture. The games never ask twice and never correct each other: each shows its latest state, and a lost message
// costs one update. So nothing ever waits here: messages have numbers, each packet repeats the last two in case one gets lost, and a small store evens out the network's hiccups.
// It is as short as the network allows: it grows by a picture when a message is late, and shrinks again when it was never needed for a while.
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
#include <map>
#include <random>
#include <utility>
#include "link.h"
#include "steam.h"
#include <mutex>
#include <thread>
#include <atomic>
#include <vector>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <chrono>
#include <condition_variable>
#ifndef SIO_UDP_CONNRESET
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR,12)
#endif
namespace{
using Bytes=std::vector<uint8_t>;
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
uint32_t crc(const uint8_t*p,size_t n){uint32_t c=~0u;while(n--){c^=*p++;for(int i=0;i<8;i++)c=c>>1^(c&1?0xedb88320u:0);}return~c;}
#pragma pack(push,1)
struct Head{uint32_t magic;uint8_t version,kind,ready,node;uint64_t session;uint32_t epoch,ackEpoch,ack,seq,base,time,echo;uint16_t size;uint8_t count,going;int16_t startIn;uint32_t sum;};
#pragma pack(pop)
constexpr uint32_t kMagic=0x4c344853,kStore=4; // kStore: pictures of delay to begin with, so that both have finished comparing before one goes on
constexpr int kVersion=1,kKeep=256,kRoom=1150; // kRoom: fits one packet on every network
enum{kData=1,kBye=2};
// Only what differs from a message the other side already has: runs of equal bytes, then runs of new ones
void number(Bytes&o,uint32_t v){while(v>127){o.push_back(uint8_t(v|128));v>>=7;}o.push_back((uint8_t)v);}
bool number(const uint8_t*&p,const uint8_t*e,uint32_t&v){v=0;for(int s=0;s<28;s+=7){if(p>=e)return false;v|=uint32_t(*p&127)<<s;if(!(*p++&128))return true;}return false;}
Bytes pack(const Bytes&m,const Bytes*base){
  Bytes o;const size_t n=m.size();auto same=[&](size_t i){return m[i]==(base?(*base)[i]:0);};
  for(size_t i=0;i<n;){size_t a=i;while(i<n&&same(i))i++;if(i==n)break;number(o,uint32_t(i-a));size_t b=i,quiet=0;while(i<n&&quiet<4){quiet=same(i)?quiet+1:0;i++;}i-=quiet;number(o,uint32_t(i-b));o.insert(o.end(),m.begin()+b,m.begin()+i);}
  return o;}
bool unpack(const uint8_t*p,int len,const Bytes*base,size_t size,Bytes&m){
  if(base)m=*base;else m.assign(size,0);const uint8_t*e=p+len;size_t at=0;
  while(p<e){uint32_t skip,take;if(!number(p,e,skip)||!number(p,e,take)||skip>size-at||take>size-at-skip||take>size_t(e-p))return false;at+=skip;memcpy(m.data()+at,p,take);at+=take;p+=take;}return true;}

struct UdpWire:Wire{
  SOCKET s=INVALID_SOCKET;sockaddr_in peer{};bool known=false,fixed=false;sockaddr_in from{};
  ~UdpWire(){if(s!=INVALID_SOCKET)closesocket(s);}
  void send(const void*d,int n)override{if(known)sendto(s,(const char*)d,n,0,(sockaddr*)&peer,sizeof peer);}
  int receive(void*d,int n)override{int l=sizeof from;int r=recvfrom(s,(char*)d,n,0,(sockaddr*)&from,&l);return r>0?r:0;}
};
// Tests: a bad line. IDAS_LINE=milliseconds,varying by,percent lost
struct BadWire:Wire{
  std::unique_ptr<Wire>w;int ms=0,more=0,lose=0;std::multimap<double,Bytes>way;std::mt19937 dice{std::random_device{}()};
  void send(const void*d,int n)override{w->send(d,n);}
  int receive(void*d,int n)override{uint8_t b[2048];for(int k;(k=w->receive(b,sizeof b))>0;)if(int(dice()%100)>=lose)way.emplace(now()+(ms+(more?dice()%more:0))/1000.,Bytes(b,b+k));
    if(way.empty()||way.begin()->first>now())return 0;auto&m=way.begin()->second;int k=std::min<int>(n,(int)m.size());memcpy(d,m.data(),k);way.erase(way.begin());return k;}
};
struct Link:IdasCable{
  std::mutex lock;std::condition_variable news;std::unique_ptr<Wire>wire;UdpWire*udp=nullptr;std::thread worker;std::atomic<bool>stop{false};uint64_t session=0;bool lockstep=false;
  // this side
  bool on=false;uint32_t epoch=0,seq=0;Bytes mine[kKeep];uint32_t acked=0;double lastSend=0;
  // the other side
  bool heard=false,left=false,peerOn=false;uint32_t peerEpoch=0,newest=0;double lastHeard=0;struct In{uint32_t seq=0;Bytes m;}in[kKeep];Bytes latest;
  uint32_t play=0;int spare=99,window=0,calm=120;bool playing=false;   // the store: number of the next message, its smallest filling lately
  uint32_t echo=0;double echoAt=0;float ping=0;long lost=0,late=0,sent=0,bytes=0;
  double startAt=0; // when both boards say at once that the ring is there. Two real boards do that together, and the games count on it: whoever is a moment behind takes the other one for a different program
  uint32_t ms(){return uint32_t(now()*1000);}
  void emit(int kind){ // the newest messages, or only a sign of life
    uint8_t b[2048];Head&h=*(Head*)b;h={kMagic,kVersion,(uint8_t)kind,on,(uint8_t)node,session,epoch,peerEpoch,newest,seq,0,ms(),echo?echo+uint32_t((now()-echoAt)*1000):0,0,0,startAt>0,(int16_t)(startAt>0?std::clamp((startAt-now())*1000,-30000.,30000.):0),0};int n=sizeof h;
    if(on&&seq&&kind==kData){const Bytes&m=mine[seq%kKeep];const Bytes*base=acked&&seq-acked<200&&mine[acked%kKeep].size()==m.size()?&mine[acked%kKeep]:nullptr;h.base=base?acked:0;h.size=(uint16_t)m.size();
      for(uint32_t q=seq;q>acked&&q&&h.count<3&&seq-q<kKeep;q--){if(mine[q%kKeep].size()!=m.size())break;Bytes c=pack(mine[q%kKeep],base);if(h.count&&n+(int)c.size()+2>kRoom)break;if(n+c.size()+2>sizeof b)break;b[n]=uint8_t(c.size());b[n+1]=uint8_t(c.size()>>8);memcpy(b+n+2,c.data(),c.size());n+=2+(int)c.size();h.count++;}}
    h.sum=crc(b,n);wire->send(b,n);sent++;bytes+=n;lastSend=now();}
  void arrived(uint8_t*b,int n){
    if(n<(int)sizeof(Head))return;Head h=*(Head*)b;if(h.magic!=kMagic||h.version!=kVersion||h.session!=session||h.node==node)return;((Head*)b)->sum=0;if(crc(b,n)!=h.sum)return;
    if(udp&&!udp->fixed){udp->peer=udp->from;udp->known=true;} // the second cabinet's address is where its packets come from
    if(h.kind==kBye){left=true;peerOn=false;return;}
    if(heard&&int32_t(h.epoch-peerEpoch)<0)return;
    if(!heard||h.epoch!=peerEpoch){peerEpoch=h.epoch;newest=0;play=0;playing=false;latest.clear();startAt=0;for(auto&x:in)x.seq=0;}
    heard=true;left=false;lastHeard=now();peerOn=h.ready;echo=h.time;echoAt=lastHeard;if(h.echo){float p=float(int32_t(ms()-h.echo));if(p>=0&&p<5000)ping=ping?ping*.95f+p*.05f:p;}
    if(on&&peerOn&&h.ackEpoch==epoch){if(node==0){if(!startAt)startAt=now()+std::max(.15,ping*.003+.05);}else if(h.going&&!startAt)startAt=now()+h.startIn/1000.-ping/2000;}
    if(h.ackEpoch==epoch&&h.ack>acked&&h.ack<=seq)acked=h.ack;
    if(!h.count||!h.size||h.size>0x4000)return;const Bytes*base=nullptr;if(h.base){auto&x=in[h.base%kKeep];if(x.seq!=h.base||x.m.size()!=h.size)return;base=&x.m;}
    Bytes keep;if(base){keep=*base;base=&keep;}uint8_t*p=b+sizeof h,*e=b+n;for(int i=0;i<h.count&&p+2<=e;i++){int l=p[0]|p[1]<<8;p+=2;if(l>e-p)return;uint32_t q=h.seq-i;auto&x=in[q%kKeep];if(q&&q>x.seq&&q+kKeep>newest){Bytes m;if(!unpack(p,l,base,h.size,m))return;x.m=std::move(m);x.seq=q;}p+=l;}
    newest=std::max(newest,h.seq);news.notify_all();}
  void run(){uint8_t b[4096];SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL);while(!stop){int got=0;{std::lock_guard l(lock);for(int n;got<64&&(n=wire->receive(b,sizeof b));got++)arrived(b,n);if(now()-lastSend>(on&&!seq?.01:.1))emit(kData);}
      if(udp){fd_set f;FD_ZERO(&f);FD_SET(udp->s,&f);timeval t{0,20000};select((int)udp->s+1,&f,nullptr,nullptr,&t);}else if(!got)Sleep(1);}}
  void begin(){lockstep=getenv("IDAS_LOCKSTEP");epoch=uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count());worker=std::thread([this]{run();});}
  ~Link(){stop=true;if(worker.joinable())worker.join();}
  // ---- what the board does
  void power(bool x)override{std::lock_guard l(lock);if(on==x&&!x)return;on=x;startAt=0;if(x){epoch++;seq=acked=0;for(auto&m:mine)m.clear();}emit(kData);}
  bool alive(){return heard&&!left&&peerOn&&now()-lastHeard<.5;}
  bool partner()override{std::lock_guard l(lock);return alive()&&startAt&&now()>=startAt;}
  void send(const u8*m,u32 size)override{std::lock_guard l(lock);seq++;mine[seq%kKeep].assign(m,m+size);emit(kData);}
  bool receive(u8*other,u8*own,u32 size)override{
    std::unique_lock l(lock);
    if(lockstep&&seq<=kStore)return alive();if(lockstep)news.wait_for(l,std::chrono::seconds(5),[&]{return left||!peerOn||(playing?newest>=play:newest>0);}); // tests: both at the same step, however fast they run
    if(!alive()||!newest)return false;
    {
      if(!playing){if(!lockstep&&newest<=kStore)return true;playing=true;play=lockstep?1:newest-kStore;spare=99;window=0;calm=240;}
      if(newest>=play+(lockstep?30:12)){lost+=newest-play;play=newest;}                                    // far behind, after a pause: catch up at once
      while(play<newest&&in[play%kKeep].seq!=play){play++;lost++;}
      if(newest>=play&&in[play%kKeep].seq==play){latest=in[play%kKeep].m;play++;spare=std::min(spare,int(newest+1-play));
        if(!lockstep&&++window>=calm){if(spare>0){play++;}spare=99;window=0;}}                              // one more than ever needed: a picture less delay
      else{late++;window=0;spare=99;calm=std::min(calm*2,3600);}}
    if(latest.size()==size)memcpy(other,latest.data(),size);
    if(seq>=2&&mine[(seq-1)%kKeep].size()==size)memcpy(own,mine[(seq-1)%kKeep].data(),size);
    return true;}
};
Link*theLink;
}
std::string linkStart(const std::string&how){
  std::vector<std::string>w;for(size_t a=0;;){size_t b=how.find(':',a);w.push_back(how.substr(a,b-a));if(b==std::string::npos)break;a=b+1;}
  auto l=std::make_unique<Link>();
  if(w[0]=="udp"&&w.size()==5){
    WSADATA d;WSAStartup(MAKEWORD(2,2),&d);l->node=atoi(w[1].c_str());auto u=std::make_unique<UdpWire>();int port=atoi(w[3].c_str());l->session=strtoull(w[4].c_str(),nullptr,16);
    u->s=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);u_long yes=1;ioctlsocket(u->s,FIONBIO,&yes);DWORD no=0,got;WSAIoctl(u->s,SIO_UDP_CONNRESET,&no,sizeof no,nullptr,0,&got,nullptr,nullptr);int room=1<<20;setsockopt(u->s,SOL_SOCKET,SO_RCVBUF,(char*)&room,sizeof room);
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(l->node?0:port);bool ok=false;for(int i=0;i<30&&!ok;i++){ok=!bind(u->s,(sockaddr*)&a,sizeof a);if(!ok)Sleep(100);}if(!ok)return"The network port "+std::to_string(port)+" is in use by another program.";
    if(l->node){u->peer.sin_family=AF_INET;u->peer.sin_port=htons(port);if(inet_pton(AF_INET,w[2].c_str(),&u->peer.sin_addr)!=1)return"That is not an address: "+w[2];u->known=u->fixed=true;}
    l->udp=u.get();l->wire=std::move(u);
  }else if(w[0]=="steam"&&w.size()==4){
    l->node=atoi(w[1].c_str());l->session=strtoull(w[3].c_str(),nullptr,16);std::string e=steam::start();if(!e.empty())return e;l->wire=steam::wire(strtoull(w[2].c_str(),nullptr,10));
  }else return"The link was not understood: "+how;
  if(const char*t=getenv("IDAS_LINE")){auto b=std::make_unique<BadWire>();sscanf(t,"%d,%d,%d",&b->ms,&b->more,&b->lose);b->w=std::move(l->wire);l->wire=std::move(b);}
  theLink=l.release();theLink->begin();idasCable=theLink;return"";}
LinkState linkState(){if(!theLink)return{};std::lock_guard l(theLink->lock);return{theLink->on,theLink->alive(),theLink->left,(int)theLink->ping,theLink->playing?int(theLink->newest+1-theLink->play):0,theLink->lost,theLink->late,theLink->sent,theLink->bytes,theLink->heard?now()-theLink->lastHeard:-1};}
void linkStop(bool bye){if(!theLink)return;idasCable=nullptr;if(bye){{std::lock_guard l(theLink->lock);for(int i=0;i<4;i++)theLink->emit(kBye);}if(!theLink->udp)Sleep(300);}theLink->stop=true;if(theLink->worker.joinable())theLink->worker.join();std::lock_guard l(theLink->lock);if(theLink->udp)closesocket(std::exchange(theLink->udp->s,INVALID_SOCKET));} // the object stays: the board may still hold it
