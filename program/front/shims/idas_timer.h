#pragma once
// IDAS_PC: how long the parts of a frame take. 0 shaders, 1 disc, 2 decoding code, 3 drawing, 4 sound memory/other
#include <chrono>
extern double idasTime[8];
struct IdasTimer { int k; std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now(); IdasTimer(int k) : k(k) {} ~IdasTimer() { idasTime[k] += std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count(); } };
