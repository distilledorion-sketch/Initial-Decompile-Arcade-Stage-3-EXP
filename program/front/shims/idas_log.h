// The log of a game. Its lines go into memory at once and to the disk by a thread of its own, so a slow or sleeping disk never holds the game up.
#pragma once
#include <cstdio>
#include <string>
FILE* idasLogOpen(const std::string&path);       // write to it like to any file; fflush hands the lines over without waiting for the disk
void idasLogDrain(int ms);                       // after fflush or fclose: waits until everything is on the disk, at most so long
