#ifndef MISSILETRAIL_H
#define MISSILETRAIL_H

#include <vector>

#include "engine/me3dapi.h"
#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ed7f8
// SIZE 0x118
class CMissileTrail : public MEControl {
public:
    CMissileTrail(); // loads missile_trail.bmp onto the face
    // FUNCTION: GRACHTEN 0x0044bef0
    // CMissileTrail::`scalar deleting destructor'
    virtual ~CMissileTrail(); // frees the buffer at 0xa4, member names guessed

    float VTable0x1c(); // vtable+0x1c, the same number as MEParticleSystem's
    void FUN_0044c040(const MEVector3& p_position); // 0x0044c040, not decompiled yet; CMissileControl starts it with its position
    void Start();            // name guessed: 0x0044c2c0, sets the flag and the start time

    // The VC6 vector object starts four bytes before its first pointer, so
    // this lands its pointers at 0xa4, 0xa8 and 0xac. element type guessed
    std::vector<undefined4> m_unk0xa0; // 0xa0, freed by the destructor
    MEFace m_unk0xb0;   // 0xb0, name guessed
    int m_unk0xe0;      // 0xe0, 100 at first
    int m_unk0xe4;      // 0xe4, 1000 at first
    int m_unk0xe8;      // 0xe8
    float m_unk0xec;    // 0xec, 0.2 at first
    float m_unk0xf0;    // 0xf0, 2.0 at first
    int m_unk0xf4;      // 0xf4
    int m_unk0xf8;      // 0xf8, 0x7f at first
    int m_unk0xfc;      // 0xfc
    bool m_unk0x100;    // 0x100
    undefined m_unk0x101[0x03]; // 0x101
    int m_unk0x104;     // 0x104, 300 at first
    undefined4 m_unk0x108; // 0x108, not set by the constructor
    float m_unk0x10c;   // 0x10c, 0.05 at first
    float m_unk0x110;   // 0x110, 10.0 at first
    float m_unk0x114;   // 0x114, 1.0 at first
};

MEReferencable* LoadMissileTrailTexture(); // 0x0044bf90, name guessed

#endif // MISSILETRAIL_H
