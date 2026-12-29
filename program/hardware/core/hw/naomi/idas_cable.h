#pragma once
// IDAS_PC: the cable between two cabinets, as the link board sees it. What carries it (network or Steam) is in front/link.cpp.
#include "types.h"
struct IdasCable {
	int node = 0;                                  // 0: the first cabinet (master), 1: the second
	virtual void power(bool on) = 0;               // the game starts or stops its link board
	virtual bool partner() = 0;                    // the other board runs as well and is heard
	virtual void send(const u8 *message, u32 size) = 0;                      // once per picture: this cabinet's message
	virtual bool receive(u8 *other, u8 *own, u32 size) = 0;                  // the other's message, and the own one as it comes back around the ring. False: the ring stands still
	virtual ~IdasCable() = default;
};
extern IdasCable *idasCable;                       // null: a cabinet by itself
