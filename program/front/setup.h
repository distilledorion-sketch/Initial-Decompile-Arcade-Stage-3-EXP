#pragma once
// Makes the games ready from the player's own files: the disc (.chd or .gdi) and the key chip file (.pic, loose or in a .zip). Only reads there; everything it writes goes to data/<game>.
#include <string>
#include <vector>
#include <mutex>
namespace setup{
  struct News{bool running=false,fresh=false;int percent=-1;std::vector<std::string>lines;}; // lines: what the start screen shows
  News news();void clear();
  bool ready(const std::string&data,int stage);            // is this stage there?
  void begin(void*window,const std::string&data,int stage);// asks for the folder and does the rest in the background
  std::vector<std::string>prepare(const std::string&folder,const std::string&data,bool pictures); // the work itself; also for --setup
  void stop();
}
