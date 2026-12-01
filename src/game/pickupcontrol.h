#ifndef PICKUPCONTROL_H
#define PICKUPCONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ee2c4
class CPickUpControl : public MEModelControl {
public:
    CPickUpControl(undefined4 p_a, undefined4 p_b); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00463e50
    // CPickUpControl::`scalar deleting destructor'
    virtual ~CPickUpControl();

    undefined m_unk0xb8[0x08]; // 0xb8
    MEReferencable* m_unk0xc0; // 0xc0, deleted by the destructor; the type is not known yet
};

#endif // PICKUPCONTROL_H
