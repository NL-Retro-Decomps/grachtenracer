#ifndef MISSILETRAIL_H
#define MISSILETRAIL_H

#include <vector>

#include "engine/me3dapi.h"
#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ed7f8
class CMissileTrail : public MEControl {
public:
    CMissileTrail(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0044bef0
    // CMissileTrail::`scalar deleting destructor'
    virtual ~CMissileTrail(); // frees the buffer at 0xa4, member names guessed

    float VTable0x1c(); // vtable+0x1c, the same number as MEParticleSystem's

    // The VC6 vector object starts four bytes before its first pointer, so
    // this lands its pointers at 0xa4, 0xa8 and 0xac. element type guessed
    std::vector<undefined4> m_unk0xa0; // 0xa0, freed by the destructor
    MEFace m_unk0xb0;   // 0xb0, name guessed
};

#endif // MISSILETRAIL_H
