#pragma once
// Two cabinets linked over a network: the front end's side. The board that uses it is hardware/core/hw/naomi/naomi_m3comm.cpp
#include <string>
#include <memory>
#include <functional>
#include "hw/naomi/idas_cable.h"
// Something that carries small packets to the other player and may lose them
struct Wire{virtual void send(const void*,int)=0;virtual int receive(void*,int)=0;virtual ~Wire()=default;}; // receive: 0 = nothing there
struct LinkState{bool started,partner,left;int ping,delay;long lost,late,sent,bytes;double silent;};
// HOW is "udp:NODE:ADDRESS:PORT:SESSION" or "steam:NODE:PEER:SESSION". Empty string: fine, else what is wrong
std::string linkStart(const std::string&how);
LinkState linkState();void linkStop(bool bye=true); // without a goodbye: the same link starts again in a moment
