// The graphics card's small programs. On Windows they are compiled where they are needed. Linux has no such compiler: there they come from data/dc/shaders_made.bin,
// which a Windows run with IDAS_SHADERS=file writes: everything that was compiled in that run (tools/linux_shaders.py asks for every possible one).
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#include <d3dcompiler.h>
#undef D3DCompile
#else
#include <windows.h>
#include <d3dcompiler.h>
#endif
#include <xxhash.h>
#include "lzma/LzmaDec.h"
#include "lzma/Alloc.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>
typedef unsigned long long u64;typedef unsigned u32;
std::string idasShaderFile;
static u64 key(const void*s,size_t n,const D3D_SHADER_MACRO*d,const char*f,const char*p){std::string t((const char*)s,n);const bool shadow=!strcmp(f,"modifierVolume");for(auto x:{f,p}){t+='\0';t+=x;}
  for(;d&&d->Name;d++){if(shadow)continue; // what the last other shader left in the switches it does not look at
    t+='\0';t+=d->Name;t+='=';t+=d->Definition?d->Definition:"";}return XXH3_64bits(t.data(),t.size());}
#pragma pack(push,1)
struct Row{u64 key;u32 at,size;};
#pragma pack(pop)
namespace{struct Blob:ID3DBlob{std::atomic<ULONG>n{1};std::string own;const char*p=nullptr;SIZE_T size=0;
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**o)override{*o=nullptr;return E_NOINTERFACE;}ULONG STDMETHODCALLTYPE AddRef()override{return++n;}ULONG STDMETHODCALLTYPE Release()override{ULONG k=--n;if(!k)delete this;return k;}
  LPVOID STDMETHODCALLTYPE GetBufferPointer()override{return(void*)p;}SIZE_T STDMETHODCALLTYPE GetBufferSize()override{return size;}virtual~Blob(){}};
struct Made{std::string all;const Row*rows=nullptr;u32 n=0;const char*body=nullptr;Made(){if(FILE*f=fopen(idasShaderFile.c_str(),"rb")){char b[65536];for(size_t k;(k=fread(b,1,sizeof b,f))>0;)all.append(b,k);fclose(f);}
    if(all.size()>13+4){const Byte*z=(const Byte*)all.data();u64 full=0;memcpy(&full,z+5,8);if(full==~0ull)full=(u64)256<<20;if(full<=(u64)256<<20){std::string o(full,0);SizeT a=o.size(),b=all.size()-13;ELzmaStatus st;const SRes r=LzmaDecode((Byte*)o.data(),&a,z+13,&b,z,5,LZMA_FINISH_ANY,&st,&g_Alloc);o.resize(r==SZ_OK?a:0);all.swap(o);}}
    if(all.size()>12&&!memcmp(all.data(),"SH4SHAD1",8)){memcpy(&n,&all[8],4);if(12+(size_t)n*sizeof(Row)>all.size()){n=0;return;}rows=(const Row*)&all[12];body=(const char*)(rows+n);}}
  const Row*find(u64 k)const{u32 a=0,b=n;while(a<b){u32 m=(a+b)/2;if(rows[m].key<k)a=m+1;else b=m;}return a<n&&rows[a].key==k&&(size_t)(body-all.data())+rows[a].at+rows[a].size<=all.size()?rows+a:nullptr;}};}
static HRESULT lookUp(LPCVOID s,SIZE_T n,LPCSTR,const D3D_SHADER_MACRO*d,ID3DInclude*,LPCSTR f,LPCSTR p,UINT,UINT,ID3DBlob**out,ID3DBlob**err){
  static const Made made;auto*b=new Blob;if(auto*r=made.find(key(s,n,d,f,p))){b->p=made.body+r->at;b->size=r->size;*out=b;return S_OK;}
  std::string t=std::string("not among the ")+std::to_string(made.n)+" made ones: "+f+" "+p;for(;d&&d->Name;d++)t+=std::string(" ")+d->Name+"="+(d->Definition?d->Definition:"");if(err){b->own=t;b->p=b->own.c_str();b->size=t.size()+1;*err=b;}else delete b;fprintf(stderr,"shader %s\n",t.c_str());return E_FAIL;}
#ifdef _WIN32
static std::mutex lock;static std::map<u64,std::string>made;
extern "C" HRESULT WINAPI idasCompile(LPCVOID s,SIZE_T n,LPCSTR name,const D3D_SHADER_MACRO*d,ID3DInclude*i,LPCSTR f,LPCSTR p,UINT a,UINT b,ID3DBlob**out,ID3DBlob**err){
  static const bool pack=getenv("IDAS_MADE");if(pack){idasShaderFile=getenv("IDAS_MADE");return lookUp(s,n,name,d,i,f,p,a,b,out,err);} // tests: the file for Linux, on Windows
  HRESULT h=D3DCompile(s,n,name,d,i,f,p,a,b,out,err);static const char*to=getenv("IDAS_SHADERS");if(to&&SUCCEEDED(h)&&*out){std::lock_guard<std::mutex>l(lock);made[key(s,n,d,f,p)]=std::string((char*)(*out)->GetBufferPointer(),(*out)->GetBufferSize());}return h;}
void idasShadersWrite(){const char*to=getenv("IDAS_SHADERS");if(!to)return;std::lock_guard<std::mutex>l(lock);std::map<std::string,u32>at;std::string body;std::vector<Row>rows;for(auto&x:made){auto i=at.find(x.second);if(i==at.end()){i=at.emplace(x.second,(u32)body.size()).first;body+=x.second;}rows.push_back({x.first,i->second,(u32)x.second.size()});}
  if(FILE*f=fopen(to,"wb")){u32 n=(u32)rows.size();fwrite("SH4SHAD1",1,8,f);fwrite(&n,4,1,f);fwrite(rows.data(),sizeof(Row),n,f);fwrite(body.data(),1,body.size(),f);fclose(f);}}
#else
extern "C" HRESULT WINAPI D3DCreateBlob(SIZE_T n,ID3DBlob**o){auto*b=new Blob;b->own.resize(n);b->p=b->own.data();b->size=n;*o=b;return S_OK;}
extern "C" HRESULT WINAPI D3DCompile(LPCVOID s,SIZE_T n,LPCSTR name,const D3D_SHADER_MACRO*d,ID3DInclude*i,LPCSTR f,LPCSTR p,UINT a,UINT b,ID3DBlob**out,ID3DBlob**err){return lookUp(s,n,name,d,i,f,p,a,b,out,err);}
#endif
