#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#else
#include "win.h"
#include <fcntl.h>
#define _read read
#define _fdopen fdopen
#define _pipe(p,n,f) pipe2(p,O_CLOEXEC)
#endif
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <vector>
#include <cstdlib>
#include "idas_log.h"
namespace{std::mutex m;std::condition_variable more,done;std::vector<char>waiting;bool ended=false,busy=false,alive=false;int from=-1;
void take(){std::vector<char>b(65536);for(;;){int n=_read(from,b.data(),(unsigned)b.size());std::lock_guard<std::mutex>l(m);if(n<=0){ended=true;more.notify_one();done.notify_all();return;}waiting.insert(waiting.end(),b.begin(),b.begin()+n);more.notify_one();}}
void put(std::string path){static const int slow=getenv("IDAS_SLOWDISK")?atoi(getenv("IDAS_SLOWDISK")):0;if(slow)Sleep(slow);FILE*f=fopen(path.c_str(),"w");
  for(;;){std::vector<char>b;{std::unique_lock<std::mutex>l(m);more.wait(l,[]{return!waiting.empty()||ended;});if(waiting.empty())break;b.swap(waiting);busy=true;}
    if(f){fwrite(b.data(),1,b.size(),f);fflush(f);}{std::lock_guard<std::mutex>l(m);busy=false;}done.notify_all();}
  if(f)fclose(f);{std::lock_guard<std::mutex>l(m);alive=false;}done.notify_all();}}
FILE* idasLogOpen(const std::string&path){int p[2];if(_pipe(p,1<<20,_O_BINARY|_O_NOINHERIT))return nullptr;FILE*f=_fdopen(p[1],"wb");if(!f)return nullptr;setvbuf(f,nullptr,_IOFBF,1<<16);from=p[0];alive=true;std::thread(take).detach();std::thread(put,path).detach();return f;}
void idasLogDrain(int ms){if(from<0)return;Sleep(20);std::unique_lock<std::mutex>l(m);done.wait_for(l,std::chrono::milliseconds(ms),[]{return ended?!alive:waiting.empty()&&!busy;});} // the short sleep: what was just handed over is still on its way through the pipe
