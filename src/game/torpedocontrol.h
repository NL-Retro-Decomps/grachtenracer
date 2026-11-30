#ifndef TORPEDOCONTROL_H
#define TORPEDOCONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ed4a8
class CFakeFloatingControl : public MEModelControl {
public:
    CFakeFloatingControl(METransform p_matrix, bool p_unk);
    // FUNCTION: GRACHTEN 0x00440430
    // CFakeFloatingControl::`scalar deleting destructor'
    virtual ~CFakeFloatingControl();
};

// VTABLE: GRACHTEN 0x004ee324
class CTorpedoControl : public CFakeFloatingControl {
public:
    // FUNCTION: GRACHTEN 0x00464560
    // CTorpedoControl::`scalar deleting destructor'
    virtual ~CTorpedoControl();
    void VTable0x04(); // vtable+0x04

    undefined m_unk0xa4[0x30];  // 0xa4
    MEReferencable* m_unk0xd4;  // 0xd4, released by slot 0x04
};

#endif // TORPEDOCONTROL_H
