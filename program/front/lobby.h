#pragma once
// Finding a second cabinet: on the local network, or with Steam by a code or at random. The result is a line for linkStart(), and both programs start their game with it.
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
class Lobby{
public:
  struct Game{std::string address;int stage;};
  struct View{bool busy=false;std::string line,code;std::vector<Game>games;};
  View view(){std::lock_guard l(lock);return v;}
  void waitLan(int stage);void searchLan();void joinLan(const std::string&address); // waits for a player; looks for games; joins one
  void waitCode(int stage);void joinCode(std::string code);void random(int stage,bool any);
  void cancel();
  bool matched(std::string&how,int&stage);        // true once: go
  ~Lobby(){cancel();}
private:
  std::mutex lock;View v;std::thread work;std::string how;int with=0;
  template<class F>void run(const std::string&line,F f);
  void say(const std::string&t,const std::string&code="");void done(const std::string&how,int stage,const std::string&line);
};
constexpr int kLinkPort=37391;
