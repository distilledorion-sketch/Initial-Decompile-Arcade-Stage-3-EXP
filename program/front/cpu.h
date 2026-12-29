#pragma once
#include <string>
#include <stdio.h>
extern bool idasOwnStart;extern int idasView,idasFov;extern bool idasWideView;
void useProcessor(const std::string&kind,const std::string&game,const std::string&folder);   // "native": the translated programs in code/*.dll. "jit": the board library's own, kept to compare with
unsigned long long machineState();              // one number for all memory and registers, to compare two runs
void processorReport(FILE*);
