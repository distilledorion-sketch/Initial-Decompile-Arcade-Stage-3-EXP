#pragma once
#include <utility>
#include <cstddef>
#include <type_traits>
#include <windows.h>
// Linux: the smart pointer for Direct3D objects, as the Windows SDK has it
namespace Microsoft::WRL{
template<class T>class ComPtr{
  T*p=nullptr;template<class U>friend class ComPtr;
public:
  struct Ref{using Type=T;ComPtr*c;operator T**()const{return c->ReleaseAndGetAddressOf();}operator void**()const{return(void**)c->ReleaseAndGetAddressOf();}T*operator*()const{return c->p;}ComPtr*get()const{return c;}};
  ComPtr()=default;ComPtr(std::nullptr_t){}ComPtr(T*x):p(x){if(p)p->AddRef();}ComPtr(const ComPtr&o):p(o.p){if(p)p->AddRef();}ComPtr(ComPtr&&o)noexcept:p(std::exchange(o.p,nullptr)){}
  ~ComPtr(){Reset();}
  ComPtr&operator=(const ComPtr&o){ComPtr t(o);std::swap(p,t.p);return*this;}ComPtr&operator=(ComPtr&&o)noexcept{std::swap(p,o.p);return*this;}ComPtr&operator=(T*x){ComPtr t(x);std::swap(p,t.p);return*this;}ComPtr&operator=(std::nullptr_t){Reset();return*this;}
  T*Get()const{return p;}T*operator->()const{return p;}explicit operator bool()const{return p;}bool operator==(const ComPtr&o)const{return p==o.p;}
  Ref operator&(){return{this};}T*const*GetAddressOf()const{return&p;}T**GetAddressOf(){return&p;}T**ReleaseAndGetAddressOf(){Reset();return&p;}
  void Reset(){if(auto x=std::exchange(p,nullptr))x->Release();}
  template<class U>HRESULT As(ComPtr<U>*o)const{return p->QueryInterface(__uuidof(U),(void**)o->ReleaseAndGetAddressOf());}
  template<class U>HRESULT As(U o)const{return As(o.get());}
};}
template<class R>typename R::Type**idasPP(R r){return r.get()->ReleaseAndGetAddressOf();}template<class T>T**idasPP(T**p){return p;}
#undef IID_PPV_ARGS
#define IID_PPV_ARGS(x) __uuidof(typename std::remove_pointer<typename std::remove_pointer<decltype(idasPP(x))>::type>::type),(void**)idasPP(x)
