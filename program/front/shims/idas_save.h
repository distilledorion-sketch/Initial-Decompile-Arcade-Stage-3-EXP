#pragma once
// IDAS_PC: saves files on another thread, so a slow disk never stops the game. The new file is finished before it takes the place of the old one, so a power cut cannot ruin a card.
#include <string>
#include <vector>
void idasSave(const std::string& path, const void* data, size_t size);
void idasMove(const std::string& path, const std::string& to);	// gives a file another name, after everything asked for before
int idasSaved(const std::string& path, std::vector<char>& data);	// what the file will hold when all is on the disk. 1: data is it, 0: there will be no such file, -1: nothing is waiting, look on the disk
void idasSaveWait();	// until everything is on the disk, a minute at most
