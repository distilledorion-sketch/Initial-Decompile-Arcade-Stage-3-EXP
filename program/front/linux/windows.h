// Linux: the few Windows names that the shared source uses. The types come with DXVK, which provides Direct3D 11 on Linux.
#pragma once
#include_next <windows.h>
#include <strings.h>
#include <stddef.h>
#include <time.h>
#include <sys/mman.h>
typedef float*LPFLOAT;
#ifndef __stdcall
#define __stdcall
#endif
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef APIENTRY
#define APIENTRY
#endif
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define PAGE_EXECUTE_READWRITE 0x40
static inline void*VirtualAlloc(void*at,size_t n,DWORD,DWORD){void*p=mmap(at,n,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);return p==MAP_FAILED?nullptr:p;}
static inline BOOL QueryPerformanceFrequency(LARGE_INTEGER*f){f->QuadPart=1000000000;return 1;}
static inline BOOL QueryPerformanceCounter(LARGE_INTEGER*c){timespec t;clock_gettime(CLOCK_MONOTONIC,&t);c->QuadPart=t.tv_sec*1000000000ll+t.tv_nsec;return 1;}
