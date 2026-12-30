#include <windows.h>
#ifndef _WIN32
#include "win.h"
#include <fcntl.h>
#endif
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <chrono>
#include <cstdlib>
#include <vector>
#include "idas_save.h"
namespace{struct Job{std::string path,to;std::vector<char>data;};std::mutex m;std::condition_variable more,done;std::deque<Job>jobs;bool started=false; // to: another name instead of new contents. The first job stays in the row until it is done
#ifdef _WIN32
std::wstring wide(const std::string&s){int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);std::wstring w(n,0);MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,w.data(),n);return w.c_str();}
#endif
void work(){static const int slow=getenv("IDAS_SLOWDISK")?atoi(getenv("IDAS_SLOWDISK")):0;for(;;){Job j;{std::unique_lock<std::mutex>l(m);more.wait(l,[]{return!jobs.empty();});j=jobs.front();}
  if(slow)Sleep(slow);
#ifndef _WIN32
  const std::string tmp=j.path+".new";if(!j.to.empty()){if(access(j.to.c_str(),0))rename(j.path.c_str(),j.to.c_str());}
  else{int h=open(tmp.c_str(),O_WRONLY|O_CREAT|O_TRUNC,0644);bool ok=h>=0;for(size_t n=0;ok&&n<j.data.size();){auto k=write(h,&j.data[n],j.data.size()-n);ok=k>0;n+=ok?k:0;}ok=ok&&!fsync(h);if(h>=0)close(h);if(ok)rename(tmp.c_str(),j.path.c_str());}
#else
  const auto to=wide(j.path),tmp=to+L".new";if(!j.to.empty())MoveFileExW(to.c_str(),wide(j.to).c_str(),0);
  else{HANDLE h=CreateFileW(tmp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);bool ok=false;if(h!=INVALID_HANDLE_VALUE){DWORD n=0;ok=WriteFile(h,j.data.data(),(DWORD)j.data.size(),&n,nullptr)&&n==j.data.size()&&FlushFileBuffers(h);CloseHandle(h);}
    if(ok)MoveFileExW(tmp.c_str(),to.c_str(),MOVEFILE_REPLACE_EXISTING);}
#endif
  {std::lock_guard<std::mutex>l(m);jobs.pop_front();}done.notify_all();}}
void add(Job j){std::lock_guard<std::mutex>l(m);if(!started){started=true;std::thread(work).detach();}
  if(j.to.empty())for(size_t i=jobs.size();i-->1;)if(jobs[i].path==j.path){if(!jobs[i].to.empty())break;jobs[i].data=std::move(j.data);return;} // not begun yet: the newer contents take its place
  jobs.push_back(std::move(j));more.notify_one();}}
void idasSave(const std::string&path,const void*data,size_t size){add({path,"",{(const char*)data,(const char*)data+size}});}
void idasMove(const std::string&path,const std::string&to){add({path,to,{}});}
int idasSaved(const std::string&path,std::vector<char>&data){std::lock_guard<std::mutex>l(m);for(size_t i=jobs.size();i-->0;)if(jobs[i].path==path){if(!jobs[i].to.empty())return 0;data=jobs[i].data;return 1;}return -1;}
void idasSaveWait(){std::unique_lock<std::mutex>l(m);done.wait_for(l,std::chrono::seconds(60),[]{return jobs.empty();});}
