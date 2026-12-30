#pragma once
// Linux: Windows' names for the network functions
#include "win.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
typedef int SOCKET;struct WSADATA{};
#define INVALID_SOCKET (-1)
#define WSAEMSGSIZE EMSGSIZE
#define IOC_VENDOR 0
#define _WSAIOW(a,b) 0
#define MAKEWORD(a,b) 0
inline int WSAStartup(int,WSADATA*){return 0;}inline int closesocket(int s){return close(s);}inline int ioctlsocket(int s,unsigned long k,u_long*v){int x=(int)*v;return ioctl(s,k,&x);}
inline int WSAIoctl(int,int,void*,int,void*,int,DWORD*,void*,void*){return 0;}inline int WSAGetLastError(){return errno;}
inline int recvfrom(int s,char*b,int n,int f,sockaddr*a,int*l){socklen_t k=(socklen_t)*l;int r=(int)recvfrom(s,(void*)b,(size_t)n,f,a,&k);*l=(int)k;return r;}
