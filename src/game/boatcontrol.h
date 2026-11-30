#ifndef BOATCONTROL_H
#define BOATCONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only what decompiled code uses is
// declared.

class CFloatingControl : public MEModelControl {
public:
    CFloatingControl(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00441da0
    // CFloatingControl::`scalar deleting destructor'
    virtual ~CFloatingControl();
};

// Held by CBoatControl at 0xd0. Class name not known yet. name guessed
struct CBoatControlUnk0xd0 {
    undefined m_unk0x00[0x08]; // 0x00
    undefined4 m_unk0x08;      // 0x08
};

// GLOBAL: GRACHTEN 0x0050dcc0
// ??_R0?AVCBoatControl@@@8

// VTABLE: GRACHTEN 0x004ed19c
class CBoatControl : public CFloatingControl {
public:
    CBoatControl(undefined4 p_a, undefined4 p_b); // not decompiled yet
    // FUNCTION: GRACHTEN 0x004311a0
    // CBoatControl::`scalar deleting destructor'
    virtual ~CBoatControl();
    undefined m_unk0xb8[0x18];        // 0xb8
    CBoatControlUnk0xd0* m_unk0xd0;   // 0xd0
};

#endif // BOATCONTROL_H
