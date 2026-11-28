#ifndef BOAT_H
#define BOAT_H

#include "decomp.h"

// Class name not confirmed by RTTI; the pick-ups write to it.
class CBoat {
public:
    undefined m_unk0x00[0x168]; // 0x00
    float m_turboTime;          // 0x168
};

#endif // BOAT_H
