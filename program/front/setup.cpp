#include "setup.h"
#ifdef _WIN32
#include <windows.h>
#include <shobjidl.h>
#else
#include "win.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <mutex>
#endif
#include <atomic>
#include <thread>
#include <memory>
#include <map>
#include <array>
#include <algorithm>
#include <filesystem>
#include <functional>
#include <cstring>
#include "lzma/LzmaDec.h"
#include "lzma/Alloc.h"
#include "stb/stb_image.h"
namespace fs=std::filesystem;typedef unsigned char u8;typedef unsigned int u32;typedef unsigned long long u64;typedef std::vector<u8>Bytes;
namespace{
struct Game{const char*name,*title,*disc,*chip;u32 crc,look;}; // look: the picture in which the title stands on the screen
const Game games[3]={{"initdexp","Stage 1","gds-0025a","317-0343-com",0x6f77f0bf,2745},{"initdv2e","Stage 2","gds-0027","317-0357-exp",0xca64ba84,2345},{"initdv3e","Stage 3","gds-0033","317-0384-com",0x6bfa821e,2745}};
struct Trouble{std::string what;};
std::mutex lock;setup::News state;std::atomic<bool>stopping{false};
void tell(const std::string&s,int percent){std::lock_guard<std::mutex>l(lock);state.lines={s};state.percent=percent;state.fresh=true;}
u32 crc32(u32 c,const u8*p,size_t n){static const auto t=[]{std::array<std::array<u32,256>,8>t;for(u32 i=0;i<256;i++){u32 v=i;for(int k=0;k<8;k++)v=v&1?v>>1^0xedb88320:v>>1;t[0][i]=v;}for(u32 i=0;i<256;i++)for(int k=1;k<8;k++)t[k][i]=t[k-1][i]>>8^t[0][t[k-1][i]&255];return t;}();
  c=~c;for(;n>=8;n-=8,p+=8){u32 a,b;memcpy(&a,p,4);memcpy(&b,p+4,4);a^=c;c=t[7][a&255]^t[6][a>>8&255]^t[5][a>>16&255]^t[4][a>>24]^t[3][b&255]^t[2][b>>8&255]^t[1][b>>16&255]^t[0][b>>24];}while(n--)c=c>>8^t[0][(c^*p++)&255];return~c;}
u64 big(const u8*p,int n){u64 v=0;while(n--)v=v<<8|*p++;return v;}
u32 little(const u8*p){return p[0]|p[1]<<8|p[2]<<16|(u32)p[3]<<24;}
#ifndef _WIN32
struct File{int h=-1;u64 size=0;explicit File(const fs::path&p){h=::open(p.c_str(),O_RDONLY|O_CLOEXEC);struct stat s;if(h>=0&&!fstat(h,&s)&&S_ISREG(s.st_mode))size=s.st_size;}
  ~File(){if(h>=0)close(h);}File(const File&)=delete;bool ok()const{return h>=0;}
  bool at(u64 pos,void*to,size_t n)const{if(pos>size||n>size-pos)return false;auto*p=(u8*)to;while(n){auto k=pread(h,p,std::min<size_t>(n,1<<24),pos);if(k<=0)return false;p+=k;pos+=k;n-=k;}return true;}
#else
struct File{HANDLE h=INVALID_HANDLE_VALUE;u64 size=0;explicit File(const fs::path&p){h=CreateFileW(p.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);LARGE_INTEGER s{};if(h!=INVALID_HANDLE_VALUE&&GetFileSizeEx(h,&s))size=s.QuadPart;}
  ~File(){if(h!=INVALID_HANDLE_VALUE)CloseHandle(h);}File(const File&)=delete;bool ok()const{return h!=INVALID_HANDLE_VALUE;}
  bool at(u64 pos,void*to,size_t n)const{if(pos>size||n>size-pos)return false;auto*p=(u8*)to;while(n){OVERLAPPED o{};o.Offset=(DWORD)pos;o.OffsetHigh=(DWORD)(pos>>32);DWORD k=0;if(!ReadFile(h,p,(DWORD)std::min<size_t>(n,1<<24),&k,&o)||!k)return false;p+=k;pos+=k;n-=k;}return true;}
#endif
  Bytes part(u64 pos,size_t n)const{if(pos>size||n>size-pos)throw Trouble{"the file ends too early"};Bytes b(n);if(n&&!at(pos,b.data(),n))throw Trouble{"the file cannot be read"};return b;}};
// A disc, in sectors of 2048 bytes. The part with the game starts at sector 45000.
struct Disc{virtual~Disc(){}virtual Bytes read(u32 sector,u32 count,const std::function<void(u32)>&step)=0;Bytes one(u32 s){return read(s,1,nullptr);}};
struct Bits{const Bytes&b;u64 p=0;u32 get(int n){u32 v=0;while(n--){if(p>>3>=b.size())throw Trouble{"the disc file is damaged"};v=v<<1|(b[p>>3]>>(7-(p&7))&1);p++;}return v;}};
struct Chd:Disc{ // MAME's compressed disc file, version 5
  File f;u32 hunk=0,frames=0;std::array<u32,4>codec{};struct Row{int kind;u64 at;u32 size;};std::vector<Row>rows;u32 first=0;
  explicit Chd(const fs::path&p):f(p){
    if(!f.ok())throw Trouble{"the disc file cannot be opened"};auto h=f.part(0,124);if(memcmp(h.data(),"MComprHD",8))throw Trouble{"not a disc file"};if(big(&h[12],4)!=5)throw Trouble{"this disc file is of an old kind (CHD before version 5)"};
    for(int i=0;i<4;i++)codec[i]=(u32)big(&h[16+4*i],4);const u64 size=big(&h[32],8),map=big(&h[40],8);u64 meta=big(&h[48],8);hunk=(u32)big(&h[56],4);if(big(&h[60],4)!=2448||!hunk||hunk%2448||hunk>1<<20||size>4ull<<30)throw Trouble{"not a disc file"};frames=hunk/2448;const u32 n=(u32)((size+hunk-1)/hunk);
    bool gd=false;for(int i=0;meta&&i<200;i++){auto m=f.part(meta,16);u32 tag=(u32)big(&m[0],4);if(tag=='CHGD'||tag=='CHGT')gd=true;meta=big(&m[8],8);}if(!gd)throw Trouble{"not a GD-ROM"};
    if(!codec[0]){auto m=f.part(map,4ull*n);for(u32 i=0;i<n;i++){u64 at=big(&m[4*i],4)*hunk;rows.push_back({at?4:6,at,hunk});}}else unpack(map,n);
    // the volume descriptor of the part with the game is found by its mark
    Bytes keep;u32 seen=~0u;for(u32 i=5000/frames;i<n;i++){if(stopping)throw Trouble{"stopped"};const u32 r=real(i);if(r==seen||rows[r].kind==2)continue;seen=r;if(!open(r,keep))continue;for(u32 k=0;k<frames;k++)if(!memcmp(&keep[k*2352+16],"\1CD001\1\0",8)){first=i*frames+k-16;return;}}
    throw Trouble{"no game on this disc"};}
  void unpack(u64 map,u32 n){
    auto m=f.part(map,16);const u32 len=(u32)big(&m[0],4);u64 at=big(&m[4],6);const int lb=m[12],sb=m[13],pb=m[14];if(len>64<<20||lb>32||sb>32||pb>32)throw Trouble{"the disc file is damaged"};auto packed=f.part(map+16,len);Bits B{packed};
    int w[16];for(int i=0;i<16;){int v=B.get(4);if(v!=1){w[i++]=v;continue;}v=B.get(4);if(v==1)w[i++]=1;else{int k=B.get(4)+3;while(k--&&i<16)w[i++]=v;}}
    u32 hist[33]{};for(int v:w)hist[v]++;hist[0]=0;u32 cur=0;for(int l=32;l>0;l--){u32 next=(cur+hist[l])>>1;hist[l]=cur;cur=next;}
    std::map<std::pair<int,u32>,int>code;for(int i=0;i<16;i++)if(w[i])code[{w[i],hist[w[i]]++}]=i;
    auto dec=[&]{u32 c=0;for(int l=1;l<=15;l++){c=c<<1|B.get(1);auto k=code.find({l,c});if(k!=code.end())return k->second;}throw Trouble{"the disc file is damaged"};};
    Bytes t;t.reserve(n);int again=0;u8 last=0;while(t.size()<n){if(again){t.push_back(last);again--;continue;}int v=dec();if(v==7){t.push_back(last);again=2+dec();}else if(v==8){t.push_back(last);again=18+(dec()<<4);again+=dec();}else t.push_back(last=(u8)v);}
    u64 same=0;for(u8 v:t){if(v<4){u32 l=B.get(lb);B.get(16);rows.push_back({v,at,l});at+=l;}else if(v==4){B.get(16);rows.push_back({4,at,hunk});at+=hunk;}else if(v==5){same=B.get(sb);rows.push_back({5,same,0});}else if(v==9)rows.push_back({5,same,0});else if(v==10)rows.push_back({5,++same,0});else throw Trouble{"this disc file needs a second one (a CHD with a parent)"};}}
  u32 real(u32 i)const{for(int k=0;k<64;k++){if(i>=rows.size())break;if(rows[i].kind!=5)return i;i=(u32)rows[i].at;}throw Trouble{"the disc file is damaged"};}
  bool open(u32 i,Bytes&out,const Bytes*held=nullptr,u64 from=0)const{ // true: 2352 bytes for each frame. false: sound, which the game's part has none of
    const Row&r=rows[i];const auto bad=Trouble{"the disc file is damaged"};out.assign(frames*2352,0);if(r.kind==6)return true;if(r.size>hunk*2)throw bad;Bytes b;if(held&&r.at>=from&&r.at+r.size<=from+held->size())b.assign(held->begin()+(size_t)(r.at-from),held->begin()+(size_t)(r.at-from)+r.size);else b=f.part(r.at,r.size);
    if(r.kind==4){for(u32 k=0;k<frames;k++)memcpy(&out[k*2352],&b[k*2448],2352);return true;}
    const u32 c=codec[r.kind],e=(frames+7)/8,k=hunk<65536?2:3;if(c=='cdfl')return false;if(b.size()<e+k)throw bad;const u32 n=(u32)big(&b[e],k);if(n>b.size()-e-k)throw bad;const u8*p=&b[e+k];
    if(c=='cdlz'){const u8 props[5]={93,0,0,0,4};SizeT to=out.size(),from=n;ELzmaStatus s;if(LzmaDecode(out.data(),&to,p,&from,props,5,LZMA_FINISH_ANY,&s,&g_Alloc)!=SZ_OK||to!=out.size())throw bad;}
    else if(c=='cdzl'){if(stbi_zlib_decode_noheader_buffer((char*)out.data(),(int)out.size(),(const char*)p,(int)n)!=(int)out.size())throw bad;}
    else throw Trouble{"this disc file is packed in a way SH-4AGE does not know"};return true;}
  Bytes read(u32 s,u32 n,const std::function<void(u32)>&step)override{
    if(s<45000)throw Trouble{"the disc file is damaged"};s=s-45000+first;const u32 a=s/frames,z=(s+n-1)/frames;Bytes out((size_t)n*2048);std::atomic<u32>next{a};std::atomic<bool>failed{false};std::string why;std::mutex m;
    // One reader, front to back (a hard disk hates anything else), then all cores unpack what it brought
    for(u32 g=a;g<=z&&!failed&&!stopping;g+=1024){const u32 h=std::min(z,g+1023);u64 lo=~0ull,hi=0;for(u32 i=g;i<=h;i++){const Row&r=rows[real(i)];if(r.kind!=6){lo=std::min(lo,r.at);hi=std::max(hi,r.at+r.size);}}
      Bytes held;if(hi>lo&&hi-lo<=2048ull*hunk&&hi<=f.size)held=f.part(lo,(size_t)(hi-lo));next=g;
      auto work=[&]{Bytes b;try{for(u32 i;!failed&&!stopping&&(i=next++)<=h;){if(!open(real(i),b,&held,lo))throw Trouble{"the disc file is damaged"};for(u32 k=0;k<frames;k++){const u32 q=i*frames+k;if(q>=s&&q<s+n)memcpy(&out[(size_t)(q-s)*2048],&b[k*2352+16],2048);}}}
        catch(const Trouble&t){std::lock_guard<std::mutex>l(m);failed=true;why=t.what;}catch(const std::exception&){std::lock_guard<std::mutex>l(m);failed=true;why="not enough memory";}};
      std::vector<std::thread>t;const u32 many=std::min<u32>(h-g,std::clamp(std::thread::hardware_concurrency(),1u,16u)-1);for(u32 i=0;i<many;i++)t.emplace_back(work);work();for(auto&x:t)x.join();if(step)step((u32)(100ull*(h-a+1)/(z-a+1)));}
    if(failed)throw Trouble{why};if(stopping)throw Trouble{"stopped"};return out;}
};
struct Gdi:Disc{ // a text file that names the tracks, next to them
  std::unique_ptr<File>f;u32 size=2352;
  explicit Gdi(const fs::path&p){File g(p);if(!g.ok()||g.size>65536)throw Trouble{"not a disc file"};auto b=g.part(0,(size_t)g.size);std::string s(b.begin(),b.end());for(size_t i=0;i<s.size();){size_t e=s.find('\n',i);if(e==s.npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;
      unsigned no,at,kind,bytes;int used=0;if(sscanf(l.c_str(),"%u %u %u %u %n",&no,&at,&kind,&bytes,&used)<4||!used||at!=45000)continue;std::string n=l.substr(used);if(!n.empty()&&n[0]=='"'){n=n.substr(1);n=n.substr(0,n.find('"'));}else n=n.substr(0,n.find_first_of(" \t\r"));
      if(bytes!=2352&&bytes!=2048)throw Trouble{"not a disc file"};size=bytes;f=std::make_unique<File>(p.parent_path()/fs::path(std::u8string(n.begin(),n.end())));if(!f->ok())throw Trouble{"the track \""+n+"\" is missing next to it"};return;}
    throw Trouble{"no game on this disc"};}
  Bytes read(u32 s,u32 n,const std::function<void(u32)>&step)override{if(s<45000)throw Trouble{"the disc file is damaged"};s-=45000;if(size==2048)return f->part((u64)s*2048,(size_t)n*2048);Bytes out((size_t)n*2048);for(u32 k=0;k<n;k+=4096){const u32 m=std::min(4096u,n-k);auto b=f->part((u64)(s+k)*2352,(size_t)m*2352);for(u32 i=0;i<m;i++)memcpy(&out[(size_t)(k+i)*2048],&b[(size_t)i*2352+16],2048);if(step)step(100ull*k/n);if(stopping)throw Trouble{"stopped"};}return out;}
};
std::string low(std::string s){for(char&c:s)c=(char)tolower((u8)c);return s;}
std::string text(const fs::path&p){auto s=p.u8string();return{s.begin(),s.end()};}
struct Chip{std::string name;Bytes data;}; // name: small letters, without the ending
void fromZip(const fs::path&p,std::vector<Chip>&out){
  File f(p);if(!f.ok()||f.size<22)return;const size_t n=(size_t)std::min<u64>(f.size,65557);auto b=f.part(f.size-n,n);size_t e=n-22;while(memcmp(&b[e],"PK\5\6",4)){if(!e)return;e--;}
  const u32 count=b[e+10]|b[e+11]<<8,size=little(&b[e+12]),at=little(&b[e+16]);if(size>16<<20)return;auto d=f.part(at,size);size_t q=0;
  for(u32 i=0;i<count&&q+46<=d.size()&&!memcmp(&d[q],"PK\1\2",4);i++){const u32 how=d[q+10]|d[q+11]<<8,packed=little(&d[q+20]),full=little(&d[q+24]),nl=d[q+28]|d[q+29]<<8,skip=(d[q+30]|d[q+31]<<8)+(d[q+32]|d[q+33]<<8),pos=little(&d[q+42]);if(q+46+nl>d.size())return;
    std::string name=low(std::string((char*)&d[q+46],nl));q+=46+nl+skip;if(name.size()<4||name.compare(name.size()-4,4,".pic")||full<0x4000||full>1<<20||packed>1<<20)continue;
    auto h=f.part(pos,30);auto c=f.part((u64)pos+30+(h[26]|h[27]<<8)+(h[28]|h[29]<<8),packed);Bytes o(full);if(how==0&&packed==full)o=c;else if(how!=8||stbi_zlib_decode_noheader_buffer((char*)o.data(),(int)full,(char*)c.data(),(int)packed)!=(int)full)continue;
    size_t s=name.find_last_of("/\\");if(s!=name.npos)name=name.substr(s+1);out.push_back({name.substr(0,name.size()-4),o});}}
bool find(const Bytes&dir,const std::string&name,u32&at,u32&size){for(size_t p=0;p+33<dir.size()&&dir[p];p+=dir[p]){size_t n=dir[p+32];if(p+33+n>dir.size())break;std::string s((char*)&dir[p+33],n);if(s.substr(0,s.find(';'))==name.substr(0,name.find(';'))){at=little(&dir[p+2]);size=little(&dir[p+10]);return true;}}return false;}
void write(const fs::path&to,const Bytes&b){fs::path t=to;t+=".new";
#ifndef _WIN32
  int h=::open(t.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_CLOEXEC,0644);if(h<0)throw Trouble{"nothing can be written to "+text(to.parent_path())};bool ok=true;for(size_t i=0;ok&&i<b.size();){auto k=::write(h,&b[i],std::min<size_t>(b.size()-i,1<<24));ok=k>0;i+=ok?k:0;}ok=ok&&!fsync(h);close(h);
  if(!ok||rename(t.c_str(),to.c_str())){unlink(t.c_str());throw Trouble{"the disk is full, or nothing can be written to "+text(to.parent_path())};}}
#else
  HANDLE h=CreateFileW(t.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);if(h==INVALID_HANDLE_VALUE)throw Trouble{"nothing can be written to "+text(to.parent_path())};bool ok=true;for(size_t i=0;ok&&i<b.size();){DWORD k=0;ok=WriteFile(h,&b[i],(DWORD)std::min<size_t>(b.size()-i,1<<24),&k,nullptr)&&k;i+=k;}CloseHandle(h);
  if(!ok||!MoveFileExW(t.c_str(),to.c_str(),MOVEFILE_REPLACE_EXISTING)){DeleteFileW(t.c_str());throw Trouble{"the disk is full, or nothing can be written to "+text(to.parent_path())};}}
#endif
// The start screen's title pictures are taken from the player's own game: it runs unseen until its title stands there
bool picture(const Game&g,int stage,const fs::path&data){
#ifndef _WIN32
  const fs::path work=data/"work";std::error_code e;fs::remove_all(work,e);fs::create_directories(work,e);const auto n=std::to_string(g.look);
  idasRun({idasMe(),std::to_string(stage),"--test",work.string(),"--save",(work/"save").string(),"--frames",std::to_string(g.look+1),"--every",n,"--set","internal_resolution=960x720"},true,300,[]{return(bool)stopping;});
  char name[40];snprintf(name,40,"%06u.bmp",g.look);bool ok=false;
  if(HBITMAP b=LoadImageA(nullptr,(work/name).c_str(),0,0,0,0)){const double k=960/240.;const int w=980,h=460,row=w*3+3&~3;BITMAPINFO bi{{40,w,-h,1,32,BI_RGB,0,0,0,0,0}};void*px;HDC a=CreateCompatibleDC(nullptr),d=CreateCompatibleDC(nullptr);HBITMAP o=CreateDIBSection(nullptr,&bi,0,&px,nullptr,0);SelectObject(a,b);SelectObject(d,o);
    StretchBlt(d,0,0,w,h,a,(int)(24*k),(int)(40*k),(int)(196*k),(int)(92*k),SRCCOPY);BITMAPFILEHEADER fh{0x4d42,(DWORD)(54+row*h),0,0,54};bi={{40,w,h,1,24,BI_RGB,(DWORD)(row*h),0,0,0,0}};Bytes out(54+row*h);memcpy(&out[0],&fh,14);memcpy(&out[14],&bi,40);bool seen=false;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)for(int c=0;c<3;c++){u8 v=u8(((u32*)px)[(size_t)y*w+x]>>8*c);seen|=v>60;out[54+(size_t)(h-1-y)*row+x*3+c]=v;}DeleteDC(a);DeleteDC(d);DeleteObject(o);DeleteObject(b);if(seen)try{write(data/g.name/"logo.bmp",out);ok=true;}catch(...){}}
  fs::remove_all(work,e);return ok;}
#else
  wchar_t me[MAX_PATH*4];GetModuleFileNameW(nullptr,me,MAX_PATH*4);const fs::path work=data/"work";std::error_code e;fs::remove_all(work,e);fs::create_directories(work,e);
  std::wstring c=L"\""+std::wstring(me)+L"\" "+std::to_wstring(stage)+L" --test \""+work.wstring()+L"\" --save \""+(work/"save").wstring()+L"\" --frames "+std::to_wstring(g.look+1)+L" --every "+std::to_wstring(g.look)+L" --set internal_resolution=1920x1440";
  STARTUPINFOW s{sizeof s};PROCESS_INFORMATION p{};if(!CreateProcessW(nullptr,c.data(),nullptr,nullptr,FALSE,BELOW_NORMAL_PRIORITY_CLASS,nullptr,nullptr,&s,&p))return false;
  DWORD end=WAIT_TIMEOUT;for(int i=0;i<1200&&end==WAIT_TIMEOUT&&!stopping;i++)end=WaitForSingleObject(p.hProcess,100);if(end==WAIT_TIMEOUT)TerminateProcess(p.hProcess,1),WaitForSingleObject(p.hProcess,5000);CloseHandle(p.hThread);CloseHandle(p.hProcess);
  char n[40];snprintf(n,40,"%06u.bmp",g.look);bool ok=false;
  if(HBITMAP b=(HBITMAP)LoadImageW(nullptr,(work/n).c_str(),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION)){BITMAP i;GetObject(b,sizeof i,&i);const double k=i.bmWidth/240.;const int w=980,h=460,row=w*3+3&~3;
    BITMAPFILEHEADER fh{0x4d42,(DWORD)(54+row*h),0,0,54};BITMAPINFO bi{{40,w,h,1,24,BI_RGB,(DWORD)(row*h),0,0,0,0}};void*px;HDC a=CreateCompatibleDC(nullptr),d=CreateCompatibleDC(nullptr);HBITMAP o=CreateDIBSection(nullptr,&bi,DIB_RGB_COLORS,&px,nullptr,0);auto x=SelectObject(a,b),y=SelectObject(d,o);
    SetStretchBltMode(d,HALFTONE);SetBrushOrgEx(d,0,0,nullptr);StretchBlt(d,0,0,w,h,a,(int)(24*k),(int)(40*k),(int)(196*k),(int)(92*k),SRCCOPY);GdiFlush();
    Bytes out(54+row*h);memcpy(&out[0],&fh,14);memcpy(&out[14],&bi,40);memcpy(&out[54],px,row*h);SelectObject(a,x);SelectObject(d,y);DeleteDC(a);DeleteDC(d);DeleteObject(o);DeleteObject(b);
    bool seen=false;for(size_t q=54;q<out.size();q++)seen|=out[q]>60;if(seen)try{write(data/g.name/"logo.bmp",out);ok=true;}catch(...){}}
  fs::remove_all(work,e);return ok;}
