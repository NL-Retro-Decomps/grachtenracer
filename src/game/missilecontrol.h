#ifndef MISSILECONTROL_H
#define MISSILECONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI.
class CMissileControl : public MEModelControl {
public:
    CMissileControl(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d, undefined4 p_e); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00463050
    // CMissileControl::`scalar deleting destructor'
    virtual ~CMissileControl();
    void VTable0x04(); // vtable+0x04, also lets go of the two objects below

    undefined4 m_unk0xb8;      // 0xb8
    MEReferencable* m_unk0xbc; // 0xbc
    undefined m_unk0xc0[0x18]; // 0xc0
    MEReferencable* m_unk0xd8; // 0xd8
};

#endif // MISSILECONTROL_H