#endif
void one(const Game&g,int stage,const std::vector<fs::path>&discs,const std::vector<Chip>&chips,const fs::path&data,int step){
  const std::string t=std::string("Initial D Arcade ")+g.title+": ";tell(t+"looking for the disc ...",step*33);
  const Chip*chip=nullptr;for(auto&c:chips)if(c.name==g.chip)chip=&c;const bool has=std::any_of(discs.begin(),discs.end(),[&](auto&d){return low(text(d.stem()))==g.disc;});if(!chip&&!has)throw Trouble{std::string("not in this folder (needs ")+g.disc+".chd and "+g.chip+".pic)"};
  if(!chip)throw Trouble{std::string("the key chip file is missing (")+g.chip+".pic, it is in "+g.name+".zip)"};
  const u8*P=chip->data.data();std::string name;for(int half:{0x7c0,0x7e0})for(int i=0;i<7;i++)name+=(char)P[half+2*i];name=name.c_str();if(P[0x6ee]||name.empty())throw Trouble{"the key chip file is damaged"};
  std::vector<fs::path>row;for(int turn=0;turn<2;turn++)for(auto&d:discs)if((low(text(d.stem()))==g.disc)==(turn==0))row.push_back(d);std::string why;
  for(auto&d:row){if(stopping)throw Trouble{"stopped"};const bool named=low(text(d.stem()))==g.disc;
    try{std::unique_ptr<Disc>disc;if(low(text(d.extension()))==".gdi")disc=std::make_unique<Gdi>(d);else disc=std::make_unique<Chd>(d);
      u32 at,size;auto dir=disc->one(little(&disc->one(little(&disc->one(45016)[0x8c]))[2]));if(!find(dir,name,at,size))throw Trouble{"it is the disc of another game"};
      if(size==0x100){auto b=disc->one(at);std::string n((char*)&b[0xc0],19);n=n.c_str();while(!n.empty()&&n.back()==' ')n.pop_back();if(!find(dir,n,at,size))throw Trouble{"no game on this disc"};}
      if(size>600u<<20||size<1<<20)throw Trouble{"no game on this disc"};
      auto b=disc->read(at,(size+2047)/2048,[&](u32 p){tell(t+"copying from the disc ...",step*33+(int)p*20/100);});
      tell(t+"checking ...",step*33+20);if(crc32(0,b.data(),b.size())!=g.crc)throw Trouble{"this is another version of the game, or the copy is damaged. SH-4AGE needs the export version"};
      std::error_code e;fs::create_directories(data/g.name,e);write(data/g.name/(std::string(g.chip)+".pic"),Bytes(P,P+0x4000));write(data/g.name/"disc.bin",b);return;}
    catch(const Trouble&x){if(x.what=="stopped"||x.what.find("written")!=x.what.npos)throw;if(named||why.empty())why=text(d.filename())+": "+x.what;}}
  throw Trouble{why.empty()?std::string("the disc is missing (")+g.disc+".chd)":why};}
}
namespace setup{
News news(){std::lock_guard<std::mutex>l(lock);News n=state;state.fresh=false;return n;}
void clear(){std::lock_guard<std::mutex>l(lock);if(!state.running)state={};}
bool ready(const std::string&data,int stage){std::error_code e;const auto&g=games[stage-1];return fs::exists(data+"/"+g.name+"/disc.bin",e)&&fs::exists(data+"/"+g.name+"/"+g.chip+".pic",e);}
std::vector<std::string>prepare(const std::string&folder,const std::string&dataDir,bool pictures){
  std::vector<std::string>said;std::vector<fs::path>discs;std::vector<Chip>chips;const fs::path data(dataDir);std::error_code e;tell("Looking through the folder ...",0);int seen=0;
  for(fs::recursive_directory_iterator i(fs::path(folder),fs::directory_options::skip_permission_denied,e),z;!e&&i!=z&&seen<200000&&!stopping;i.increment(e),seen++){std::error_code k;if(i.depth()>6)i.disable_recursion_pending();if(!i->is_regular_file(k))continue;const std::string x=low(text(i->path().extension()));
    try{if(x==".chd"||x==".gdi")discs.push_back(i->path());else if(x==".zip"&&i->file_size(k)<1ull<<30)fromZip(i->path(),chips);else if(x==".pic"){File f(i->path());if(f.ok()&&f.size>=0x4000&&f.size<1<<20)chips.push_back({low(text(i->path().stem())),f.part(0,(size_t)f.size)});}}catch(const Trouble&){}}
  int good=0;for(int s=1;s<=3&&!stopping;s++){const auto&g=games[s-1];const std::string t=std::string(g.title)+": ";
    if(!ready(dataDir,s))try{one(g,s,discs,chips,data,s-1);}catch(const Trouble&x){said.push_back(t+x.what+".");continue;}catch(const std::exception&){said.push_back(t+"not enough memory.");continue;}
    if(pictures&&!fs::exists(data/g.name/"logo.bmp",e)){tell(std::string("Initial D Arcade ")+g.title+": first start ...",(s-1)*33+25);if(!picture(g,s,data)&&!stopping){said.push_back(t+"ready, but its first start did not get as far as the title.");good++;continue;}}
    good++;said.push_back(t+"ready.");}
  if(!good&&discs.empty()&&chips.empty())said={"There are no disc files (.chd or .gdi) in this folder."};return said;}
void begin(void*window,const std::string&data,int){
  {std::lock_guard<std::mutex>l(lock);if(state.running)return;state={};state.running=state.fresh=true;state.lines={"Choose the folder with your own game files."};}
#ifndef _WIN32
  std::thread([=]{std::string folder=idasDropped();if(const char*t=getenv("IDAS_FOLDER"))folder=t;std::vector<std::string>said; // the desktop's own window for choosing a folder, or a folder dragged onto the game's window
    if(folder.empty()){const char*with[]={"zenity --file-selection --directory --title='The folder with your own game discs and key chip files' 2>/dev/null","kdialog --title 'The folder with your own game discs and key chip files' --getexistingdirectory \"$HOME\" 2>/dev/null"};bool any=false;const char*k=getenv("XDG_CURRENT_DESKTOP");const int first=k&&strstr(k,"KDE")?1:0;
      for(int i=0;i<2&&!any;i++){const char*c=with[first^i];if(system((std::string("command -v ")+std::string(c,strchr(c,' '))+" >/dev/null 2>&1").c_str()))continue;any=true;if(FILE*p=popen(c,"r")){char b[4096]{};if(fgets(b,sizeof b,p))folder=b;pclose(p);while(!folder.empty()&&folder.back()=='\n')folder.pop_back();}}
      if(!any)said={"Drag the folder with your game files onto this window."};}
    if(!folder.empty())said=prepare(folder,data,true);std::lock_guard<std::mutex>l(lock);state={};state.lines=said;state.fresh=true;}).detach();}
#else
  std::thread([=]{CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);std::string folder;IFileOpenDialog*d=nullptr;
    if(const char*t=getenv("IDAS_FOLDER"))folder=t;else if(SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_ALL,IID_PPV_ARGS(&d)))){DWORD o;d->GetOptions(&o);d->SetOptions(o|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM|FOS_NOCHANGEDIR);d->SetTitle(L"The folder with your own game discs (.chd) and key chip files (.pic or .zip)");IShellItem*i=nullptr;
      if(SUCCEEDED(d->Show((HWND)window))&&SUCCEEDED(d->GetResult(&i))){PWSTR w=nullptr;if(SUCCEEDED(i->GetDisplayName(SIGDN_FILESYSPATH,&w))){folder=text(fs::path(w));CoTaskMemFree(w);}i->Release();}d->Release();}
    CoUninitialize();std::vector<std::string>said;if(!folder.empty())said=prepare(folder,data,true);std::lock_guard<std::mutex>l(lock);state={};state.lines=said;state.fresh=true;}).detach();}
#endif
void stop(){stopping=true;for(int i=0;i<300;i++){{std::lock_guard<std::mutex>l(lock);if(!state.running)return;}Sleep(20);}}
}
